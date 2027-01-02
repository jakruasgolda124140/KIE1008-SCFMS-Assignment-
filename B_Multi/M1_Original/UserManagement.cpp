#include "UserManagement.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
using namespace std;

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
