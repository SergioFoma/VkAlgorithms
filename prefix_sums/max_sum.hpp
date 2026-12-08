#pragma once

#include <array>
#include <cstddef>
#include <numeric>
#include <limits>

namespace algorithm {

template <size_t Sz>
long long FindMaxSum(const std::array<int, Sz>& arr, size_t k) {

  if (k >= Sz) {
    return std::accumulate(arr.begin(), arr.end(), 0LL);
  }

  const size_t prefix_sz = Sz + 1;
  std::array<long long, prefix_sz> prefix_sums{};

  for (size_t ind = 1; ind < prefix_sz; ++ind) {
    prefix_sums[ind] = prefix_sums[ind - 1] + arr[ind - 1];
  }

  long long res = std::numeric_limits<int>::min() * k;
  for (size_t ind = k; ind < prefix_sz; ++ind) {
    res = std::max<long long>(res, prefix_sums[ind] - prefix_sums[ind - k]);
  }

  return res;
}
} // namespace algorithm
