#include "MaintenanceRequest.h"
#include "../Shared/Validation.h"
#include <ostream>
using namespace std;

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
    check::text(notes, "Notes", 500);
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
    if (withHistory) {
        out << "  Service history (" << history.size() << ")\n";
        history.forEach([&out](const ServiceHistory& item) {
            out << "  " << item.date << " | " << item.actor << " | "
                << statusName(item.before) << " -> " << statusName(item.after)
                << " | " << item.notes << '\n';
        });
    }
}
