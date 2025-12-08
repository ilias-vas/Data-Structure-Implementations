#include "graph.hpp"
#include <cstddef>
#include <iostream>
#include <ostream>
#include <vector>


void Graph::addEdge(std::vector<std::vector<edgenode>>& adj, int u, int v, int wt) {
    if (adj.empty()) {

    }
    auto newNodeV = edgenode(v, wt);
    auto newNodeU = edgenode(u, wt);

    adj[u].push_back(newNodeV);
    adj[v].push_back(newNodeU);
}

void Graph::printGraph(std::vector<std::vector<edgenode>>& adj) {
    for (size_t i = 0; i < adj.size(); ++i) {
        std::cout << "Vertex: " << i;
        for (auto node : adj[i]) {
            std::cout << " --> " << node.id << ": weight from vertex " << i  << "("<< node.weight << ")";
        }
        std::cout << std::endl;
    }
}
