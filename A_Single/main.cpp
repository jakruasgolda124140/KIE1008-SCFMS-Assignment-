// KIE1008 | Smart Campus Facility Maintenance System | C++17
// Standalone edition. Generated from B_Multi by tests/assemble.py.
// M1_Original contains the group-provided Person and UserManagement sources.
// Use fictional login details. See the guide for first-run setup.

#include <cstddef>
#include <cstdint>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iosfwd>
#include <iostream>
#include <map>
#include <memory>
#include <ostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace std;

// ===== M1_Original/Person.h =====
class Person {
private:
    string name;
    string id;
    string email;
    string role;

public:
    Person(string name, string id, string email, string role);

    string getName() const;
    string getID() const;
    string getEmail() const;
    string getRole() const;

    virtual void displayMenu() const = 0;
    virtual bool canChoose(int choice) const = 0;
    virtual ~Person() = default;
};

class FacilityManager : public Person {
public:
    FacilityManager(string name, string id, string email);

    void displayMenu() const override;
    bool canChoose(int choice) const override;
};

class Technician : public Person {
public:
    Technician(string name, string id, string email);

    void displayMenu() const override;
    bool canChoose(int choice) const override;
};

class Requester : public Person {
public:
    Requester(string name, string id, string email);

    void displayMenu() const override;
    bool canChoose(int choice) const override;
};

// ===== M1_Original/Person.cpp =====
// ---------- Person ----------

Person::Person(string name, string id, string email, string role) {
    this->name = name;
    this->id = id;
    this->email = email;
    this->role = role;
}

string Person::getName() const {
    return name;
}

string Person::getID() const {
    return id;
}

string Person::getEmail() const {
    return email;
}

string Person::getRole() const {
    return role;
}

// ---------- Facility Manager ----------

FacilityManager::FacilityManager(string name, string id, string email)
    : Person(name, id, email, "Facility Manager") {
}

void FacilityManager::displayMenu() const {
    cout << "\n--- Facility Manager Menu ---\n";
    cout << "1. Register a user\n";
    cout << "2. Remove a user\n";
    cout << "3. Review and search maintenance requests\n";
    cout << "4. Assign the next pending request\n";
    cout << "5. View jobs, target dates and overdue requests\n";
    cout << "0. Log out\n";
}

bool FacilityManager::canChoose(int choice) const {
    return choice >= 1 && choice <= 5;
}

// ---------- Technician ----------

Technician::Technician(string name, string id, string email)
    : Person(name, id, email, "Technician") {
}

void Technician::displayMenu() const {
    cout << "\n--- Technician Menu ---\n";
    cout << "6. View my assigned jobs\n";
    cout << "7. Update job status and enter repair notes\n";
    cout << "0. Log out\n";
}

bool Technician::canChoose(int choice) const {
    return choice == 6 || choice == 7;
}

// ---------- Requester ----------

Requester::Requester(string name, string id, string email)
    : Person(name, id, email, "Requester") {
}

void Requester::displayMenu() const {
    cout << "\n--- Requester Menu ---\n";
    cout << "8. Submit a maintenance request\n";
    cout << "9. View my requests and their status\n";
    cout << "10. Update my request\n";
    cout << "11. Cancel my request\n";
    cout << "0. Log out\n";
}

bool Requester::canChoose(int choice) const {
    return choice >= 8 && choice <= 11;
}

// ===== M1_Original/UserManagement.h =====
class UserManagement {
private:
    FacilityManager manager;
    vector<Technician> technicians;
    vector<Requester> requesters;

public:
    UserManagement();

    const Person* findUser(string id) const;

    void registerUser(string managerID, string role,
                      string name, string id, string email);

    // Pass the first linked request ID, or an empty string if none exists.
    void removeUser(string managerID, string targetID, string linkedRequestID);

    void saveUsers(string filename) const;
    void loadUsers(string filename);
};

// ===== M1_Original/UserManagement.cpp =====
// The manager is created automatically when the program starts.
UserManagement::UserManagement()
    : manager("Campus Manager", "M001", "manager@campus.edu") {
}

const Person* UserManagement::findUser(string id) const {
    if (manager.getID() == id) {
        return &manager;
    }

    for (const Technician& technician : technicians) {
        if (technician.getID() == id) {
            return &technician;
        }
    }

    for (const Requester& requester : requesters) {
        if (requester.getID() == id) {
            return &requester;
        }
    }

    return nullptr;
}

// Basic campus email format check, shared by registration and file loading.
static bool validEmail(const string& email) {
    size_t at = email.find('@');
    size_t dot = email.rfind('.');

    if (at == string::npos || at == 0 || at != email.rfind('@')) {
        return false;
    }

    if (dot == string::npos || dot <= at + 1 || dot + 1 == email.size()) {
        return false;
    }

    return email.find_first_of(" \t\r\n") == string::npos &&
           email.find("..") == string::npos && email.front() != '.' &&
           email[at - 1] != '.' && email[at + 1] != '.';
}

void UserManagement::registerUser(string managerID, string role,
                                  string name, string id, string email) {
    if (managerID != manager.getID()) {
        throw runtime_error("Only the facility manager can register users.");
    }

    if (name.find_first_not_of(" \t") == string::npos ||
        id.empty() || email.empty()) {
        throw runtime_error("Name, ID and email are required.");
    }

    if (id == "0" || id.find_first_of(" \t") != string::npos) {
        throw runtime_error("Enter an ID without spaces. ID 0 is reserved.");
    }

    if (!validEmail(email)) {
        throw runtime_error("Invalid email format. Example: ali@campus.edu");
    }

    if (findUser(id) != nullptr) {
        throw runtime_error("This user ID already exists.");
    }

    if (role == "Technician") {
        technicians.push_back(Technician(name, id, email));
    } else if (role == "Requester") {
        requesters.push_back(Requester(name, id, email));
    } else {
        throw runtime_error("Choose Technician or Requester.");
    }
}

