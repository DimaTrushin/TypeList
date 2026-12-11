#include "Lists/Lists.h"

#include <algorithm>
#include <cstddef>
#include <functional>
#include <gtest/gtest.h>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

template<auto... Es>
struct AVec {};

enum Color : int { red = -3, green = 7 };

enum class Kind { ofInt, ofLong, ofChar, ofColor, ofUnsigned, ofBool };

// An element of a list of values of several types, compared at run time.
struct Element {
  Kind kind;
  long long value;

  friend bool operator==(const Element&, const Element&) = default;
};

constexpr Kind kindAt(int i) {
  return Kind(i % 6);
}

constexpr long long valueAt(int i) {
  switch (kindAt(i)) {
  case Kind::ofInt:
    return -(i % 97);
  case Kind::ofLong:
    return i % 13 - 6;
  case Kind::ofChar:
    return 'a' + i % 26;
  case Kind::ofColor:
    return i % 4 == 1 ? red : green;
  case Kind::ofUnsigned:
    return i % 300;
  case Kind::ofBool:
    return i % 7 == 0;
  }
  return 0;
}

template<int i>
constexpr auto elementAt() {
  constexpr long long value = valueAt(i);
  if constexpr (kindAt(i) == Kind::ofInt) {
    return int(value);
  } else if constexpr (kindAt(i) == Kind::ofLong) {
    return long(value);
  } else if constexpr (kindAt(i) == Kind::ofChar) {
    return char(value);
  } else if constexpr (kindAt(i) == Kind::ofColor) {
    return Color(value);
  } else if constexpr (kindAt(i) == Kind::ofUnsigned) {
    return static_cast<unsigned int>(value);
  } else {
    return value != 0;
  }
}

template<class T>
constexpr Kind kindOf() {
  if constexpr (std::is_same_v<T, int>) {
    return Kind::ofInt;
  } else if constexpr (std::is_same_v<T, long>) {
    return Kind::ofLong;
  } else if constexpr (std::is_same_v<T, char>) {
    return Kind::ofChar;
  } else if constexpr (std::is_same_v<T, Color>) {
    return Kind::ofColor;
  } else if constexpr (std::is_same_v<T, unsigned int>) {
    return Kind::ofUnsigned;
  } else {
    static_assert(std::is_same_v<T, bool>);
    return Kind::ofBool;
  }
}

template<auto... Es>
std::vector<Element> elementsOf(AVec<Es...>) {
  return {Element{kindOf<decltype(Es)>(), static_cast<long long>(Es)}...};
}

template<class Seq>
struct LongMixedImpl;

template<int... is>
struct LongMixedImpl<std::integer_sequence<int, is...>> {
  using type = AVec<elementAt<is>()...>;
};

template<int size>
using LongMixed =
    typename LongMixedImpl<std::make_integer_sequence<int, size>>::type;

// Longer than the lists picked by an index per element on every compiler.
constexpr int longSize = 5000;
// As long as clang sorts in one evaluation within its limit of steps.
constexpr int sortSize = 2000;
constexpr int shortSize = 300;

std::vector<Element> elements(int size) {
  std::vector<Element> result;
  for (int i = 0; i < size; ++i) {
    result.push_back({kindAt(i), valueAt(i)});
  }
  return result;
}

// Without the first k occurrences of every element, where k is the number of
// its occurrences in removed, and the removed elements.
std::pair<std::vector<Element>, std::vector<Element>> split(
    const std::vector<Element>& xs, std::vector<Element> removed) {
  std::vector<Element> rest;
  std::vector<Element> taken;
  for (const Element& x : xs) {
    bool isRemoved = false;
    for (Element& r : removed) {
      if (r == x) {
        r.kind = Kind(-1);
        isRemoved = true;
        break;
      }
    }
    (isRemoved ? taken : rest).push_back(x);
  }
  return {rest, taken};
}

// Grouped by element in the order of the first occurrences in xs.
std::vector<Element> grouped(const std::vector<Element>& elems,
                             const std::vector<Element>& xs) {
  std::vector<Element> result;
  for (const Element& x : xs) {
    bool isSeen = false;
    for (const Element& y : result) {
      isSeen = isSeen || y == x;
    }
    for (const Element& e : elems) {
      if (!isSeen && e == x) {
        result.push_back(e);
      }
    }
  }
  return result;
}

