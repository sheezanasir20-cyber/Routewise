#include "records.h"
#include <iostream>
using namespace std;

void show(const Parcel* p) {
    const char* labels[] = {"Registered", "Pending", "In Transit", "Delivered"};
    cout << "Tracking " << p->trackId << " | " << labels[p->status]
         << " | customer " << p->customer->id << " (" << p->customer->name << ", "
         << p->customer->phone << ")\n  " << p->src << " -> " << p->dst
         << " | " << p->weight << " kg | priority " << p->priority << '\n';
}
int Index::height(Node* node) { return node ? node->height : 0; }
void Index::update(Node* node) {
    int a = height(node->left), b = height(node->right);
    node->height = 1 + (a > b ? a : b);
}
// Rotate around the heavy child. Update the demoted node first.
Index::Node* Index::right(Node* node) {
    Node* top = node->left;
    node->left = top->right;
    top->right = node;
    update(node);
    update(top);
    return top;
}
Index::Node* Index::left(Node* node) {
    Node* top = node->right;
    node->right = top->left;
    top->left = node;
    update(node);
    update(top);
    return top;
}
Index::Node* Index::insert(Node* node, Parcel* p) {
    if (!node) return new Node{p, nullptr, nullptr, 1};
    if (p->trackId < node->parcel->trackId) node->left = insert(node->left, p);
    else node->right = insert(node->right, p);
    update(node);
    if (!balanced) return node;
    int diff = height(node->left) - height(node->right);
    if (diff > 1) {
        if (p->trackId > node->left->parcel->trackId) node->left = left(node->left);
        return right(node);
    }
    if (diff < -1) {
        if (p->trackId < node->right->parcel->trackId) node->right = right(node->right);
        return left(node);
    }
    return node;
}
Parcel* Index::find(int id) const {
    Node* cur = root;
    while (cur) {
        int key = cur->parcel->trackId;
        if (id == key) return cur->parcel;
        cur = id < key ? cur->left : cur->right;
    }
    return nullptr;
}
void Index::walk(Node* node, bool details) {
    if (!node) return;
    walk(node->left, details);
    if (details) show(node->parcel);
    else cout << ' ' << node->parcel->trackId;
    walk(node->right, details);
}
void Index::clear(Node* node) {
    if (!node) return;
    clear(node->left);
    clear(node->right);
    delete node;
}
