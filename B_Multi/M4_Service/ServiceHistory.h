#ifndef SCFMS_SERVICE_HISTORY_H
#define SCFMS_SERVICE_HISTORY_H
#include <cstddef>
#include <string>

enum class Status { New, Pending, InProgress, Completed, Cancelled };
std::string statusName(Status status);

// One entry, including same-status progress notes. New marks the initial event only.
struct ServiceHistory {
    std::string date, actor;
    Status before, after;
    std::string notes;
};

// Each request owns its own list. Clients can traverse it but cannot relink nodes.
class HistoryList {
    struct Node {
        ServiceHistory entry;
        Node* next;
    };
    Node* head = nullptr;
    Node* tail = nullptr;
    std::size_t count = 0;
public:
    HistoryList() = default;
    HistoryList(const HistoryList&) = delete;
    HistoryList& operator=(const HistoryList&) = delete;
    ~HistoryList();
    void append(const ServiceHistory& entry);
    std::size_t size() const { return count; }
    template<class Visitor> void forEach(Visitor visit) const {
        for (const Node* p = head; p; p = p->next) visit(p->entry);
    }
};

#endif
