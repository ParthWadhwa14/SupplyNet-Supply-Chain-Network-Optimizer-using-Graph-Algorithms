#ifndef DEPENDENCY_PLANNER_H
#define DEPENDENCY_PLANNER_H

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

class DependencyPlanner {
private:
    std::unordered_map<std::string, std::vector<std::string>> graph;
    std::unordered_set<std::string> tasks;

public:
    void addDependency(const std::string& before, const std::string& after);
    void deliveryPlan() const;
    void displayDependencies() const;
    void clear();
};

#endif
