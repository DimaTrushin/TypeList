#include "Lists/Lists.h"

#include <array>
#include <gtest/gtest.h>
#include <type_traits>
#include <utility>

namespace {

template<class T, T... Es>
struct EVec {};

template<auto... Es>
struct AVec {};

constexpr bool less(int a, int b) {
  return a < b;
}

struct LessC {
  constexpr bool operator()(int a, int b) const {
    return a < b;
  }
};

// More values than clang sorts in one constant evaluation within its limit
// of steps.
constexpr int longSortSize = 10000;

// A permutation of the values in [0, longSortSize).
constexpr int shuffled(int i) {
  return int(i * 7919LL % longSortSize);
}

template<class Seq>
struct LongSortImpl;

template<int... is>
struct LongSortImpl<std::integer_sequence<int, is...>> {
  using ESorted = EVec<int, is...>;
  using EShuffled = EVec<int, shuffled(is)...>;
  using EReversed = EVec<int, (longSortSize - 1 - is)...>;
  using ASorted = AVec<is...>;
  using AShuffled = AVec<shuffled(is)...>;
  using AReversed = AVec<(longSortSize - 1 - is)...>;
};

using LongSort = LongSortImpl<std::make_integer_sequence<int, longSortSize>>;

constexpr bool lessByEighth(int a, int b) {
  return a / 8 < b / 8;
}

struct LessByEighthC {
  constexpr bool operator()(int a, int b) const {
    return a / 8 < b / 8;
  }
};

// The shuffled values stably sorted by lessByEighth.
std::array<int, longSortSize> sortedByEighth() {
  std::array<int, longSortSize> sorted{};
  std::array<int, longSortSize / 8> counts{};
  for (int i = 0; i < longSortSize; ++i) {
    const int v = shuffled(i);
    sorted[std::size_t(v / 8 * 8 + counts[std::size_t(v / 8)]++)] = v;
  }
  return sorted;
}

template<int... vs>
std::array<int, sizeof...(vs)> arrayOf(EVec<int, vs...>) {
  return {vs...};
}

template<auto... vs>
std::array<int, sizeof...(vs)> arrayOf(AVec<vs...>) {
  return {vs...};
}
} // namespace

TEST(ListsEL, LongSort) {
  EXPECT_TRUE((std::is_same_v<ext::EL::SortF<less, LongSort::EShuffled>,
                              LongSort::ESorted>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortF<less, LongSort::EReversed>,
                              LongSort::ESorted>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortC<LessC, LongSort::ESorted>,
                              LongSort::ESorted>));
  EXPECT_EQ(arrayOf(ext::EL::SortC<LessByEighthC, LongSort::EShuffled>()),
            sortedByEighth());
}

TEST(ListsAL, LongSort) {
  EXPECT_TRUE((std::is_same_v<ext::AL::SortC<LessC, LongSort::AShuffled>,
                              LongSort::ASorted>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortC<LessC, LongSort::AReversed>,
                              LongSort::ASorted>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortF<less, LongSort::ASorted>,
                              LongSort::ASorted>));
  EXPECT_EQ((arrayOf(ext::AL::SortF<lessByEighth, LongSort::AShuffled>())),
            sortedByEighth());
}
