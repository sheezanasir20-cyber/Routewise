#ifndef ROUTEWISE_DELIVERY_H
#define ROUTEWISE_DELIVERY_H
#include "records.h"
#include "queue.h"

class Heap {
    Parcel* items[parcelCap] = {};
    int n = 0;
    static bool before(Parcel* a, Parcel* b);
    void up(int i);
    void down(int i);
    void erase(int i);
public:
    bool empty() const { return n == 0; }
    void push(Parcel* parcel);
    Parcel* pop();
    void remove(Parcel* parcel);
    void display() const;
};

class Delivery {
    struct Event { Parcel* parcel; Status before; Event* next; };
    struct Entry { Parcel* parcel; Entry* prev; Entry* next; };
    // This list owns customers. Occupied hash slots own parcels.
    Customer* customers = nullptr;
    Parcel* slots[parcelCap] = {};
    Index bst{false}, avl{true};
    Queue<Parcel*> normal;
    Heap urgent;
    Entry* first = nullptr;
    Entry* last = nullptr;
    Event* top = nullptr;
    unsigned long long clock = 0;
    int count = 0;
    int slot(int id) const;
    Customer* customer(int id) const;
    Parcel* get(int id) const;
    void change(Parcel* parcel, Status status);
public:
    Delivery() = default;
    Delivery(const Delivery&) = delete;
    Delivery& operator=(const Delivery&) = delete;
    ~Delivery();
    void addCustomer(int id, const std::string& name, const std::string& phone,
                     const std::string& address);
    void addParcel(int id, int owner, const std::string& src, const std::string& dst,
                   double weight, int priority);
    void search(int id) const;
    void request(int id, bool fast);
    void dispatch();
    void complete(int id);
    void undo();
    void pending() const;
    void history() const;
    void records() const;
    void compare() const;
    void stats() const;
};
#endif