void UserManagement::removeUser(string managerID, string targetID,
                                string linkedRequestID) {
    if (managerID != manager.getID()) {
        throw runtime_error("Only the facility manager can remove users.");
    }

    if (targetID == manager.getID()) {
        throw runtime_error("The facility manager cannot be removed.");
    }

    // Keep both active assignments and historical request references valid.
    if (!linkedRequestID.empty()) {
        throw invalid_argument("User linked to request " + linkedRequestID +
                               ". Removal refused.");
    }

    for (size_t i = 0; i < technicians.size(); i++) {
        if (technicians[i].getID() == targetID) {
            technicians.erase(technicians.begin() + i);
            return;
        }
    }

    for (size_t i = 0; i < requesters.size(); i++) {
        if (requesters[i].getID() == targetID) {
            requesters.erase(requesters.begin() + i);
            return;
        }
    }

    throw runtime_error("User ID was not found.");
}

// Save one user per line. quoted() preserves names such as "Tan Wei Ming".
static void writeUser(ofstream& file, const Person& user) {
    file << quoted(user.getRole()) << ' '
         << quoted(user.getName()) << ' '
         << quoted(user.getID()) << ' '
         << quoted(user.getEmail()) << '\n';
}

void UserManagement::saveUsers(string filename) const {
    ofstream file(filename);

    if (!file) {
        throw runtime_error("Cannot open the user file for saving.");
    }

    // The fixed manager is created by the constructor on every run.
    for (const Technician& technician : technicians) {
        writeUser(file, technician);
    }

    for (const Requester& requester : requesters) {
        writeUser(file, requester);
    }

    file.close();
    if (!file) {
        throw runtime_error("Could not finish saving users.");
    }
}

void UserManagement::loadUsers(string filename) {
    ifstream file(filename);

    if (!file) {
        throw runtime_error("Cannot open the user file for loading.");
    }

    UserManagement loaded;
    string line;
    // Each saved user occupies one line. A broken field must not consume the next user.
    while (getline(file, line)) {
        istringstream row(line);
        string role, name, id, email;
        if (!(row >> quoted(role) >> quoted(name) >> quoted(id) >> quoted(email))) {
            throw runtime_error("Incomplete user record in the file.");
        }
        char extra;
        if (row >> extra) {
            throw runtime_error("Unexpected data after the user record.");
        }

        // Use a temporary registry so one bad row leaves all existing users intact.
        loaded.registerUser(manager.getID(), role, name, id, email);
    }

    if (file.bad() || !file.eof()) {
        throw runtime_error("Could not read the user file.");
    }

    technicians.swap(loaded.technicians);
    requesters.swap(loaded.requesters);
}

// ===== M3_Service/ServiceHistory.h =====
enum class Status { New, Pending, InProgress, Completed, Cancelled };
std::string statusName(Status status);

// One entry, including same-status progress notes. New marks the initial event only.
struct ServiceHistory {
    std::string date, actor;
    Status before, after;
    std::string notes;
};

// ===== M3_Service/HistoryList.h =====
// Member 3 (Lim Chin Hong). Each request owns one singly linked list.
// ServiceHistory keeps the actor and both states separate from the repair note.
class HistoryList {
private:
    struct HistoryNode {
        ServiceHistory entry;
        HistoryNode* next;
    };

    HistoryNode* head = nullptr;  // Oldest entry
    HistoryNode* tail = nullptr;  // Newest entry
    std::size_t count = 0;

    void swap(HistoryList& other) noexcept;

public:
    HistoryList() = default;
    ~HistoryList();

    // Copies need independent nodes. Moves transfer the chain to its new owner.
    HistoryList(const HistoryList& other);
    HistoryList(HistoryList&& other) noexcept;
    HistoryList& operator=(HistoryList other) noexcept;

    bool empty() const { return head == nullptr; }
    std::size_t size() const { return count; }
    Status lastStatus() const { return tail ? tail->entry.after : Status::New; }

    void append(const ServiceHistory& entry);
    void display(std::ostream& out) const;
    void clear() noexcept;

    // FileStore saves these entries in the same order as the console displays them.
    template<class Visitor> void forEach(Visitor visit) const {
        for (const HistoryNode* p = head; p; p = p->next) visit(p->entry);
    }
};

// ===== M2_Requests/MaintenanceRequest.h =====
class MaintenanceRequest {
    friend class MaintenanceSystem;
    friend class FileStore;
    string requestId, ownerId, place, problem, description;
    string techId, targetDate;
    Status state = Status::New;
    HistoryList history;

    void record(const string& actor, Status next, const string& notes);
public:
    MaintenanceRequest(const string& id, const string& owner,
                       const string& location, const string& category,
                       const string& details);
    static void validateDetails(const string& location, const string& category,
                                const string& details);
    const string& id() const { return requestId; }
    const string& owner() const { return ownerId; }
    const string& location() const { return place; }
    const string& category() const { return problem; }
    const string& details() const { return description; }
    const string& technician() const { return techId; }
    const string& target() const { return targetDate; }
    Status status() const { return state; }
    bool active() const;
    bool overdue(const string& onDate) const;
    const HistoryList& entries() const { return history; }
    void display(ostream& out, const string& onDate, bool withHistory) const;
};

// ===== Shared/Validation.h =====
// A failed rule is recoverable at the menu. I/O failures are handled separately.
namespace check {
    void rule(bool ok, const std::string& message);
    void text(const std::string& value, const std::string& label, std::size_t limit);
    std::string upper(std::string value);
    std::string id(const std::string& raw);
    void email(const std::string& address);
    void date(const std::string& value);
    std::string today();
}

// ===== M2_Requests/MaintenanceRequest.cpp =====
MaintenanceRequest::MaintenanceRequest(const string& id, const string& owner,
                                       const string& location, const string& category,
                                       const string& details)
    : requestId(check::id(id)), ownerId(check::id(owner)), place(location),
      problem(category), description(details) {
    validateDetails(location, category, details);
}

void MaintenanceRequest::validateDetails(const string& location, const string& category,
                                         const string& details) {
    check::text(location, "Location", 100);
    check::text(category, "Category", 60);
    check::text(details, "Description", 400);
}

// State and its evidence change together. The service checks actor permissions.
void MaintenanceRequest::record(const string& actor, Status next, const string& notes) {
    history.append({check::today(), actor, state, next, notes});
    state = next;
}

bool MaintenanceRequest::active() const {
    return state == Status::Pending || state == Status::InProgress;
}

