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

void HistoryList::append(const ServiceHistory& entry) {
    Node* node = new Node{entry, nullptr};
    if (tail) tail->next = node;
    else head = node;
    tail = node;
    ++count;
}

HistoryList::~HistoryList() {
    // Iteration avoids a deep recursive destructor for long histories.
    while (head) {
        Node* old = head;
        head = head->next;
        delete old;
    }
}
