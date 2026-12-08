#pragma once

#include <string_view>
#include <vector>

namespace algorithm {

inline bool IsBalanced(std::string_view str) {
  const size_t prefix_sz = str.size() + 1;
  std::vector<long long> prefix_sums(prefix_sz, 0);

  for (size_t ind = 1; ind < prefix_sz; ++ind) {
    const char c = str[ind - 1];
    if (c == '(') {
      prefix_sums[ind] = prefix_sums[ind - 1] + 1;
    } else if (c == ')') {
      prefix_sums[ind] = prefix_sums[ind - 1] - 1;
    } else {
      return false;
    }
  }

  for (size_t ind = 1; ind < prefix_sz; ++ind) {
    if (prefix_sums[ind] < 0) {
      return false;
    }
  }

  return prefix_sums[prefix_sz - 1] == 0;
}

} // namespace algorithm
