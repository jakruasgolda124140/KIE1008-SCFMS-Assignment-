#include "../Shared/MaintenanceSystem.h"
#include "../Shared/Validation.h"
#include <ostream>
#include <stdexcept>
using namespace std;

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