bool MaintenanceRequest::overdue(const string& onDate) const {
    check::date(onDate);
    return active() && !targetDate.empty() && targetDate < onDate;
}

void MaintenanceRequest::display(ostream& out, const string& onDate, bool withHistory) const {
    out << "[" << requestId << "] " << statusName(state)
        << (overdue(onDate) ? " | OVERDUE" : "") << " | " << place << " | " << problem
        << "\n  Requester " << ownerId << " | Technician " << (techId.empty() ? "-" : techId)
        << " | Target " << (targetDate.empty() ? "unset" : targetDate)
        << "\n  " << description << '\n';
    if (withHistory) history.display(out);
}

// ===== M4_Dispatch/PendingQueue.h =====
// Separate FIFO of request IDs. It never owns the requests themselves.
class PendingQueue {
    struct Node {
        std::string id;
        Node* next;
    };
    Node* head = nullptr;
    Node* tail = nullptr;
    std::size_t count = 0;
public:
    PendingQueue() = default;
    PendingQueue(const PendingQueue&) = delete;
    PendingQueue& operator=(const PendingQueue&) = delete;
    ~PendingQueue();
    bool empty() const { return head == nullptr; }
    std::size_t size() const { return count; }
    void enqueue(const std::string& id);
    std::string front() const;
    void dequeue();
    bool remove(const std::string& id);
    template<class Visitor> void forEach(Visitor visit) const {
        for (const Node* p = head; p; p = p->next) visit(p->id);
    }
};

// ===== Shared/MaintenanceSystem.h =====
enum class Role { Manager, Technician, Requester };
Role roleOf(const Person& user);
enum class Filter { All, Active, Completed, Overdue };
enum class Field { Id, Location, Category };

class MaintenanceSystem {
    friend class FileStore;
    const std::string managerId = "M001";
    UserManagement users;
    std::map<std::string, std::string> verifiers;
    std::vector<std::unique_ptr<MaintenanceRequest>> requests;
    PendingQueue pending;
    std::string sessionId;

    // Lookup results borrow from the registries. Only the registries own objects.
    const Person* findUser(const std::string& id) const;
    MaintenanceRequest* findRequest(const std::string& id) const;
    void addAccount(Role role, const std::string& id, const std::string& name,
                    const std::string& email, const std::string& verifier);
    const Person& requireRole(Role role) const;
    bool canRead(const Person& user, const MaintenanceRequest& job) const;
    MaintenanceRequest& accessible(const std::string& id) const;
public:
    void bootstrap(const std::string& passphrase);
    void login(const std::string& id, const std::string& passphrase);
    void logout() { sessionId.clear(); }
    const Person& current() const;
    void registerUser(Role role, const std::string& id, const std::string& name,
                      const std::string& email, const std::string& passphrase);
    void removeUser(const std::string& id);
    void showUsers(std::ostream& out) const;
    void showQueue(std::ostream& out) const;
    std::string nextId() const;
    std::string assignNext(const std::string& technician, const std::string& target);
    void setTarget(const std::string& id, const std::string& target);
    void submit(const std::string& id, const std::string& location,
                const std::string& category, const std::string& details);
    void edit(const std::string& id, const std::string& location,
              const std::string& category, const std::string& details);
    void cancel(const std::string& id, const std::string& reason);
    void addProgress(const std::string& id, const std::string& notes);
    void complete(const std::string& id, const std::string& repairs);
    const MaintenanceRequest& view(const std::string& id) const;
    void list(Filter filter, std::ostream& out) const;
    void search(Field field, const std::string& query, std::ostream& out) const;
};

// ===== M5_Integration/Persistence.h =====
// A snapshot includes every registry, every history node and the explicit FIFO.
class FileStore {
    std::filesystem::path primary, backup, temporary, damaged;
    std::string lastSaved;
    static std::string encode(const MaintenanceSystem& system);
    static std::unique_ptr<MaintenanceSystem> decode(const std::string& data);
    static void checkHistory(const MaintenanceSystem& system, const MaintenanceRequest& job);
    void stage(const std::string& bytes) const;
public:
    explicit FileStore(const std::filesystem::path& directory);
    const std::filesystem::path& path() const { return primary; }
    // A null result means a genuinely new database. A damaged file raises an error.
    std::unique_ptr<MaintenanceSystem> open(std::istream& in, std::ostream& out);
    void save(const MaintenanceSystem& system);
};

// ===== Shared/Console.h =====
class Console {
    std::istream& in;
    std::ostream& out;
    FileStore store;
    std::unique_ptr<MaintenanceSystem> system;

    std::string read(const std::string& prompt);
    int choice(int first, int last);
    void account(Role role);
    void importLegacyUsers();
    void search();
    void history();
    void showTarget(const std::string& id);
    bool manager(int option);
    bool requester(int option);
    bool technician(int option);
    void session();
public:
    Console(std::istream& input, std::ostream& output);
    void run();
};

int runConsole(std::istream& input, std::ostream& output);

// ===== M2_Requests/RequesterMenu.cpp =====
// Requester options 8 to 11. Updates keep the same request ID and queue position.
bool Console::requester(int option) {
    switch (option) {
        case 8: {
            string id = read("Request ID > ");
            string location = read("Campus location > ");
            string category = read("Problem category > ");
            string details = read("Description > ");
            system->submit(id, location, category, details);
            showTarget(id);
            return true;
        }
        case 10: {
            string id = read("Request ID > ");
            // Check ownership before showing any saved values.
            const MaintenanceRequest& job = system->view(id);
            check::rule(job.status() == Status::Pending, "Only a pending request can be edited.");
            out << "Press Enter to keep the current value.\n";
            string location = read("Campus location [" + job.location() + "] > ");
            string category = read("Problem category [" + job.category() + "] > ");
            string details = read("Description [" + job.details() + "] > ");
            if (location.empty()) location = job.location();
            if (category.empty()) category = job.category();
            if (details.empty()) details = job.details();
            if (location == job.location() && category == job.category() && details == job.details()) {
                out << "No changes made.\n";
                return false;
            }
            system->edit(id, location, category, details);
            showTarget(id);
            return true;
        }
        case 9:
            out << "1 My requests   2 History   3 Search my requests\n";
            switch (choice(1, 3)) {
                case 1: system->list(Filter::All, out); break;
                case 2: history(); break;
                case 3: search(); break;
            }
            break;
        case 11: {
            string id = read("Request ID > ");
            string reason = read("Cancellation reason > ");
            system->cancel(id, reason);
            showTarget(id);
            return true;
        }
    }
    return false;
}

