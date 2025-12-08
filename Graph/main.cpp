#include "graph.hpp"
#include <vector>

int main() {

    Graph g;
    std::vector<std::vector<Graph::edgenode>> adj(6);

    g.addEdge(adj, 0, 1, 10);
    g.addEdge(adj, 0, 2, 15);
    g.addEdge(adj, 0, 5, 20);
    g.addEdge(adj, 1, 2, 22);
    g.addEdge(adj, 1, 3, 86);
    g.addEdge(adj, 2, 3, 32);
    g.addEdge(adj, 2, 4, 49);
    g.addEdge(adj, 3, 4, 14);
    g.addEdge(adj, 4, 5, 8);

    g.printGraph(adj);
}
