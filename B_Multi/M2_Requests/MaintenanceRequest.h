#ifndef SCFMS_MAINTENANCE_REQUEST_H
#define SCFMS_MAINTENANCE_REQUEST_H
#include "../M4_Service/ServiceHistory.h"
#include <iosfwd>
#include <string>

class MaintenanceRequest {
    friend class MaintenanceSystem;
    friend class FileStore;
    std::string requestId, ownerId, place, problem, description;
    std::string techId, targetDate;
    Status state = Status::New;
    HistoryList history;

    void record(const std::string& actor, Status next, const std::string& notes);
public:
    MaintenanceRequest(const std::string& id, const std::string& owner,
                       const std::string& location, const std::string& category,
                       const std::string& details);
    static void validateDetails(const std::string& location, const std::string& category,
                                const std::string& details);
    const std::string& id() const { return requestId; }
    const std::string& owner() const { return ownerId; }
    const std::string& technician() const { return techId; }
    const std::string& target() const { return targetDate; }
    Status status() const { return state; }
    bool active() const;
    bool overdue(const std::string& onDate) const;
    const HistoryList& entries() const { return history; }
    void display(std::ostream& out, const std::string& onDate, bool withHistory) const;
};
#endif
