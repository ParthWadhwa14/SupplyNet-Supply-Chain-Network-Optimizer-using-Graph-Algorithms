#include "DataLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool DataLoader::loadNetwork(const std::string& filePath, SupplyGraph& graph) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cout << "Could not open network file: " << filePath << "\n";
        return false;
    }

    std::string line;
    int count = 0;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::stringstream ss(line);
        std::string from, to;
        int cost, capacity;
        if (ss >> from >> to >> cost >> capacity) {
            graph.addRoute(from, to, cost, capacity);
            count++;
        }
    }

    std::cout << "Loaded " << count << " routes from " << filePath << "\n";
    return true;
}

bool DataLoader::loadDependencies(const std::string& filePath, DependencyPlanner& planner) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cout << "Could not open dependencies file: " << filePath << "\n";
        return false;
    }

    std::string line;
    int count = 0;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::stringstream ss(line);
        std::string before, after;
        if (ss >> before >> after) {
            planner.addDependency(before, after);
            count++;
        }
    }

    std::cout << "Loaded " << count << " dependencies from " << filePath << "\n";
    return true;
}
