#pragma once

#include <cassert>
#include <unordered_map>

#include "graph_def.hpp"

namespace algorithm {

enum class Color {
  kRed,
  kBlue
};

template <typename T>
using BipartiteMap = std::unordered_map<const T*, Color>;

template <typename T>
bool DFS(const AdjacencyList<T>& adjacency_list,
         VisitedMap<T>& visited_map,
         BipartiteMap<T>& bipartite_map, const T* current,
         Color current_color) {
  assert(current);

  if (!visited_map.contains(current)) {
    visited_map.insert({current, kDefaultValue});
    bipartite_map[current] = current_color;
  } else {
    return (bipartite_map[current] == current_color);
  }

  bool result = true;
  const auto& childs = adjacency_list.at(current);
  for (const T* child: childs) {
    Color correct_color = (current_color == Color::kBlue ? Color::kRed : Color::kBlue);
    result &= DFS(adjacency_list, visited_map, bipartite_map, child, correct_color);
  }

  return result;
}


template <typename T>
bool IsBipartite(const AdjacencyList<T>& adjacency_list) {

  BipartiteMap<T> bipartite_map{};

  VisitedMap<T> visited_map{};

  bool result = true;

  for (const auto& [node, childs]: adjacency_list) {
    if (!visited_map.contains(node)) {
      result &= DFS(adjacency_list, visited_map, bipartite_map,
          node, Color::kBlue);
    }
  }

  return result;
}

} // namespace algorithm
