#pragma once

#include <cassert>
#include <unordered_map>

#include "graph_def.hpp"
#include "find_cycle.hpp"

namespace algorithm {

template <typename T>
void FindConnectComp(const AdjacencyList<T>& adjacency_list,
                           VisitedMap<T>& visited_nodes,
                           const T* current_node) {
  assert(current_node);

  const std::vector<T*> childs = adjacency_list.at(current_node);

  for (const T* child: childs) {
    if (!visited_nodes.contains(child)) {
      visited_nodes.insert({child, kDefaultValue});
      FindConnectComp(adjacency_list, visited_nodes, child);
    }
  }
}

template <typename T>
bool IsTree(const AdjacencyList<T>& adjacency_list) {
  if (adjacency_list.empty()) {
    return true;
  }

  const T* start_node = adjacency_list.begin()->first;

  VisitedMap<T> visited_nodes{{start_node, kDefaultValue}};

  FindConnectComp(adjacency_list, visited_nodes, start_node);

  if (visited_nodes.size() != adjacency_list.size()) { //tree has one connectivity component
    return false;
  }

  return !FindCycle(adjacency_list);
}
} // namespace algorithm


