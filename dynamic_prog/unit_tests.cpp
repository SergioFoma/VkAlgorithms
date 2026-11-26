#include <array>
#include <climits>
#include <cstddef>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "greatest_sequence.hpp"
#include "pascal_triangle.hpp"
#include "coin_exchange.hpp"
#include "maximum_palindrom.hpp"

// --- Примеры из условия задачи ---

TEST(FindMaxSequence, StatementExample1) {
  std::array<int, 6> nums{3, 2, 8, 9, 5, 10};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 3u);  // 2, 8, 9
}

TEST(FindMaxSequence, StatementExample2) {
  std::array<int, 6> nums{1, 2, 7, 9, 0, 10};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 4u);  // 1, 2, 7, 9
}

TEST(FindMaxSequence, StatementExample3AllEqual) {
  std::array<int, 4> nums{8, 8, 8, 8};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 1u);
}

// --- Минимальные размеры (цикл не выполняется / один шаг) ---

TEST(FindMaxSequence, SingleElement) {
  EXPECT_EQ(algorithm::FindMaxSequence(std::array<int, 1>{42}), 1u);
  EXPECT_EQ(algorithm::FindMaxSequence(std::array<int, 1>{0}), 1u);
  EXPECT_EQ(algorithm::FindMaxSequence(std::array<int, 1>{-7}), 1u);
  EXPECT_EQ(algorithm::FindMaxSequence(std::array<int, 1>{INT_MAX}), 1u);
  EXPECT_EQ(algorithm::FindMaxSequence(std::array<int, 1>{INT_MIN}), 1u);
}

TEST(FindMaxSequence, TwoElementsIncreasing) {
  std::array<int, 2> nums{1, 2};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 2u);
}

TEST(FindMaxSequence, TwoElementsDecreasing) {
  std::array<int, 2> nums{2, 1};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 1u);
}

TEST(FindMaxSequence, TwoElementsEqual) {
  std::array<int, 2> nums{5, 5};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 1u);
}

// --- Монотонные массивы ---

TEST(FindMaxSequence, StrictlyIncreasingWholeArray) {
  std::array<int, 7> nums{-3, -1, 0, 2, 5, 9, 100};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 7u);
}

TEST(FindMaxSequence, StrictlyDecreasingWholeArray) {
  std::array<int, 6> nums{10, 9, 8, 7, 6, 5};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 1u);
}

TEST(FindMaxSequence, NonStrictIncreaseBreaksSequence) {
  // Равенство соседей не продолжает возрастающую последовательность.
  std::array<int, 6> nums{1, 2, 2, 3, 3, 3};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 2u);
}

// --- Расположение максимальной последовательности ---

TEST(FindMaxSequence, MaxSequenceAtBeginning) {
  std::array<int, 6> nums{1, 2, 3, 4, 0, -1};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 4u);
}

TEST(FindMaxSequence, MaxSequenceInMiddle) {
  std::array<int, 7> nums{9, 1, 2, 3, 4, 0, -2};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 4u);
}

TEST(FindMaxSequence, MaxSequenceAtEnd) {
  std::array<int, 7> nums{5, 4, 3, 1, 2, 3, 4};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 4u);
}

TEST(FindMaxSequence, SeveralSequencesOfSameMaxLen) {
  // Две последовательности длины 2: {1, 2} и {-1, 0}.
  std::array<int, 5> nums{1, 2, 0, -1, 0};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 2u);
}

TEST(FindMaxSequence, LongerSequenceAfterShorterOne) {
  // max_len должен обновиться: сначала длина 2, потом длина 3.
  std::array<int, 7> nums{1, 2, 0, -5, 6, 7, 0};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 3u);
}

TEST(FindMaxSequence, AlternatingUpDown) {
  std::array<int, 6> nums{1, 3, 2, 4, 3, 5};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 2u);
}

// --- Значения элементов ---

TEST(FindMaxSequence, AllNegative) {
  std::array<int, 6> nums{-5, -4, -3, -10, -9, -100};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 3u);  // -5, -4, -3
}

