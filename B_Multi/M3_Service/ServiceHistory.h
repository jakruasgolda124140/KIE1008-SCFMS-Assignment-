#ifndef SCFMS_SERVICE_HISTORY_H
#define SCFMS_SERVICE_HISTORY_H
#include <string>

enum class Status { New, Pending, InProgress, Completed, Cancelled };
std::string statusName(Status status);

// One entry, including same-status progress notes. New marks the initial event only.
struct ServiceHistory {
    std::string date, actor;
    Status before, after;
    std::string notes;
};

#endif
