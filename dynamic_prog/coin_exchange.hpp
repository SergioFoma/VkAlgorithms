#pragma once

#include <array>
#include <vector>
#include <climits>
#include <sys/types.h>

namespace algorithm {

template <size_t Sz>
void UpdateCoinsNumber(std::vector<unsigned int>& coins_number,
                       const std::array<unsigned int, Sz>& coins,
                       unsigned int amount) {
    
  unsigned int current_amount = 0;
  for (size_t ind = 0; ind < Sz; ++ind) {
    current_amount = amount + coins[ind];
    
    if (current_amount >= coins_number.size()) {
      continue;
    }

    if (coins_number[amount] + 1 < coins_number[current_amount]) {
      coins_number[current_amount] = coins_number[amount] + 1;
      UpdateCoinsNumber(coins_number, coins, current_amount);
    }
  }
}

template <size_t Sz>
ssize_t FindMinCoinsNumber(const std::array<unsigned int, Sz>& coins, unsigned int amount) {
  
  std::vector<unsigned int> coins_number(amount + 1, UINT_MAX);
  coins_number[0] = 0;
  unsigned int current_amount = 0;

  UpdateCoinsNumber(coins_number, coins, current_amount);

  return (coins_number[amount] == UINT_MAX ?
            static_cast<ssize_t>(-1) :
            static_cast<ssize_t>(coins_number[amount]));
}

} // namespace algorithm
