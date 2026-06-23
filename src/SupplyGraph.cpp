#include "SupplyGraph.h"
#include "DSU.h"
#include <iostream>
#include <queue>
#include <algorithm>
#include <climits>
#include <iomanip>

bool SupplyGraph::hasLocation(const std::string& location) const {
    return adj.find(location) != adj.end();
}

void SupplyGraph::addLocation(const std::string& location) {
    if (!hasLocation(location)) {
        adj[location] = std::vector<Edge>();
        std::cout << "Added location: " << location << "\n";
    } else {
        std::cout << "Location already exists: " << location << "\n";
    }
}

void SupplyGraph::addRoute(const std::string& from, const std::string& to, int cost, int capacity) {
    if (cost < 0) {
        std::cout << "Route cost cannot be negative.\n";
        return;
    }
    if (capacity < 0) {
        std::cout << "Route capacity cannot be negative.\n";
        return;
    }

    addLocation(from);
    addLocation(to);

    adj[from].push_back(Edge(from, to, cost, capacity));
    adj[to].push_back(Edge(to, from, cost, capacity));
    undirectedEdges.push_back(Edge(from, to, cost, capacity));

    std::cout << "Added route: " << from << " <-> " << to
              << " | cost: " << cost << " | capacity: " << capacity << "\n";
}

void SupplyGraph::setBlockedStatus(const std::string& a, const std::string& b, bool status) {
    for (auto& edge : adj[a]) {
        if (edge.to == b) edge.blocked = status;
    }
    for (auto& edge : adj[b]) {
        if (edge.to == a) edge.blocked = status;
    }
    for (auto& edge : undirectedEdges) {
        if ((edge.from == a && edge.to == b) || (edge.from == b && edge.to == a)) {
            edge.blocked = status;
        }
    }
}

bool SupplyGraph::blockRoute(const std::string& from, const std::string& to) {
    if (!hasLocation(from) || !hasLocation(to)) {
        std::cout << "One or both locations do not exist.\n";
        return false;
    }
    bool exists = false;
    for (const auto& edge : adj.at(from)) {
        if (edge.to == to) {
            exists = true;
            break;
        }
    }
    if (!exists) {
        std::cout << "Route does not exist.\n";
        return false;
    }
    setBlockedStatus(from, to, true);
    std::cout << "Blocked route: " << from << " <-> " << to << "\n";
    return true;
}

bool SupplyGraph::unblockRoute(const std::string& from, const std::string& to) {
    if (!hasLocation(from) || !hasLocation(to)) {
        std::cout << "One or both locations do not exist.\n";
        return false;
    }
    bool exists = false;
    for (const auto& edge : adj.at(from)) {
        if (edge.to == to) {
            exists = true;
            break;
        }
    }
    if (!exists) {
        std::cout << "Route does not exist.\n";
        return false;
    }
    setBlockedStatus(from, to, false);
    std::cout << "Unblocked route: " << from << " <-> " << to << "\n";
    return true;
}

void SupplyGraph::shortestPath(const std::string& source, const std::string& destination) const {
    if (!hasLocation(source) || !hasLocation(destination)) {
        std::cout << "Source or destination location does not exist.\n";
        return;
    }

    std::unordered_map<std::string, int> dist;
    std::unordered_map<std::string, std::string> parent;

    for (const auto& pair : adj) {
        dist[pair.first] = INT_MAX;
    }

    using State = std::pair<int, std::string>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        auto [currentDist, node] = pq.top();
        pq.pop();

        if (currentDist != dist[node]) continue;

        for (const auto& edge : adj.at(node)) {
            if (edge.blocked) continue;
            if (dist[node] != INT_MAX && dist[node] + edge.cost < dist[edge.to]) {
                dist[edge.to] = dist[node] + edge.cost;
                parent[edge.to] = node;
                pq.push({dist[edge.to], edge.to});
            }
        }
    }

    if (dist[destination] == INT_MAX) {
        std::cout << "No available route from " << source << " to " << destination << ".\n";
        return;
    }

    std::vector<std::string> path;
    std::string current = destination;
    while (current != source) {
        path.push_back(current);
        current = parent[current];
    }
    path.push_back(source);
    std::reverse(path.begin(), path.end());

    std::cout << "Best route: ";
    for (size_t i = 0; i < path.size(); i++) {
        if (i) std::cout << " -> ";
        std::cout << path[i];
    }
    std::cout << "\nTotal cost: " << dist[destination] << "\n";
}

