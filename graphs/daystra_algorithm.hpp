#pragma once

#include <queue>
#include <limits>
#include <unordered_map>
#include <algorithm>
#include <cassert>

#include "graph_def.hpp"

namespace algorithm {

template <typename T>
using DaystraMap = std::unordered_map<const T*, size_t>;

template <typename T>
struct Comparator {
  bool operator()(const DaystraData<T>& first, const DaystraData<T>& second) const {
    return first.len > second.len;
  }
};

template <typename T>
DaystraMap<T> Daystra(const ScalesMap<T>& scales_map, const T* source) {
  assert(source);

  if (scales_map.empty()) {
    return {};
  }

  DaystraMap<T> daystra_map{};
  for (const auto& [node, daystra_data]: scales_map) {
    daystra_map.insert({node, kMaxLen});
  }
  daystra_map[source] = 0;

  std::priority_queue<DaystraData<T>, std::vector<DaystraData<T>>, Comparator<T>> queue{};
  queue.push({source, 0});

  while (!queue.empty()) {
    const DaystraData<T> current = std::move(queue.top());
    queue.pop();
    const auto& childs = scales_map.at(current.node);

    for (const auto& child: childs) {
      size_t new_len = child.len + current.len;
      size_t current_len = daystra_map[child.node];

      daystra_map[child.node] = std::min(current_len, new_len);

      if (new_len < current_len) {
        queue.push({child.node, new_len});
      }
    }
  }

  return daystra_map;
}
} // namespace algorithm
