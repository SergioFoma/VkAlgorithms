#include <algorithm>
#include <array>
#include <cstddef>
#include <numeric>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "bracket_balance.hpp"
#include "max_len.hpp"
#include "max_sum.hpp"
#include "pivot_index.hpp"

namespace {

// Reference brute-force implementation: computes the sum of every window
// of length k directly. Used only to cross-check results in tests.
template <size_t Sz>
long long BruteForceMaxSum(const std::array<int, Sz>& arr, size_t k) {
  if (k == 0 || k >= Sz) {
    return std::accumulate(arr.begin(), arr.end(), 0LL);
  }
  long long best = std::numeric_limits<long long>::min();
  for (size_t start = 0; start + k <= Sz; ++start) {
    long long sum = 0;
    for (size_t i = start; i < start + k; ++i) {
      sum += arr[i];
    }
    best = std::max(best, sum);
  }
  return best;
}

// Reference brute-force implementation: counts 0s and 1s in every contiguous
// subarray directly. Used only to cross-check results in tests.
template <size_t Sz>
size_t BruteForceMaxLen(const std::array<int, Sz>& arr) {
  size_t best = 0;
  for (size_t start = 0; start < Sz; ++start) {
    size_t zeros = 0;
    size_t ones = 0;
    for (size_t end = start; end < Sz; ++end) {
      (arr[end] == 0 ? zeros : ones)++;
      if (zeros == ones) {
        best = std::max(best, end - start + 1);
      }
    }
  }
  return best;
}

// Reference implementation: index of the minimum element found by a linear
// scan. Used only to cross-check results in tests.
template <size_t Sz>
size_t BruteForcePivotIndex(const std::array<int, Sz>& arr) {
  if (Sz == 0) {
    return 0;
  }
  return static_cast<size_t>(std::min_element(arr.begin(), arr.end()) - arr.begin());
}

// Reference implementation: repeatedly removes adjacent "()" pairs; the
// sequence is valid iff nothing remains. Used only to cross-check in tests.
inline bool BruteForceIsBalanced(std::string str) {
  size_t pos = 0;
  while ((pos = str.find("()")) != std::string::npos) {
    str.erase(pos, 2);
  }
  return str.empty();
}

}  // namespace

// --- Basic examples ---

TEST(FindMaxSum, SimpleExample) {
  std::array<int, 5> arr{1, 2, 3, 4, 5};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 2), 9);  // 4 + 5
}

TEST(FindMaxSum, MaxWindowInTheMiddle) {
  std::array<int, 6> arr{2, 1, 5, 1, 3, 2};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 3), 9);  // 5 + 1 + 3
}

TEST(FindMaxSum, MaxWindowAtTheBeginning) {
  std::array<int, 5> arr{100, 200, 1, 2, 3};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 2), 300);
}

TEST(FindMaxSum, MaxWindowAtTheEnd) {
  std::array<int, 5> arr{1, 2, 3, 100, 200};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 2), 300);
}

// --- Edge values of k ---

TEST(FindMaxSum, KEqualsOne) {
  std::array<int, 4> arr{4, -2, 7, 1};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 1), 7);  // maximum element
}

TEST(FindMaxSum, KEqualsArraySize) {
  std::array<int, 4> arr{1, -2, 3, 4};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 4), 6);  // sum of the whole array
}

TEST(FindMaxSum, KGreaterThanArraySize) {
  std::array<int, 3> arr{1, 2, 3};
  // No window of length k exists; the implementation returns the sum of the whole array.
  EXPECT_EQ(algorithm::FindMaxSum(arr, 10), 6);
}

TEST(FindMaxSum, SingleElement) {
  std::array<int, 1> arr{42};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 1), 42);
}

TEST(FindMaxSum, SingleElementNegative) {
  std::array<int, 1> arr{-42};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 1), -42);
}

// --- Element signs ---

TEST(FindMaxSum, AllNegative) {
  std::array<int, 4> arr{-5, -1, -8, -3};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 2), -6);  // -5 + -1
}

TEST(FindMaxSum, AllNegativeKEqualsOne) {
  std::array<int, 4> arr{-5, -1, -8, -3};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 1), -1);
}

TEST(FindMaxSum, AllPositive) {
  std::array<int, 4> arr{5, 1, 8, 3};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 2), 11);  // 8 + 3
}

TEST(FindMaxSum, AllZeros) {
  std::array<int, 5> arr{0, 0, 0, 0, 0};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 3), 0);
}

