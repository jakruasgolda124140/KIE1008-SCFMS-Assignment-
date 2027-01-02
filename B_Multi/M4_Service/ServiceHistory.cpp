#include "ServiceHistory.h"
#include <stdexcept>
using namespace std;

string statusName(Status status) {
    switch (status) {
        case Status::New:        return "New";
        case Status::Pending:    return "Pending";
        case Status::InProgress: return "In Progress";
        case Status::Completed:  return "Completed";
        case Status::Cancelled:  return "Cancelled";
    }
    throw invalid_argument("Unknown status.");
}
