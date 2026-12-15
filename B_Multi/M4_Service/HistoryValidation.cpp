#include "../M5_Integration/Persistence.h"
#include "../Shared/Validation.h"
using namespace std;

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
