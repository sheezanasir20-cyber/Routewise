#ifndef ROUTEWISE_QUEUE_H
#define ROUTEWISE_QUEUE_H

// The tail links back to the FIFO front. Nodes own their values only.
template<class T>
class Queue {
    struct Node { T value; Node* next; };
    Node* tail = nullptr;
public:
    Queue() = default;
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
    bool empty() const { return tail == nullptr; }
    void pushFront(T value) {
        Node* node = new Node{value, nullptr};
        if (!tail) {
            node->next = node;
            tail = node;
        } else {
            node->next = tail->next;
            tail->next = node;
        }
    }
    void push(T value) {
        pushFront(value);
        tail = tail->next;
    }
    T pop() { // Caller checks empty first.
        Node* front = tail->next;
        T value = front->value;
        if (front == tail) tail = nullptr;
        else tail->next = front->next;
        delete front;
        return value;
    }
    void remove(T value) {
        if (!tail) return;
        Node* prev = tail;
        do {
            Node* cur = prev->next;
            if (cur->value == value) {
                if (cur == prev) tail = nullptr;
                else {
                    prev->next = cur->next;
                    if (cur == tail) tail = prev;
                }
                delete cur;
                return;
            }
            prev = cur;
        } while (prev != tail);
    }
    template<class Visit> void each(Visit visit) const {
        if (!tail) return;
        Node* cur = tail->next;
        do {
            visit(cur->value);
            cur = cur->next;
        } while (cur != tail->next);
    }
    ~Queue() { while (!empty()) pop(); }
};
#endif
