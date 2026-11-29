#include "network.h"
#include "queue.h"
#include <iostream>
#include <limits>
using namespace std;

namespace {
const long long inf = numeric_limits<long long>::max();
// Both algorithms repeatedly choose the unused vertex with smallest key.
int least(const long long key[], const bool used[], int n) {
    int best = -1;
    for (int i = 0; i < n; ++i)
        if (!used[i] && key[i] < inf && (best < 0 || key[i] < key[best])) best = i;
    return best;
}
}

Network::Network() { names[n++] = "Warehouse"; }
Network::~Network() {
    for (int i = 0; i < n; ++i)
        while (adj[i]) {
            Road* old = adj[i];
            adj[i] = old->next;
            delete old;
        }
}
int Network::find(const string& name) const {
    for (int i = 0; i < n; ++i) if (names[i] == name) return i;
    return -1;
}
void Network::location(const string& name) {
    if (find(name) >= 0) cout << "Location already exists.\n";
    else if (n == cap) cout << "Location limit reached.\n";
    else {
        names[n++] = name;
        cout << "Added location: " << name << '\n';
    }
}
void Network::road(int a, int b, int km) {
    if (a < 0 || b < 0 || a >= n || b >= n || a == b || km <= 0) {
        cout << "Choose distinct existing locations and a positive distance.\n";
        return;
    }
    if (matrix[a][b]) {
        cout << "Road already exists.\n";
        return;
    }
    adj[a] = new Road{b, km, adj[a]};
    adj[b] = new Road{a, km, adj[b]};
    matrix[a][b] = matrix[b][a] = km;
    cout << "Added road (" << km << " km).\n";
}
void Network::display() const {
    cout << "Adjacency list (index, location, neighbors in km)\n";
    for (int i = 0; i < n; ++i) {
        cout << i << " " << names[i] << ":";
        for (Road* r = adj[i]; r; r = r->next)
            cout << " " << names[r->to] << "(" << r->km << ")";
        cout << '\n';
    }
    cout << "Adjacency matrix (same indices, 0 = no road)\n#";
    for (int i = 0; i < n; ++i) cout << '\t' << i;
    cout << '\n';
    for (int i = 0; i < n; ++i) {
        cout << i;
        for (int j = 0; j < n; ++j) cout << '\t' << matrix[i][j];
        cout << '\n';
    }
}
void Network::visit(int at, bool seen[]) const {
    seen[at] = true;
    cout << " | " << names[at];
    for (Road* r = adj[at]; r; r = r->next)
        if (!seen[r->to]) visit(r->to, seen);
}
void Network::traverse(int src, int dst, bool bfs) const {
    bool seen[cap] = {};
    cout << (bfs ? "BFS" : "DFS");
    if (bfs) {
        Queue<int> q;
        q.push(src);
        seen[src] = true;
        while (!q.empty()) {
            int at = q.pop();
            cout << " | " << names[at];
            for (Road* r = adj[at]; r; r = r->next) {
                if (seen[r->to]) continue;
                seen[r->to] = true;
                q.push(r->to);
            }
        }
    } else visit(src, seen);
    cout << "\nReachable: " << (seen[dst] ? "yes" : "no") << '\n';
}
void Network::shortest(int src, int dst) const {
    long long dist[cap];
    int prev[cap];
    bool used[cap] = {};
    for (int i = 0; i < n; ++i) { dist[i] = inf; prev[i] = -1; }
    dist[src] = 0;
    while (true) {
        int at = least(dist, used, n);
        if (at == -1 || at == dst) break;
        used[at] = true;
        for (int i = 0; i < n; ++i) {
            int km = matrix[at][i];
            if (km && !used[i] && dist[at] + km < dist[i]) {
                dist[i] = dist[at] + km;
                prev[i] = at;
            }
        }
    }
    if (dist[dst] == inf) { cout << "No route.\n"; return; }
    // Follow predecessors backwards, then print the path from its source.
    int path[cap], len = 0;
    for (int at = dst; at != -1; at = prev[at]) path[len++] = at;
    cout << "Route: ";
    while (len) {
        cout << names[path[--len]];
        if (len) cout << " -> ";
    }
    cout << "\nDistance: " << dist[dst] << " km\n";
}
void Network::mst() const {
    long long key[cap], total = 0;
    int prev[cap];
    bool used[cap] = {};
    for (int i = 0; i < n; ++i) { key[i] = inf; prev[i] = -1; }
    key[0] = 0;
    for (int step = 0; step < n; ++step) {
        int at = least(key, used, n);
        if (at == -1) { cout << "Disconnected: no spanning tree covers all locations.\n"; return; }
        used[at] = true;
        total += key[at];
        for (int i = 0; i < n; ++i) {
            int km = matrix[at][i];
            if (!used[i] && km && km < key[i]) { key[i] = km; prev[i] = at; }
        }
    }
    cout << "Minimum delivery network\n";
    for (int i = 1; i < n; ++i)
        cout << names[prev[i]] << " -- " << names[i] << ": " << key[i] << " km\n";
    cout << "MST cost: " << total << " km\n";
}
