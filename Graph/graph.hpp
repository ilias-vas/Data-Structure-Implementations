#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
class Graph {
    public:
        struct edgenode {
            int id;
            int weight;
            edgenode(int id, int wt) : id(id), weight(wt) {}
        };

        void addEdge(std::vector<std::vector<edgenode>>& adj, int u, int v, int wt);
        void printGraph(std::vector<std::vector<edgenode>>& adj);
        void bfs(std::vector<std::vector<edgenode>>& adj, int start);
        void dfs(std::vector<std::vector<edgenode>>& adj, int start);
};
#endif