// ===== M2_Requests/Requests.cpp =====
MaintenanceRequest* MaintenanceSystem::findRequest(const string& id) const {
    for (const auto& job : requests)
        if (job->id() == id) return job.get();
    return nullptr;
}

bool MaintenanceSystem::canRead(const Person& user, const MaintenanceRequest& job) const {
    return roleOf(user) == Role::Manager ||
           (roleOf(user) == Role::Requester && job.owner() == user.getID()) ||
           (roleOf(user) == Role::Technician && job.technician() == user.getID());
}

MaintenanceRequest& MaintenanceSystem::accessible(const string& id) const {
    const Person& user = current();
    MaintenanceRequest* job = findRequest(check::id(id));
    check::rule(job && canRead(user, *job), "Request not found or access denied.");
    return *job;
}

const MaintenanceRequest& MaintenanceSystem::view(const string& id) const {
    return accessible(id);
}

// A requester cannot supply a different owner ID. It comes from the session.
void MaintenanceSystem::submit(const string& id, const string& location,
                               const string& category, const string& details) {
    string owner = requireRole(Role::Requester).getID();
    string key = check::id(id);
    check::rule(!findRequest(key), "Duplicate request ID.");
    auto job = make_unique<MaintenanceRequest>(key, owner, location, category, details);
    job->record(owner, Status::Pending, "Submitted");
    requests.push_back(move(job));
    try {
        pending.enqueue(key);
    } catch (...) {
        requests.pop_back();
        throw;
    }
}

void MaintenanceSystem::edit(const string& id, const string& location,
                             const string& category, const string& details) {
    const auto& user = requireRole(Role::Requester);
    auto& job = accessible(id);
    check::rule(job.state == Status::Pending, "Only a pending request can be edited.");
    MaintenanceRequest::validateDetails(location, category, details);
    job.record(user.getID(), Status::Pending, "Updated request details");
    job.place = location;
    job.problem = category;
    job.description = details;
}

void MaintenanceSystem::cancel(const string& id, const string& reason) {
    const auto& user = requireRole(Role::Requester);
    auto& job = accessible(id);
    check::rule(job.state == Status::Pending, "Only a pending request can be cancelled.");
    check::text(reason, "Reason", 400);
    job.record(user.getID(), Status::Cancelled, reason);
    if (!pending.remove(job.id())) throw logic_error("Missing pending queue entry.");
}

void MaintenanceSystem::search(Field field, const string& query, ostream& out) const {
    const auto& user = current();
    check::text(query, "Search text", 100);
    const string key = field == Field::Id ? check::id(query) : check::upper(query);
    const string day = check::today();
    size_t matches = 0;
    for (const auto& job : requests) {
        if (!canRead(user, *job)) continue;
        bool found = false;
        switch (field) {
            case Field::Id:       found = job->id() == key; break;
            case Field::Location: found = check::upper(job->place).find(key) != string::npos; break;
            case Field::Category: found = check::upper(job->problem).find(key) != string::npos; break;
        }
        if (found) {
            job->display(out, day, false);
            ++matches;
        }
    }
    out << "Matches " << matches << '\n';
}

// ===== M3_Service/HistoryList.cpp =====
// Adapted from Lim Chin Hong's addRecord. The session checks who may act.
// Editing details, setting a target or adding a note can repeat an open state.
static bool validHistoryStep(Status before, Status after) {
    switch (before) {
        case Status::New:
            return after == Status::Pending;
        case Status::Pending:
            return after == Status::Pending || after == Status::InProgress ||
                   after == Status::Cancelled;
        case Status::InProgress:
            return after == Status::InProgress || after == Status::Completed;
        case Status::Completed:
        case Status::Cancelled:
            return false;
    }
    return false;
}

void HistoryList::append(const ServiceHistory& entry) {
    check::date(entry.date);
    check::text(entry.notes, "Notes", 500);
    if (tail) {
        check::rule(entry.date >= tail->entry.date, "History dates must be in chronological order.");
        check::rule(entry.before == lastStatus(), "Broken history chain.");
    }
    check::rule(validHistoryStep(entry.before, entry.after), "Invalid history transition.");

    // Allocate only after validation. The new final node always points to null.
    HistoryNode* node = new HistoryNode{entry, nullptr};
    if (empty()) {
        head = node;
    } else {
        tail->next = node;
    }
    tail = node;
    ++count;
}

void HistoryList::display(ostream& out) const {
    out << "  Service history (" << size() << ")\n";
    forEach([&out](const ServiceHistory& item) {
        out << "  " << item.date << " | " << item.actor << " | "
            << statusName(item.before) << " -> " << statusName(item.after)
            << " | " << item.notes << '\n';
    });
}

void HistoryList::clear() noexcept {
    while (head) {
        HistoryNode* old = head;
        head = head->next;  // Save the link before releasing this node.
        delete old;
    }
    tail = nullptr;
    count = 0;
}

HistoryList::~HistoryList() {
    clear();
}

void HistoryList::swap(HistoryList& other) noexcept {
    std::swap(head, other.head);
    std::swap(tail, other.tail);
    std::swap(count, other.count);
}

HistoryList::HistoryList(const HistoryList& other) {
    // A temporary releases any nodes already allocated if copying fails.
    HistoryList copy;
    for (const HistoryNode* p = other.head; p; p = p->next) {
        copy.append(p->entry);
    }
    swap(copy);
}

HistoryList::HistoryList(HistoryList&& other) noexcept {
    swap(other);
}

// A value parameter makes an independent copy or accepts a moved list.
// On return, its destructor releases this object's former nodes.
HistoryList& HistoryList::operator=(HistoryList other) noexcept {
    swap(other);
    return *this;
}

