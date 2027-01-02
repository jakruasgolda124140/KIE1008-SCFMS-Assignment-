#include "MaintenanceSystem.h"
#include "Credentials.h"
#include "Validation.h"
#include <stdexcept>
using namespace std;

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
