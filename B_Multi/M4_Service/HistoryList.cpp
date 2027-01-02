#include "HistoryList.h"
#include "../Shared/Validation.h"
#include <ostream>
#include <utility>
using namespace std;

// Adapted from Lim Chin Hong's addRecord. The session checks who may act.
// Editing details, setting a target or adding a note can repeat an open state.
static bool validHistoryStep(Status before, Status after) {
    switch (before) {
        case Status::New:
            return after == Status::Pending;
        case Status::Pending:
            return after == Status::Pending || after == Status::InProgress ||
                   after == Status::Cancelled;
        case Status::InProgress:
            return after == Status::InProgress || after == Status::Completed;
        case Status::Completed:
        case Status::Cancelled:
            return false;
    }
    return false;
}

void HistoryList::append(const ServiceHistory& entry) {
    check::date(entry.date);
    check::text(entry.notes, "Notes", 500);
    if (tail) {
        check::rule(entry.date >= tail->entry.date, "History dates must be in chronological order.");
        check::rule(entry.before == lastStatus(), "Broken history chain.");
    }
    check::rule(validHistoryStep(entry.before, entry.after), "Invalid history transition.");

    // Allocate only after validation. The new final node always points to null.
    HistoryNode* node = new HistoryNode{entry, nullptr};
    if (empty()) {
        head = node;
    } else {
        tail->next = node;
    }
    tail = node;
    ++count;
}

void HistoryList::display(ostream& out) const {
    out << "  Service history (" << size() << ")\n";
    forEach([&out](const ServiceHistory& item) {
        out << "  " << item.date << " | " << item.actor << " | "
            << statusName(item.before) << " -> " << statusName(item.after)
            << " | " << item.notes << '\n';
    });
}

void HistoryList::clear() noexcept {
    while (head) {
        HistoryNode* old = head;
        head = head->next;  // Save the link before releasing this node.
        delete old;
    }
    tail = nullptr;
    count = 0;
}

HistoryList::~HistoryList() {
    clear();
}

void HistoryList::swap(HistoryList& other) noexcept {
    std::swap(head, other.head);
    std::swap(tail, other.tail);
    std::swap(count, other.count);
}

HistoryList::HistoryList(const HistoryList& other) {
    // A temporary releases any nodes already allocated if copying fails.
    HistoryList copy;
    for (const HistoryNode* p = other.head; p; p = p->next) {
        copy.append(p->entry);
    }
    swap(copy);
}

HistoryList::HistoryList(HistoryList&& other) noexcept {
    swap(other);
}

// A value parameter makes an independent copy or accepts a moved list.
// On return, its destructor releases this object's former nodes.
HistoryList& HistoryList::operator=(HistoryList other) noexcept {
    swap(other);
    return *this;
}
