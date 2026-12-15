#pragma once
#include "Builtins.h"
#include "ValuesBasic.h"

#include <bit>
#include <cstddef>
#include <type_traits>
#include <utility>

namespace ext {
namespace Logic {
namespace detail {
// std::array without <array>: including it costs as much as all the other
// standard headers of the list headers together.
template<class T, std::size_t n>
struct Array {
  T elems[n];

  constexpr T& operator[](std::size_t i) noexcept { return elems[i]; }
  constexpr const T& operator[](std::size_t i) const noexcept {
    return elems[i];
  }
  constexpr const T& front() const noexcept { return elems[0]; }
  constexpr const T& back() const noexcept { return elems[n - 1]; }
  static constexpr std::size_t size() noexcept { return n; }
  constexpr T* begin() noexcept { return elems; }
  constexpr const T* begin() const noexcept { return elems; }
  constexpr T* end() noexcept { return elems + n; }
  constexpr const T* end() const noexcept { return elems + n; }
  constexpr T* data() noexcept { return elems; }
  constexpr const T* data() const noexcept { return elems; }
};

template<class T>
struct Array<T, 0> {
  constexpr T& operator[](std::size_t i) const noexcept { return begin()[i]; }
  static constexpr std::size_t size() noexcept { return 0; }
  constexpr T* begin() const noexcept { return nullptr; }
  constexpr T* end() const noexcept { return nullptr; }
  constexpr T* data() const noexcept { return nullptr; }
};
} // namespace detail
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
// allOf, anyOf, countOf, indexOfFirst, indexOfLast, foldLeft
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

// op(...op(op(xs[0], xs[1]), xs[2])..., xs[n - 1]), where op returns T.
template<class Op, class T, std::size_t n>
constexpr T foldLeft(Op op, const T (&xs)[n]) {
  T folded = xs[0];
  for (std::size_t i = 1; i < n; ++i) {
    folded = op(folded, xs[i]);
  }
  return folded;
}
} // namespace detail
//--------------------------------------------------------------------------------
// countKept, keptIndices, cutMask, CutMaskOf, Kept
//--------------------------------------------------------------------------------
// A mask is a constexpr Array<bool, n> whose last element is false, so
// that it is never empty. Kept<mask> gives the positions of its true elements,
// found by a loop: a list picks its elements at them without recursion.
//
// gcc reads an element of a static constexpr array in time linear in the size
// of the array: a loop over a whole array given by reference reads a local
// copy of it instead.

namespace detail {

template<std::size_t n>
constexpr std::size_t countKept(const Array<bool, n>& mask) noexcept {
  const Array<bool, n> keeps = mask;
  std::size_t count = 0;
  for (bool keep : keeps) {
    count += keep;
  }
  return count;
}

template<std::size_t count, std::size_t n>
constexpr Array<int, count> keptIndices(const Array<bool, n>& mask) noexcept {
  const Array<bool, n> keeps = mask;
  Array<int, count> indices{};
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
constexpr Array<bool, size + 1> cutMask() noexcept {
  Array<bool, size + 1> mask{};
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

template<std::size_t size, int... inds>
struct CutMaskOf {
  static constexpr auto value = cutMask<size, inds...>();
};

// Named after its elements, not after a type list: gcc mangles the name of
// every mask, in time quadratic in the number of types it contains.
template<bool... keeps>
struct MaskOf {
  static constexpr Array<bool, sizeof...(keeps) + 1> value = {keeps..., false};
};

// Not a member of Kept, so that an element of the expansion over ks does not
// look the specialization on the pack up again.
template<auto& mask>
struct KeptIndicesOf {
  static constexpr std::size_t count = countKept(mask);
  static constexpr Array<int, count> indices = keptIndices<count>(mask);
};

// The indices are a template argument, not a static member read per index:
// gcc reads an element of a static array in time linear in its size, and
// clang emits the member again for every read when generating code.
template<auto indices, class Ks = std::make_index_sequence<indices.size()>>
struct KeptAt;

template<auto indices, std::size_t... ks>
struct KeptAt<indices, std::index_sequence<ks...>> {
  template<template<int...> class Make>
  using Apply = Make<indices[ks]...>;
};

template<auto& mask>
struct Kept : KeptAt<KeptIndicesOf<mask>::indices> {};
} // namespace detail
//--------------------------------------------------------------------------------
// isTotallyOrdered, isSortable, Entry, sortedEntries, equalRange, areUnique,
// firstOccurrences, remainderMask, firstIndices, groupedRemoved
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

template<bool isFloat, class T, T... Es>
struct AreFiniteValues : Bool_t<true> {};

template<class T, T... Es>
struct AreFiniteValues<true, T, Es...> : Bool_t<((Es == Es) && ...)> {};

template<auto E0, auto... Es>
constexpr bool areFiniteAutoValuesNonEmpty() {
  if constexpr (!std::is_floating_point_v<decltype(E0)>) {
    return true;
  } else {
    return ((E0 == E0) && ... && (Es == Es));
  }
}

template<auto... Es>
constexpr bool areFiniteAutoValues() {
  if constexpr (sizeof...(Es) == 0) {
    return true;
  } else {
    return areFiniteAutoValuesNonEmpty<Es...>();
  }
}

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
// evaluator. Built-in arrays, since every call of Array::operator[] is
// counted as steps too. With selected, only the selected values are sorted,
// into the first entries.
template<class T, std::size_t n>
constexpr Array<Entry<T>, n>
sortedEntries(const Array<T, n>& values,
              const Array<bool, n>* selected = nullptr) noexcept {
  const Array<T, n> vs = values;
  Array<bool, n> chosen{};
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
  Array<Entry<T>, n> entries{};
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
constexpr Range equalRange(const Array<Entry<T>, n>& entries, const U& x,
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
constexpr Occurrence occurrenceOf(const Array<Entry<T>, n>& entries, const U& x,
                                  std::size_t size = n) noexcept {
  const Range range = equalRange(entries, x, size);
  if (range.begin == range.end) {
    return {0, -1, -1};
  }
  return {int(range.end - range.begin), entries[range.begin].index,
          entries[range.end - 1].index};
}

template<class T, std::size_t n>
constexpr bool areUnique(const Array<Entry<T>, n>& sorted,
                         std::size_t size = n) noexcept {
  const Array<Entry<T>, n> entries = sorted;
  for (std::size_t k = 1; k < size; ++k) {
    if (entries[k - 1].value == entries[k].value) {
      return false;
    }
  }
  return true;
}

// The mask of the first occurrences of the values.
template<class T, std::size_t n>
constexpr Array<bool, n + 1> firstOccurrences(const Array<Entry<T>, n>& sorted,
                                              std::size_t size = n) noexcept {
  const Array<Entry<T>, n> entries = sorted;
  Array<bool, n + 1> mask{};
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
constexpr Array<bool, n + 1>
remainderMask(const Array<Entry<T>, n>& sortedEntries,
              const Array<Entry<T>, m>& sortedRemoved) noexcept {
  const Array<Entry<T>, n> entries = sortedEntries;
  const Array<Entry<T>, m> removed = sortedRemoved;
  Array<bool, n + 1> mask{};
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

// The index of the first occurrence of the value of every element.
template<class T, std::size_t n>
constexpr Array<int, n>
firstIndices(const Array<Entry<T>, n>& sorted) noexcept {
  const Array<Entry<T>, n> entries = sorted;
  Array<int, n> firsts{};
  int first = 0;
  for (std::size_t k = 0; k < n; ++k) {
    if (k == 0 || entries[k - 1].value != entries[k].value) {
      first = entries[k].index;
    }
    firsts[std::size_t(entries[k].index)] = first;
  }
  return firsts;
}

// The positions of the elements removed by a remainder mask, ordered by the
// first occurrences of their values, given by firsts, and then by position.
template<std::size_t count, std::size_t n>
constexpr Array<int, count>
groupedRemoved(const Array<int, n>& firstsOf,
               const Array<bool, n + 1>& remainder) noexcept {
  const Array<int, n> firsts = firstsOf;
  const Array<bool, n + 1> mask = remainder;
  int heads[n + 1]{};
  int tails[n + 1]{};
  int nexts[n + 1]{};
  for (std::size_t i = 0; i < n; ++i) {
    if (!mask[i]) {
      const std::size_t first = std::size_t(firsts[i]);
      if (heads[first] == 0) {
        heads[first] = int(i) + 1;
      } else {
        nexts[std::size_t(tails[first]) - 1] = int(i) + 1;
      }
      tails[first] = int(i) + 1;
    }
  }
  Array<int, count> result{};
  std::size_t k = 0;
  for (std::size_t first = 0; first < n; ++first) {
    for (int i = heads[first]; i != 0; i = nexts[std::size_t(i) - 1]) {
      result[k++] = i - 1;
    }
  }
  return result;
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
constexpr int indexOfFirstEqual(const Array<T, n>& values, const T& x,
                                const Array<bool, n>* selected = nullptr) {
  const Array<T, n> vs = values;
  Array<bool, n> chosen{};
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
constexpr int indexOfLastEqual(const Array<T, n>& values, const T& x,
                               const Array<bool, n>* selected = nullptr) {
  const Array<T, n> vs = values;
  Array<bool, n> chosen{};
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
constexpr int countEqual(const Array<T, n>& values, const T& x,
                         const Array<bool, n>* selected = nullptr) {
  const Array<T, n> vs = values;
  Array<bool, n> chosen{};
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
// mergedRuns, LessF, LessC, StableOrder, SortedByValues, SortedBy, Order,
// Ordered
//--------------------------------------------------------------------------------
// A sort finds the order of the indices of the elements, and a list picks its
// elements in it. The values of one type compared by a call are sorted by the
// constant evaluator, by a merge sort in several evaluations: each one merges
// for about 2^16 comparisons, as clang allows 1048576 steps to an evaluation
// and gcc 33554432 operations. Otherwise, Before<i, j>::value tells whether the
// element i goes before the element j: short ranges compare all their pairs,
// longer ones merge their sorted halves, and the place of an element of the
// left half is searched in the right half from the place of the previous one:
// O(N log N) instantiations of Before for most lists, O(N log^2 N) at worst,
// not N^2. Both are stable.

namespace detail {

constexpr std::size_t comparisonsPerEvaluation = std::size_t(1) << 16;

// The element n of runs is the width of the runs of the order in runs that
// are sorted, or 0 before the first evaluation, which finds whether the values
// are sorted or strictly reversed. The runs are merged up to the comparisons
// of one evaluation. The loops index the arrays through pointers, as every
// call of Array::operator[] is counted as steps too.
template<class T, std::size_t n, class Less>
constexpr Array<int, n + 1> mergedRuns(const Array<T, n>& values,
                                       const Array<int, n + 1>& runs,
                                       Less less) {
  const Array<T, n> vs = values;
  const T* const xs = vs.data();
  Array<int, n + 1> orders[2] = {runs, {}};
  int* order = orders[0].data();
  int* buffer = orders[1].data();
  std::size_t width = std::size_t(runs[n]);
  if (width == 0) {
    for (int i = 0; i < int(n); ++i) {
      order[i] = i;
    }
    std::size_t sorted = 1;
    while (sorted < n && !less(xs[sorted], xs[sorted - 1])) {
      ++sorted;
    }
    std::size_t reversed = 1;
    while (sorted == 1 && reversed < n &&
           less(xs[reversed], xs[reversed - 1])) {
      ++reversed;
    }
    if (reversed >= n) {
      for (int i = 0; i < int(n); ++i) {
        order[i] = int(n) - 1 - i;
      }
    }
    width = sorted >= n || reversed >= n ? n : 1;
  }
  for (std::size_t levels = 0;
       width < n && levels * n < comparisonsPerEvaluation; ++levels) {
    for (std::size_t begin = 0; begin < n; begin += 2 * width) {
      const std::size_t middle = begin + width < n ? begin + width : n;
      const std::size_t end = middle + width < n ? middle + width : n;
      std::size_t left = begin;
      std::size_t right = middle;
      std::size_t k = begin;
      while (left < middle && right < end) {
        buffer[k++] = less(xs[order[right]], xs[order[left]]) ? order[right++]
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
    width *= 2;
  }
  Array<int, n + 1>& result = order == orders[0].data() ? orders[0] : orders[1];
  result[n] = int(width < n ? width : n);
  return result;
}

// get() is the comparison of a sort given as a value or as a class.
template<auto P>
struct LessF {
  static constexpr auto get() {
    return P;
  }
};

template<class P>
struct LessC {
  static constexpr P get() {
    return P();
  }
};

// An order is the template argument of Order, never a member of a class nor
// a template argument of a function: gcc emits such members and functions with
// names containing the whole list. The functions take the orders as values.
template<auto order>
struct Order {};

// The places of the elements of left among the elements of right: the
// numbers of the elements of right that go before them. As left is sorted, a
// place is searched from the previous one with steps 1, 2, 4...: about two
// comparisons per element of a random list, one of a sorted one. Each 64th
// place is searched in all of right, which bounds the depth of instantiation.
template<template<int, int> class Before, auto left, auto right>
struct PlacesIn {
  template<int x, int lo, int middle, int hi, bool isBefore>
  struct Halved;

  // The number of the elements of right in [0, hi) that go before x, which
  // the first lo do.
  template<int x, int lo, int hi, bool isFound = (lo == hi)>
  struct Search : Values::Int_t<lo> {};

  template<int x, int lo, int hi>
  struct Search<x, lo, hi, false>
      : Halved<x, lo, lo + (hi - lo) / 2, hi,
               bool(Before<right[std::size_t(lo + (hi - lo) / 2)],
                           x>::value)> {};

  template<int x, int lo, int middle, int hi>
  struct Halved<x, lo, middle, hi, true> : Search<x, middle + 1, hi> {};

  template<int x, int lo, int middle, int hi>
  struct Halved<x, lo, middle, hi, false> : Search<x, lo, middle> {};

  // The number of the elements of right that go before x, which the first
  // from do. Past the end, the last element is compared again.
  template<int x, int from, int step = 1,
           bool isBefore =
               from + step <= int(right.size()) &&
               bool(Before<right[std::size_t(
                               from + step <= int(right.size())
                                   ? from + step - 1
                                   : int(right.size()) - 1)],
                           x>::value)>
  struct Gallop
      : Search<x, from,
               from + step <= int(right.size()) ? from + step - 1
                                                : int(right.size())> {};

  template<int x, int from, int step>
  struct Gallop<x, from, step, true> : Gallop<x, from + step, 2 * step> {};

  template<int k, bool isFirstOfBlock = (k % 64 == 0)>
  struct Of : Gallop<left[std::size_t(k)], Of<k - 1>::value> {};

  template<int k>
  struct Of<k, true> : Search<left[std::size_t(k)], 0, int(right.size())> {};
};

// The elements of left precede the equal ones of right, which follow them in
// the list.
template<std::size_t m, std::size_t n>
consteval Array<int, m + n> mergedOrder(const Array<int, m>& left,
                                        const Array<int, n>& right,
                                        const Array<int, m>& places) {
  Array<int, m + n> result{};
  Array<bool, m + n> isLeft{};
  for (std::size_t k = 0; k < m; ++k) {
    result[std::size_t(places[k]) + k] = left[k];
    isLeft[std::size_t(places[k]) + k] = true;
  }
  std::size_t next = 0;
  for (std::size_t k = 0; k < m + n; ++k) {
    if (!isLeft[k]) {
      result[k] = right[next++];
    }
  }
  return result;
}

template<std::size_t m, std::size_t n>
consteval Array<int, m + n> joinedOrder(const Array<int, m>& first,
                                        const Array<int, n>& second) {
  Array<int, m + n> result{};
  for (std::size_t k = 0; k < m; ++k) {
    result[k] = first[k];
  }
  for (std::size_t k = 0; k < n; ++k) {
    result[m + k] = second[k];
  }
  return result;
}

enum class Joint { leftRight, rightLeft, merge };

template<template<int, int> class Before, class Left, class Right,
         Joint joint>
struct Merged;

template<template<int, int> class Before, auto left, auto right>
struct Merged<Before, Order<left>, Order<right>, Joint::leftRight> {
  using type = Order<joinedOrder(left, right)>;
};

template<template<int, int> class Before, auto left, auto right>
struct Merged<Before, Order<left>, Order<right>, Joint::rightLeft> {
  using type = Order<joinedOrder(right, left)>;
};

template<template<int, int> class Before, auto left, auto right,
         class Ls = std::make_index_sequence<left.size()>>
struct Interleaved;

template<template<int, int> class Before, auto left, auto right,
         std::size_t... ls>
struct Interleaved<Before, left, right, std::index_sequence<ls...>> {
  using type = Order<mergedOrder(
      left, right,
      Array<int, sizeof...(ls)>{
          PlacesIn<Before, left, right>::template Of<int(ls)>::value...})>;
};

template<template<int, int> class Before, auto left, auto right>
struct Merged<Before, Order<left>, Order<right>, Joint::merge>
    : Interleaved<Before, left, right> {};

// Sorted and reversed halves are joined after one or two comparisons.
template<template<int, int> class Before, class Left, class Right>
struct MergedOrder;

template<template<int, int> class Before, auto left, auto right>
struct MergedOrder<Before, Order<left>, Order<right>>
    : Merged<Before, Order<left>, Order<right>,
             !bool(Before<right.front(), left.back()>::value)
                 ? Joint::leftRight
             : bool(Before<right.back(), left.front()>::value)
                 ? Joint::rightLeft
                 : Joint::merge> {};

// The pair k of a range compares a later element with an earlier one.
consteval Array<int, 2> pairAt(int k) {
  int later = 1;
  while (k >= later) {
    k -= later;
    ++later;
  }
  return {later, k};
}

template<std::size_t n, std::size_t pairs>
consteval Array<int, n> pairwiseOrder(int begin,
                                      const Array<bool, pairs>& isLaterBefore) {
  Array<int, n> result{};
  for (int i = 0; i < int(n); ++i) {
    int place = 0;
    for (int j = 0; j < int(n); ++j) {
      if (j < i) {
        place += !isLaterBefore[std::size_t(i * (i - 1) / 2 + j)];
      } else if (j > i) {
        place += isLaterBefore[std::size_t(j * (j - 1) / 2 + i)];
      }
    }
    result[std::size_t(place)] = begin + i;
  }
  return result;
}

// The order of the indices in [begin, begin + n) by comparing all the pairs.
template<template<int, int> class Before, int begin, int n,
         class Ks = std::make_index_sequence<std::size_t(n * (n - 1) / 2)>>
struct PairwiseOrder;

template<template<int, int> class Before, int begin, int n,
         std::size_t... ks>
struct PairwiseOrder<Before, begin, n, std::index_sequence<ks...>> {
  using type = Order<pairwiseOrder<std::size_t(n)>(
      begin, Array<bool, sizeof...(ks)>{
                 bool(Before<begin + pairAt(int(ks))[0],
                             begin + pairAt(int(ks))[1]>::value)...})>;
};

// The order of the indices in [begin, end).
template<template<int, int> class Before, int begin, int end,
         bool isShort = (end - begin <= 8)>
struct SortedOrder
    : MergedOrder<
          Before,
          typename SortedOrder<Before, begin, begin + (end - begin) / 2>::type,
          typename SortedOrder<Before, begin + (end - begin) / 2,
                               end>::type> {};

template<template<int, int> class Before, int begin, int end>
struct SortedOrder<Before, begin, end, true>
    : PairwiseOrder<Before, begin, end - begin> {};

template<class OrderT, class Ks = void>
struct Ordered;

template<auto order>
struct Ordered<Order<order>, void>
    : Ordered<Order<order>, std::make_index_sequence<order.size()>> {};

template<auto order, std::size_t... ks>
struct Ordered<Order<order>, std::index_sequence<ks...>> {
  template<template<int...> class Make>
  using Apply = Make<order[ks]...>;
};

// The elements of a list of n elements in the order of Before, where
// Pick<inds...> is the list of its elements at the indices inds.
template<template<int, int> class Before, int n,
         template<int...> class Pick>
using SortedBy = typename Ordered<
    typename SortedOrder<Before, 0, n>::type>::template Apply<Pick>;

template<class T, std::size_t n, std::size_t... ks>
constexpr Array<T, n> valuesInOrder(const Array<T, n>& values,
                                    const Array<int, n + 1>& runs,
                                    std::index_sequence<ks...>) {
  const Array<T, n> vs = values;
  const T* const xs = vs.data();
  const int* const order = runs.data();
  return {xs[order[ks]]...};
}

// The list is made of a template argument, not of the elements of the static
// member values: gcc reads each of them in time linear in the size of values.
// Make is a class template, as an alias template is named in the debug
// information by its arguments as written.
template<auto sorted, class Ks = std::make_index_sequence<sorted.size()>>
struct Listed;

template<auto sorted, std::size_t... ks>
struct Listed<sorted, std::index_sequence<ks...>> {
  template<template<auto...> class Make>
  using Apply = typename Make<sorted[ks]...>::type;
};

// type is Order<runs>, where the first values.size() elements of runs are
// the indices of values in the order of Less::get().
template<auto& values, class Less, auto runs = Array<int, values.size() + 1>{},
         bool isSorted = (std::size_t(runs[values.size()]) >= values.size())>
struct StableOrder
    : StableOrder<values, Less, mergedRuns(values, runs, Less::get())> {};

template<auto& values, class Less, auto runs>
struct StableOrder<values, Less, runs, true> {
  using type = Order<runs>;
};

template<auto& values, class Less,
         class OrderT = typename StableOrder<values, Less>::type>
struct SortedValues;

template<auto& values, class Less, auto runs>
struct SortedValues<values, Less, Order<runs>>
    : Listed<valuesInOrder(values, runs,
                           std::make_index_sequence<values.size()>())> {};

// The list Make<vs...>::type of values in the order of Less::get().
template<auto& values, class Less, template<auto...> class Make>
using SortedByValues =
    typename SortedValues<values, Less>::template Apply<Make>;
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
