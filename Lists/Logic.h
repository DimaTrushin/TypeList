#pragma once
#include "Builtins.h"
#include "ValuesBasic.h"

#include <array>
#include <bit>
#include <cstddef>
#include <type_traits>
#include <utility>

namespace ext {
namespace Logic {
//--------------------------------------------------------------------------------
// Bool_t, bool_v, Type_t, Value_t
//--------------------------------------------------------------------------------

using Values::Bool_t;
using Values::bool_v;
using Values::Type_t;
using Values::Value_t;

using Values::MakeValue;
using Values::MakeValue_t;
using Values::MakeValue_u;
using Values::MakeValue_w;
//--------------------------------------------------------------------------------
// False / True
//--------------------------------------------------------------------------------

template<class W>
struct False_w : Bool_t<false> {};

template<class T>
struct False_t : Bool_t<false> {};

template<class T>
constexpr bool False = false;

template<class W>
constexpr bool False_u = false;

template<class W>
struct True_w : Bool_t<true> {};

template<class T>
struct True_t : Bool_t<true> {};

template<class T>
constexpr bool True = true;

template<class W>
constexpr bool True_u = true;
//--------------------------------------------------------------------------------
// IfElse
//--------------------------------------------------------------------------------
// Selected names both branches, but instantiates neither of them.

namespace detail {

template<bool condition>
struct Selector {
  template<class W1, class W2>
  using type = W1;
};

template<>
struct Selector<false> {
  template<class W1, class W2>
  using type = W2;
};

template<bool condition, class W1, class W2>
using Selected = typename Selector<condition>::template type<W1, W2>;
} // namespace detail

template<bool condition, class W1, class W2>
struct IfElse_w : detail::Selected<condition, W1, W2> {};

template<bool condition, class W1, class W2>
constexpr auto IfElse_v = detail::Selected<condition, W1, W2>::value;

template<bool condition, class W1, class W2>
using IfElse_u = typename detail::Selected<condition, W1, W2>::type;

template<bool condition, class T1, class T2>
struct IfElse_t : detail::Selected<condition, Type_t<T1>, Type_t<T2>> {};

template<bool condition, class T1, class T2>
using IfElse = detail::Selected<condition, T1, T2>;
//--------------------------------------------------------------------------------
// allOf, anyOf, countOf, indexOfFirst, indexOfLast
//--------------------------------------------------------------------------------
// Over an array, not a fold expression: clang rejects a fold of more than
// 2048 operands and builds || and && folds in quadratic time. The callers
// pass {false, cs...} or {true, cs...}, and {cs..., false} to indexOfFirst
// and indexOfLast, so that the array is never empty.

namespace detail {

template<std::size_t n>
constexpr bool allOf(const bool (&cs)[n]) noexcept {
  for (bool c : cs) {
    if (!c) {
      return false;
    }
  }
  return true;
}

template<std::size_t n>
constexpr bool anyOf(const bool (&cs)[n]) noexcept {
  for (bool c : cs) {
    if (c) {
      return true;
    }
  }
  return false;
}

template<std::size_t n>
constexpr int countOf(const bool (&cs)[n]) noexcept {
  int count = 0;
  for (bool c : cs) {
    count += c;
  }
  return count;
}

// The index of the first true condition, or -1.
template<std::size_t n>
constexpr int indexOfFirst(const bool (&cs)[n]) noexcept {
  for (std::size_t i = 0; i < n; ++i) {
    if (cs[i]) {
      return int(i);
    }
  }
  return -1;
}

// The index of the last true condition, or -1.
template<std::size_t n>
constexpr int indexOfLast(const bool (&cs)[n]) noexcept {
  for (std::size_t i = n; i > 0; --i) {
    if (cs[i - 1]) {
      return int(i - 1);
    }
  }
  return -1;
}
} // namespace detail
//--------------------------------------------------------------------------------
// countKept, keptIndices, cutMask, Kept
//--------------------------------------------------------------------------------
// A mask is a constexpr std::array<bool, n> whose last element is false, so
// that it is never empty. Kept<mask> gives the positions of its true elements,
// found by a loop: a list picks its elements at them without recursion.
//
// gcc reads an element of a static constexpr array in time linear in the size
// of the array: a loop over a whole array given by reference reads a local
// copy of it instead.

namespace detail {

template<std::size_t n>
constexpr std::size_t countKept(const std::array<bool, n>& mask) noexcept {
  const std::array<bool, n> keeps = mask;
  std::size_t count = 0;
  for (bool keep : keeps) {
    count += keep;
  }
  return count;
}

template<std::size_t count, std::size_t n>
constexpr std::array<int, count> keptIndices(
    const std::array<bool, n>& mask) noexcept {
  const std::array<bool, n> keeps = mask;
  std::array<int, count> indices{};
  std::size_t k = 0;
  for (std::size_t i = 0; i < n; ++i) {
    if (keeps[i]) {
      indices[k++] = int(i);
    }
  }
  return indices;
}

// Out of bounds indices are ignored.
template<std::size_t size, int... inds>
constexpr std::array<bool, size + 1> cutMask() noexcept {
  std::array<bool, size + 1> mask{};
  for (std::size_t i = 0; i < size; ++i) {
    mask[i] = true;
  }
  for (int ind : {inds..., -1}) {
    if (0 <= ind && ind < int(size)) {
      mask[std::size_t(ind)] = false;
    }
  }
  return mask;
}

// Not a member of Kept, so that an element of the expansion over ks does not
// look the specialization on the pack up again.
template<auto& mask>
struct KeptIndicesOf {
  static constexpr std::size_t count = countKept(mask);
  static constexpr std::array<int, count> indices = keptIndices<count>(mask);
};

template<auto& mask,
         class Ks = std::make_index_sequence<KeptIndicesOf<mask>::count>>
struct Kept;

template<auto& mask, std::size_t... ks>
struct Kept<mask, std::index_sequence<ks...>> {
  template<template<int...> class Make>
  using Apply = Make<KeptIndicesOf<mask>::indices[ks]...>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// isTotallyOrdered, isSortable, Entry, sortedEntries, equalRange, areUnique,
// firstOccurrences, remainderMask
//--------------------------------------------------------------------------------
// The values of a totally ordered type, where < is a total order and == is
// the identity, are sorted with their indices once per list, so that a query
// on the list is a binary search made by the constant evaluator, not
// instantiations over the elements. float and double are sorted too, for the
// queries by ==: 0.0 and -0.0 are equal, and NaN, equal to nothing, is sorted
// after the other values and never found. They are not totally ordered.

namespace detail {

template<class T>
constexpr bool isTotallyOrdered =
    (std::is_integral_v<T> || std::is_enum_v<T>) &&
    sizeof(T) <= sizeof(unsigned long long);

template<class T>
constexpr bool isSortable =
    isTotallyOrdered<T> || EXT_IS_SAME(T, float) || EXT_IS_SAME(T, double);

template<class T>
struct Entry {
  T value;
  int index;
};

// Increasing with the value.
template<class T>
constexpr unsigned long long orderKey(T x) noexcept {
  if constexpr (std::is_enum_v<T>) {
    return orderKey(static_cast<std::underlying_type_t<T>>(x));
  } else if constexpr (std::is_floating_point_v<T>) {
    if (x != x) {
      return ~0ULL;
    }
    if (x == T{0}) {
      return 1ULL << 63;
    }
    const auto bits = std::bit_cast<unsigned long long>(double(x));
    return bits >> 63 ? ~bits : bits | (1ULL << 63);
  } else if constexpr (std::is_signed_v<T>) {
    return static_cast<unsigned long long>(static_cast<long long>(x)) ^
           (1ULL << 63);
  } else {
    return static_cast<unsigned long long>(x);
  }
}

// Sorted by value, and by index among equal values. A radix sort over the
// bytes of the distance from the least key: the number of its steps is linear,
// so that a long list stays within the limit of the steps of the constant
// evaluator. Built-in arrays, since every call of std::array::operator[] is
// counted as steps too. With selected, only the selected values are sorted,
// into the first entries.
template<class T, std::size_t n>
constexpr std::array<Entry<T>, n> sortedEntries(
    const std::array<T, n>& values,
    const std::array<bool, n>* selected = nullptr) noexcept {
  const std::array<T, n> vs = values;
  std::array<bool, n> chosen{};
  if (selected != nullptr) {
    chosen = *selected;
  }
  unsigned long long keys[n + 1]{};
  std::size_t orders[2][n + 1]{};
  std::size_t* order = orders[0];
  std::size_t* buffer = orders[1];
  unsigned long long least = ~0ULL;
  unsigned long long greatest = 0;
  std::size_t size = 0;
  for (std::size_t i = 0; i < n; ++i) {
    if (selected == nullptr || chosen[i]) {
      const unsigned long long key = orderKey(vs[i]);
      keys[i] = key;
      order[size++] = i;
      least = key < least ? key : least;
      greatest = key > greatest ? key : greatest;
    }
  }
  const unsigned long long span = size != 0 ? greatest - least : 0;
  for (int shift = 0; shift < 64 && (span >> shift) != 0; shift += 8) {
    std::size_t starts[257]{};
    for (std::size_t i = 0; i < size; ++i) {
      ++starts[(((keys[order[i]] - least) >> shift) & 255) + 1];
    }
    for (std::size_t digit = 0; digit < 256; ++digit) {
      starts[digit + 1] += starts[digit];
    }
    for (std::size_t i = 0; i < size; ++i) {
      buffer[starts[((keys[order[i]] - least) >> shift) & 255]++] = order[i];
    }
    std::size_t* const sorted = buffer;
    buffer = order;
    order = sorted;
  }
  std::array<Entry<T>, n> entries{};
  for (std::size_t i = 0; i < size; ++i) {
    entries[i] = {vs[order[i]], int(order[i])};
  }
  return entries;
}

struct Range {
  std::size_t begin;
  std::size_t end;
};

// The positions of the entries equal to x among the first size ones.
template<class T, std::size_t n, class U>
constexpr Range equalRange(const std::array<Entry<T>, n>& entries, const U& x,
                           std::size_t size = n) noexcept {
  if constexpr (EXT_IS_SAME(T, U)) {
    std::size_t begin = 0;
    std::size_t end = size;
    if constexpr (std::is_floating_point_v<T>) {
      if (x != x) {
        return {0, 0};
      }
      while (begin < end) {
        std::size_t middle = begin + (end - begin) / 2;
        if (entries[middle].value == entries[middle].value) {
          begin = middle + 1;
        } else {
          end = middle;
        }
      }
      size = begin;
      begin = 0;
    }
    while (begin < end) {
      std::size_t middle = begin + (end - begin) / 2;
      if (entries[middle].value < x) {
        begin = middle + 1;
      } else {
        end = middle;
      }
    }
    std::size_t last = begin;
    end = size;
    while (last < end) {
      std::size_t middle = last + (end - last) / 2;
      if (x < entries[middle].value) {
        end = middle;
      } else {
        last = middle + 1;
      }
    }
    return {begin, last};
  } else {
    return {0, 0};
  }
}

struct Occurrence {
  int count;
  int first;
  int last;
};

// The number of the entries equal to x among the first size ones, and the
// least and the greatest index among them, or -1.
template<class T, std::size_t n, class U>
constexpr Occurrence occurrenceOf(const std::array<Entry<T>, n>& entries,
                                  const U& x, std::size_t size = n) noexcept {
  const Range range = equalRange(entries, x, size);
  if (range.begin == range.end) {
    return {0, -1, -1};
  }
  return {int(range.end - range.begin), entries[range.begin].index,
          entries[range.end - 1].index};
}

template<class T, std::size_t n>
constexpr bool areUnique(const std::array<Entry<T>, n>& sorted,
                         std::size_t size = n) noexcept {
  const std::array<Entry<T>, n> entries = sorted;
  for (std::size_t k = 1; k < size; ++k) {
    if (entries[k - 1].value == entries[k].value) {
      return false;
    }
  }
  return true;
}

// The mask of the first occurrences of the values.
template<class T, std::size_t n>
constexpr std::array<bool, n + 1> firstOccurrences(
    const std::array<Entry<T>, n>& sorted, std::size_t size = n) noexcept {
  const std::array<Entry<T>, n> entries = sorted;
  std::array<bool, n + 1> mask{};
  for (std::size_t k = 0; k < size; ++k) {
    if (k == 0 || entries[k - 1].value != entries[k].value) {
      mask[std::size_t(entries[k].index)] = true;
    }
  }
  return mask;
}

// The mask of the elements left after the removal of the first k occurrences
// of every value, where k is the number of its occurrences in removed.
template<class T, std::size_t n, std::size_t m>
constexpr std::array<bool, n + 1> remainderMask(
    const std::array<Entry<T>, n>& sortedEntries,
    const std::array<Entry<T>, m>& sortedRemoved) noexcept {
  const std::array<Entry<T>, n> entries = sortedEntries;
  const std::array<Entry<T>, m> removed = sortedRemoved;
  std::array<bool, n + 1> mask{};
  std::size_t j = 0;
  for (std::size_t k = 0; k < n; ++k) {
    while (j < m && removed[j].value < entries[k].value) {
      ++j;
    }
    bool isRemoved = j < m && removed[j].value == entries[k].value;
    mask[std::size_t(entries[k].index)] = !isRemoved;
    j += isRemoved;
  }
  return mask;
}
} // namespace detail
//--------------------------------------------------------------------------------
// indexOfFirstEqual, indexOfLastEqual, countEqual
//--------------------------------------------------------------------------------
// For the values that are not sorted: a query is a loop of the constant
// evaluator over the values of the list, made once per list, not an
// instantiation over the elements. Only the selected values are compared.

namespace detail {

template<class T, std::size_t n>
constexpr int indexOfFirstEqual(const std::array<T, n>& values, const T& x,
                                const std::array<bool, n>* selected = nullptr) {
  const std::array<T, n> vs = values;
  std::array<bool, n> chosen{};
  if (selected != nullptr) {
    chosen = *selected;
  }
  for (std::size_t i = 0; i < n; ++i) {
    if ((selected == nullptr || chosen[i]) && vs[i] == x) {
      return int(i);
    }
  }
  return -1;
}

template<class T, std::size_t n>
constexpr int indexOfLastEqual(const std::array<T, n>& values, const T& x,
                               const std::array<bool, n>* selected = nullptr) {
  const std::array<T, n> vs = values;
  std::array<bool, n> chosen{};
  if (selected != nullptr) {
    chosen = *selected;
  }
  for (std::size_t i = n; i > 0; --i) {
    if ((selected == nullptr || chosen[i - 1]) && vs[i - 1] == x) {
      return int(i - 1);
    }
  }
  return -1;
}

template<class T, std::size_t n>
constexpr int countEqual(const std::array<T, n>& values, const T& x,
                         const std::array<bool, n>* selected = nullptr) {
  const std::array<T, n> vs = values;
  std::array<bool, n> chosen{};
  if (selected != nullptr) {
    chosen = *selected;
  }
  int count = 0;
  for (std::size_t i = 0; i < n; ++i) {
    count += (selected == nullptr || chosen[i]) && vs[i] == x;
  }
  return count;
}
} // namespace detail
//--------------------------------------------------------------------------------
// stableOrder, MergeSortedOrder, Ordered
//--------------------------------------------------------------------------------
// A sort finds the order of the indices of the elements, and a list picks its
// elements in it. The values of one type compared by a call are sorted by the
// constant evaluator. Otherwise, the halves are sorted and merged, where
// Before<i, j>::value tells whether the element i goes before the element j,
// and the place of an element in the merge is found by a binary search in the
// other half: O(N log^2 N) instantiations of Before, not N^2. Both are stable.

namespace detail {

template<class T, std::size_t n, class Less>
constexpr std::array<int, n> stableOrder(const std::array<T, n>& values,
                                         Less less) {
  const std::array<T, n> vs = values;
  int orders[2][n + 1]{};
  int* order = orders[0];
  int* buffer = orders[1];
  for (std::size_t i = 0; i < n; ++i) {
    order[i] = int(i);
  }
  for (std::size_t width = 1; width < n; width *= 2) {
    for (std::size_t begin = 0; begin < n; begin += 2 * width) {
      const std::size_t middle = begin + width < n ? begin + width : n;
      const std::size_t end = middle + width < n ? middle + width : n;
      std::size_t left = begin;
      std::size_t right = middle;
      std::size_t k = begin;
      while (left < middle && right < end) {
        buffer[k++] = less(vs[std::size_t(order[right])],
                           vs[std::size_t(order[left])])
                          ? order[right++]
                          : order[left++];
      }
      while (left < middle) {
        buffer[k++] = order[left++];
      }
      while (right < end) {
        buffer[k++] = order[right++];
      }
    }
    int* const merged = buffer;
    buffer = order;
    order = merged;
  }
  std::array<int, n> result{};
  for (std::size_t i = 0; i < n; ++i) {
    result[i] = order[i];
  }
  return result;
}

// The orders are passed as the classes holding them, not as references to
// them: the name of a reference argument contains the names of all the merges
// below, and gcc builds such names for the debug information.

// The number of the elements of Sorted::order in [lo, hi) that go before x.
template<template<int, int> class Before, class Sorted, int x, int lo, int hi>
struct CountBefore
    : std::conditional_t<
          bool(Before<Sorted::order[lo + (hi - lo) / 2], x>::value),
          CountBefore<Before, Sorted, x, lo + (hi - lo) / 2 + 1, hi>,
          CountBefore<Before, Sorted, x, lo, lo + (hi - lo) / 2>> {};

template<template<int, int> class Before, class Sorted, int x, int lo>
struct CountBefore<Before, Sorted, x, lo, lo> : Values::Int_t<lo> {};

// The number of the elements of Sorted::order in [lo, hi) that do not go
// after x.
template<template<int, int> class Before, class Sorted, int x, int lo, int hi>
struct CountNotAfter
    : std::conditional_t<
          !bool(Before<x, Sorted::order[lo + (hi - lo) / 2]>::value),
          CountNotAfter<Before, Sorted, x, lo + (hi - lo) / 2 + 1, hi>,
          CountNotAfter<Before, Sorted, x, lo, lo + (hi - lo) / 2>> {};

template<template<int, int> class Before, class Sorted, int x, int lo>
struct CountNotAfter<Before, Sorted, x, lo, lo> : Values::Int_t<lo> {};

// An element of Left::order precedes the equal ones of Right::order.
template<template<int, int> class Before, class Left, class Right,
         class LeftKs = std::make_index_sequence<Left::order.size()>,
         class RightKs = std::make_index_sequence<Right::order.size()>>
struct MergedOrder;

template<template<int, int> class Before, class Left, class Right,
         std::size_t... ls, std::size_t... rs>
struct MergedOrder<Before, Left, Right, std::index_sequence<ls...>,
                   std::index_sequence<rs...>> {
  static constexpr int leftSize = int(sizeof...(ls));
  static constexpr int rightSize = int(sizeof...(rs));
  static constexpr std::array<int, sizeof...(ls) + sizeof...(rs)> order = [] {
    constexpr int leftPlaces[] = {
        int(ls) + CountBefore<Before, Right, Left::order[ls], 0,
                              rightSize>::value...,
        0};
    constexpr int rightPlaces[] = {
        int(rs) + CountNotAfter<Before, Left, Right::order[rs], 0,
                                leftSize>::value...,
        0};
    const std::array<int, sizeof...(ls)> lefts = Left::order;
    const std::array<int, sizeof...(rs)> rights = Right::order;
    std::array<int, sizeof...(ls) + sizeof...(rs)> result{};
    for (int k = 0; k < leftSize; ++k) {
      result[std::size_t(leftPlaces[k])] = lefts[std::size_t(k)];
    }
    for (int k = 0; k < rightSize; ++k) {
      result[std::size_t(rightPlaces[k])] = rights[std::size_t(k)];
    }
    return result;
  }();
};

// The order of the indices in [begin, end).
template<template<int, int> class Before, int begin, int end,
         bool isLeaf = (end - begin <= 1)>
struct MergeSortedOrder
    : MergedOrder<Before,
                  MergeSortedOrder<Before, begin, begin + (end - begin) / 2>,
                  MergeSortedOrder<Before, begin + (end - begin) / 2, end>> {};

template<template<int, int> class Before, int begin, int end>
struct MergeSortedOrder<Before, begin, end, true> {
  static constexpr std::array<int, end - begin> order = [] {
    std::array<int, end - begin> result{};
    if constexpr (end > begin) {
      result[0] = begin;
    }
    return result;
  }();
};

template<auto& order, class Ks = std::make_index_sequence<order.size()>>
struct Ordered;

template<auto& order, std::size_t... ks>
struct Ordered<order, std::index_sequence<ks...>> {
  template<template<int...> class Make>
  using Apply = Make<order[ks]...>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// allOfCalls, anyOfCalls
//--------------------------------------------------------------------------------
// As allOf and anyOf, but the conditions are calls, made in order up to the
// first decisive one, as || and && do: a later call MAY be no constant
// expression. The callers pass {&returnTrue, calls...} or
// {&returnFalse, calls...}.

namespace detail {

using Call = bool (*)();

constexpr bool returnTrue() noexcept {
  return true;
}

constexpr bool returnFalse() noexcept {
  return false;
}

template<std::size_t n>
constexpr bool allOfCalls(const Call (&calls)[n]) {
  for (Call call : calls) {
    if (!call()) {
      return false;
    }
  }
  return true;
}

template<std::size_t n>
constexpr bool anyOfCalls(const Call (&calls)[n]) {
  for (Call call : calls) {
    if (call()) {
      return true;
    }
  }
  return false;
}

// P(e) for a predicate given as a value.
template<auto P, auto e>
constexpr bool callF() {
  return bool(P(e));
}

// P()(e) for a predicate given as a class.
template<class P, auto e>
constexpr bool callC() {
  return bool(P()(e));
}
} // namespace detail
//--------------------------------------------------------------------------------
// And, And2
//--------------------------------------------------------------------------------
// And takes computed values and has no depth limit. And_w reads W::value only
// up to the first false one, so the later wrappers MAY be ill-formed then;
// for that it substitutes one alias per wrapper, and gcc counts each one
// against the depth of template instantiation.

namespace detail {

// Res is the wrapper read last.
template<bool readNext>
struct AndStep {
  template<class Res, class... Ws>
  using type = Res;
};

template<>
struct AndStep<true> {
  template<class Res, class W, class... Ws>
  using type = typename AndStep<bool(W::value) &&
                                sizeof...(Ws) != 0>::template type<W, Ws...>;
};

template<class... Ws>
using AndOf = typename AndStep<sizeof...(Ws) != 0>::template type<Bool_t<true>,
                                                                  Ws...>;
} // namespace detail

template<class... Ws>
struct And_w : detail::AndOf<Ws...> {};

template<class... Ws>
constexpr bool And_u = bool(detail::AndOf<Ws...>::value);

template<bool... Cs>
constexpr bool And = detail::allOf({true, Cs...});

template<bool... Cs>
struct And_t : Bool_t<And<Cs...>> {};

template<class W1, class W2>
struct And2_w : detail::AndOf<W1, W2> {};

template<class W1, class W2>
constexpr bool And2_u = And_u<W1, W2>;

template<bool c1, bool c2>
struct And2_t : Bool_t<And<c1, c2>> {};

template<bool c1, bool c2>
constexpr bool And2 = And<c1, c2>;
//--------------------------------------------------------------------------------
// Or, Or2
//--------------------------------------------------------------------------------
// Or takes computed values and has no depth limit. Or_w reads W::value only
// up to the first true one, so the later wrappers MAY be ill-formed then;
// for that it substitutes one alias per wrapper, and gcc counts each one
// against the depth of template instantiation.

namespace detail {

// Res is the wrapper read last.
template<bool readNext>
struct OrStep {
  template<class Res, class... Ws>
  using type = Res;
};

template<>
struct OrStep<true> {
  template<class Res, class W, class... Ws>
  using type = typename OrStep<!bool(W::value) &&
                               sizeof...(Ws) != 0>::template type<W, Ws...>;
};

template<class... Ws>
using OrOf = typename OrStep<sizeof...(Ws) != 0>::template type<Bool_t<false>,
                                                                Ws...>;
} // namespace detail

template<class... Ws>
struct Or_w : detail::OrOf<Ws...> {};

template<class... Ws>
constexpr bool Or_u = bool(detail::OrOf<Ws...>::value);

template<bool... Cs>
constexpr bool Or = detail::anyOf({false, Cs...});

template<bool... Cs>
struct Or_t : Bool_t<Or<Cs...>> {};

template<class W1, class W2>
struct Or2_w : detail::OrOf<W1, W2> {};

template<class W1, class W2>
constexpr bool Or2_u = Or_u<W1, W2>;

template<bool c1, bool c2>
struct Or2_t : Bool_t<Or<c1, c2>> {};

template<bool c1, bool c2>
constexpr bool Or2 = Or<c1, c2>;
//--------------------------------------------------------------------------------
// Not
//--------------------------------------------------------------------------------

template<class W>
struct Not_w : Bool_t<!bool(W::value)> {};

template<class W>
constexpr bool Not_u = !bool(W::value);

template<bool C>
constexpr bool Not = !C;

template<bool C>
struct Not_t : Bool_t<Not<C>> {};
//--------------------------------------------------------------------------------
// Imply
//--------------------------------------------------------------------------------
// Imply_w reads W2::value only if W1::value is true, so W2 MAY be ill-formed
// otherwise.

// A => B
template<class W1, class W2>
struct Imply_w : detail::Selected<bool(W1::value), W2, Bool_t<true>> {};

template<class W1, class W2>
constexpr bool Imply_u =
    bool(detail::Selected<bool(W1::value), W2, Bool_t<true>>::value);

// A => B
template<bool A, bool B>
constexpr bool Imply = !A || B;

template<bool A, bool B>
struct Imply_t : Bool_t<Imply<A, B>> {};
//--------------------------------------------------------------------------------
// Equiv
//--------------------------------------------------------------------------------

// A <=> B
template<class W1, class W2>
struct Equiv_w : Bool_t<(bool(W1::value) == bool(W2::value))> {};

template<class W1, class W2>
constexpr bool Equiv_u = bool(W1::value) == bool(W2::value);

// A <=> B
template<bool A, bool B>
constexpr bool Equiv = A == B;

template<bool A, bool B>
struct Equiv_t : Bool_t<Equiv<A, B>> {};
//--------------------------------------------------------------------------------
// areSame2
//--------------------------------------------------------------------------------

template<class T1, class T2>
constexpr bool areSame2 = EXT_IS_SAME(T1, T2);

template<class T1, class T2>
struct areSame2_t : Bool_t<EXT_IS_SAME(T1, T2)> {};

template<class W1, class W2>
struct areSame2_w
    : Bool_t<EXT_IS_SAME(typename W1::type, typename W2::type)> {};

template<class W1, class W2>
constexpr bool areSame2_u =
    EXT_IS_SAME(typename W1::type, typename W2::type);
//--------------------------------------------------------------------------------
// areSame
//--------------------------------------------------------------------------------

namespace detail {

template<class... Ts>
constexpr bool allSame = true;

template<class T1, class... Ts>
constexpr bool allSame<T1, Ts...> = And<EXT_IS_SAME(T1, Ts)...>;
} // namespace detail

template<class... Ts>
struct areSame_t : Bool_t<detail::allSame<Ts...>> {};

template<class... Ts>
constexpr bool areSame = detail::allSame<Ts...>;

template<class... Ws>
struct areSame_w : Bool_t<detail::allSame<typename Ws::type...>> {};

template<class... Ws>
constexpr bool areSame_u = detail::allSame<typename Ws::type...>;
//--------------------------------------------------------------------------------
// isLess, isNotLess, isGreater, isNotGreater, areEqualValues
//--------------------------------------------------------------------------------

template<class W1, class W2>
struct isLess_w : Bool_t<(W1::value < W2::value)> {};

template<class W1, class W2>
constexpr bool isLess_u = (W1::value < W2::value);

template<auto A, auto B>
struct isLess_t : Bool_t<(A < B)> {};

template<auto A, auto B>
constexpr bool isLess = (A < B);

template<class W1, class W2>
struct isNotLess_w : Bool_t<(W1::value >= W2::value)> {};

template<class W1, class W2>
constexpr bool isNotLess_u = (W1::value >= W2::value);

template<auto A, auto B>
struct isNotLess_t : Bool_t<(A >= B)> {};

template<auto A, auto B>
constexpr bool isNotLess = (A >= B);

template<class W1, class W2>
struct isGreater_w : Bool_t<(W1::value > W2::value)> {};

template<class W1, class W2>
constexpr bool isGreater_u = (W1::value > W2::value);

template<auto A, auto B>
struct isGreater_t : Bool_t<(A > B)> {};

template<auto A, auto B>
constexpr bool isGreater = (A > B);

template<class W1, class W2>
struct isNotGreater_w : Bool_t<(W1::value <= W2::value)> {};

template<class W1, class W2>
constexpr bool isNotGreater_u = (W1::value <= W2::value);

template<auto A, auto B>
struct isNotGreater_t : Bool_t<(A <= B)> {};

template<auto A, auto B>
constexpr bool isNotGreater = (A <= B);

template<class W1, class W2>
struct areEqualValues_w : Bool_t<(W1::value == W2::value)> {};

template<class W1, class W2>
constexpr bool areEqualValues_u = (W1::value == W2::value);

template<auto A, auto B>
struct areEqualValues_t : Bool_t<(A == B)> {};

template<auto A, auto B>
constexpr bool areEqualValues = (A == B);
//--------------------------------------------------------------------------------
// JoinLists: the join of a pack of lists for TL, EL and AL
//--------------------------------------------------------------------------------

namespace detail {
// No list is picked from the pack by an index: an index costs the whole pack,
// so picking every list costs the square of the count.
template<class... Ls>
struct ListPack {};

template<template<class, class> class Merge2, class... Ls>
struct JoinFew;

template<template<class, class> class Merge2, class L1>
struct JoinFew<Merge2, L1> {
  using type = L1;
};

template<template<class, class> class Merge2, class L1, class L2>
struct JoinFew<Merge2, L1, L2> {
  using type = Merge2<L1, L2>;
};

template<template<class, class> class Merge2, class L1, class L2, class L3>
struct JoinFew<Merge2, L1, L2, L3> {
  using type = Merge2<Merge2<L1, L2>, L3>;
};

template<template<class, class> class Merge2, class L1, class L2, class L3,
         class L4>
struct JoinFew<Merge2, L1, L2, L3, L4> {
  using type = Merge2<Merge2<L1, L2>, Merge2<L3, L4>>;
};

// Every four lists are merged into one of Done, and then Done is joined, so
// that an element is copied about log2(count) times.
template<template<class, class> class Merge2, class Done, class... Ls>
struct JoinByFours;

template<template<class, class> class Merge2, class... Ds, class L1, class L2,
         class L3, class L4, class L5, class... Ls>
struct JoinByFours<Merge2, ListPack<Ds...>, L1, L2, L3, L4, L5, Ls...>
    : JoinByFours<Merge2,
                  ListPack<Ds..., Merge2<Merge2<L1, L2>, Merge2<L3, L4>>>,
                  L5, Ls...> {};

template<template<class, class> class Merge2, class... Ds, class... Ls>
  requires(sizeof...(Ls) <= 4)
struct JoinByFours<Merge2, ListPack<Ds...>, Ls...>
    : JoinFew<Merge2, Ds..., typename JoinFew<Merge2, Ls...>::type> {};

template<template<class, class> class Merge2, class L1, class L2, class L3,
         class L4, class L5, class... Ls>
struct JoinFew<Merge2, L1, L2, L3, L4, L5, Ls...>
    : JoinByFours<Merge2, ListPack<>, L1, L2, L3, L4, L5, Ls...> {};

// JoinByFours passes the rest of the pack at every step, so many lists are
// joined by levels instead, each one pass over the pack: at the level of a
// step, the list at every multiple of 2 * step absorbs the list at the step
// after it, and the other lists are left as they are.
constexpr std::size_t joinByFoursCount = 256;

template<std::size_t>
using SkippedPtr = const void*;

template<std::size_t, class T>
using Repeat = T;

template<class T>
struct PackBox {};

template<class Indices>
struct SkipLists;

template<std::size_t... skipped>
struct SkipLists<std::index_sequence<skipped...>> {
  template<class... Rest>
  static ListPack<Rest...> rest(SkippedPtr<skipped>..., PackBox<Rest>*...);
};

template<bool isAbsorbing, template<class, class> class Merge2>
struct Absorb {
  template<class Kept, class Absorbed>
  using type = Kept;
};

template<template<class, class> class Merge2>
struct Absorb<true, Merge2> {
  template<class Kept, class Absorbed>
  using type = Merge2<Kept, Absorbed>;
};

// count is a parameter: sizeof...(Ls) inside the expansion costs clang the
// whole pack per list, and a static member of JoinLevel costs gcc as much.
template<std::size_t step, std::size_t count,
         template<class, class> class Merge2, class Lists, class Shifted,
         class Indices>
struct JoinLevel;

template<std::size_t step, std::size_t count,
         template<class, class> class Merge2, class... Ls, class... Ss,
         std::size_t... is>
struct JoinLevel<step, count, Merge2, ListPack<Ls...>, ListPack<Ss...>,
                 std::index_sequence<is...>> {
  using type = ListPack<typename Absorb<
      is % (2 * step) == 0 && is + step < count,
      Merge2>::template type<Ls, Ss>...>;
};

template<std::size_t step, template<class, class> class Merge2, class Lists,
         class Steps = std::make_index_sequence<step>>
struct JoinByLevels;

template<std::size_t step, template<class, class> class Merge2, class... Ls,
         std::size_t... steps>
  requires(step < sizeof...(Ls))
struct JoinByLevels<step, Merge2, ListPack<Ls...>,
                    std::index_sequence<steps...>> {
  using Shifted = decltype(SkipLists<std::index_sequence<steps...>>::rest(
      static_cast<PackBox<Ls>*>(nullptr)...,
      static_cast<PackBox<Repeat<steps, void>>*>(nullptr)...));
  using Level =
      typename JoinLevel<step, sizeof...(Ls), Merge2, ListPack<Ls...>,
                         Shifted, std::index_sequence_for<Ls...>>::type;
  using type = typename JoinByLevels<2 * step, Merge2, Level>::type;
};

template<std::size_t step, template<class, class> class Merge2, class L,
         class... Ls, std::size_t... steps>
  requires(step > sizeof...(Ls))
struct JoinByLevels<step, Merge2, ListPack<L, Ls...>,
                    std::index_sequence<steps...>> {
  using type = L;
};

template<template<class, class> class Merge2, class... Ls>
using JoinLists = typename std::conditional_t<
    (sizeof...(Ls) <= joinByFoursCount), JoinFew<Merge2, Ls...>,
    JoinByLevels<1, Merge2, ListPack<Ls...>>>::type;
} // namespace detail
} // namespace Logic
} // namespace ext