TEST(FindMaxSum, MixedWithZeros) {
  std::array<int, 6> arr{0, -1, 0, 2, 0, -2};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 2), 2);  // 0 + 2 or 2 + 0
}

// --- int overflow: sums must be computed in long long ---

TEST(FindMaxSum, LargeValuesNoOverflow) {
  std::array<int, 4> arr{2000000000, 2000000000, 2000000000, 2000000000};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 3), 6000000000LL);
}

TEST(FindMaxSum, LargeValuesWholeArray) {
  std::array<int, 4> arr{2000000000, 2000000000, 2000000000, 2000000000};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 4), 8000000000LL);
}

TEST(FindMaxSum, LargeNegativeValues) {
  std::array<int, 3> arr{-2000000000, -2000000000, -2000000000};
  EXPECT_EQ(algorithm::FindMaxSum(arr, 2), -4000000000LL);
}

// --- Cross-check against the naive solution on pseudo-random data ---

TEST(FindMaxSum, MatchesBruteForceOnPseudoRandomData) {
  // Deterministic generator (LCG) to keep the test reproducible.
  unsigned long long state = 123456789;
  auto next_rand = [&state]() {
    state = state * 6364136223846793005ULL + 1442695040888963407ULL;
    return static_cast<int>((state >> 33) % 2001) - 1000;  // [-1000, 1000]
  };

  constexpr size_t kSize = 12;
  for (int iter = 0; iter < 50; ++iter) {
    std::array<int, kSize> arr{};
    for (auto& x : arr) {
      x = next_rand();
    }
    for (size_t k = 1; k <= kSize; ++k) {
      EXPECT_EQ(algorithm::FindMaxSum(arr, k), BruteForceMaxSum(arr, k))
          << "iter=" << iter << " k=" << k;
    }
  }
}

// ===========================================================================
// FindMaxLen: longest contiguous subarray with equal number of 0s and 1s
// ===========================================================================

// --- Basic examples ---

TEST(FindMaxLen, SimplePair) {
  std::array<int, 2> arr{0, 1};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 2u);
}

TEST(FindMaxLen, SimplePairReversed) {
  std::array<int, 2> arr{1, 0};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 2u);
}

TEST(FindMaxLen, AlternatingWholeArray) {
  std::array<int, 6> arr{0, 1, 0, 1, 0, 1};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 6u);
}

TEST(FindMaxLen, ZerosThenOnes) {
  std::array<int, 6> arr{0, 0, 0, 1, 1, 1};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 6u);
}

TEST(FindMaxLen, BalancedWindowInTheMiddle) {
  std::array<int, 7> arr{1, 1, 0, 1, 0, 1, 1};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 4u);  // [1,0,1,0] at positions 1..4
}

TEST(FindMaxLen, BalancedWindowAtTheBeginning) {
  std::array<int, 5> arr{0, 1, 1, 1, 1};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 2u);  // [0,1] at positions 0..1
}

TEST(FindMaxLen, BalancedWindowAtTheEnd) {
  std::array<int, 6> arr{1, 1, 1, 0, 0, 1};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 4u);  // [1,0,0,1] at positions 2..5
}

TEST(FindMaxLen, UnequalTotals) {
  std::array<int, 5> arr{0, 0, 1, 1, 1};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 4u);  // [0,0,1,1] at positions 0..3
}

TEST(FindMaxLen, ScatteredZerosAndOnes) {
  std::array<int, 8> arr{0, 0, 1, 0, 1, 1, 0, 0};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 6u);  // positions 1..6
}

// --- No balanced subarray exists ---

TEST(FindMaxLen, AllZeros) {
  std::array<int, 5> arr{0, 0, 0, 0, 0};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 0u);
}

TEST(FindMaxLen, AllOnes) {
  std::array<int, 5> arr{1, 1, 1, 1, 1};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 0u);
}

TEST(FindMaxLen, SingleZero) {
  std::array<int, 1> arr{0};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 0u);
}

TEST(FindMaxLen, SingleOne) {
  std::array<int, 1> arr{1};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 0u);
}

TEST(FindMaxLen, TwoZeros) {
  std::array<int, 2> arr{0, 0};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 0u);
}

TEST(FindMaxLen, TwoOnes) {
  std::array<int, 2> arr{1, 1};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 0u);
}

TEST(FindMaxLen, EmptyArray) {
  std::array<int, 0> arr{};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 0u);
}

// --- Odd length: answer is always even ---

