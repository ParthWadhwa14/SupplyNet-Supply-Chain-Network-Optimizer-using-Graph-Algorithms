````markdown
# SupplyNet — Supply Chain Network Optimizer using Graph Algorithms

SupplyNet is a command-line C++ project that models a supply chain network as a weighted graph and applies core graph algorithms to optimize delivery routes, analyze connectivity, plan dependency-based deliveries, and calculate maximum goods transfer capacity.

This project is built as a pure Data Structures and Algorithms project — no frontend, no backend, no database. The focus is on implementing graph algorithms from scratch and using them in a practical logistics-style system.

---

## Why I Built This

Most inventory or supply chain projects become simple CRUD applications. SupplyNet is different.

It treats warehouses, hubs, and stores as graph nodes, and delivery routes as weighted edges with cost and capacity. The system then applies algorithms like Dijkstra, Kruskal, BFS, Topological Sort, and Edmonds-Karp Max Flow to solve realistic optimization problems.

---

## Features

- Add and manage locations such as warehouses, hubs, and stores
- Load a supply chain network from a text file
- Find the least-cost delivery route between two locations
- Detect all reachable locations from a source
- Build the minimum-cost connected supply network
- Block and unblock routes dynamically
- Plan deliveries based on dependency constraints
- Calculate maximum goods transfer capacity between two locations
- Display network statistics through a command-line interface

---

## Algorithms and Data Structures Used

| Feature | Algorithm / Data Structure |
|---|---|
| Shortest delivery path | Dijkstra’s Algorithm |
| Least-cost network design | Kruskal’s Minimum Spanning Tree |
| Cycle detection in MST | Disjoint Set Union |
| Reachability analysis | BFS / Graph Traversal |
| Delivery dependency planning | Topological Sort |
| Maximum goods transfer | Edmonds-Karp Max Flow |
| Fast graph representation | Adjacency List |
| Route prioritization | Min Heap / Priority Queue |
| Location mapping | Hash Map |

---

## Project Structure

