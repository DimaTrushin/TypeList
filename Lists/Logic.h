#pragma once
#include "Builtins.h"
#include "ValuesBasic.h"

#include <cstddef>
#include <type_traits>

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

namespace detail {

template<class T>
struct FalseImpl : Bool_t<false> {};

template<class T>
struct TrueImpl : Bool_t<true> {};
} // namespace detail

template<class W>
struct False_w : detail::FalseImpl<W> {};

template<class T>
struct False_t : False_w<Type_t<T>> {};

template<class T>
constexpr bool False = detail::FalseImpl<T>::value;

template<class W>
constexpr bool False_u = False_w<W>::value;

template<class W>
struct True_w : detail::TrueImpl<W> {};

template<class T>
struct True_t : True_w<Type_t<T>> {};

template<class T>
constexpr bool True = detail::TrueImpl<T>::value;

template<class W>
constexpr bool True_u = True_w<W>::value;
//--------------------------------------------------------------------------------
// IfElse
//--------------------------------------------------------------------------------

namespace detail {

template<bool condition, class W1, class W2>
struct IfElseImpl : W2 {};

template<class W1, class W2>
struct IfElseImpl<true, W1, W2> : W1 {};
} // namespace detail

template<bool condition, class W1, class W2>
struct IfElse_w : detail::IfElseImpl<condition, W1, W2> {};

template<bool condition, class W1, class W2>
constexpr auto IfElse_v = IfElse_w<condition, W1, W2>::value;

template<bool condition, class W1, class W2>
using IfElse_u = typename IfElse_w<condition, W1, W2>::type;

template<bool condition, class T1, class T2>
struct IfElse_t : IfElse_w<condition, Type_t<T1>, Type_t<T2>> {};

template<bool condition, class T1, class T2>
using IfElse = typename IfElse_t<condition, T1, T2>::type;
//--------------------------------------------------------------------------------
// allOf, anyOf, countOf
//--------------------------------------------------------------------------------
// Over an array, not a fold expression: clang rejects a fold of more than
// 2048 operands and builds || and && folds in quadratic time. The callers
// pass {false, cs...} or {true, cs...}, so that the array is never empty.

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
// for that it nests one instantiation per wrapper.

namespace detail {

template<class /*void*/, class W1, class... Ws>
struct AndImpl : W1 {};

template<class W1, class W2, class... Ws>
struct AndImpl<std::enable_if_t<bool(W1::value)>, W1, W2, Ws...>
    : AndImpl<void, W2, Ws...> {};
} // namespace detail

template<class... Ws>
struct And_w : detail::AndImpl<void, Ws...> {};

template<>
struct And_w<> : Bool_t<true> {};

template<class... Ws>
constexpr bool And_u = And_w<Ws...>::value;

template<bool... Cs>
constexpr bool And = detail::allOf({true, Cs...});

template<bool... Cs>
struct And_t : Bool_t<And<Cs...>> {};

template<class W1, class W2>
struct And2_w : And_w<W1, W2> {};

template<class W1, class W2>
constexpr bool And2_u = And2_w<W1, W2>::value;

template<bool c1, bool c2>
struct And2_t : And_t<c1, c2> {};

template<bool c1, bool c2>
constexpr bool And2 = And<c1, c2>;
//--------------------------------------------------------------------------------
// Or, Or2
//--------------------------------------------------------------------------------
// Or takes computed values and has no depth limit. Or_w reads W::value only
// up to the first true one, so the later wrappers MAY be ill-formed then;
// for that it nests one instantiation per wrapper.

namespace detail {

template<class /*void*/, class W1, class... Ws>
struct OrImpl : W1 {};

template<class W1, class W2, class... Ws>
struct OrImpl<std::enable_if_t<!bool(W1::value)>, W1, W2, Ws...>
    : OrImpl<void, W2, Ws...> {};
} // namespace detail

template<class... Ws>
struct Or_w : detail::OrImpl<void, Ws...> {};

template<>
struct Or_w<> : Bool_t<false> {};

template<class... Ws>
constexpr bool Or_u = Or_w<Ws...>::value;

template<bool... Cs>
constexpr bool Or = detail::anyOf({false, Cs...});

template<bool... Cs>
struct Or_t : Bool_t<Or<Cs...>> {};

template<class W1, class W2>
struct Or2_w : Or_w<W1, W2> {};

template<class W1, class W2>
constexpr bool Or2_u = Or2_w<W1, W2>::value;

template<bool c1, bool c2>
struct Or2_t : Or_t<c1, c2> {};

template<bool c1, bool c2>
constexpr bool Or2 = Or<c1, c2>;
//--------------------------------------------------------------------------------
// Not
//--------------------------------------------------------------------------------

namespace detail {

template<class W>
struct NotImpl : Bool_t<!bool(W::value)> {};
} // namespace detail

template<class W>
struct Not_w : detail::NotImpl<W> {};

template<class W>
constexpr bool Not_u = Not_w<W>::value;

template<bool C>
constexpr bool Not = !C;