TEST(FindMaxLen, OddLengthArray) {
  std::array<int, 7> arr{1, 1, 1, 0, 0, 1, 0};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 6u);  // positions 1..6
}

TEST(FindMaxLen, MostlyOnesWithTwoZeros) {
  std::array<int, 5> arr{0, 1, 1, 1, 0};
  EXPECT_EQ(algorithm::FindMaxLen(arr), 2u);  // [0,1] or [1,0], no longer window
}

// --- Cross-check against the naive solution on pseudo-random data ---

TEST(FindMaxLen, MatchesBruteForceOnPseudoRandomData) {
  // Deterministic generator (LCG) to keep the test reproducible.
  unsigned long long state = 20261208;
  auto next_bit = [&state]() {
    state = state * 6364136223846793005ULL + 1442695040888963407ULL;
    return static_cast<int>((state >> 33) & 1);
  };

  constexpr size_t kSize = 16;
  for (int iter = 0; iter < 200; ++iter) {
    std::array<int, kSize> arr{};
    for (auto& x : arr) {
      x = next_bit();
    }
    EXPECT_EQ(algorithm::FindMaxLen(arr), BruteForceMaxLen(arr)) << "iter=" << iter;
  }
}

// ===========================================================================
// FindPivotIndex: index of the minimum element in a sorted-then-rotated array
// (elements are assumed to be distinct)
// ===========================================================================

// --- Not rotated ---

TEST(FindPivotIndex, NotRotated) {
  std::array<int, 5> arr{1, 2, 3, 4, 5};
  EXPECT_EQ(algorithm::FindPivotIndex(arr), 0u);
}

TEST(FindPivotIndex, NotRotatedWithNegatives) {
  std::array<int, 4> arr{-3, -2, -1, 0};
  EXPECT_EQ(algorithm::FindPivotIndex(arr), 0u);
}

// --- Various rotation amounts ---

TEST(FindPivotIndex, RotatedByOne) {
  std::array<int, 5> arr{5, 1, 2, 3, 4};
  EXPECT_EQ(algorithm::FindPivotIndex(arr), 1u);
}

TEST(FindPivotIndex, RotatedByTwo) {
  std::array<int, 5> arr{4, 5, 1, 2, 3};
  EXPECT_EQ(algorithm::FindPivotIndex(arr), 2u);
}

TEST(FindPivotIndex, ClassicExample) {
  std::array<int, 5> arr{3, 4, 5, 1, 2};
  EXPECT_EQ(algorithm::FindPivotIndex(arr), 3u);
}

TEST(FindPivotIndex, MinimumAtTheEnd) {
  std::array<int, 5> arr{2, 3, 4, 5, 1};
  EXPECT_EQ(algorithm::FindPivotIndex(arr), 4u);
}

TEST(FindPivotIndex, MixedSigns) {
  std::array<int, 8> arr{3, 4, 5, -2, -1, 0, 1, 2};
  EXPECT_EQ(algorithm::FindPivotIndex(arr), 3u);
}

TEST(FindPivotIndex, AllNegativeRotated) {
  std::array<int, 4> arr{-1, 0, -3, -2};
  EXPECT_EQ(algorithm::FindPivotIndex(arr), 2u);
}

// --- Small arrays ---

TEST(FindPivotIndex, SingleElement) {
  std::array<int, 1> arr{42};
  EXPECT_EQ(algorithm::FindPivotIndex(arr), 0u);
}

TEST(FindPivotIndex, TwoElementsSorted) {
  std::array<int, 2> arr{1, 2};
  EXPECT_EQ(algorithm::FindPivotIndex(arr), 0u);
}

TEST(FindPivotIndex, TwoElementsRotated) {
  std::array<int, 2> arr{2, 1};
  EXPECT_EQ(algorithm::FindPivotIndex(arr), 1u);
}

TEST(FindPivotIndex, EmptyArray) {
  std::array<int, 0> arr{};
  EXPECT_EQ(algorithm::FindPivotIndex(arr), 0u);
}

// --- Cross-check against the linear scan on pseudo-random data ---