// ===== M3_Service/HistoryValidation.cpp =====
// Replay the permitted transitions. Verify both the actors and the final fields.
void FileStore::checkHistory(const MaintenanceSystem& system, const MaintenanceRequest& job) {
    auto owner = system.findUser(job.owner());
    check::rule(owner && roleOf(*owner) == Role::Requester, "Invalid requester link.");
    bool assigned = job.state == Status::InProgress || job.state == Status::Completed;
    if (assigned) {
        auto tech = system.findUser(job.techId);
        check::rule(tech && roleOf(*tech) == Role::Technician, "Invalid technician link.");
        check::date(job.targetDate);
    } else {
        check::rule(job.techId.empty(), "Unexpected technician on unassigned request.");
    }
    if (!job.targetDate.empty()) check::date(job.targetDate);
    Status state = Status::New;
    string due;
    job.history.forEach([&](const ServiceHistory& e) {
        check::date(e.date);
        check::text(e.notes, "History notes", 500);
        const Person* actor = system.findUser(e.actor);
        check::rule(actor && state == e.before, "Broken history chain.");
        bool manager = roleOf(*actor) == Role::Manager;
        bool requester = e.actor == job.owner();
        bool technician = e.actor == job.techId;
        bool valid = false;
        if (state == Status::New) {
            valid = requester && e.after == Status::Pending && e.notes == "Submitted";
        } else if (state == Status::Pending || state == Status::InProgress) {
            if (manager && state == e.after) {
                check::rule(e.notes.compare(0, 7, "Target ") == 0, "Bad target event.");
                due = e.notes.substr(7);
                check::date(due);
                valid = true;
            } else if (state == Status::Pending && manager && e.after == Status::InProgress) {
                string prefix = "Assigned to " + job.techId + " | Target ";
                check::rule(e.notes.compare(0, prefix.size(), prefix) == 0, "Bad assignment event.");
                due = e.notes.substr(prefix.size());
                check::date(due);
                valid = true;
            } else if (state == Status::Pending && requester) {
                valid = e.after == Status::Cancelled ||
                        (e.after == Status::Pending && e.notes == "Updated request details");
            } else if (state == Status::InProgress && technician) {
                valid = e.after == Status::InProgress || e.after == Status::Completed;
            }
        }
        check::rule(valid, "Invalid history transition or actor.");
        state = e.after;
    });
    check::rule(state != Status::New && state == job.state && due == job.targetDate,
                "History disagrees with request status or target.");
}

// ===== M3_Service/Service.cpp =====
void MaintenanceSystem::addProgress(const string& id, const string& notes) {
    const auto& user = requireRole(Role::Technician);
    auto& job = accessible(id);
    check::rule(job.state == Status::InProgress, "Progress requires an In Progress job.");
    job.record(user.getID(), Status::InProgress, notes);
}

void MaintenanceSystem::complete(const string& id, const string& repairs) {
    const auto& user = requireRole(Role::Technician);
    auto& job = accessible(id);
    check::rule(job.state == Status::InProgress, "Completion requires an In Progress job.");
    job.record(user.getID(), Status::Completed, repairs);
}

void MaintenanceSystem::list(Filter filter, ostream& out) const {
    const auto& user = current();
    const string day = check::today();
    size_t matches = 0;
    for (const auto& job : requests) {
        if (!canRead(user, *job)) continue;
        if (filter == Filter::Active && !job->active()) continue;
        if (filter == Filter::Completed && job->status() != Status::Completed) continue;
        if (filter == Filter::Overdue && !job->overdue(day)) continue;
        job->display(out, day, false);
        ++matches;
    }
    out << "Matches " << matches << '\n';
}

// ===== M3_Service/ServiceHistory.cpp =====
string statusName(Status status) {
    switch (status) {
        case Status::New:        return "New";
        case Status::Pending:    return "Pending";
        case Status::InProgress: return "In Progress";
        case Status::Completed:  return "Completed";
        case Status::Cancelled:  return "Cancelled";
    }
    throw invalid_argument("Unknown status.");
}

// ===== M3_Service/TechnicianMenu.cpp =====
// Member 1's options 6 and 7.
bool Console::technician(int option) {
    if (option == 6) {
        out << "1 My jobs   2 History   3 Overdue   4 Search my jobs\n";
        switch (choice(1, 4)) {
            case 1: system->list(Filter::All, out); break;
            case 2: history(); break;
            case 3: system->list(Filter::Overdue, out); break;
            case 4: search(); break;
        }
        return false;
    }
    out << "1 Add progress note   2 Complete job\n";
    int update = choice(1, 2);
    string id = read("Request ID > ");
    string notes = read(update == 1 ? "Progress notes > " : "Final repair notes > ");
    if (update == 1) system->addProgress(id, notes);
    else system->complete(id, notes);
    showTarget(id);
    return true;
}

// ===== M4_Dispatch/Dispatch.cpp =====
void MaintenanceSystem::showUsers(ostream& out) const {
    requireRole(Role::Manager);
    for (const auto& item : verifiers) {
        const Person* user = findUser(item.first);
        if (!user) throw logic_error("Missing account.");
        out << user->getID() << " | " << user->getRole() << " | " << user->getName()
            << " | " << user->getEmail();
        if (roleOf(*user) == Role::Technician) {
            size_t assigned = 0;
            for (const auto& job : requests)
                if (job->technician() == user->getID() && job->active()) ++assigned;
            out << " | Open jobs " << assigned;
        }
        out << '\n';
    }
}

void MaintenanceSystem::showQueue(ostream& out) const {
    requireRole(Role::Manager);
    out << "Pending FIFO (" << pending.size() << "), next first\n";
    size_t position = 0;
    pending.forEach([&](const string& id) { out << ++position << ". " << id << '\n'; });
    if (pending.empty()) out << "Pending queue is empty.\n";
}

string MaintenanceSystem::nextId() const {
    requireRole(Role::Manager);
    return pending.front();
}

string MaintenanceSystem::assignNext(const string& technician, const string& target) {
    const auto& manager = requireRole(Role::Manager);
    string key = pending.front();
    auto& job = accessible(key);
    check::rule(job.state == Status::Pending && job.techId.empty(),
                "Only an unassigned pending request can be assigned.");
    const Person* tech = findUser(check::id(technician));
    check::rule(tech && roleOf(*tech) == Role::Technician, "Invalid technician ID.");
    string due = target == "=" ? job.targetDate : target;
    check::date(due);
    // Validate everything before consuming the head. A failed attempt keeps its place.
    job.record(manager.getID(), Status::InProgress, "Assigned to " + tech->getID() + " | Target " + due);
    job.techId = tech->getID();
    job.targetDate = due;
    pending.dequeue();
    return key;
}

