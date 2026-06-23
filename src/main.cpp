#include "SupplyGraph.h"
#include "DependencyPlanner.h"
#include "DataLoader.h"
#include <iostream>
#include <sstream>
#include <string>

void printHelp() {
    std::cout << "\nSupplyNet Commands:\n";
    std::cout << "  help                                      Show commands\n";
    std::cout << "  loadnetwork <file>                       Load routes from file\n";
    std::cout << "  loaddeps <file>                          Load delivery dependencies from file\n";
    std::cout << "  addlocation <name>                       Add a location\n";
    std::cout << "  addroute <from> <to> <cost> <capacity>   Add bidirectional route\n";
    std::cout << "  shortest <source> <destination>          Dijkstra shortest path\n";
    std::cout << "  reachable <source>                       BFS reachable locations\n";
    std::cout << "  mst                                      Kruskal MST / forest\n";
    std::cout << "  block <from> <to>                        Block a route\n";
    std::cout << "  unblock <from> <to>                      Unblock a route\n";
    std::cout << "  maxflow <source> <sink>                  Edmonds-Karp max flow\n";
    std::cout << "  dependency <before> <after>              Add delivery dependency\n";
    std::cout << "  deliveryplan                             Topological delivery order\n";
    std::cout << "  showdeps                                 Show dependencies\n";
    std::cout << "  cleardeps                                Clear dependencies\n";
    std::cout << "  display                                  Display network\n";
    std::cout << "  stats                                    Display network statistics\n";
    std::cout << "  exit                                     Exit program\n\n";
}

int main() {
    SupplyGraph graph;
    DependencyPlanner planner;
    DataLoader loader;

    std::cout << "SupplyNet: Supply Chain Network Optimizer using Graph Algorithms\n";
    std::cout << "Type 'help' to see available commands.\n";

    std::string line;
    while (true) {
        std::cout << "\n> ";
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string command;
        ss >> command;

        if (command == "help") {
            printHelp();
        } else if (command == "loadnetwork") {
            std::string file;
            ss >> file;
            if (file.empty()) std::cout << "Usage: loadnetwork <file>\n";
            else loader.loadNetwork(file, graph);
        } else if (command == "loaddeps") {
            std::string file;
            ss >> file;
            if (file.empty()) std::cout << "Usage: loaddeps <file>\n";
            else loader.loadDependencies(file, planner);
        } else if (command == "addlocation") {
            std::string name;
            ss >> name;
            if (name.empty()) std::cout << "Usage: addlocation <name>\n";
            else graph.addLocation(name);
        } else if (command == "addroute") {
            std::string from, to;
            int cost, capacity;
            if (ss >> from >> to >> cost >> capacity) graph.addRoute(from, to, cost, capacity);
            else std::cout << "Usage: addroute <from> <to> <cost> <capacity>\n";
        } else if (command == "shortest") {
            std::string source, destination;
            if (ss >> source >> destination) graph.shortestPath(source, destination);
            else std::cout << "Usage: shortest <source> <destination>\n";
        } else if (command == "reachable") {
            std::string source;
            if (ss >> source) graph.reachable(source);
            else std::cout << "Usage: reachable <source>\n";
        } else if (command == "mst") {
            graph.minimumSpanningTree();
        } else if (command == "block") {
            std::string from, to;
            if (ss >> from >> to) graph.blockRoute(from, to);
            else std::cout << "Usage: block <from> <to>\n";
        } else if (command == "unblock") {
            std::string from, to;
            if (ss >> from >> to) graph.unblockRoute(from, to);
            else std::cout << "Usage: unblock <from> <to>\n";
        } else if (command == "maxflow") {
            std::string source, sink;
            if (ss >> source >> sink) graph.maxFlow(source, sink);
            else std::cout << "Usage: maxflow <source> <sink>\n";
        } else if (command == "dependency") {
            std::string before, after;
            if (ss >> before >> after) planner.addDependency(before, after);
            else std::cout << "Usage: dependency <before> <after>\n";
        } else if (command == "deliveryplan") {
            planner.deliveryPlan();
        } else if (command == "showdeps") {
            planner.displayDependencies();
        } else if (command == "cleardeps") {
            planner.clear();
        } else if (command == "display") {
            graph.displayNetwork();
        } else if (command == "stats") {
            graph.stats();
        } else if (command == "exit") {
            std::cout << "Exiting SupplyNet.\n";
            break;
        } else {
            std::cout << "Unknown command. Type 'help' for available commands.\n";
        }
    }

    return 0;
}
