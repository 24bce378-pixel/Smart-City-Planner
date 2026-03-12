# Smart City Route Planner 🌆

A sophisticated C++ application that utilizes graph theory and pathfinding algorithms to navigate a city's road network. The system intelligently accounts for real-time traffic conditions to find the most efficient route between any two locations.

## 🚀 Key Features

-   **Dynamic Pathfinding**: Uses **Dijkstra's Algorithm** to calculate the shortest path.
-   **Traffic-Aware Routing**: Each road has a `trafficFactor`. The system calculates an "Effective Distance" (`Physical Distance * Traffic Factor`) to prioritize faster routes even if they are physically longer.
-   **Bidirectional Road Network**: Roads are modeled as undirected edges in a graph, allowing travel in both directions.
-   **Interactive Console UI**: A menu-driven interface to:
    -   Visualize the city's topology.
    -   Query routes between locations using IDs.
    -   Update traffic conditions on-the-fly to see how routes adapt.

## 🧠 Technical Overview

### Algorithms & Data Structures
1.  **Dijkstra's Algorithm**: The core pathfinding logic. It maintains a priority queue of minimum distances to ensure optimal path discovery in $O(E \log V)$ time.
2.  **Adjacency List**: Efficiently stores the graph representation ($V$ nodes and $E$ edges), allowing for fast neighbor lookups.
3.  **Priority Queue**: Implemented using `std::priority_queue` with a custom comparator (`std::greater`) to always process the nearest unvisited node first.

### OOP Principles Used
-   **Encapsulation**: The `SmartCityGraph` class hides the complexity of the adjacency list and pathfinding logic, exposing only necessary public methods.
-   **Modularity**: Data structures for `Edge` and `Node` are separated from the main graph logic.

## 🛠️ Getting Started

### Prerequisites
-   A C++ compiler supporting C++11 or later (GCC/Clang/MSVC).

### Compilation
Compile the source code using `g++`:
```bash
g++ SmartCityPlanner.cpp -o SmartCityPlanner
```

### Running the Program
Execute the binary:
```bash
./SmartCityPlanner
```

## 📊 Example Scenario
The system comes pre-loaded with a sample city layout:
-   **Locations**: Downtown (1), Hospital (2), Suburbs (3), Airport (4), Tech Park (5).
-   **Default Route (1 -> 4)**: The system naturally picks the route through the Suburbs if the traffic is low, calculating the best effective weight.

## 🛣️ Traffic Impact
If a road between `Suburbs` and `Airport` becomes heavily congested (e.g., Traffic Factor = 5.0), the planner will automatically redirect you via the `Hospital` or `Tech Park` if those routes result in a lower total effective distance.

## 📁 File Structure
-   `SmartCityPlanner.cpp`: The single-header source code containing the Graph implementation and main loop.
-   `SmartCityPlanner.exe`: Compiled executable (on Windows).

---
*Developed as a demonstration of C++ Graph Algorithms and Smart City concepts.*
