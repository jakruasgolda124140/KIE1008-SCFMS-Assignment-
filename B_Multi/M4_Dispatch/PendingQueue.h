#ifndef SCFMS_PENDING_QUEUE_H
#define SCFMS_PENDING_QUEUE_H
#include <string>
#include <cstddef>

// Separate FIFO of request IDs. It never owns the requests themselves.
class PendingQueue {
    struct Node {
        std::string id;
        Node* next;
    };
    Node* head = nullptr;
    Node* tail = nullptr;
    std::size_t count = 0;
public:
    PendingQueue() = default;
    PendingQueue(const PendingQueue&) = delete;
    PendingQueue& operator=(const PendingQueue&) = delete;
    ~PendingQueue();
    bool empty() const { return head == nullptr; }
    std::size_t size() const { return count; }
    void enqueue(const std::string& id);
    std::string front() const;
    void dequeue();
    bool remove(const std::string& id);
    template<class Visitor> void forEach(Visitor visit) const {
        for (const Node* p = head; p; p = p->next) visit(p->id);
    }
};
#endif
