#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include "SupplyGraph.h"
#include "DependencyPlanner.h"
#include <string>

class DataLoader {
public:
    bool loadNetwork(const std::string& filePath, SupplyGraph& graph);
    bool loadDependencies(const std::string& filePath, DependencyPlanner& planner);
};

#endif