TEST(FindMaxSequence, MixedSignsAndZero) {
  std::array<int, 6> nums{-2, -1, 0, 1, -5, 0};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 4u);  // -2, -1, 0, 1
}

TEST(FindMaxSequence, IntLimitsNoOverflow) {
  std::array<int, 3> nums{INT_MIN, INT_MIN + 1, INT_MAX};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 3u);
}

TEST(FindMaxSequence, IntLimitsDrop) {
  std::array<int, 3> nums{INT_MAX, INT_MIN, INT_MIN};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 1u);
}

TEST(FindMaxSequence, ZerosOnly) {
  std::array<int, 5> nums{0, 0, 0, 0, 0};
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 1u);
}

// --- Большой массив ---

TEST(FindMaxSequence, LargeIncreasingArray) {
  std::array<int, 1000> nums{};
  for (size_t i = 0; i < nums.size(); ++i) {
    nums[i] = static_cast<int>(i);
  }
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 1000u);
}

TEST(FindMaxSequence, LargeArrayWithBreaks) {
  // 10 подряд идущих возрастающих отрезков длины 100, разделённых сбросами.
  std::array<int, 1000> nums{};
  for (size_t i = 0; i < nums.size(); ++i) {
    nums[i] = static_cast<int>(i % 100);
  }
  EXPECT_EQ(algorithm::FindMaxSequence(nums), 100u);
}

// ============================================================
// Задание 2: треугольник Паскаля (pascal_triangle.hpp)
// ============================================================

namespace {

// Эталонный треугольник: строка 0 = {1}, края каждой строки = 1,
// внутренние элементы — сумма двух элементов над ними.
std::vector<std::vector<int>> ExpectedTriangle(size_t n) {
  std::vector<std::vector<int>> triangle(n);
  for (size_t row = 0; row < n; ++row) {
    triangle[row].assign(row + 1, 1);
    for (size_t col = 1; col < row; ++col) {
      triangle[row][col] = triangle[row - 1][col - 1] + triangle[row - 1][col];
    }
  }
  return triangle;
}

}  // namespace

TEST(PascalTriangle, OneRow) {
  EXPECT_EQ(algorithm::CreatePascalTriangle(1),
            (std::vector<std::vector<int>>{{1}}));
}

TEST(PascalTriangle, TwoRows) {
  EXPECT_EQ(algorithm::CreatePascalTriangle(2),
            (std::vector<std::vector<int>>{{1}, {1, 1}}));
}

TEST(PascalTriangle, ThreeRows) {
  EXPECT_EQ(algorithm::CreatePascalTriangle(3),
            (std::vector<std::vector<int>>{{1}, {1, 1}, {1, 2, 1}}));
}

TEST(PascalTriangle, FiveRows) {
  std::vector<std::vector<int>> expected{
      {1}, {1, 1}, {1, 2, 1}, {1, 3, 3, 1}, {1, 4, 6, 4, 1}};
  EXPECT_EQ(algorithm::CreatePascalTriangle(5), expected);
}

TEST(PascalTriangle, RowSizes) {
  const size_t n = 12;
  auto triangle = algorithm::CreatePascalTriangle(n);
  ASSERT_EQ(triangle.size(), n);
  for (size_t row = 0; row < n; ++row) {
    EXPECT_EQ(triangle[row].size(), row + 1) << "row " << row;
  }
}

TEST(PascalTriangle, EdgesAreOne) {
  const size_t n = 12;
  auto triangle = algorithm::CreatePascalTriangle(n);
  ASSERT_EQ(triangle.size(), n);
  for (size_t row = 0; row < n; ++row) {
    ASSERT_FALSE(triangle[row].empty()) << "row " << row;
    EXPECT_EQ(triangle[row].front(), 1) << "row " << row;
    EXPECT_EQ(triangle[row].back(), 1) << "row " << row;
  }
}

