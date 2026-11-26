#pragma once

#include <array>
#include <algorithm>

namespace algorithm {

template <size_t Sz>
size_t FindMaxSequence(const std::array<int, Sz>& nums) {
  size_t first_el = 1; // first elem -  it's sequence, that has size = 1
  size_t max_len = first_el;

  std::array<size_t, Sz> sequence_sizes {first_el};

  for (size_t ind = 1; ind < Sz; ++ind) {
    if (nums[ind] > nums[ind - 1]) {
      sequence_sizes[ind] = sequence_sizes[ind - 1] + 1;
      max_len = std::max(max_len, sequence_sizes[ind]);
    } else {
      sequence_sizes[ind] = 1;
    }
  }

  return max_len;
}
} // namespace algorithm
