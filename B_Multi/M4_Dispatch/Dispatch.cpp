#include "../Shared/MaintenanceSystem.h"
#include "../Shared/Validation.h"
#include <ostream>
#include <stdexcept>
using namespace std;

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
