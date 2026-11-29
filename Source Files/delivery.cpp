#include "delivery.h"
#include <iostream>
#include <limits>
#include <utility>
using namespace std;

// An older request wins when priorities are equal.
bool Heap::before(Parcel* a, Parcel* b) {
    if (a->priority == b->priority) return a->arrival < b->arrival;
    return a->priority > b->priority;
}
void Heap::up(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (!before(items[i], items[parent])) break;
        swap(items[i], items[parent]);
        i = parent;
    }
}
void Heap::down(int i) {
    while (2 * i + 1 < n) {
        int best = 2 * i + 1;
        if (best + 1 < n && before(items[best + 1], items[best])) ++best;
        if (!before(items[best], items[i])) break;
        swap(items[i], items[best]);
        i = best;
    }
}
void Heap::push(Parcel* p) {
    items[n++] = p;
    up(n - 1);
}
void Heap::erase(int i) {
    items[i] = items[--n];
    items[n] = nullptr;
    if (i == n) return;
    if (i && before(items[i], items[(i - 1) / 2])) up(i);
    else down(i);
}
Parcel* Heap::pop() {
    Parcel* p = items[0];
    erase(0);
    return p;
}
void Heap::remove(Parcel* p) {
    for (int i = 0; i < n; ++i)
        if (items[i] == p) { erase(i); return; }
}
void Heap::display() const {
    // Drain a copy so viewing the dispatch order does not change pending work.
    Heap copy = *this;
    while (!copy.empty()) {
        Parcel* p = copy.pop();
        cout << " " << p->trackId << "(p" << p->priority << ")";
    }
}
Delivery::~Delivery() {
    while (top) {
        Event* old = top;
        top = top->next;
        delete old;
    }
    while (first) {
        Entry* old = first;
        first = first->next;
        delete old;
    }
    while (!normal.empty()) normal.pop();
    for (Parcel* p : slots) delete p;
    while (customers) {
        Customer* old = customers;
        customers = customers->next;
        delete old;
    }
    // Index destructors release tree nodes without following parcel pointers.
}
int Delivery::slot(int id) const {
    int i = id % parcelCap;
    // Stop at a match or a free slot. One full lap also handles a full table.
    for (int step = 0; step < parcelCap; ++step) {
        if (!slots[i] || slots[i]->trackId == id) return i;
        i = (i + 1) % parcelCap;
    }
    return -1;
}
Parcel* Delivery::get(int id) const {
    int i = slot(id);
    return i < 0 ? nullptr : slots[i];
}
Customer* Delivery::customer(int id) const {
    for (Customer* c = customers; c; c = c->next) if (c->id == id) return c;
    return nullptr;
}
void Delivery::addCustomer(int id, const string& name, const string& phone, const string& address) {
    if (customer(id)) { cout << "Duplicate customer ID.\n"; return; }
    customers = new Customer{id, name, phone, address, customers};
    cout << "Registered customer " << id << ": " << name << '\n';
}
void Delivery::addParcel(int id, int owner, const string& src, const string& dst,
                         double weight, int priority) {
    Customer* c = customer(owner);
    if (!c) { cout << "Unknown customer.\n"; return; }
    int i = slot(id);
    if (i < 0) { cout << "Tracking table full.\n"; return; }
    if (slots[i]) { cout << "Duplicate tracking ID.\n"; return; }
    Parcel* p = new Parcel{id, c, src, dst, weight, priority, Registered, false, 0};
    slots[i] = p;
    bst.add(p);
    avl.add(p);
    ++count;
    cout << "Registered parcel.\n";
    show(p);
}
void Delivery::search(int id) const {
    Parcel* p = get(id);
    cout << "Hash: " << (p ? "found" : "missing")
         << " | BST: " << (bst.find(id) ? "found" : "missing")
         << " | AVL: " << (avl.find(id) ? "found" : "missing") << '\n';
    if (p) show(p);
}
void Delivery::change(Parcel* p, Status status) {
    top = new Event{p, p->status, top};
    p->status = status;
}
void Delivery::request(int id, bool fast) {
    Parcel* p = get(id);
    if (!p || p->status != Registered) { cout << "Request requires a registered parcel.\n"; return; }
    if (clock == numeric_limits<unsigned long long>::max()) {
        cout << "Arrival counter exhausted.\n";
        return;
    }
    p->arrival = ++clock;
    p->urgent = fast;
    if (fast) urgent.push(p);
    else normal.push(p);
    change(p, Pending);
    cout << "Queued " << id << (fast ? " (urgent).\n" : " (normal).\n");
}
void Delivery::dispatch() {
    if (urgent.empty() && normal.empty()) { cout << "No pending deliveries.\n"; return; }
    Parcel* p = urgent.empty() ? normal.pop() : urgent.pop();
    change(p, Transit);
    cout << "Dispatched " << p->trackId << " | " << (p->urgent ? "urgent" : "normal")
         << " | priority " << p->priority << '\n';
}
void Delivery::complete(int id) {
    Parcel* p = get(id);
    if (!p || p->status != Transit) { cout << "Delivery requires an in-transit parcel.\n"; return; }
    Entry* node = new Entry{p, last, nullptr};
    if (last) last->next = node;
    else first = node;
    last = node;
    change(p, Delivered);
    cout << "Delivered " << id << '\n';
}
void Delivery::undo() {
    if (!top) { cout << "Nothing to undo.\n"; return; }
    Event* event = top;
    Parcel* p = event->parcel;
    switch (event->before) {
    case Registered:
        if (p->urgent) urgent.remove(p);
        else normal.remove(p);
        p->urgent = false;
        p->arrival = 0;
        break;
    case Pending:
        // FIFO dispatch removed the front. The heap uses the original timestamp.
        if (p->urgent) urgent.push(p);
        else normal.pushFront(p);
        break;
    case Transit: {
        // LIFO undo guarantees this delivery is the history tail.
        Entry* old = last;
        last = last->prev;
        if (last) last->next = nullptr;
        else first = nullptr;
        delete old;
        break;
    }
    case Delivered: break; // Terminal state has no outgoing transition.
    }
    p->status = event->before;
    top = event->next;
    delete event;
    cout << "Restored ";
    show(p);
}
void Delivery::pending() const {
    cout << "Urgent (dispatch order):";
    urgent.display();
    cout << "\nNormal (FIFO):";
    normal.each([](Parcel* p) { cout << ' ' << p->trackId; });
    cout << '\n';
}
void Delivery::history() const {
    cout << "Delivery history (oldest first)\n";
    if (!first) cout << "No completed deliveries.\n";
    for (Entry* e = first; e; e = e->next) show(e->parcel);
}
void Delivery::records() const {
    cout << "Parcel records (tracking ID order)\n";
    if (!count) cout << "No parcels.\n";
    bst.display(true);
}
void Delivery::compare() const {
    cout << "Height in nodes (empty 0, leaf 1)\nBST height: " << bst.height()
         << "\nAVL height: " << avl.height() << "\nBST in-order:";
    bst.display(false);
    cout << "\nAVL in-order:";
    avl.display(false);
    cout << '\n';
}
void Delivery::stats() const {
    int totals[4] = {};
    for (Parcel* p : slots) if (p) ++totals[p->status];
    cout << "Total parcels: " << count << " | Registered: " << totals[Registered]
         << " | Pending: " << totals[Pending] << " | In Transit: " << totals[Transit]
         << " | Delivered: " << totals[Delivered] << '\n';
}
