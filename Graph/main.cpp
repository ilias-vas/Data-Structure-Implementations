#include "graph.hpp"
#include <gtest/gtest.h>

#include <string>
#include <vector>

static std::vector<std::vector<Graph::edgenode>> makeGraph6(Graph& g) {
    std::vector<std::vector<Graph::edgenode>> adj(6);

    g.addEdge(adj, 0, 1, 1);
    g.addEdge(adj, 0, 2, 1);
    g.addEdge(adj, 0, 5, 1);
    g.addEdge(adj, 1, 2, 1);
    g.addEdge(adj, 1, 3, 1);
    g.addEdge(adj, 2, 3, 1);
    g.addEdge(adj, 2, 4, 1);
    g.addEdge(adj, 3, 4, 1);
    g.addEdge(adj, 4, 5, 1);

    return adj;
}

TEST(GraphTraversal, BFS_From0_PrintsExpectedOrder) {
    Graph g;
    auto adj = makeGraph6(g);

    testing::internal::CaptureStdout();
    g.bfs(adj, 0);
    std::string out = testing::internal::GetCapturedStdout();

    EXPECT_EQ(out, "0 1 2 5 3 4 \n");
}

TEST(GraphTraversal, DFS_From0_PrintsExpectedOrder) {
    Graph g;
    auto adj = makeGraph6(g);

    testing::internal::CaptureStdout();
    g.dfs(adj, 0);
    std::string out = testing::internal::GetCapturedStdout();

    EXPECT_EQ(out, "0 1 2 3 4 5 \n");
}

TEST(GraphTraversal, BFS_Disconnected_OnlyVisitsReachable) {
    Graph g;
    std::vector<std::vector<Graph::edgenode>> adj(5);

    // Component A: 0-1-2
    g.addEdge(adj, 0, 1, 1);
    g.addEdge(adj, 1, 2, 1);

    // Component B: 3-4
    g.addEdge(adj, 3, 4, 1);

    testing::internal::CaptureStdout();
    g.bfs(adj, 0);
    std::string out = testing::internal::GetCapturedStdout();

    EXPECT_EQ(out, "0 1 2 \n");
}

TEST(GraphTraversal, DFS_Disconnected_OnlyVisitsReachable) {
    Graph g;
    std::vector<std::vector<Graph::edgenode>> adj(5);

    g.addEdge(adj, 0, 1, 1);
    g.addEdge(adj, 1, 2, 1);

    g.addEdge(adj, 3, 4, 1);

    testing::internal::CaptureStdout();
    g.dfs(adj, 3);
    std::string out = testing::internal::GetCapturedStdout();

    EXPECT_EQ(out, "3 4 \n");
}

TEST(GraphTraversal, BFS_SingleVertex_PrintsJustStart) {
    Graph g;
    std::vector<std::vector<Graph::edgenode>> adj(1);

    testing::internal::CaptureStdout();
    g.bfs(adj, 0);
    std::string out = testing::internal::GetCapturedStdout();

    EXPECT_EQ(out, "0 \n");
}

TEST(GraphTraversal, DFS_SingleVertex_PrintsJustStart) {
    Graph g;
    std::vector<std::vector<Graph::edgenode>> adj(1);

    testing::internal::CaptureStdout();
    g.dfs(adj, 0);
    std::string out = testing::internal::GetCapturedStdout();

    EXPECT_EQ(out, "0 \n");
}

TEST(GraphTraversal, DFS_CanBeCalledTwice_BecauseVisitedResets) {
    Graph g;
    auto adj = makeGraph6(g);

    testing::internal::CaptureStdout();
    g.dfs(adj, 0);
    g.dfs(adj, 0);
    std::string out = testing::internal::GetCapturedStdout();

    EXPECT_EQ(out, "0 1 2 3 4 5 \n0 1 2 3 4 5 \n");
}
