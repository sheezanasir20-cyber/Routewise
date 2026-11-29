#include "delivery.h"
#include "network.h"
#include <cmath>
#include <iostream>
#include <sstream>
using namespace std;

namespace {
struct EndInput {};
string field(const char* prompt) {
    while (true) {
        cout << prompt << ": ";
        string s;
        if (!getline(cin, s)) throw EndInput{};
        const string space = " \t\r\n";
        size_t first = s.find_first_not_of(space);
        if (first != string::npos) return s.substr(first, s.find_last_not_of(space) - first + 1);
        cout << "Enter a value.\n";
    }
}
template<class T> T number(const char* prompt, T minValue) {
    while (true) {
        istringstream in(field(prompt));
        T value;
        char extra;
        if (in >> value && !(in >> extra) && isfinite(static_cast<double>(value))
            && value >= minValue) return value;
        cout << "Enter a valid number (minimum " << minValue << ").\n";
    }
}
void menu() {
    cout << "\nRouteWise | Delivery and Route Optimization\n"
         << " 1  Register customer          12  BFS traversal\n"
         << " 2  Register parcel            13  DFS traversal\n"
         << " 3  Search parcel              14  Shortest delivery route\n"
         << " 4  Add normal request         15  Minimum spanning tree\n"
         << " 5  Add urgent request         16  Compare BST and AVL\n"
         << " 6  Process next delivery      17  System statistics\n"
         << " 7  Mark delivered             18  Exit\n"
         << " 8  Undo last operation        19  Add location\n"
         << " 9  Display pending            20  Add road\n"
         << "10  Display parcel records     21  Delivery history\n"
         << "11  Display city network        0  Show menu again\n";
}
void run() {
    Delivery system;
    Network net;
    menu();
    while (true) {
        int op = number("Option (0 for menu)", 0);
        switch (op) {
        case 0: menu(); break;
        case 1: {
            int id = number("Customer ID", 1);
            string name = field("Name");
            string phone = field("Phone");
            string address = field("Address");
            system.addCustomer(id, name, phone, address);
            break;
        }
        case 2: {
            int id = number("Tracking ID", 1);
            int owner = number("Customer ID", 1);
            string src = field("Source");
            string dst = field("Destination");
            double weight;
            do {
                weight = number("Weight (kg, greater than zero)", 0.0);
                if (weight == 0) cout << "Weight must be positive.\n";
            } while (weight == 0);
            int priority = number("Priority (higher is more urgent)", 1);
            if (net.find(src) < 0 || net.find(dst) < 0) cout << "Unknown location.\n";
            else system.addParcel(id, owner, src, dst, weight, priority);
            break;
        }
        case 3: system.search(number("Tracking ID", 1)); break;
        case 4: case 5: system.request(number("Tracking ID", 1), op == 5); break;
        case 6: system.dispatch(); break;
        case 7: system.complete(number("Tracking ID", 1)); break;
        case 8: system.undo(); break;
        case 9: system.pending(); break;
        case 10: system.records(); break;
        case 11: net.display(); break;
        case 12: case 13: case 14: case 20: {
            int src = net.find(field("Source location"));
            int dst = net.find(field("Destination location"));
            if (op == 20) net.road(src, dst, number("Road distance (whole km)", 1));
            else if (src < 0 || dst < 0) cout << "Unknown location.\n";
            else if (op == 14) net.shortest(src, dst);
            else net.traverse(src, dst, op == 12);
            break;
        }
        case 15: net.mst(); break;
        case 16: system.compare(); break;
        case 17: system.stats(); break;
        case 18: return;
        case 19: net.location(field("New location")); break;
        case 21: system.history(); break;
        default: cout << "Unknown option. Type 0 to see the menu.\n";
        }
    }
}
}
int main() {
    try { run(); }
    catch (EndInput&) { cout << "\nInput closed.\n"; }
    return 0;
}