void SupplyGraph::reachable(const std::string& source) const {
    if (!hasLocation(source)) {
        std::cout << "Location does not exist.\n";
        return;
    }

    std::unordered_set<std::string> visited;
    std::queue<std::string> q;

    visited.insert(source);
    q.push(source);

    std::cout << "Reachable locations from " << source << ":\n";

    while (!q.empty()) {
        std::string node = q.front();
        q.pop();
        std::cout << "- " << node << "\n";

        for (const auto& edge : adj.at(node)) {
            if (!edge.blocked && visited.find(edge.to) == visited.end()) {
                visited.insert(edge.to);
                q.push(edge.to);
            }
        }
    }
}

void SupplyGraph::minimumSpanningTree() const {
    if (adj.empty()) {
        std::cout << "Network is empty.\n";
        return;
    }

    std::vector<Edge> edges;
    for (const auto& edge : undirectedEdges) {
        if (!edge.blocked) edges.push_back(edge);
    }

    std::sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.cost < b.cost;
    });

    DSU dsu;
    for (const auto& pair : adj) {
        dsu.makeSet(pair.first);
    }

    int totalCost = 0;
    std::vector<Edge> selected;

    for (const auto& edge : edges) {
        if (dsu.unite(edge.from, edge.to)) {
            selected.push_back(edge);
            totalCost += edge.cost;
        }
    }

    if (selected.size() + 1 != adj.size()) {
        std::cout << "The active network is disconnected, so a full MST is not possible.\n";
        std::cout << "Minimum spanning forest for reachable components:\n";
    } else {
        std::cout << "Minimum Spanning Tree using Kruskal's Algorithm:\n";
    }

    for (const auto& edge : selected) {
        std::cout << edge.from << " - " << edge.to << " | cost: " << edge.cost << "\n";
    }
    std::cout << "Total selected network cost: " << totalCost << "\n";
}

int SupplyGraph::maxFlow(const std::string& source, const std::string& sink) const {
    if (!hasLocation(source) || !hasLocation(sink)) {
        std::cout << "Source or sink location does not exist.\n";
        return 0;
    }

    std::unordered_map<std::string, std::unordered_map<std::string, int>> capacity;
    for (const auto& pair : adj) {
        for (const auto& edge : pair.second) {
            if (!edge.blocked && edge.capacity > 0) {
                capacity[edge.from][edge.to] += edge.capacity;
            }
        }
    }

    int flow = 0;

    while (true) {
        std::unordered_map<std::string, std::string> parent;
        std::queue<std::string> q;
        q.push(source);
        parent[source] = "";

        while (!q.empty() && parent.find(sink) == parent.end()) {
            std::string node = q.front();
            q.pop();

            for (const auto& nextPair : capacity[node]) {
                const std::string& next = nextPair.first;
                int residual = nextPair.second;
                if (residual > 0 && parent.find(next) == parent.end()) {
                    parent[next] = node;
                    q.push(next);
                    if (next == sink) break;
                }
            }
        }

        if (parent.find(sink) == parent.end()) break;

        int bottleneck = INT_MAX;
        std::string current = sink;
        while (current != source) {
            std::string prev = parent[current];
            bottleneck = std::min(bottleneck, capacity[prev][current]);
            current = prev;
        }

        current = sink;
        while (current != source) {
            std::string prev = parent[current];
            capacity[prev][current] -= bottleneck;
            capacity[current][prev] += bottleneck;
            current = prev;
        }

        flow += bottleneck;
    }

    std::cout << "Maximum goods transferable from " << source << " to " << sink
              << ": " << flow << " units\n";
    return flow;
}

void SupplyGraph::displayNetwork() const {
    if (adj.empty()) {
        std::cout << "Network is empty.\n";
        return;
    }

    std::cout << "Supply Network:\n";
    for (const auto& pair : adj) {
        std::cout << pair.first << ":\n";
        for (const auto& edge : pair.second) {
            std::cout << "  -> " << edge.to
                      << " | cost: " << edge.cost
                      << " | capacity: " << edge.capacity
                      << " | " << (edge.blocked ? "BLOCKED" : "active") << "\n";
        }
    }
}

void SupplyGraph::stats() const {
    int activeRoutes = 0;
    int blockedRoutes = 0;
    int totalCapacity = 0;

    for (const auto& edge : undirectedEdges) {
        if (edge.blocked) blockedRoutes++;
        else activeRoutes++;
        totalCapacity += edge.capacity;
    }

    std::cout << "Network Statistics:\n";
    std::cout << "Locations: " << adj.size() << "\n";
    std::cout << "Active routes: " << activeRoutes << "\n";
    std::cout << "Blocked routes: " << blockedRoutes << "\n";
    std::cout << "Total route capacity: " << totalCapacity << " units\n";
}

std::vector<std::string> SupplyGraph::getLocations() const {
    std::vector<std::string> locations;
    for (const auto& pair : adj) locations.push_back(pair.first);
    std::sort(locations.begin(), locations.end());
    return locations;
}
