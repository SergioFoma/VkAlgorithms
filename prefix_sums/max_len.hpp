#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <unordered_map>

namespace algorithm {

template <size_t Sz>
size_t FindMaxLen(const std::array<int, Sz>& arr) {
  const size_t prefix_sz = Sz + 1;
  std::array<long long, prefix_sz> prefix_sums{};

  for (size_t ind = 1; ind < prefix_sz; ++ind) {
    prefix_sums[ind] = prefix_sums[ind - 1] + ((arr[ind - 1] == 1) ? 1 : -1);
  }

  std::unordered_map<long long, size_t> first_occurrence;
  first_occurrence.reserve(prefix_sz);

  size_t res = 0;
  for (size_t ind = 0; ind < prefix_sz; ++ind) {
    auto it = first_occurrence.find(prefix_sums[ind]);
    if (it != first_occurrence.end()) {
      res = std::max(res, ind - it->second);
    } else {
      first_occurrence.emplace(prefix_sums[ind], ind);
    }
  }

  return res;
}

} // namespace algorithm
