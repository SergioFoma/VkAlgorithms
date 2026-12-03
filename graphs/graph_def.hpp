#pragma once

#include <vector>
#include <unordered_map>

namespace algorithm {

/**
 The reason for using a pointer to memory as a key
 is that pointers to elements are unique.
*/
template <typename T>
using AdjacencyList = std::unordered_map<const T*, const std::vector<T*>>;

template <typename T>
using VisitedMap = std::unordered_map<const T*, bool>;

constexpr size_t kMaxLen = std::numeric_limits<size_t>::max();

template <typename T>
struct DaystraData {
  const T* node = nullptr;
  size_t len = kMaxLen;
};

template <typename T>
using ScalesMap = std::unordered_map<const T*, std::vector<DaystraData<T>>>;

constexpr bool kDefaultValue = true;
} // namespace algorithm
