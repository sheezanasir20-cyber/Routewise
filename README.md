# RouteWise — Smart Delivery and Route Optimization System

**Course:** CL2001 — Data Structures Lab  
**Institution:** National University of Computer and Emerging Sciences (FAST-NUCES)  
**Language:** C++ (Console-Based Application)  

---

## Project Overview

**RouteWise** is a console-based courier management, parcel dispatch, and city route-optimization system written in C++. Rather than demonstrating data structures in isolation, RouteWise integrates custom-built linear, hierarchical, hash-based, and graph data structures into a single cohesive workflow—managing customer registration, parcel indexing, priority scheduling, LIFO undo operations, road-network exploration, shortest-path routing, and minimum-cost network planning without relying on STL containers.

---

## Team Division

| Team Member | Assigned Files | Project Modules | Core Responsibilities |
| :--- | :--- | :--- | :--- |
| **Muhammad Dawood** | `records.h`, `records.cpp`, `delivery.h`, `delivery.cpp` | Modules 1, 2 (Urgent), 3, 4 | Linear-probing Hash Table, BST, self-balancing AVL Tree, Max-Heap, Singly & Doubly Linked Lists, LIFO Undo Stack, and memory cleanup |
| **Sheeza Nasir** | `queue.h`, `network.h`, `network.cpp`, `main.cpp` | Modules 2 (Normal), 5, 6, 7, 8 + CLI | Circular Linked-List `Queue<T>`, Graph (Adjacency List & Matrix), BFS, DFS, Dijkstra's Shortest Path, Prim's MST, and CLI input validation |

---

## System Architecture & Data Structures

Every data structure required for evaluation is implemented from scratch using raw pointers and manual dynamic memory management:

* **Singly Linked List (`Customer` in `delivery.h` / `delivery.cpp`):** Stores registered customer profiles (`id`, `name`, `phone`, `address`) dynamically with duplicate-ID validation.
* **Hash Table with Linear Probing (`Parcel* slots[101]` in `delivery.cpp`):** Provides $O(1)$ average-case parcel lookup by `trackId` across a prime-sized table (`parcelCap = 101`), resolving collisions via circular linear probing.
* **Binary Search Tree & AVL Tree (`Index` in `records.h` / `records.cpp`):** Maintains dual ordered indices of parcel records (`bst` without balancing and `avl` with left/right rotations and node-height tracking) to support sorted in-order traversal and live height comparison.
* **Circular Singly Linked-List Queue (`Queue<T>` in `queue.h`):** Template queue using a single `tail` pointer (`tail->next` points to the front) to process normal delivery requests in FIFO order, support front-reinsertion (`pushFront`) during undo operations, and drive BFS graph traversal.
* **Binary Max-Heap (`Heap` in `delivery.h` / `delivery.cpp`):** Array-backed priority queue for urgent deliveries that dispatches higher `priority` parcels first and breaks ties using earlier `arrival` timestamps.
* **Doubly Linked List (`Entry` in `delivery.h` / `delivery.cpp`):** Records completed deliveries in chronological order (`first` to `last`) while allowing $O(1)$ tail removal when undoing a delivery completion.
* **LIFO Stack (`Event* top` in `delivery.h` / `delivery.cpp`):** Tracks parcel state transitions (`Registered` $\rightarrow$ `Pending` $\rightarrow$ `Transit` $\rightarrow$ `Delivered`) so the most recent operation can be reversed cleanly.
* **Weighted Undirected Graph (`Network` in `network.h` / `network.cpp`):** Models up to `64` city locations (initialized with `"Warehouse"` at index `0`) using synchronized **Adjacency List** (`Road* adj[]`) and **Adjacency Matrix** (`matrix[][]`) representations.

---

## Key Features & Menu Operations

1. **Customer & Parcel Management (`1`–`3`, `10`, `17`):** Register customers and parcels (validating existing locations and customer IDs), perform multi-structure parcel lookups (Hash Table, BST, and AVL simultaneously), list sorted parcel records, and inspect live status statistics.
2. **Normal & Urgent Dispatch (`4`–`7`, `9`):** Queue parcels as normal (FIFO) or urgent (priority Max-Heap), dispatch the next highest-precedence parcel into transit, and mark in-transit parcels as delivered.
3. **Undo & Delivery History (`8`, `21`):** Reverse the latest status change—automatically removing or restoring parcels in the urgent heap, normal queue, or delivery history list—and view chronological delivery logs.
4. **Tree Performance Comparison (`16`):** Compare the node height and in-order traversals of the unbalanced BST against the self-balancing AVL tree on the active dataset.
5. **City Network & Route Optimization (`11`–`15`, `19`–`20`):** Add locations and bidirectional weighted roads, inspect both adjacency representations, run **BFS** or **DFS** reachability traversals, compute the **Shortest Delivery Route** via Dijkstra's algorithm, and generate the **Minimum Spanning Tree (MST)** via Prim's algorithm.

