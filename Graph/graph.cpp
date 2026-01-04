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

void Graph::bfs(std::vector<std::vector<edgenode>>& adj, int start) {
    std::vector<bool> visited(adj.size(), false);
    std::queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        std::cout << u << " ";

        for (const auto& edge : adj[u]) {
            int v = edge.id;
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    std::cout << std::endl;
}

void Graph::dfs(std::vector<std::vector<edgenode>>& adj, int start) {
    static std::vector<bool> visited;
    visited.assign(adj.size(), false);

    std::function<void(int)> dfs_rec = [&](int u) {
        visited[u] = true;
        std::cout << u << " ";
        for (const auto& edge : adj[u]) {
            int v = edge.id;
            if (!visited[v]) {
                dfs_rec(v);
            }
        }
    };

    dfs_rec(start);
    std::cout << std::endl;
}