```text
SupplyNet/
├── src/
│   ├── main.cpp
│   ├── Edge.h
│   ├── DSU.cpp
│   ├── DSU.h
│   ├── SupplyGraph.cpp
│   ├── SupplyGraph.h
│   ├── DependencyPlanner.cpp
│   ├── DependencyPlanner.h
│   ├── DataLoader.cpp
│   └── DataLoader.h
│
├── data/
│   ├── network.txt
│   └── dependencies.txt
│
├── Makefile
├── .gitignore
└── README.md
````

---

## How to Run

### 1. Clone the repository

```bash
git clone https://github.com/YOUR_USERNAME/SupplyNet.git
cd SupplyNet
```

### 2. Compile the project

```bash
make
```

If `make` does not work, compile manually:

```bash
g++ -std=c++17 src/*.cpp -o supplynet
```

### 3. Run the program

```bash
./supplynet
```

On Windows PowerShell:

```powershell
.\supplynet.exe
```

---

## Sample Commands

After running the program, use these commands inside the SupplyNet prompt:

```text
loadnetwork data/network.txt
loaddeps data/dependencies.txt
shortest WarehouseA Store5
reachable WarehouseA
mst
maxflow WarehouseA Store5
deliveryplan
block Store4 Store5
shortest WarehouseA Store5
stats
exit
```

---

## Example Output

### Shortest Path using Dijkstra’s Algorithm

```text
> shortest WarehouseA Store5

Best route: WarehouseA -> Store1 -> Store3 -> Store4 -> Store5
Total cost: 15
```

---

### Reachability using BFS

```text
> reachable WarehouseA

Reachable locations from WarehouseA:
- WarehouseA
- Store1
- Store2
- Hub1
- Store3
- Hub2
- WarehouseB
- Store4
- Store5
```

---

### Minimum Spanning Tree using Kruskal’s Algorithm

```text
> mst

Minimum Spanning Tree using Kruskal's Algorithm:
Store1 - Store3 | cost: 2
Store4 - Store5 | cost: 2
Hub1 - Store3 | cost: 3
Store2 - Store3 | cost: 3
WarehouseB - Hub2 | cost: 3
WarehouseA - Store1 | cost: 4
Hub2 - Store4 | cost: 4
Store2 - Hub2 | cost: 6

Total selected network cost: 27
```

---

### Max Flow using Edmonds-Karp Algorithm

```text
> maxflow WarehouseA Store5

Maximum goods transferable from WarehouseA to Store5: 50 units
```

---

### Delivery Planning using Topological Sort

```text
> deliveryplan

Valid delivery order using Topological Sort:
WarehouseA -> Hub1 -> Store3 -> Store4 -> WarehouseB -> Hub2 -> Store5
```

---

## Input File Format

### `data/network.txt`

Each line represents a route:

```text
source destination cost capacity
```

Example:

```text
WarehouseA Store1 4 30
WarehouseA Store2 8 20
WarehouseA Hub1 5 25
Hub1 Store3 3 15
Store1 Store3 2 10
Store2 Store3 3 25
Store2 Hub2 6 30
Hub2 Store4 4 20
Store3 Store4 7 10
WarehouseB Hub2 3 40
WarehouseB Store5 6 35
Store4 Store5 2 15
Hub1 WarehouseB 9 20
```

Here:

* `source` = starting location
* `destination` = ending location
* `cost` = delivery cost or distance
* `capacity` = maximum goods transferable through that route

---

### `data/dependencies.txt`

Each line represents a delivery dependency:

```text
before after
```

Example:

```text
WarehouseA Hub1
Hub1 Store3
Store3 Store4
WarehouseB Hub2
Hub2 Store5
```

This means the first location must be processed before the second location.

---

## Commands Supported

| Command                              | Description                                |
| ------------------------------------ | ------------------------------------------ |
| `help`                               | Shows all available commands               |
| `loadnetwork <file>`                 | Loads routes from a network file           |
| `loaddeps <file>`                    | Loads delivery dependencies                |
| `addlocation <name>`                 | Adds a new location                        |
| `addroute <u> <v> <cost> <capacity>` | Adds a route between two locations         |
| `shortest <source> <destination>`    | Finds least-cost path using Dijkstra       |
| `reachable <source>`                 | Shows all reachable locations              |
| `mst`                                | Builds minimum spanning tree using Kruskal |
| `block <u> <v>`                      | Blocks a route                             |
| `unblock <u> <v>`                    | Unblocks a route                           |
| `maxflow <source> <sink>`            | Calculates max goods flow                  |
| `dependency <before> <after>`        | Adds delivery dependency                   |
| `deliveryplan`                       | Shows valid delivery order                 |
| `stats`                              | Displays network statistics                |
| `exit`                               | Exits the program                          |

---

## Time Complexity

| Operation             | Algorithm                             | Time Complexity    |
| --------------------- | ------------------------------------- | ------------------ |
| Shortest path         | Dijkstra                              | `O((V + E) log V)` |
| Reachability          | BFS                                   | `O(V + E)`         |
| Minimum spanning tree | Kruskal + DSU                         | `O(E log E)`       |
| Topological sort      | Kahn’s Algorithm / DFS-based approach | `O(V + E)`         |
| Max flow              | Edmonds-Karp                          | `O(VE²)`           |
| Add route             | Adjacency List update                 | `O(1)` average     |
| Block route           | Edge update                           | `O(E)` worst case  |

Where:

* `V` = number of locations
* `E` = number of routes

---

## Core DSA Concepts Demonstrated

This project demonstrates:

* Graph representation using adjacency lists
* Weighted graph traversal
* Priority queue usage in Dijkstra’s Algorithm
* Greedy optimization through Minimum Spanning Tree
* Disjoint Set Union with path compression
* Breadth-first search for connectivity
* Directed acyclic graph processing
* Topological sorting
* Network flow using residual graphs
* Dynamic route blocking and recomputation

---

## Resume Description

```text
SupplyNet — Supply Chain Network Optimizer using Graph Algorithms
Built a C++ graph-based supply chain optimization engine using Dijkstra’s Algorithm, Kruskal’s MST with Disjoint Set Union, BFS reachability, Topological Sort, and Edmonds-Karp Max Flow to optimize delivery routes, network cost, dependency-based deliveries, and goods transfer capacity.
```

---

## Future Improvements

* Add A* search for heuristic-based route optimization
* Support real map coordinates for locations
* Add CSV import/export
* Add multi-warehouse demand allocation
* Add delivery cost vs delivery time optimization
* Add visualization using Graphviz
* Add unit tests for each algorithm

---

## Author

Created by **Parth Wadhwa** as a Data Structures and Algorithms focused C++ project.

```
```
