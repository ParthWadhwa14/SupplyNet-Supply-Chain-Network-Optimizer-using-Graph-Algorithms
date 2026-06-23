#include "DependencyPlanner.h"
#include <iostream>
#include <queue>
#include <algorithm>

void DependencyPlanner::addDependency(const std::string& before, const std::string& after) {
    graph[before].push_back(after);
    tasks.insert(before);
    tasks.insert(after);
    if (graph.find(after) == graph.end()) graph[after] = {};
    std::cout << "Added dependency: " << before << " must be delivered before " << after << "\n";
}

void DependencyPlanner::deliveryPlan() const {
    if (tasks.empty()) {
        std::cout << "No delivery dependencies added.\n";
        return;
    }

    std::unordered_map<std::string, int> indegree;
    for (const auto& task : tasks) indegree[task] = 0;

    for (const auto& pair : graph) {
        for (const auto& next : pair.second) {
            indegree[next]++;
        }
    }

    std::priority_queue<std::string, std::vector<std::string>, std::greater<std::string>> pq;
    for (const auto& pair : indegree) {
        if (pair.second == 0) pq.push(pair.first);
    }

    std::vector<std::string> order;
    auto tempIndegree = indegree;

    while (!pq.empty()) {
        std::string current = pq.top();
        pq.pop();
        order.push_back(current);

        auto it = graph.find(current);
        if (it != graph.end()) {
            for (const auto& next : it->second) {
                tempIndegree[next]--;
                if (tempIndegree[next] == 0) pq.push(next);
            }
        }
    }

    if (order.size() != tasks.size()) {
        std::cout << "Cycle detected. No valid delivery order exists.\n";
        return;
    }

    std::cout << "Valid delivery order using Topological Sort:\n";
    for (size_t i = 0; i < order.size(); i++) {
        if (i) std::cout << " -> ";
        std::cout << order[i];
    }
    std::cout << "\n";
}

void DependencyPlanner::displayDependencies() const {
    if (tasks.empty()) {
        std::cout << "No dependencies added.\n";
        return;
    }

    std::cout << "Delivery Dependencies:\n";
    for (const auto& pair : graph) {
        for (const auto& next : pair.second) {
            std::cout << pair.first << " -> " << next << "\n";
        }
    }
}

void DependencyPlanner::clear() {
    graph.clear();
    tasks.clear();
    std::cout << "Cleared all delivery dependencies.\n";
}