TEST(PascalTriangle, Symmetry) {
  const size_t n = 12;
  auto triangle = algorithm::CreatePascalTriangle(n);
  ASSERT_EQ(triangle.size(), n);
  for (size_t row = 0; row < n; ++row) {
    for (size_t col = 0; col < triangle[row].size(); ++col) {
      EXPECT_EQ(triangle[row][col],
                triangle[row][triangle[row].size() - 1 - col])
          << "row " << row << ", col " << col;
    }
  }
}

TEST(PascalTriangle, RecurrenceHolds) {
  const size_t n = 12;
  auto triangle = algorithm::CreatePascalTriangle(n);
  ASSERT_EQ(triangle.size(), n);
  for (size_t row = 1; row < n; ++row) {
    ASSERT_EQ(triangle[row].size(), row + 1) << "row " << row;
    for (size_t col = 1; col < row; ++col) {
      EXPECT_EQ(triangle[row][col],
                triangle[row - 1][col - 1] + triangle[row - 1][col])
          << "row " << row << ", col " << col;
    }
  }
}

TEST(PascalTriangle, RowSumsArePowersOfTwo) {
  const size_t n = 15;  // сумма строки k = 2^k, помещается в long long
  auto triangle = algorithm::CreatePascalTriangle(n);
  ASSERT_EQ(triangle.size(), n);
  for (size_t row = 0; row < n; ++row) {
    long long sum = 0;
    for (int value : triangle[row]) {
      sum += value;
    }
    EXPECT_EQ(sum, 1LL << row) << "row " << row;
  }
}

TEST(PascalTriangle, MatchesReferenceUpTo20Rows) {
  EXPECT_EQ(algorithm::CreatePascalTriangle(20), ExpectedTriangle(20));
}

// n = 0: ожидаем пустой треугольник.
TEST(PascalTriangle, ZeroRowsReturnsEmpty) {
  EXPECT_TRUE(algorithm::CreatePascalTriangle(0).empty());
}

// ============================================================
// Задание 3: размен монет (coin_exchange.hpp)
// ============================================================

TEST(CoinExchange, ZeroAmountNeedsZeroCoins) {
  std::array<unsigned int, 3> coins{1, 2, 5};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 0u), 0);
}

TEST(CoinExchange, SingleCoinExactMatch) {
  std::array<unsigned int, 3> coins{1, 2, 5};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 5u), 1);
}

TEST(CoinExchange, ClassicExample11) {
  std::array<unsigned int, 3> coins{1, 2, 5};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 11u), 3);  // 5 + 5 + 1
}

TEST(CoinExchange, ImpossibleOddWithEvenCoins) {
  std::array<unsigned int, 1> coins{2};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 3u), -1);
}

TEST(CoinExchange, ImpossibleAmountSmallerThanAllCoins) {
  std::array<unsigned int, 1> coins{5};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 3u), -1);
}

TEST(CoinExchange, OnlyOnes) {
  std::array<unsigned int, 1> coins{1};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 7u), 7);
}

TEST(CoinExchange, OnlyTwosEvenAmount) {
  std::array<unsigned int, 1> coins{2};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 8u), 4);
}

TEST(CoinExchange, GreedyFailsCase) {
  // Жадный выбор дал бы 4 + 1 + 1 = 3 монеты, оптимум 3 + 3 = 2.
  std::array<unsigned int, 3> coins{1, 3, 4};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 6u), 2);
}

TEST(CoinExchange, UnsortedCoins) {
  std::array<unsigned int, 4> coins{5, 1, 10, 2};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 27u), 4);  // 10 + 10 + 5 + 2
}

TEST(CoinExchange, LargeAmountAllOnesAvailable) {
  std::array<unsigned int, 3> coins{1, 2, 5};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 100u), 20);  // 20 x 5
}

TEST(CoinExchange, AmountOneWithUnitCoin) {
  std::array<unsigned int, 2> coins{2, 1};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 1u), 1);
}

TEST(CoinExchange, ImpossibleNoUnitCoin) {
  std::array<unsigned int, 2> coins{2, 4};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 7u), -1);
}

