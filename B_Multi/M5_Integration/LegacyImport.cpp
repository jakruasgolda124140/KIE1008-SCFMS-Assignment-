#include "../Shared/Console.h"
#include "../Shared/Validation.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
using namespace std;

// Optional first-run migration from Member 1's quoted, user-only file.
// Nothing is saved until every row is valid. The original users.txt stays intact.
void Console::importLegacyUsers() {
    const string path = "users.txt";
    if (!filesystem::exists(path)) return;
    string decision = read("Found users.txt. Type IMPORT to copy users or SKIP to start fresh > ");
    if (decision == "SKIP") return;
    if (decision != "IMPORT") throw runtime_error("Setup cancelled. No users imported.");
    if (!filesystem::is_regular_file(path) || filesystem::file_size(path) > 8 * 1024 * 1024)
        throw runtime_error("Invalid users.txt file.");
    UserManagement old;
    old.loadUsers(path); // Reuse Member 1's loader and its duplicate checks.
    ifstream file(path);
    if (!file) throw runtime_error("Could not open users.txt.");
    string line;
    size_t count = 0;
    while (getline(file, line)) {
        istringstream row(line);
        string title, name, id, email, extra;
        if (!(row >> quoted(title) >> quoted(name) >> quoted(id) >> quoted(email)) || row >> extra)
            throw runtime_error("Malformed users.txt row.");
        const Person* user = old.findUser(id);
        check::rule(user && user->getRole() == title && title != "Facility Manager"
                    && user->getName() == name && user->getEmail() == email, "Invalid legacy user.");
        out << "Importing " << title << " " << check::id(id) << " (" << name << ")\n";
        string passphrase = read("New demo passphrase for this user > ");
        system->registerUser(roleOf(*user), id, name, email, passphrase);
        ++count;
    }
    if (file.bad() || !file.eof()) throw runtime_error("Failed reading users.txt.");
    out << "Imported users: " << count << '\n';
}
