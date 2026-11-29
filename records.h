#ifndef ROUTEWISE_RECORDS_H
#define ROUTEWISE_RECORDS_H
#include <string>

const int parcelCap = 101;
enum Status { Registered, Pending, Transit, Delivered };
struct Customer {
    int id;
    std::string name, phone, address;
    Customer* next;
};
struct Parcel {
    int trackId;
    Customer* customer;
    std::string src, dst;
    double weight;
    int priority;
    Status status;
    bool urgent;
    unsigned long long arrival;
};
void show(const Parcel* parcel);

class Index {
    struct Node { Parcel* parcel; Node* left; Node* right; int height; };
    Node* root = nullptr;
    bool balanced;
    static int height(Node* node);
    static void update(Node* node);
    static Node* right(Node* node);
    static Node* left(Node* node);
    Node* insert(Node* node, Parcel* parcel);
    static void clear(Node* node);
    static void walk(Node* node, bool details);
public:
    explicit Index(bool avl) : balanced(avl) {}
    Index(const Index&) = delete;
    Index& operator=(const Index&) = delete;
    ~Index() { clear(root); }
    void add(Parcel* parcel) { root = insert(root, parcel); }
    Parcel* find(int id) const;
    int height() const { return height(root); }
    void display(bool details) const { walk(root, details); }
};
#endif