struct IsOddC {
  constexpr bool operator()(auto x) const {
    return static_cast<long long>(x) % 2 != 0;
  }
};

constexpr long long numberOf(auto x) {
  return static_cast<long long>(x);
}

struct LessC {
  constexpr bool operator()(const auto& x, const auto& y) const {
    return numberOf(x) < numberOf(y);
  }
};

constexpr auto lessF = [](auto x, auto y) {
  return numberOf(x) < numberOf(y);
};

constexpr long long sumOf(int size) {
  long long sum = 0;
  for (int i = 0; i < size; ++i) {
    sum += valueAt(i);
  }
  return sum;
}
} // namespace

TEST(ListsAL, LongMixedPicks) {
  using ext::AL::Cut;
  using ext::AL::Head;
  using ext::AL::PopBack1;
  using ext::AL::Reverse;
  using ext::AL::Tail;
  using L = LongMixed<longSize>;
  const std::vector<Element> xs = elements(longSize);

  std::vector<Element> reversed(xs.rbegin(), xs.rend());
  EXPECT_EQ(elementsOf(Reverse<L>()), reversed);
  EXPECT_EQ(elementsOf(Head<L, 4500>()),
            std::vector<Element>(xs.begin(), xs.begin() + 4500));
  EXPECT_EQ(elementsOf(Tail<L, 4500>()),
            std::vector<Element>(xs.end() - 4500, xs.end()));
  EXPECT_EQ(elementsOf(PopBack1<L>()),
            std::vector<Element>(xs.begin(), xs.end() - 1));
  std::vector<Element> cut = xs;
  cut.erase(cut.begin() + 2500);
  cut.erase(cut.begin());
  EXPECT_EQ(elementsOf(Cut<L, AVec<0, 2500>>()), cut);
}

TEST(ListsAL, LongMixedFilters) {
  using L = LongMixed<longSize>;
  const std::vector<Element> xs = elements(longSize);

  std::vector<Element> odd;
  std::vector<Element> noReds;
  std::vector<Element> noDuplicates;
  for (const Element& x : xs) {
    if (x.value % 2 != 0) {
      odd.push_back(x);
    }
    if (!(x == Element{Kind::ofColor, red})) {
      noReds.push_back(x);
    }
    bool isSeen = false;
    for (const Element& y : noDuplicates) {
      isSeen = isSeen || y == x;
    }
    if (!isSeen) {
      noDuplicates.push_back(x);
    }
  }
  EXPECT_EQ(elementsOf(ext::AL::FilterC<IsOddC, L>()), odd);
  EXPECT_EQ(elementsOf(ext::AL::EraseAll<L, red>()), noReds);
  EXPECT_EQ(elementsOf(ext::AL::NoDuplicates<L>()), noDuplicates);
}

TEST(ListsAL, LongMixedSets) {
  using L = LongMixed<longSize>;
  using S = LongMixed<shortSize>;
  const std::vector<Element> xs = elements(longSize);
  const std::vector<Element> ys = elements(shortSize);

  const auto [rest, taken] = split(xs, ys);
  EXPECT_EQ(elementsOf(ext::AL::Diff<L, S>()), rest);
  EXPECT_EQ(elementsOf(ext::AL::Intersect<L, S>()), grouped(taken, xs));
  const auto [shortRest, shortTaken] = split(ys, xs);
  EXPECT_EQ(elementsOf(ext::AL::Diff<S, L>()), shortRest);
  EXPECT_EQ(elementsOf(ext::AL::Intersect<S, L>()), grouped(shortTaken, ys));
}

TEST(ListsAL, LongMixedSortsAndFolds) {
  using L = LongMixed<sortSize>;
  std::vector<Element> sorted = elements(sortSize);
  std::stable_sort(sorted.begin(), sorted.end(),
                   [](const Element& x, const Element& y) {
                     return x.value < y.value;
                   });

  EXPECT_EQ(elementsOf(ext::AL::SortC<LessC, L>()), sorted);
  EXPECT_EQ(elementsOf(ext::AL::SortF<lessF, L>()), sorted);
  constexpr auto sum = ext::AL::FoldLC<std::plus<>, 0, L>;
  EXPECT_EQ(sum, sumOf(sortSize));
  EXPECT_TRUE((std::is_same_v<decltype(sum), const long>));
}
