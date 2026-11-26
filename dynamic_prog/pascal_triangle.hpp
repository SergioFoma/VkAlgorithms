#pragma once

#include <vector>

namespace algorithm {

inline std::vector<std::vector<int>> CreatePascalTriangle(size_t n) {

  if (n == 0) {
    return {};
  }

  std::vector<std::vector<int>> pascal_triangle(n);
  
  int unit = 1;
  size_t first_level_sz = 1;
  std::vector<int> first_level (first_level_sz, unit);
  pascal_triangle[0] = std::move(first_level);
  
  for (size_t level_ind = 1; level_ind < n; ++level_ind) {
    const std::vector<int>& last_level = pascal_triangle[level_ind - 1];
    size_t last_level_sz = last_level.size();
    std::vector<int> current_level(last_level_sz + 1);

    current_level[0] = unit;
    for (size_t el_ind = 1; el_ind < last_level_sz; ++el_ind) {
      current_level[el_ind] = last_level[el_ind] + last_level[el_ind - 1];
    }
    current_level[last_level_sz] = unit;

    pascal_triangle[level_ind] = std::move(current_level);
  }
  
  return pascal_triangle;
}

} // namespace algorithm