template<bool C>
struct Not_t : Bool_t<Not<C>> {};
//--------------------------------------------------------------------------------
// Imply
//--------------------------------------------------------------------------------
// Imply_w reads W2::value only if W1::value is true, so W2 MAY be ill-formed
// otherwise.

namespace detail {
template<class W1, class W2>
struct ImplyImpl : Or_w<Not_w<W1>, W2> {};
} // namespace detail

// A => B
template<class W1, class W2>
struct Imply_w : detail::ImplyImpl<W1, W2> {};

template<class W1, class W2>
constexpr bool Imply_u = Imply_w<W1, W2>::value;

// A => B
template<bool A, bool B>
constexpr bool Imply = !A || B;

template<bool A, bool B>
struct Imply_t : Bool_t<Imply<A, B>> {};
//--------------------------------------------------------------------------------
// Equiv
//--------------------------------------------------------------------------------

namespace detail {
template<class W1, class W2>
struct EquivImpl : Bool_t<(bool(W1::value) == bool(W2::value))> {};
} // namespace detail

// A <=> B
template<class W1, class W2>
struct Equiv_w : detail::EquivImpl<W1, W2> {};

template<class W1, class W2>
constexpr bool Equiv_u = Equiv_w<W1, W2>::value;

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
struct areSame2_t : Bool_t<areSame2<T1, T2>> {};

template<class W1, class W2>
struct areSame2_w : areSame2_t<typename W1::type, typename W2::type> {};

template<class W1, class W2>
constexpr bool areSame2_u = areSame2_w<W1, W2>::value;
//--------------------------------------------------------------------------------
// areSame
//--------------------------------------------------------------------------------

namespace detail {

template<class... Ts>
struct areSameImpl : Bool_t<true> {};

template<class T1, class... Ts>
struct areSameImpl<T1, Ts...> : Bool_t<And<EXT_IS_SAME(T1, Ts)...>> {};
} // namespace detail

template<class... Ts>
struct areSame_t : detail::areSameImpl<Ts...> {};

template<class... Ts>
constexpr bool areSame = areSame_t<Ts...>::value;

template<class... Ws>
struct areSame_w : areSame_t<typename Ws::type...> {};

template<class... Ws>
constexpr bool areSame_u = areSame_w<Ws...>::value;
//--------------------------------------------------------------------------------
// isLess, isNotLess, isGreater, isNotGreater, areEqualValues
//--------------------------------------------------------------------------------

namespace detail {

template<class W1, class W2>
struct isLessImpl : Bool_t<(W1::value < W2::value)> {};

template<class W1, class W2>
struct isNotLessImpl : Bool_t<(W1::value >= W2::value)> {};

template<class W1, class W2>
struct isGreaterImpl : Bool_t<(W1::value > W2::value)> {};

template<class W1, class W2>
struct isNotGreaterImpl : Bool_t<(W1::value <= W2::value)> {};

template<class W1, class W2>
struct areEqualValuesImpl : Bool_t<(W1::value == W2::value)> {};
} // namespace detail

template<class W1, class W2>
struct isLess_w : detail::isLessImpl<W1, W2> {};

template<class W1, class W2>
constexpr bool isLess_u = isLess_w<W1, W2>::value;

template<auto A, auto B>
struct isLess_t : isLess_w<MakeValue<A>, MakeValue<B>> {};

template<auto A, auto B>
constexpr bool isLess = isLess_t<A, B>::value;

template<class W1, class W2>
struct isNotLess_w : detail::isNotLessImpl<W1, W2> {};

template<class W1, class W2>
constexpr bool isNotLess_u = isNotLess_w<W1, W2>::value;

template<auto A, auto B>
struct isNotLess_t : isNotLess_w<MakeValue<A>, MakeValue<B>> {};

template<auto A, auto B>
constexpr bool isNotLess = isNotLess_t<A, B>::value;

template<class W1, class W2>
struct isGreater_w : detail::isGreaterImpl<W1, W2> {};

template<class W1, class W2>
constexpr bool isGreater_u = isGreater_w<W1, W2>::value;

template<auto A, auto B>
struct isGreater_t : isGreater_w<MakeValue<A>, MakeValue<B>> {};

template<auto A, auto B>
constexpr bool isGreater = isGreater_t<A, B>::value;

template<class W1, class W2>
struct isNotGreater_w : detail::isNotGreaterImpl<W1, W2> {};

template<class W1, class W2>
constexpr bool isNotGreater_u = isNotGreater_w<W1, W2>::value;

template<auto A, auto B>
struct isNotGreater_t : isNotGreater_w<MakeValue<A>, MakeValue<B>> {};

template<auto A, auto B>
constexpr bool isNotGreater = isNotGreater_t<A, B>::value;

template<class W1, class W2>
struct areEqualValues_w : detail::areEqualValuesImpl<W1, W2> {};

template<class W1, class W2>
constexpr bool areEqualValues_u = areEqualValues_w<W1, W2>::value;

template<auto A, auto B>
struct areEqualValues_t : areEqualValues_w<MakeValue<A>, MakeValue<B>> {};

template<auto A, auto B>
constexpr bool areEqualValues = areEqualValues_t<A, B>::value;
} // namespace Logic
} // namespace ext