void MaintenanceSystem::setTarget(const string& id, const string& target) {
    const auto& manager = requireRole(Role::Manager);
    auto& job = accessible(id);
    check::rule(job.active(), "Cannot change the target of a closed request.");
    check::date(target);
    job.record(manager.getID(), job.state, "Target " + target);
    job.targetDate = target;
}

// ===== M4_Dispatch/ManagerMenu.cpp =====
// Member 1's options 1 to 5. Return true only for changes that need saving.
bool Console::manager(int option) {
    switch (option) {
        case 1:
            out << "1 Technician   2 Requester\n";
            account(choice(1, 2) == 1 ? Role::Technician : Role::Requester);
            return true;
        case 2: system->removeUser(read("User ID to remove > ")); return true;
        case 3:
            out << "1 All requests   2 History   3 Search   4 Pending FIFO   5 Users and workloads\n";
            switch (choice(1, 5)) {
                case 1: system->list(Filter::All, out); break;
                case 2: history(); break;
                case 3: search(); break;
                case 4: system->showQueue(out); break;
                case 5: system->showUsers(out); break;
            }
            break;
        case 4: {
            string id = system->nextId();
            out << "Next in FIFO\n";
            showTarget(id);
            system->showUsers(out);
            string tech = read("Technician ID > ");
            string due = read("Target YYYY-MM-DD (= keeps an existing date) > ");
            system->assignNext(tech, due);
            showTarget(id);
            return true;
        }
        case 5:
            out << "1 Active   2 Completed   3 Overdue   4 Set target date\n";
            switch (choice(1, 4)) {
                case 1: system->list(Filter::Active, out); break;
                case 2: system->list(Filter::Completed, out); break;
                case 3: system->list(Filter::Overdue, out); break;
                case 4: {
                    string id = read("Request ID > ");
                    string due = read("Target YYYY-MM-DD > ");
                    system->setTarget(id, due);
                    showTarget(id);
                    return true;
                }
            }
            break;
    }
    return false;
}

// ===== M4_Dispatch/PendingQueue.cpp =====
void PendingQueue::enqueue(const string& id) {
    Node* node = new Node{id, nullptr};
    if (tail) tail->next = node;
    else head = node;
    tail = node;
    ++count;
}

string PendingQueue::front() const {
    if (empty()) throw invalid_argument("Pending queue is empty.");
    return head->id; // A copy stays valid after dequeue.
}

void PendingQueue::dequeue() {
    if (empty()) throw invalid_argument("Pending queue is empty.");
    Node* old = head;
    head = head->next;
    if (!head) tail = nullptr;
    delete old;
    --count;
}

// Pending cancellation can remove a middle node without reordering the rest.
bool PendingQueue::remove(const string& id) {
    Node* previous = nullptr;
    Node* current = head;
    while (current && current->id != id) {
        previous = current;
        current = current->next;
    }
    if (!current) return false;
    if (previous) previous->next = current->next;
    else head = current->next;
    if (current == tail) tail = previous;
    delete current;
    --count;
    return true;
}

PendingQueue::~PendingQueue() {
    while (head) dequeue();
}

// ===== M5_Integration/Console.cpp =====
namespace {
struct EndOfInput {};

}

// Read complete lines so invalid numeric input cannot poison the next menu.
string Console::read(const string& prompt) {
    out << prompt << flush;
    string value;
    if (!getline(in, value)) {
        if (in.eof()) throw EndOfInput{};
        throw runtime_error("Console input failed.");
    }
    if (!value.empty() && value.back() == '\r') value.pop_back();
    check::rule(value.size() <= 500, "Input too long.");
    return value;
}

int Console::choice(int first, int last) {
    string raw = read("Choice > ");
    check::rule(!raw.empty() && raw.size() <= 2 && raw.find_first_not_of("0123456789")
                == string::npos, "Enter a menu number.");
    int number = stoi(raw);
    check::rule(first <= number && number <= last, "Invalid menu selection.");
    return number;
}

void Console::account(Role role) {
    string name = read("Full name > ");
    string id = read("User ID > ");
    string email = read("Email > ");
    string password = read("Demo passphrase (8-64 bytes, visible) > ");
    system->registerUser(role, id, name, email, password);
}

void Console::search() {
    out << "1 Exact request ID   2 Location contains   3 Category contains\n";
    int field = choice(1, 3);
    Field by = field == 1 ? Field::Id : field == 2 ? Field::Location : Field::Category;
    system->search(by, read("Search > "), out);
}

void Console::history() {
    system->view(read("Request ID > ")).display(out, check::today(), true);
}

void Console::showTarget(const string& id) {
    system->view(id).display(out, check::today(), false);
}

void Console::session() {
    for (;;) {
        const Person& user = system->current();
        bool changed = false;
        try {
            user.displayMenu(); // Runtime dispatch through a Person reference.
            int option = choice(0, 11);
            if (option == 0) {
                system->logout();
                return;
            }
            check::rule(user.canChoose(option), "That option is unavailable for your role.");
            switch (roleOf(user)) {
                case Role::Manager:    changed = manager(option); break;
                case Role::Requester:  changed = requester(option); break;
                case Role::Technician: changed = technician(option); break;
            }
        } catch (const invalid_argument& error) {
            out << "Error: " << error.what() << '\n';
            continue;
        }
        if (changed) {
            store.save(*system);
            out << "Saved.\n";
        }
    }
}

Console::Console(istream& input, ostream& output)
    : in(input), out(output), store(filesystem::current_path()) {}

