#include <gtest/gtest.h>

#include <deque>
#include <string>
#include <vector>

#include "check_bipartite.hpp"
#include "check_on_tree.hpp"
#include "daystra_algorithm.hpp"
#include "find_cycle.hpp"

namespace {

class Graph {
 public:
  explicit Graph(int node_count) : nodes_(node_count), children_(node_count) {
    for (int i = 0; i < node_count; ++i) {
      nodes_[i] = i + 1;
    }
  }

  void AddEdge(int a, int b) {
    children_[a - 1].push_back(&nodes_[b - 1]);
    children_[b - 1].push_back(&nodes_[a - 1]);
  }

  algorithm::AdjacencyList<int> adjacency_list() const {
    algorithm::AdjacencyList<int> adj;
    for (std::size_t i = 0; i < nodes_.size(); ++i) {
      adj.emplace(&nodes_[i], children_[i]);
    }
    return adj;
  }

 private:
  std::vector<int> nodes_;
  std::vector<std::vector<int*>> children_;
};

class WeightedGraph {
 public:
  explicit WeightedGraph(int node_count)
      : nodes_(node_count), children_(node_count) {
    for (int i = 0; i < node_count; ++i) {
      nodes_[i] = i + 1;
    }
  }

  void AddEdge(int a, int b, size_t weight) {
    children_[a - 1].push_back({&nodes_[b - 1], weight});
  }

  void AddUndirectedEdge(int a, int b, size_t weight) {
    AddEdge(a, b, weight);
    AddEdge(b, a, weight);
  }

  const int* node(int i) const { return &nodes_[i - 1]; }

  algorithm::ScalesMap<int> scales_map() const {
    algorithm::ScalesMap<int> map;
    for (std::size_t i = 0; i < nodes_.size(); ++i) {
      map.emplace(&nodes_[i], children_[i]);
    }
    return map;
  }

