#ifndef SUPPLY_GRAPH_H
#define SUPPLY_GRAPH_H

#include "Edge.h"
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

class SupplyGraph {
private:
    std::unordered_map<std::string, std::vector<Edge>> adj;
    std::vector<Edge> undirectedEdges;

    bool hasLocation(const std::string& location) const;
    void setBlockedStatus(const std::string& a, const std::string& b, bool status);

public:
    void addLocation(const std::string& location);
    void addRoute(const std::string& from, const std::string& to, int cost, int capacity = 0);
    bool blockRoute(const std::string& from, const std::string& to);
    bool unblockRoute(const std::string& from, const std::string& to);

    void shortestPath(const std::string& source, const std::string& destination) const;
    void reachable(const std::string& source) const;
    void minimumSpanningTree() const;
    int maxFlow(const std::string& source, const std::string& sink) const;

    void displayNetwork() const;
    void stats() const;
    std::vector<std::string> getLocations() const;
};

#endif
