#include "Persistence.h"
#include "../Shared/Validation.h"
#include "../Shared/Credentials.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>
using namespace std;
namespace fs = std::filesystem;

namespace {
constexpr size_t maxFileSize = 8 * 1024 * 1024;

// Only regular files are accepted at the application's reserved paths.
bool present(const fs::path& path) {
    auto info = fs::symlink_status(path);
    if (!fs::exists(info)) return false;
    if (!fs::is_regular_file(info)) throw runtime_error("Expected regular file at " + path.string());
    return true;
}

string readBytes(const fs::path& path) {
    if (!present(path)) throw runtime_error("Missing file " + path.string());
    auto length = fs::file_size(path);
    if (length == 0 || length > maxFileSize)
        throw runtime_error("Empty or oversized file " + path.string());
    ifstream in(path, ios::binary);
    string bytes(static_cast<size_t>(length), '\0');
    if (!in.read(bytes.data(), static_cast<streamsize>(length)) ||
        in.peek() != char_traits<char>::eof() || in.bad())
        throw runtime_error("Could not read " + path.string());
    return bytes;
}

void expect(istream& in, const string& wanted) {
    string token;
    check::rule(bool(in >> token) && token == wanted, "Expected " + wanted + " in data file.");
}

size_t readCount(istream& in, size_t limit) {
    size_t count = 0;
    check::rule(bool(in >> count) && count <= limit, "Invalid record count.");
    return count;
}

Status readStatus(istream& in) {
    int value = 0;
    check::rule(bool(in >> value) && value >= 0 && value <= 4, "Bad status code.");
    return static_cast<Status>(value);
}
}

FileStore::FileStore(const fs::path& directory)
    : primary(directory / "scfms.txt"), backup(directory / "scfms.bak"),
      temporary(directory / "scfms.tmp"), damaged(directory / "scfms.damaged") {}

// Quoted fields retain embedded spaces, double quotes and backslashes.
string FileStore::encode(const MaintenanceSystem& system) {
    ostringstream out;
    out.exceptions(ios::badbit | ios::failbit);
    out << "SCFMS 1\nUSERS " << system.verifiers.size() << '\n';
    for (const auto& item : system.verifiers) {
        const Person* p = system.findUser(item.first);
        if (!p) throw logic_error("Missing user record.");
        out << "U " << static_cast<int>(roleOf(*p)) << ' ' << quoted(p->getID()) << ' '
            << quoted(p->getName()) << ' ' << quoted(p->getEmail()) << ' ' << quoted(item.second) << '\n';
    }
    out << "REQUESTS " << system.requests.size() << '\n';
    for (const auto& job : system.requests) {
        out << "R " << quoted(job->id()) << ' ' << quoted(job->owner()) << ' '
            << quoted(job->place) << ' ' << quoted(job->problem) << ' ' << quoted(job->description)
            << ' ' << static_cast<int>(job->status()) << ' ' << quoted(job->technician())
            << ' ' << quoted(job->target()) << ' ' << job->history.size() << '\n';
        job->history.forEach([&out](const ServiceHistory& e) {
            out << "H " << quoted(e.date) << ' ' << quoted(e.actor) << ' '
                << static_cast<int>(e.before) << ' ' << static_cast<int>(e.after)
                << ' ' << quoted(e.notes) << '\n';
        });
    }
    out << "QUEUE " << system.pending.size() << '\n';
    system.pending.forEach([&out](const string& key) { out << "Q " << quoted(key) << '\n'; });
    out << "END\n";
    string body = out.str();
    return "SHA256 " + credentials::checksum(body) + "\n" + body;
}