void Console::run() {
    out << "SMART CAMPUS FACILITY MAINTENANCE SYSTEM\n"
        << "Data file: " << store.path().string() << "\nLocal date: " << check::today()
        << "\nUse fictional data only. Console passphrases are visible.\n";
    system = store.open(in, out);
    if (!system) {
        system = make_unique<MaintenanceSystem>();
        out << "First run | Campus Manager (M001)\n";
        for (;;) {
            try {
                string passphrase = read("Set M001 demo passphrase (8-64 bytes) > ");
                system->bootstrap(passphrase);
                system->login("M001", passphrase);
                break;
            } catch (const invalid_argument& error) {
                out << "Error: " << error.what() << "\nRe-enter the passphrase.\n";
            }
        }
        importLegacyUsers();
        system->logout();
        store.save(*system);
        out << "Manager saved. Log in to continue.\n";
    }
    for (;;) {
        try {
            string id = read("\nEnter user ID (0 to exit) > ");
            if (id == "0") return;
            string password = read("Passphrase > ");
            system->login(id, password);
            out << "Welcome, " << system->current().getName() << "!\n";
        } catch (const invalid_argument& error) {
            out << "Error: " << error.what() << '\n';
            continue;
        }
        session();
    }
}

int runConsole(istream& input, ostream& output) {
    try {
        Console(input, output).run();
    } catch (const EndOfInput&) {
        output << "\nInput ended. Incomplete action discarded.\n";
    } catch (const exception& error) {
        // Do not let a failed save become an apparently successful session.
        output << "\nStopped: " << error.what()
               << "\nAn unconfirmed change may be lost. Check the data folder before restarting.\n";
        return 1;
    }
    output << "Goodbye.\n";
    return 0;
}

// ===== M5_Integration/LegacyImport.cpp =====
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

// ===== Shared/Credentials.h =====
// Isolated teaching implementation. Use only fictional accounts and passphrases.
namespace credentials {
    std::string checksum(const std::string& bytes);
    std::string derive(const std::string& password, const std::string& salt, unsigned rounds);
    std::string create(const std::string& password);
    bool wellFormed(const std::string& stored);
    bool matches(const std::string& password, const std::string& stored);
}

// ===== M5_Integration/Persistence.cpp =====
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

// ===== Shared/Accounts.cpp =====
// Adapter for the group's original UserManagement and Person interfaces.
// Keep one user registry. The map only adds a verifier per registered ID.
Role roleOf(const Person& user) {
    if (user.getRole() == "Facility Manager") return Role::Manager;
    if (user.getRole() == "Technician") return Role::Technician;
    if (user.getRole() == "Requester") return Role::Requester;
    throw invalid_argument("Unknown user role.");
}

const Person* MaintenanceSystem::findUser(const string& id) const {
    return users.findUser(id);
}

void MaintenanceSystem::addAccount(Role role, const string& id, const string& name,
                                   const string& email, const string& verifier) {
    string key = check::id(id);
    check::rule(key != "0", "ID 0 is reserved for exit.");
    check::rule(!verifiers.count(key), "Duplicate user ID.");
    check::text(name, "Name", 80);
    check::email(email);
    check::rule(credentials::wellFormed(verifier), "Malformed user credential.");
    if (role == Role::Manager) {
        const Person* manager = findUser(managerId);
        check::rule(manager && key == managerId && name == manager->getName()
                    && email == manager->getEmail(), "Manager data does not match Member 1.");
    } else {
        check::rule(!findUser(key), "Duplicate user ID.");
        check::rule(role == Role::Technician || role == Role::Requester, "Invalid role.");
        string title = role == Role::Technician ? "Technician" : "Requester";
        users.registerUser(managerId, title, name, key, email);
    }
    verifiers.emplace(key, verifier);
}

void MaintenanceSystem::bootstrap(const string& passphrase) {
    check::rule(verifiers.empty(), "Manager already initialized.");
    const Person* manager = findUser(managerId);
    if (!manager) throw logic_error("Member 1 manager missing.");
    addAccount(Role::Manager, managerId, manager->getName(), manager->getEmail(),
               credentials::create(passphrase));
}

void MaintenanceSystem::login(const string& id, const string& passphrase) {
    logout(); // Failed login never retains an earlier user's privileges.
    string key = check::id(id);
    auto it = verifiers.find(key);
    check::rule(findUser(key) && it != verifiers.end() && credentials::matches(passphrase, it->second),
                "Invalid user ID or passphrase.");
    sessionId = key;
}

const Person& MaintenanceSystem::current() const {
    const Person* user = findUser(sessionId);
    check::rule(user != nullptr, "Please log in first.");
    return *user;
}

const Person& MaintenanceSystem::requireRole(Role role) const {
    const Person& user = current();
    check::rule(roleOf(user) == role, "Unauthorized action for this role.");
    return user;
}

void MaintenanceSystem::registerUser(Role role, const string& id, const string& name,
                                     const string& email, const string& passphrase) {
    requireRole(Role::Manager);
    check::rule(role == Role::Requester || role == Role::Technician,
                "Register a requester or technician only.");
    check::rule(!findUser(check::id(id)), "Duplicate user ID.");
    addAccount(role, id, name, email, credentials::create(passphrase));
}

void MaintenanceSystem::removeUser(const string& id) {
    const Person& manager = requireRole(Role::Manager);
    string key = check::id(id);
    const Person* user = findUser(key);
    check::rule(user != nullptr, "User not found.");
    check::rule(roleOf(*user) != Role::Manager, "Cannot remove the manager.");
    // Check live request records before removing the account.
    string linkedRequestID;
    for (const auto& job : requests) {
        if (job->owner() == key || job->technician() == key) {
            linkedRequestID = job->id();
            break;
        }
    }
    users.removeUser(manager.getID(), key, linkedRequestID);
    verifiers.erase(key);
}

