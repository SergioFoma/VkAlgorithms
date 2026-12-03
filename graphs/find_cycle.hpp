#pragma once

#include <algorithm>
#include <cassert>

#include "graph_def.hpp"

namespace algorithm {

template <typename T>
bool DFS(const AdjacencyList<T>& adjacency_list, VisitedMap<T>& visited_nodes,
         const T* current_node, const T* parent = nullptr) {
  assert(current_node);

  if (!visited_nodes.contains(current_node)) {
    visited_nodes.insert({current_node, kDefaultValue});
  }

  const std::vector<T*> childs = adjacency_list.at(current_node);

  for (const T* child: childs) {
    if (child == parent) {
      continue;
    }
    if (visited_nodes.contains(child) ||
        DFS(adjacency_list, visited_nodes, child, current_node)) {
          return true;
    }
  }

  return false;
}

/**
  it is assumed that the graph is not oriented
*/
template <typename T>
bool FindCycle(const AdjacencyList<T>& adjacency_list) {
  if (adjacency_list.empty()) {
    return false;
  }

  VisitedMap<T> visited_nodes{};

  for (const auto& [node, childs]: adjacency_list) {
    if (!visited_nodes.contains(node) &&
        DFS(adjacency_list, visited_nodes, node)) {
          return true;
    }
  }

  return false;
}
} // namespace algorithm