TEST(CoinExchange, DuplicateCoins) {
  std::array<unsigned int, 4> coins{2, 2, 5, 5};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 12u), 3);  // 5 + 5 + 2
}

TEST(CoinExchange, ExactMultipleOfSingleCoin) {
  std::array<unsigned int, 1> coins{3};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 12u), 4);
}

TEST(CoinExchange, LargeCoinSet) {
  std::array<unsigned int, 5> coins{1, 5, 10, 25, 50};
  EXPECT_EQ(algorithm::FindMinCoinsNumber(coins, 99u), 8);
  // 50 + 25 + 10 + 10 + 1 + 1 + 1 + 1 = 99 -> 8
}

// ============================================================
// Задание 4: максимальный палиндром в строке (maximum_palindrom.hpp)
// Возвращается длина самой длинной подстроки-палиндрома.
// ============================================================

TEST(MaxPalindrom, EmptyString) {
  EXPECT_EQ(algorithm::FindMaxPalindrom(""), 0u);
}

TEST(MaxPalindrom, SingleCharacter) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("a"), 1u);
}

TEST(MaxPalindrom, TwoEqualCharacters) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("aa"), 2u);
}

TEST(MaxPalindrom, TwoDifferentCharacters) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("ab"), 1u);
}

TEST(MaxPalindrom, AllSameCharacters) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("aaaa"), 4u);
  EXPECT_EQ(algorithm::FindMaxPalindrom("aaaaa"), 5u);
}

TEST(MaxPalindrom, OddLengthPalindrome) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("aba"), 3u);
}

TEST(MaxPalindrom, EvenLengthPalindrome) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("abba"), 4u);
}

TEST(MaxPalindrom, WholeStringIsPalindrome) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("racecar"), 7u);
}

TEST(MaxPalindrom, NoPalindromeLongerThanOne) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("abcde"), 1u);
}

TEST(MaxPalindrom, ClassicBabad) {
  // "bab" или "aba" — обе длины 3.
  EXPECT_EQ(algorithm::FindMaxPalindrom("babad"), 3u);
}

TEST(MaxPalindrom, ClassicCbbd) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("cbbd"), 2u);
}

TEST(MaxPalindrom, PalindromeAtStart) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("abbaxyz"), 4u);
}

TEST(MaxPalindrom, PalindromeAtEnd) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("xyzabba"), 4u);
}

TEST(MaxPalindrom, PalindromeInMiddle) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("xyracecarz"), 7u);
}

TEST(MaxPalindrom, NestedSameCharacter) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("aabaa"), 5u);
}

TEST(MaxPalindrom, LongEvenPalindromeInMiddle) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("forgeeksskeegfor"), 10u);  // geeksskeeg
}

TEST(MaxPalindrom, MultiplePalindromesPickLongest) {
  EXPECT_EQ(algorithm::FindMaxPalindrom("abacdfgdcaba"), 3u);
}

TEST(MaxPalindrom, CaseSensitive) {
  // 'A' и 'a' различны, поэтому "Aa" не палиндром длины 2.
  EXPECT_EQ(algorithm::FindMaxPalindrom("Aa"), 1u);
}

TEST(MaxPalindrom, SubstringNotSubsequence) {
  // Подстрока обязана быть непрерывной: в "abca" есть подпоследовательность
  // "aa" (края), но непрерывного палиндрома длины >= 2 нет.
  EXPECT_EQ(algorithm::FindMaxPalindrom("abca"), 1u);
}

TEST(MaxPalindrom, LongUniformString) {
  std::string s(200, 'z');
  EXPECT_EQ(algorithm::FindMaxPalindrom(s), 200u);
}

TEST(MaxPalindrom, LongPalindromeEmbedded) {
  std::string palindrome(101, 'q');
  std::string s = "abc" + palindrome + "def";
  EXPECT_EQ(algorithm::FindMaxPalindrom(s), 101u);
}
