#include "../Shared/MaintenanceSystem.h"
#include "../Shared/Validation.h"
#include <ostream>
#include <utility>
#include <stdexcept>
using namespace std;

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
