#pragma once
#include "Builtins.h"
#include "ValuesBasic.h"

#include <array>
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

namespace detail {

template<std::size_t n>
constexpr std::size_t countKept(const std::array<bool, n>& mask) noexcept {
  std::size_t count = 0;
  for (bool keep : mask) {
    count += keep;
  }
  return count;
}

template<std::size_t count, std::size_t n>
constexpr std::array<int, count> keptIndices(
    const std::array<bool, n>& mask) noexcept {
  std::array<int, count> indices{};
  std::size_t k = 0;
  for (std::size_t i = 0; i < n; ++i) {
    if (mask[i]) {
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

template<auto& mask, class Ks = std::make_index_sequence<countKept(mask)>>
struct Kept;

template<auto& mask, std::size_t... ks>
struct Kept<mask, std::index_sequence<ks...>> {
  static constexpr std::array<int, sizeof...(ks)> indices =
      keptIndices<sizeof...(ks)>(mask);

  template<template<int...> class Make>
  using Apply = Make<indices[ks]...>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// isTotallyOrdered, Entry, sortedEntries, equalRange, areUnique,
// firstOccurrences, remainderMask
//--------------------------------------------------------------------------------
// The values of a totally ordered type, where < is a total order and == is
// the identity, are sorted with their indices once per list, so that a query
// on the list is a binary search made by the constant evaluator, not
// instantiations over the elements.

namespace detail {

template<class T>
constexpr bool isTotallyOrdered =
    (std::is_integral_v<T> || std::is_enum_v<T>) &&
    sizeof(T) <= sizeof(unsigned long long);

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
// counted as steps too.
template<class T, std::size_t n>
constexpr std::array<Entry<T>, n> sortedEntries(
    const std::array<T, n>& values) noexcept {
  unsigned long long keys[n + 1]{};
  std::size_t orders[2][n + 1]{};
  std::size_t* order = orders[0];
  std::size_t* buffer = orders[1];
  unsigned long long least = ~0ULL;
  unsigned long long greatest = 0;
  for (std::size_t i = 0; i < n; ++i) {
    const unsigned long long key = orderKey(values[i]);
    keys[i] = key;
    order[i] = i;
    least = key < least ? key : least;
    greatest = key > greatest ? key : greatest;
  }
  const unsigned long long span = n != 0 ? greatest - least : 0;
  for (int shift = 0; shift < 64 && (span >> shift) != 0; shift += 8) {
    std::size_t starts[257]{};
    for (std::size_t i = 0; i < n; ++i) {
      ++starts[(((keys[order[i]] - least) >> shift) & 255) + 1];
    }
    for (std::size_t digit = 0; digit < 256; ++digit) {
      starts[digit + 1] += starts[digit];
    }
    for (std::size_t i = 0; i < n; ++i) {
      buffer[starts[((keys[order[i]] - least) >> shift) & 255]++] = order[i];
    }
    std::size_t* const sorted = buffer;
    buffer = order;
    order = sorted;
  }
  std::array<Entry<T>, n> entries{};
  for (std::size_t i = 0; i < n; ++i) {
    entries[i] = {values[order[i]], int(order[i])};
  }
  return entries;
}

struct Range {
  std::size_t begin;
  std::size_t end;
};

// The positions of the entries equal to x.
template<class T, std::size_t n, class U>
constexpr Range equalRange(const std::array<Entry<T>, n>& entries,
                           const U& x) noexcept {
  if constexpr (EXT_IS_SAME(T, U)) {
    std::size_t begin = 0;
    std::size_t end = n;
    while (begin < end) {
      std::size_t middle = begin + (end - begin) / 2;
      if (entries[middle].value < x) {
        begin = middle + 1;
      } else {
        end = middle;
      }
    }
    std::size_t last = begin;
    end = n;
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

template<class T, std::size_t n>
constexpr bool areUnique(const std::array<Entry<T>, n>& entries) noexcept {
  for (std::size_t k = 1; k < n; ++k) {
    if (entries[k - 1].value == entries[k].value) {
      return false;
    }
  }
  return true;
}

// The mask of the first occurrences of the values.
template<class T, std::size_t n>
constexpr std::array<bool, n + 1> firstOccurrences(
    const std::array<Entry<T>, n>& entries) noexcept {
  std::array<bool, n + 1> mask{};
  for (std::size_t k = 0; k < n; ++k) {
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
    const std::array<Entry<T>, n>& entries,
    const std::array<Entry<T>, m>& removed) noexcept {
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
} // namespace Logic
} // namespace ext
