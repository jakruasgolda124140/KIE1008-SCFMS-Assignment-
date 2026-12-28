#ifndef SCFMS_MAINTENANCE_REQUEST_H
#define SCFMS_MAINTENANCE_REQUEST_H
#include "../M4_Service/ServiceHistory.h"
#include <iosfwd>
#include <string>

using namespace std;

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
#endif