---

## Time & Space Complexity Analysis

Let $P$ be the number of parcels, $C$ be the number of customers, $V$ be the number of city locations, and $E$ be the number of roads.

| Operation | Data Structure / Algorithm | Average Time | Worst-Case Time | Space Complexity |
| :--- | :--- | :--- | :--- | :--- |
| Register Customer | Singly Linked List | $O(C)$ | $O(C)$ | $O(C)$ |
| Register Parcel | Hash Table + BST + AVL | $O(\log P)$ | $O(P)$ (BST) / $O(\log P)$ (AVL) | $O(P)$ |
| Search Parcel | Hash Table (Linear Probing) | $O(1)$ | $O(P)$ | $O(1)$ |
| Search Parcel (Tree) | BST / AVL Tree | $O(\log P)$ | $O(P)$ (BST) / $O(\log P)$ (AVL) | $O(1)$ |
| Add Normal Request | Circular Queue (`push`) | $O(1)$ | $O(1)$ | $O(P)$ |
| Add Urgent Request | Binary Max-Heap (`push`) | $O(\log P)$ | $O(\log P)$ | $O(P)$ |
| Process Next Delivery | Max-Heap / Circular Queue (`pop`) | $O(\log P)$ / $O(1)$ | $O(\log P)$ / $O(1)$ | $O(1)$ |
| Mark Delivered | Doubly Linked List (`append`) | $O(1)$ | $O(1)$ | $O(P)$ |
| Undo Last Operation | Stack + Heap/Queue/DLL rollback | $O(1)$ or $O(\log P)$ | $O(P)$ (queue/heap remove) | $O(1)$ |
| BFS / DFS Traversal | Adjacency List + Queue / Recursion | $O(V + E)$ | $O(V + E)$ | $O(V)$ |
| Shortest Delivery Route | Dijkstra's Algorithm (Matrix) | $O(V^2)$ | $O(V^2)$ | $O(V)$ |
| Minimum Delivery Network | Prim's MST Algorithm (Matrix) | $O(V^2)$ | $O(V^2)$ | $O(V)$ |

---

## Compilation & Execution

### Prerequisites
* A C++11 (or newer) compliant compiler such as `g++` or `clang++`.

### Build & Run (Linux / macOS / Windows MinGW)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp delivery.cpp network.cpp records.cpp -o routewise
./routewise
```
*(On Windows Command Prompt or PowerShell, run `routewise.exe` instead of `./routewise`.)*

---

## Sample Demonstration Dataset

You can paste or type the following sequence into the running program to build a city network, register customers and parcels (in ascending tracking ID order to highlight BST vs. AVL height differences), test urgent vs. normal dispatch, undo an operation, and run routing algorithms:

```text
19
City Center
19
University
19
Airport
19
Hospital
20
Warehouse
City Center
6
20
City Center
University
5
20
University
Airport
7
20
Warehouse
Hospital
10
20
Hospital
Airport
12
1
101
Ali Raza
0300-1234567
Model Town
1
102
Sara Khan
0321-7654321
Johar Town
2
1001
101
Warehouse
Airport
2.5
2
2
1002
102
Warehouse
University
1.2
5
2
1003
101
City Center
Hospital
4.0
3
2
1004
102
University
Airport
0.8
4
16
4
1001
5
1002
5
1004
9
6
6
7
1002
8
21
12
Warehouse
Airport
14
Warehouse
Airport
15
17
18
```

### Expected Highlights from the Sample Run
* **BST vs. AVL (`16`):** Inserting tracking IDs `1001, 1002, 1003, 1004` sequentially yields a skewed **BST height of `4`** versus a balanced **AVL height of `3`**.
* **Priority Dispatch (`6`):** Parcel `1002` (urgent, priority `5`) dispatches before `1004` (urgent, priority `4`), and both dispatch before `1001` (normal).
* **Shortest Path (`14`):** `Warehouse -> City Center -> University -> Airport` with a total distance of **`18 km`**.
* **Minimum Spanning Tree (`15`):** Connects all 5 locations (`Warehouse`, `City Center`, `University`, `Airport`, `Hospital`) with a total MST cost of **`28 km`**.

---

## Project File Structure

```text
RouteWise/
├── main.cpp        # Integrated CLI menu, input validation, and application loop
├── records.h       # Customer/Parcel structs and BST/AVL Index class declaration
├── records.cpp     # BST/AVL insertion, rotations, search, and traversal implementations
├── delivery.h      # Max-Heap and Delivery manager class declarations
├── delivery.cpp    # Linear probing hash table, dispatch, undo stack, and history logic
├── queue.h         # Generic circular singly linked-list Queue<T> template
├── network.h       # City graph Network class declaration
├── network.cpp     # Adjacency list/matrix, BFS, DFS, Dijkstra, and Prim's MST
└── README.md       # Project documentation
```