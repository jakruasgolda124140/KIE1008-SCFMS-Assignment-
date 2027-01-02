#ifndef SCFMS_HISTORY_LIST_H
#define SCFMS_HISTORY_LIST_H

#include "ServiceHistory.h"
#include <cstddef>
#include <iosfwd>

// Member 3 (Lim Chin Hong). Each request owns one singly linked list.
// ServiceHistory keeps the actor and both states separate from the repair note.
class HistoryList {
private:
    struct HistoryNode {
        ServiceHistory entry;
        HistoryNode* next;
    };

    HistoryNode* head = nullptr;  // Oldest entry
    HistoryNode* tail = nullptr;  // Newest entry
    std::size_t count = 0;

    void swap(HistoryList& other) noexcept;

public:
    HistoryList() = default;
    ~HistoryList();

    // Copies need independent nodes. Moves transfer the chain to its new owner.
    HistoryList(const HistoryList& other);
    HistoryList(HistoryList&& other) noexcept;
    HistoryList& operator=(HistoryList other) noexcept;

    bool empty() const { return head == nullptr; }
    std::size_t size() const { return count; }
    Status lastStatus() const { return tail ? tail->entry.after : Status::New; }

    void append(const ServiceHistory& entry);
    void display(std::ostream& out) const;
    void clear() noexcept;

    // FileStore saves these entries in the same order as the console displays them.
    template<class Visitor> void forEach(Visitor visit) const {
        for (const HistoryNode* p = head; p; p = p->next) visit(p->entry);
    }
};

#endif
