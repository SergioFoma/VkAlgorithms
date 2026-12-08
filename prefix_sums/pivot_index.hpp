#pragma once

#include <array>
#include <cstddef>

namespace algorithm {

template <size_t Sz>
size_t FindPivotIndex(const std::array<int, Sz>& arr) {
  if (Sz == 0) {
    return 0;
  }

  size_t left = 0;
  size_t right = Sz - 1;

  while (left < right) {
    const size_t mid = left + (right - left) / 2;
    if (arr[mid] > arr[right]) {
      left = mid + 1;
    } else {
      right = mid;
    }
  }

  return left;
}
} // namespace algorithm
