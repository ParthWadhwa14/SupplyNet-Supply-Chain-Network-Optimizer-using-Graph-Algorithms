#ifndef DSU_H
#define DSU_H

#include <unordered_map>
#include <string>

class DSU {
private:
    std::unordered_map<std::string, std::string> parent;
    std::unordered_map<std::string, int> rank;

public:
    void makeSet(const std::string& x);
    std::string find(const std::string& x);
    bool unite(const std::string& a, const std::string& b);
};

#endif
