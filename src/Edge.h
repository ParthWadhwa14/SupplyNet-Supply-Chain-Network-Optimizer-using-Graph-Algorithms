#ifndef EDGE_H
#define EDGE_H

#include <string>

struct Edge {
    std::string from;
    std::string to;
    int cost;
    int capacity;
    bool blocked;

    Edge() : cost(0), capacity(0), blocked(false) {}

    Edge(const std::string& u, const std::string& v, int c, int cap = 0, bool isBlocked = false)
        : from(u), to(v), cost(c), capacity(cap), blocked(isBlocked) {}
};

#endif