// Build a separate object. A parsing error releases it without installing partial data.
unique_ptr<MaintenanceSystem> FileStore::decode(const string& data) {
    size_t newline = data.find('\n');
    check::rule(newline == 71, "Invalid snapshot header.");
    string body = data.substr(newline + 1);
    check::rule(data.substr(0, newline) == "SHA256 " + credentials::checksum(body),
                "Checksum mismatch.");
    istringstream in(body);
    auto result = make_unique<MaintenanceSystem>();
    expect(in, "SCFMS");
    expect(in, "1");
    expect(in, "USERS");
    size_t userCount = readCount(in, body.size());
    size_t managers = 0;
    for (size_t i = 0; i < userCount; ++i) {
        expect(in, "U");
        int role = -1;
        string id, name, email, verifier;
        check::rule(bool(in >> role >> quoted(id) >> quoted(name) >> quoted(email) >> quoted(verifier))
                    && role >= 0 && role <= 2, "Malformed user.");
        if (role == static_cast<int>(Role::Manager)) ++managers;
        result->addAccount(static_cast<Role>(role), id, name, email, verifier);
    }
    check::rule(managers == 1, "Exactly one manager required.");
    expect(in, "REQUESTS");
    size_t requestCount = readCount(in, body.size());
    for (size_t i = 0; i < requestCount; ++i) {
        expect(in, "R");
        string id, owner, location, category, details;
        check::rule(bool(in >> quoted(id) >> quoted(owner) >> quoted(location)
                           >> quoted(category) >> quoted(details)), "Malformed request.");
        check::rule(!result->findRequest(check::id(id)), "Duplicate request ID.");
        auto job = make_unique<MaintenanceRequest>(id, owner, location, category, details);
        job->state = readStatus(in);
        check::rule(bool(in >> quoted(job->techId) >> quoted(job->targetDate)), "Bad assignment.");
        size_t events = readCount(in, body.size());
        for (size_t n = 0; n < events; ++n) {
            expect(in, "H");
            ServiceHistory e;
            check::rule(bool(in >> quoted(e.date) >> quoted(e.actor)), "Missing event fields.");
            e.before = readStatus(in);
            e.after = readStatus(in);
            check::rule(bool(in >> quoted(e.notes)), "Missing history note.");
            job->history.append(e);
        }
        checkHistory(*result, *job);
        result->requests.push_back(move(job));
    }
    expect(in, "QUEUE");
    size_t remaining = readCount(in, requestCount);
    // The registry is append-only. Its pending subsequence must equal the saved FIFO.
    for (const auto& job : result->requests) {
        if (job->status() != Status::Pending) continue;
        expect(in, "Q");
        string id;
        check::rule(remaining && bool(in >> quoted(id)) && id == job->id(),
                    "Incorrect pending queue order or membership.");
        result->pending.enqueue(id);
        --remaining;
    }
    check::rule(remaining == 0, "Unexpected extra queue entries.");
    expect(in, "END");
    check::rule(encode(*result) == data, "Unexpected content or noncanonical data.");
    return result;
}

void FileStore::stage(const string& bytes) const {
    if (bytes.size() > maxFileSize) throw runtime_error("Snapshot exceeds the 8 MiB limit.");
    // Unlink a stale staging file first so another hard link is never truncated.
    if (present(temporary)) fs::remove(temporary);
    ofstream out(temporary, ios::binary | ios::trunc);
    if (!out) throw runtime_error("Cannot open temporary file for writing.");
    out.write(bytes.data(), static_cast<streamsize>(bytes.size()));
    out.close();
    if (!out || readBytes(temporary) != bytes) throw runtime_error("Temporary write failed.");
}

unique_ptr<MaintenanceSystem> FileStore::open(istream& in, ostream& out) {
    bool hasMain = present(primary);
    if (hasMain) {
        try {
            string bytes = readBytes(primary);
            auto restored = decode(bytes);
            lastSaved = move(bytes);
            out << "Loaded saved data.\n";
            return restored;
        } catch (const exception& error) {
            out << "Primary data rejected. " << error.what() << '\n';
        }
    }
    if (!present(backup)) {
        if (hasMain) throw runtime_error("No valid backup. Original file left untouched.");
        if (present(temporary) || present(damaged))
            throw runtime_error("Unresolved data files found. Inspect them before starting a new database.");
        return nullptr;
    }

    string bytes = readBytes(backup);
    auto restored = decode(bytes);
    out << "The primary is missing or damaged. A valid backup is available.\n"
        << "It may lack the latest change. Type RESTORE to use it, or Enter to exit: ";
    string answer;
    if (!getline(in, answer) || answer != "RESTORE")
        throw runtime_error("Recovery declined. Data files left untouched.");
    if (hasMain && present(damaged))
        throw runtime_error("Move scfms.damaged to a safe location before retrying.");
    stage(bytes);
    if (hasMain) fs::rename(primary, damaged);
    fs::rename(temporary, primary);
    lastSaved = move(bytes);
    out << "Backup restored.\n";
    return restored;
}

void FileStore::save(const MaintenanceSystem& system) {
    string bytes = encode(system);
    // If another instance changed the file since login, refuse to overwrite it.
    bool existing = present(primary);
    if (existing != !lastSaved.empty() || (existing && readBytes(primary) != lastSaved))
        throw runtime_error("Data changed outside this session. Restart before editing.");
    stage(bytes);
    if (existing) {
        if (present(backup)) fs::remove(backup);
        fs::rename(primary, backup);
    }
    // If interrupted between renames, the last committed snapshot is still in .bak.
    fs::rename(temporary, primary);
    lastSaved = move(bytes);
}