 private:
  std::vector<int> nodes_;
  std::vector<std::vector<algorithm::DaystraData<int>>> children_;
};

TEST(FindCycleTest, EmptyGraph) {
  Graph g(0);
  EXPECT_FALSE(algorithm::FindCycle(g.adjacency_list()));
}

TEST(FindCycleTest, SingleNodeWithoutEdges) {
  Graph g(1);
  EXPECT_FALSE(algorithm::FindCycle(g.adjacency_list()));
}

TEST(FindCycleTest, SingleEdgeIsNotCycle) {
  Graph g(2);
  g.AddEdge(1, 2);
  EXPECT_FALSE(algorithm::FindCycle(g.adjacency_list()));
}

TEST(FindCycleTest, PathIsNotCycle) {
  Graph g(5);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(3, 4);
  g.AddEdge(4, 5);
  EXPECT_FALSE(algorithm::FindCycle(g.adjacency_list()));
}

TEST(FindCycleTest, TreeIsNotCycle) {
  Graph g(7);
  g.AddEdge(1, 2);
  g.AddEdge(1, 3);
  g.AddEdge(2, 4);
  g.AddEdge(2, 5);
  g.AddEdge(3, 6);
  g.AddEdge(3, 7);
  EXPECT_FALSE(algorithm::FindCycle(g.adjacency_list()));
}

TEST(FindCycleTest, TwoDisconnectedTreesWithoutCycle) {
  Graph g(6);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(4, 5);
  g.AddEdge(5, 6);
  EXPECT_FALSE(algorithm::FindCycle(g.adjacency_list()));
}

TEST(FindCycleTest, Triangle) {
  Graph g(3);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(3, 1);
  EXPECT_TRUE(algorithm::FindCycle(g.adjacency_list()));
}

TEST(FindCycleTest, Square) {
  Graph g(4);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(3, 4);
  g.AddEdge(4, 1);
  EXPECT_TRUE(algorithm::FindCycle(g.adjacency_list()));
}

TEST(FindCycleTest, CycleWithTail) {
  Graph g(5);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(3, 4);
  g.AddEdge(4, 5);
  g.AddEdge(5, 3);
  EXPECT_TRUE(algorithm::FindCycle(g.adjacency_list()));
}

TEST(FindCycleTest, CompleteGraphK4) {
  Graph g(4);
  g.AddEdge(1, 2);
  g.AddEdge(1, 3);
  g.AddEdge(1, 4);
  g.AddEdge(2, 3);
  g.AddEdge(2, 4);
  g.AddEdge(3, 4);
  EXPECT_TRUE(algorithm::FindCycle(g.adjacency_list()));
}

TEST(FindCycleTest, CycleInSecondComponent) {
  Graph g(7);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(4, 5);
  g.AddEdge(5, 6);
  g.AddEdge(6, 7);
  g.AddEdge(7, 4);
  EXPECT_TRUE(algorithm::FindCycle(g.adjacency_list()));
}

TEST(FindCycleTest, LongCycle) {
  const int n = 50;
  Graph g(n);
  for (int i = 1; i < n; ++i) {
    g.AddEdge(i, i + 1);
  }
  g.AddEdge(n, 1);
  EXPECT_TRUE(algorithm::FindCycle(g.adjacency_list()));
}

TEST(FindCycleTest, WorksWithStringNodes) {
  std::deque<std::string> nodes{"a", "b", "c"};
  algorithm::AdjacencyList<std::string> adj;
  adj.emplace(&nodes[0], std::vector<std::string*>{&nodes[1], &nodes[2]});
  adj.emplace(&nodes[1], std::vector<std::string*>{&nodes[0], &nodes[2]});
  adj.emplace(&nodes[2], std::vector<std::string*>{&nodes[0], &nodes[1]});
  EXPECT_TRUE(algorithm::FindCycle(adj));
}

TEST(FindCycleTest, SelfLoopIsNotCycle) {
  Graph g(1);
  g.AddEdge(1, 1);
  EXPECT_TRUE(algorithm::FindCycle(g.adjacency_list()));
}

TEST(IsTreeTest, EmptyGraph) {
  Graph g(0);
  EXPECT_TRUE(algorithm::IsTree(g.adjacency_list()));
}

TEST(IsTreeTest, SingleNode) {
  Graph g(1);
  EXPECT_TRUE(algorithm::IsTree(g.adjacency_list()));
}

TEST(IsTreeTest, SingleEdge) {
  Graph g(2);
  g.AddEdge(1, 2);
  EXPECT_TRUE(algorithm::IsTree(g.adjacency_list()));
}

TEST(IsTreeTest, Path) {
  Graph g(4);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(3, 4);
  EXPECT_TRUE(algorithm::IsTree(g.adjacency_list()));
}

TEST(IsTreeTest, BinaryTree) {
  Graph g(7);
  g.AddEdge(1, 2);
  g.AddEdge(1, 3);
  g.AddEdge(2, 4);
  g.AddEdge(2, 5);
  g.AddEdge(3, 6);
  g.AddEdge(3, 7);
  EXPECT_TRUE(algorithm::IsTree(g.adjacency_list()));
}

TEST(IsTreeTest, LongPath) {
  const int n = 50;
  Graph g(n);
  for (int i = 1; i < n; ++i) {
    g.AddEdge(i, i + 1);
  }
  EXPECT_TRUE(algorithm::IsTree(g.adjacency_list()));
}

TEST(IsTreeTest, TriangleIsNotTree) {
  Graph g(3);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(3, 1);
  EXPECT_FALSE(algorithm::IsTree(g.adjacency_list()));
}

TEST(IsTreeTest, SquareIsNotTree) {
  Graph g(4);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(3, 4);
  g.AddEdge(4, 1);
  EXPECT_FALSE(algorithm::IsTree(g.adjacency_list()));
}

TEST(IsTreeTest, CycleWithTailIsNotTree) {
  Graph g(5);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(3, 4);
  g.AddEdge(4, 5);
  g.AddEdge(5, 3);
  EXPECT_FALSE(algorithm::IsTree(g.adjacency_list()));
}

TEST(IsTreeTest, TwoDisconnectedTreesIsNotTree) {
  Graph g(6);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(4, 5);
  g.AddEdge(5, 6);
  EXPECT_FALSE(algorithm::IsTree(g.adjacency_list()));
}

TEST(IsTreeTest, DisconnectedWithCycleIsNotTree) {
  Graph g(7);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(4, 5);
  g.AddEdge(5, 6);
  g.AddEdge(6, 7);
  g.AddEdge(7, 4);
  EXPECT_FALSE(algorithm::IsTree(g.adjacency_list()));
}

TEST(IsTreeTest, WorksWithStringNodes) {
  std::deque<std::string> nodes{"a", "b", "c"};
  algorithm::AdjacencyList<std::string> adj;
  adj.emplace(&nodes[0], std::vector<std::string*>{&nodes[1]});
  adj.emplace(&nodes[1], std::vector<std::string*>{&nodes[0], &nodes[2]});
  adj.emplace(&nodes[2], std::vector<std::string*>{&nodes[1]});
  EXPECT_TRUE(algorithm::IsTree(adj));
}

TEST(DijkstraTest, EmptyGraph) {
  WeightedGraph g(0);
  int dummy = 0;
  auto dist = algorithm::Daystra(g.scales_map(), &dummy);
  EXPECT_TRUE(dist.empty());
}

TEST(DijkstraTest, SingleNode) {
  WeightedGraph g(1);
  auto dist = algorithm::Daystra(g.scales_map(), g.node(1));
  EXPECT_EQ(dist.at(g.node(1)), 0u);
}

TEST(DijkstraTest, TwoNodesUndirected) {
  WeightedGraph g(2);
  g.AddUndirectedEdge(1, 2, 5);
  auto dist = algorithm::Daystra(g.scales_map(), g.node(1));
  EXPECT_EQ(dist.at(g.node(1)), 0u);
  EXPECT_EQ(dist.at(g.node(2)), 5u);
}

TEST(DijkstraTest, Path) {
  WeightedGraph g(4);
  g.AddUndirectedEdge(1, 2, 2);
  g.AddUndirectedEdge(2, 3, 3);
  g.AddUndirectedEdge(3, 4, 4);
  auto dist = algorithm::Daystra(g.scales_map(), g.node(1));
  EXPECT_EQ(dist.at(g.node(1)), 0u);
  EXPECT_EQ(dist.at(g.node(2)), 2u);
  EXPECT_EQ(dist.at(g.node(3)), 5u);
  EXPECT_EQ(dist.at(g.node(4)), 9u);
}

TEST(DijkstraTest, ChoosesShorterAlternativePath) {
  WeightedGraph g(3);
  g.AddUndirectedEdge(1, 2, 1);
  g.AddUndirectedEdge(1, 3, 4);
  g.AddUndirectedEdge(2, 3, 2);
  auto dist = algorithm::Daystra(g.scales_map(), g.node(1));
  EXPECT_EQ(dist.at(g.node(1)), 0u);
  EXPECT_EQ(dist.at(g.node(2)), 1u);
  EXPECT_EQ(dist.at(g.node(3)), 3u);
}

TEST(DijkstraTest, UnreachableNode) {
  WeightedGraph g(3);
  g.AddUndirectedEdge(1, 2, 7);
  auto dist = algorithm::Daystra(g.scales_map(), g.node(1));
  EXPECT_EQ(dist.at(g.node(1)), 0u);
  EXPECT_EQ(dist.at(g.node(2)), 7u);
  EXPECT_EQ(dist.at(g.node(3)), algorithm::kMaxLen);
}

TEST(DijkstraTest, DirectedReachability) {
  WeightedGraph g(2);
  g.AddEdge(1, 2, 5);
  auto dist = algorithm::Daystra(g.scales_map(), g.node(2));
  EXPECT_EQ(dist.at(g.node(2)), 0u);
  EXPECT_EQ(dist.at(g.node(1)), algorithm::kMaxLen);
}

TEST(DijkstraTest, ZeroWeightEdges) {
  WeightedGraph g(3);
  g.AddUndirectedEdge(1, 2, 0);
  g.AddUndirectedEdge(2, 3, 0);
  auto dist = algorithm::Daystra(g.scales_map(), g.node(1));
  EXPECT_EQ(dist.at(g.node(1)), 0u);
  EXPECT_EQ(dist.at(g.node(2)), 0u);
  EXPECT_EQ(dist.at(g.node(3)), 0u);
}

TEST(DijkstraTest, SourceNotFirstNode) {
  WeightedGraph g(3);
  g.AddUndirectedEdge(1, 2, 2);
  g.AddUndirectedEdge(2, 3, 3);
  auto dist = algorithm::Daystra(g.scales_map(), g.node(3));
  EXPECT_EQ(dist.at(g.node(3)), 0u);
  EXPECT_EQ(dist.at(g.node(2)), 3u);
  EXPECT_EQ(dist.at(g.node(1)), 5u);
}

TEST(DijkstraTest, LargerGraph) {
  WeightedGraph g(6);
  g.AddUndirectedEdge(1, 2, 7);
  g.AddUndirectedEdge(1, 3, 9);
  g.AddUndirectedEdge(1, 6, 14);
  g.AddUndirectedEdge(2, 3, 10);
  g.AddUndirectedEdge(2, 4, 15);
  g.AddUndirectedEdge(3, 4, 11);
  g.AddUndirectedEdge(3, 6, 2);
  g.AddUndirectedEdge(4, 5, 6);
  g.AddUndirectedEdge(5, 6, 9);
  auto dist = algorithm::Daystra(g.scales_map(), g.node(1));
  EXPECT_EQ(dist.at(g.node(1)), 0u);
  EXPECT_EQ(dist.at(g.node(2)), 7u);
  EXPECT_EQ(dist.at(g.node(3)), 9u);
  EXPECT_EQ(dist.at(g.node(4)), 20u);
  EXPECT_EQ(dist.at(g.node(5)), 20u);
  EXPECT_EQ(dist.at(g.node(6)), 11u);
}

TEST(DijkstraTest, WorksWithStringNodes) {
  std::deque<std::string> nodes{"a", "b", "c"};
  algorithm::ScalesMap<std::string> map;
  map.emplace(&nodes[0], std::vector<algorithm::DaystraData<std::string>>{
                             {&nodes[1], 2}, {&nodes[2], 5}});
  map.emplace(&nodes[1], std::vector<algorithm::DaystraData<std::string>>{
                             {&nodes[0], 2}, {&nodes[2], 1}});
  map.emplace(&nodes[2], std::vector<algorithm::DaystraData<std::string>>{
                             {&nodes[0], 5}, {&nodes[1], 1}});
  auto dist = algorithm::Daystra(map, &nodes[0]);
  EXPECT_EQ(dist.at(&nodes[0]), 0u);
  EXPECT_EQ(dist.at(&nodes[1]), 2u);
  EXPECT_EQ(dist.at(&nodes[2]), 3u);
}

TEST(BipartiteTest, EmptyGraph) {
  Graph g(0);
  EXPECT_TRUE(algorithm::IsBipartite(g.adjacency_list()));
}

TEST(BipartiteTest, SingleNode) {
  Graph g(1);
  EXPECT_TRUE(algorithm::IsBipartite(g.adjacency_list()));
}

TEST(BipartiteTest, SingleEdge) {
  Graph g(2);
  g.AddEdge(1, 2);
  EXPECT_TRUE(algorithm::IsBipartite(g.adjacency_list()));
}

TEST(BipartiteTest, Path) {
  Graph g(4);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(3, 4);
  EXPECT_TRUE(algorithm::IsBipartite(g.adjacency_list()));
}

TEST(BipartiteTest, Tree) {
  Graph g(7);
  g.AddEdge(1, 2);
  g.AddEdge(1, 3);
  g.AddEdge(2, 4);
  g.AddEdge(2, 5);
  g.AddEdge(3, 6);
  g.AddEdge(3, 7);
  EXPECT_TRUE(algorithm::IsBipartite(g.adjacency_list()));
}

TEST(BipartiteTest, EvenCycle) {
  Graph g(4);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(3, 4);
  g.AddEdge(4, 1);
  EXPECT_TRUE(algorithm::IsBipartite(g.adjacency_list()));
}

TEST(BipartiteTest, OddCycleTriangle) {
  Graph g(3);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(3, 1);
  EXPECT_FALSE(algorithm::IsBipartite(g.adjacency_list()));
}

TEST(BipartiteTest, OddCycleFive) {
  Graph g(5);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(3, 4);
  g.AddEdge(4, 5);
  g.AddEdge(5, 1);
  EXPECT_FALSE(algorithm::IsBipartite(g.adjacency_list()));
}

TEST(BipartiteTest, CompleteGraphK4) {
  Graph g(4);
  g.AddEdge(1, 2);
  g.AddEdge(1, 3);
  g.AddEdge(1, 4);
  g.AddEdge(2, 3);
  g.AddEdge(2, 4);
  g.AddEdge(3, 4);
  EXPECT_FALSE(algorithm::IsBipartite(g.adjacency_list()));
}

TEST(BipartiteTest, CompleteBipartiteK33) {
  Graph g(6);
  g.AddEdge(1, 4);
  g.AddEdge(1, 5);
  g.AddEdge(1, 6);
  g.AddEdge(2, 4);
  g.AddEdge(2, 5);
  g.AddEdge(2, 6);
  g.AddEdge(3, 4);
  g.AddEdge(3, 5);
  g.AddEdge(3, 6);
  EXPECT_TRUE(algorithm::IsBipartite(g.adjacency_list()));
}

TEST(BipartiteTest, DisconnectedBipartite) {
  Graph g(6);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(4, 5);
  g.AddEdge(5, 6);
  EXPECT_TRUE(algorithm::IsBipartite(g.adjacency_list()));
}

TEST(BipartiteTest, DisconnectedWithOddCycle) {
  Graph g(6);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(4, 5);
  g.AddEdge(5, 6);
  g.AddEdge(6, 4);
  EXPECT_FALSE(algorithm::IsBipartite(g.adjacency_list()));
}

TEST(BipartiteTest, SelfLoop) {
  Graph g(1);
  g.AddEdge(1, 1);
  EXPECT_FALSE(algorithm::IsBipartite(g.adjacency_list()));
}

TEST(BipartiteTest, WorksWithStringNodes) {
  std::deque<std::string> nodes{"a", "b", "c"};
  algorithm::AdjacencyList<std::string> adj;
  adj.emplace(&nodes[0], std::vector<std::string*>{&nodes[1]});
  adj.emplace(&nodes[1], std::vector<std::string*>{&nodes[0], &nodes[2]});
  adj.emplace(&nodes[2], std::vector<std::string*>{&nodes[1]});
  EXPECT_TRUE(algorithm::IsBipartite(adj));
}

}
