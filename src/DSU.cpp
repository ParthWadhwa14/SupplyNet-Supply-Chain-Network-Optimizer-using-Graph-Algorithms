#include "DSU.h"

void DSU::makeSet(const std::string& x) {
    if (parent.find(x) == parent.end()) {
        parent[x] = x;
        rank[x] = 0;
    }
}

std::string DSU::find(const std::string& x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]);
    }
    return parent[x];
}

bool DSU::unite(const std::string& a, const std::string& b) {
    makeSet(a);
    makeSet(b);

    std::string rootA = find(a);
    std::string rootB = find(b);

    if (rootA == rootB) return false;

    if (rank[rootA] < rank[rootB]) {
        parent[rootA] = rootB;
    } else if (rank[rootA] > rank[rootB]) {
        parent[rootB] = rootA;
    } else {
        parent[rootB] = rootA;
        rank[rootA]++;
    }
    return true;
}