// ===== Shared/Credentials.cpp =====
// Self-contained C++17 so the class can compile offline without a crypto library.
// SHA-256 compression follows FIPS 180-4. PBKDF2 follows RFC 8018 section 5.2.
// This is a classroom example, not an audited authentication service.
namespace credentials {
namespace {
constexpr unsigned roundsForDemo = 10000;
uint32_t rotateRight(uint32_t x, unsigned n) {
    return (x >> n) | (x << (32 - n));
}

string hexBytes(const string& data) {
    const string digits = "0123456789abcdef";
    string out;
    for (unsigned char c : data) {
        out += digits[c >> 4];
        out += digits[c & 15];
    }
    return out;
}

string sha256(string data) {
    static const uint32_t k[64] = {
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
        0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
        0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
        0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
        0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
    };
    uint32_t h[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,
                     0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    uint64_t bits = static_cast<uint64_t>(data.size()) * 8;
    data += static_cast<char>(0x80);
    while (data.size() % 64 != 56) data += '\0';
    for (int j = 7; j >= 0; --j) data += static_cast<char>(bits >> (8 * j));

    for (size_t offset = 0; offset < data.size(); offset += 64) {
        uint32_t w[64] = {};
        for (size_t i = 0; i < 64; ++i)
            w[i / 4] = (w[i / 4] << 8) | static_cast<unsigned char>(data[offset + i]);
        for (int i = 16; i < 64; ++i) {
            uint32_t x = w[i - 15], y = w[i - 2];
            uint32_t s0 = rotateRight(x,7) ^ rotateRight(x,18) ^ (x >> 3);
            uint32_t s1 = rotateRight(y,17) ^ rotateRight(y,19) ^ (y >> 10);
            w[i] = w[i-16] + s0 + w[i-7] + s1;
        }
        uint32_t a=h[0], b=h[1], c=h[2], d=h[3], e=h[4], f=h[5], g=h[6], z=h[7];
        for (int i = 0; i < 64; ++i) {
            uint32_t s1 = rotateRight(e,6) ^ rotateRight(e,11) ^ rotateRight(e,25);
            uint32_t choose = (e & f) ^ (~e & g);
            uint32_t t1 = z + s1 + choose + k[i] + w[i];
            uint32_t s0 = rotateRight(a,2) ^ rotateRight(a,13) ^ rotateRight(a,22);
            uint32_t t2 = s0 + ((a & b) ^ (a & c) ^ (b & c));
            z=g; g=f; f=e; e=d+t1; d=c; c=b; b=a; a=t1+t2;
        }
        h[0]+=a; h[1]+=b; h[2]+=c; h[3]+=d; h[4]+=e; h[5]+=f; h[6]+=g; h[7]+=z;
    }
    string digest;
    for (uint32_t word : h)
        for (int j = 3; j >= 0; --j) digest += static_cast<char>(word >> (8 * j));
    return digest;
}
}

string checksum(const string& bytes) { return hexBytes(sha256(bytes)); }

// A single 32-byte PBKDF2 block. Each U value is an HMAC-SHA256 result.
string derive(const string& password, const string& salt, unsigned rounds) {
    check::rule(rounds > 0, "Invalid iteration count.");
    string key = password.size() > 64 ? sha256(password) : password;
    key.resize(64, '\0');
    string inner = key, outer = key;
    for (size_t i = 0; i < 64; ++i) {
        inner[i] ^= 0x36;
        outer[i] ^= 0x5c;
    }
    string u = salt + string("\0\0\0\1", 4);
    string result(32, '\0');
    for (unsigned i = 0; i < rounds; ++i) {
        u = sha256(outer + sha256(inner + u));
        for (size_t j = 0; j < result.size(); ++j) result[j] ^= u[j];
    }
    return hexBytes(result);
}

string create(const string& password) {
    check::text(password, "Passphrase", 64);
    check::rule(password.size() >= 8, "Use at least 8 characters for the passphrase.");
    random_device source;
    string bytes;
    for (int i = 0; i < 16; ++i) bytes += static_cast<char>(source() & 255u);
    string salt = hexBytes(bytes);
    return salt + derive(password, salt, roundsForDemo);
}

bool wellFormed(const string& stored) {
    return stored.size() == 96 && stored.find_first_not_of("0123456789abcdef") == string::npos;
}

bool matches(const string& password, const string& stored) {
    if (!wellFormed(stored) || password.size() < 8 || password.size() > 64) return false;
    return derive(password, stored.substr(0, 32), roundsForDemo) == stored.substr(32);
}
}

// ===== Shared/Validation.cpp =====
namespace check {
void rule(bool ok, const string& message) {
    if (!ok) throw invalid_argument(message);
}

void text(const string& value, const string& label, size_t limit) {
    rule(!value.empty() && value.size() <= limit, label + " must contain 1 to "
         + to_string(limit) + " bytes.");
    rule(value.front() != ' ' && value.back() != ' ', label + " has outer spaces.");
    for (unsigned char c : value)
        rule(c >= 32 && c != 127, label + " contains a control character.");
}

string upper(string value) {
    for (char& c : value)
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    return value;
}

// IDs are case-insensitive. Normalize before lookup, comparison and storage.
string id(const string& raw) {
    text(raw, "ID", 20);
    string value = upper(raw);
    for (char c : value)
        rule((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_',
             "ID accepts only letters A-Z, digits, hyphens and underscores.");
    rule(value.find_first_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789") != string::npos,
         "ID needs at least one letter or digit.");
    return value;
}

// Basic campus-style email check. It does not try to verify delivery.
void email(const string& address) {
    text(address, "Email", 120);
    size_t at = address.find('@'), dot = address.rfind('.');
    rule(at != string::npos && at > 0 && at == address.rfind('@')
         && dot != string::npos && dot > at + 1 && dot + 1 < address.size()
         && address.find(' ') == string::npos && address.find("..") == string::npos
         && address.front() != '.' && address[at - 1] != '.' && address[at + 1] != '.',
         "Enter an email such as name@campus.test.");
}

// Fixed-width ISO dates can be compared lexicographically after validation.
void date(const string& value) {
    const string error = "Invalid date. Use YYYY-MM-DD (1900-9999).";
    rule(value.size() == 10 && value[4] == '-' && value[7] == '-', error);
    for (size_t i = 0; i < value.size(); ++i)
        if (i != 4 && i != 7) rule(value[i] >= '0' && value[i] <= '9', error);
    int year = stoi(value.substr(0, 4));
    int month = stoi(value.substr(5, 2));
    int day = stoi(value.substr(8, 2));
    rule(year >= 1900 && month >= 1 && month <= 12, error);
    const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    int last = days[month - 1] + ((leap && month == 2) ? 1 : 0);
    rule(day >= 1 && day <= last, error);
}

string today() {
    time_t timestamp = time(nullptr);
    const tm* local = localtime(&timestamp);
    char buffer[11];
    if (!local || !strftime(buffer, sizeof(buffer), "%Y-%m-%d", local))
        throw runtime_error("Cannot read local date.");
    date(buffer);
    return buffer;
}
}

// ===== main.cpp =====
int main() {
    return runConsole(cin, cout);
}