TEST(FindPivotIndex, MatchesBruteForceOnPseudoRandomData) {
  // Deterministic generator (LCG) to keep the test reproducible.
  unsigned long long state = 424242;
  auto next_rand = [&state]() {
    state = state * 6364136223846793005ULL + 1442695040888963407ULL;
    return static_cast<int>((state >> 33) % 1000);
  };

  constexpr size_t kSize = 16;
  for (int iter = 0; iter < 200; ++iter) {
    // Build a strictly increasing array with distinct values.
    std::array<int, kSize> sorted{};
    int value = next_rand() - 500;
    for (auto& x : sorted) {
      value += 1 + next_rand() % 5;
      x = value;
    }
    // Rotate by a random shift.
    const size_t shift = static_cast<size_t>(next_rand()) % kSize;
    std::array<int, kSize> rotated{};
    for (size_t i = 0; i < kSize; ++i) {
      rotated[i] = sorted[(i + shift) % kSize];
    }
    EXPECT_EQ(algorithm::FindPivotIndex(rotated), BruteForcePivotIndex(rotated))
        << "iter=" << iter << " shift=" << shift;
  }
}

// ===========================================================================
// IsBalanced: correctness of a bracket sequence via prefix sums
// ===========================================================================

// --- Valid sequences ---

TEST(IsBalanced, EmptyString) {
  EXPECT_TRUE(algorithm::IsBalanced(""));
}

TEST(IsBalanced, SinglePair) {
  EXPECT_TRUE(algorithm::IsBalanced("()"));
}

TEST(IsBalanced, Nested) {
  EXPECT_TRUE(algorithm::IsBalanced("(())"));
}

TEST(IsBalanced, Sequential) {
  EXPECT_TRUE(algorithm::IsBalanced("()()"));
}

TEST(IsBalanced, MixedNestingAndSequence) {
  EXPECT_TRUE(algorithm::IsBalanced("(()())"));
}

TEST(IsBalanced, DeepNesting) {
  EXPECT_TRUE(algorithm::IsBalanced("((()))"));
}

TEST(IsBalanced, ComplexValid) {
  EXPECT_TRUE(algorithm::IsBalanced("()(())(()(()))"));
}

// --- Invalid sequences ---

TEST(IsBalanced, SingleOpen) {
  EXPECT_FALSE(algorithm::IsBalanced("("));
}

TEST(IsBalanced, SingleClose) {
  EXPECT_FALSE(algorithm::IsBalanced(")"));
}

TEST(IsBalanced, CloseBeforeOpen) {
  // Prefix balance goes negative at the first character
  EXPECT_FALSE(algorithm::IsBalanced(")("));
}

TEST(IsBalanced, MoreOpensThanCloses) {
  EXPECT_FALSE(algorithm::IsBalanced("(()"));
}

TEST(IsBalanced, MoreClosesThanOpens) {
  EXPECT_FALSE(algorithm::IsBalanced("())"));
}

TEST(IsBalanced, NegativeBalanceInTheMiddle) {
  // Total sum is 0, but a prefix sum is negative
  EXPECT_FALSE(algorithm::IsBalanced("())("));
}

TEST(IsBalanced, AllClosesThenAllOpens) {
  EXPECT_FALSE(algorithm::IsBalanced("))(("));
}

// --- Non-bracket characters are rejected ---

TEST(IsBalanced, ForeignCharacter) {
  EXPECT_FALSE(algorithm::IsBalanced("(a)"));
}

// --- Long sequences: linear time ---

TEST(IsBalanced, LongValidSequence) {
  std::string str(100000, '(');
  str.append(100000, ')');
  EXPECT_TRUE(algorithm::IsBalanced(str));
}

TEST(IsBalanced, LongInvalidSequence) {
  std::string str(100000, ')');
  str.append(100000, '(');
  EXPECT_FALSE(algorithm::IsBalanced(str));
}

TEST(IsBalanced, LongSequenceWithEarlyNegativeBalance) {
  std::string str = ")";
  str.append(100000, '(');
  str.append(100001, ')');
  EXPECT_FALSE(algorithm::IsBalanced(str));
}

// --- Cross-check against the naive solution on pseudo-random data ---

TEST(IsBalanced, MatchesBruteForceOnPseudoRandomData) {
  // Deterministic generator (LCG) to keep the test reproducible.
  unsigned long long state = 555555;
  auto next_rand = [&state]() {
    state = state * 6364136223846793005ULL + 1442695040888963407ULL;
    return static_cast<int>((state >> 33) % 1000);
  };

  for (int iter = 0; iter < 300; ++iter) {
    const size_t len = static_cast<size_t>(next_rand() % 13);
    std::string str;
    str.reserve(len);
    for (size_t i = 0; i < len; ++i) {
      str += (next_rand() % 2 == 0) ? '(' : ')';
    }
    EXPECT_EQ(algorithm::IsBalanced(str), BruteForceIsBalanced(str))
        << "iter=" << iter << " str=" << str;
  }
}

