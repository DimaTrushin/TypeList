#pragma once
#include "Builtins.h"
#include "ValuesBasic.h"

#include <cstddef>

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
