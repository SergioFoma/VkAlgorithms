#pragma once

#include <string>
#include <vector>

namespace algorithm {

inline size_t FindMaxPalindrom(const std::string& str) {
  size_t str_sz = str.size();

  if (str_sz == 0) {
    return {};
  }
  
  std::vector<bool> palindrom_map(str_sz * str_sz, false); // matrix like linear array

  for (size_t diag_ind = 0; diag_ind < str_sz; ++diag_ind) {
    palindrom_map[diag_ind * str_sz + diag_ind] = true;
  }

  for (size_t len = 1; len < str_sz; ++len) {
    for (size_t start_ind = 0; start_ind < str_sz - len; ++start_ind) {
      if (str[start_ind] == str[start_ind + len] && 
          (len == 1 ||
           palindrom_map[(start_ind + 1) * str_sz + (start_ind + len - 1)] == true)) {
        palindrom_map[start_ind * str_sz + (start_ind + len)] = true;
      } else {
        palindrom_map[start_ind * str_sz + (start_ind + len)] = false;
      }
    }
  }

  size_t max_len = 1;
  for (int row = 0; row < str_sz; ++row) {
    for (int column = str_sz - 1; column >= row; --column) {
      if (palindrom_map[row * str_sz + column]) {
        if (static_cast<size_t>(column - row + 1) > max_len) {
          max_len = column - row + 1;
        }
        break;
      }
    }
  }

  return max_len;
}
} // namespace algorithm
