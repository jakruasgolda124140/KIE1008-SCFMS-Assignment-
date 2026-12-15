#include "PendingQueue.h"
#include <stdexcept>
using namespace std;

void PendingQueue::enqueue(const string& id) {
    Node* node = new Node{id, nullptr};
    if (tail) tail->next = node;
    else head = node;
    tail = node;
    ++count;
}

string PendingQueue::front() const {
    if (empty()) throw invalid_argument("Pending queue is empty.");
    return head->id; // A copy stays valid after dequeue.
}

void PendingQueue::dequeue() {
    if (empty()) throw invalid_argument("Pending queue is empty.");
    Node* old = head;
    head = head->next;
    if (!head) tail = nullptr;
    delete old;
    --count;
}

// Pending cancellation can remove a middle node without reordering the rest.
bool PendingQueue::remove(const string& id) {
    Node* previous = nullptr;
    Node* current = head;
    while (current && current->id != id) {
        previous = current;
        current = current->next;
    }
    if (!current) return false;
    if (previous) previous->next = current->next;
    else head = current->next;
    if (current == tail) tail = previous;
    delete current;
    --count;
    return true;
}

PendingQueue::~PendingQueue() {
    while (head) dequeue();
}
