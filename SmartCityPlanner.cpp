#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <map>
#include <climits>
#include <algorithm>

using namespace std;

// ==================== Edge Structure ====================
struct Edge {
    int destination;
    double distance;
    double trafficFactor; // 1.0 = Normal, >1.0 = Congested

    double getEffectiveWeight() const {
        return distance * trafficFactor;
    }
};

// ==================== Node Representation ====================
struct Node {
    int id;
    string name;
};

// ==================== Smart City Graph Class ====================
class SmartCityGraph {
private:
    map<int, string> nodeNames;
    map<int, vector<Edge>> adjList;

public:
    void addLocation(int id, string name) {
        nodeNames[id] = name;
    }

    void addRoad(int u, int v, double dist, double traffic = 1.0) {
        adjList[u].push_back({v, dist, traffic});
        adjList[v].push_back({u, dist, traffic}); // Bidirectional roads
    }

    void updateTraffic(int u, int v, double newTraffic) {
        for (auto& edge : adjList[u]) {
            if (edge.destination == v) edge.trafficFactor = newTraffic;
        }
        for (auto& edge : adjList[v]) {
            if (edge.destination == u) edge.trafficFactor = newTraffic;
        }
    }

    void findShortestPath(int startNode, int endNode) {
        if (nodeNames.find(startNode) == nodeNames.end() || nodeNames.find(endNode) == nodeNames.end()) {
            cout << "Error: One or both locations do not exist.\n";
            return;
        }

        map<int, double> minDistance;
        map<int, int> parent;
        for (auto const& [id, name] : nodeNames) {
            minDistance[id] = INT_MAX;
        }

        priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;

        minDistance[startNode] = 0;
        pq.push({0, startNode});

        while (!pq.empty()) {
            double d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d > minDistance[u]) continue;

            for (const auto& edge : adjList[u]) {
                int v = edge.destination;
                double weight = edge.getEffectiveWeight();

                if (minDistance[u] + weight < minDistance[v]) {
                    minDistance[v] = minDistance[u] + weight;
                    parent[v] = u;
                    pq.push({minDistance[v], v});
                }
            }
        }

        if (minDistance[endNode] == INT_MAX) {
            cout << "No path found from " << nodeNames[startNode] << " to " << nodeNames[endNode] << endl;
        } else {
            cout << "\n--- Optimal Route Found ---\n";
            cout << "Total Effective Distance (with traffic): " << minDistance[endNode] << " units\n";
            
            vector<int> path;
            for (int v = endNode; v != startNode; v = parent[v]) {
                path.push_back(v);
            }
            path.push_back(startNode);
            reverse(path.begin(), path.end());

            cout << "Path: ";
            for (size_t i = 0; i < path.size(); ++i) {
                cout << nodeNames[path[i]] << (i == path.size() - 1 ? "" : " -> ");
            }
            cout << endl;
        }
    }

    void displayCityMap() {
        cout << "\n=== City Map (Locations & Roads) ===\n";
        for (auto const& [id, name] : nodeNames) {
            cout << "[" << id << "] " << name << " connected to: ";
            for (const auto& edge : adjList[id]) {
                cout << nodeNames[edge.destination] << " (Dist: " << edge.distance 
                     << ", Traffic: " << edge.trafficFactor << "x) ";
            }
            cout << endl;
        }
    }
};

// ==================== Main Application ====================
int main() {
    SmartCityGraph city;

    // Default City Setup
    city.addLocation(1, "Downtown");
    city.addLocation(2, "Hospital");
    city.addLocation(3, "Suburbs");
    city.addLocation(4, "Airport");
    city.addLocation(5, "Tech Park");

    city.addRoad(1, 2, 5.0);   // Downtown - Hospital
    city.addRoad(1, 3, 10.0);  // Downtown - Suburbs
    city.addRoad(2, 4, 15.0);  // Hospital - Airport
    city.addRoad(3, 4, 8.0);   // Suburbs - Airport
    city.addRoad(3, 5, 2.0);   // Suburbs - Tech Park
    city.addRoad(5, 4, 12.0);  // Tech Park - Airport

    int choice;
    do {
        cout << "\n=== Smart City Route Planner ===\n";
        cout << "1. View City Map\n";
        cout << "2. Find Shortest Path\n";
        cout << "3. Update Traffic Condition\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                city.displayCityMap();
                break;
            case 2: {
                int start, end;
                cout << "Enter Start Location ID: ";
                cin >> start;
                cout << "Enter End Location ID: ";
                cin >> end;
                city.findShortestPath(start, end);
                break;
            }
            case 3: {
                int u, v;
                double traffic;
                cout << "Enter Road Connection (Location ID 1 and 2): ";
                cin >> u >> v;
                cout << "Enter Traffic Factor (e.g., 2.0 for double time): ";
                cin >> traffic;
                city.updateTraffic(u, v, traffic);
                cout << "Traffic updated successfully.\n";
                break;
            }
            case 4:
                cout << "Exiting Planner. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}
