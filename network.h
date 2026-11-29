#ifndef ROUTEWISE_NETWORK_H
#define ROUTEWISE_NETWORK_H
#include <string>

class Network {
    static const int cap = 64;
    struct Road { int to; int km; Road* next; };
    int n = 0;
    std::string names[cap];
    int matrix[cap][cap] = {};
    Road* adj[cap] = {};
    void visit(int at, bool seen[]) const;
public:
    Network();
    Network(const Network&) = delete;
    Network& operator=(const Network&) = delete;
    ~Network();
    int find(const std::string& name) const;
    void location(const std::string& name);
    void road(int a, int b, int km);
    void display() const;
    void traverse(int src, int dst, bool bfs) const;
    void shortest(int src, int dst) const;
    void mst() const;
};
#endif
