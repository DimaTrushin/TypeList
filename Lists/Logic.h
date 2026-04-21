#pragma once
#include "Values.h"

#include <type_traits>

namespace ext {
namespace Logic {
//--------------------------------------------------------------------------------
// Bool_t
//--------------------------------------------------------------------------------

using Values::Bool_t;
using Values::bool_v;
//--------------------------------------------------------------------------------
// False
//--------------------------------------------------------------------------------

namespace detail {

template<class T>
struct FalseImpl : std::false_type {};
} // namespace detail

template<class T>
struct False_t : detail::FalseImpl<T> {};

template<class T>
constexpr bool False = detail::FalseImpl<T>::value;
//--------------------------------------------------------------------------------
// IfElse
//--------------------------------------------------------------------------------

namespace NSTypeContainerDetail {

template<bool condition, class T1, class T2>
struct IfElseImpl : std::conditional<condition, T1, T2> {};
} // namespace NSTypeContainerDetail

template<bool condition, class T1, class T2>
using IfElse =
    typename NSTypeContainerDetail::IfElseImpl<condition, T1, T2>::type;
//--------------------------------------------------------------------------------
// IfElseExt
//--------------------------------------------------------------------------------

namespace detail {
template<bool, class T1, class T2>
struct IfElseExtImpl {
  using type = T1;
};

template<class T1, class T2>
struct IfElseExtImpl<false, T1, T2> {
  using type = T2;
};
} // namespace detail

template<bool condition, class T1, class T2>
struct IfElseExt_t : detail::IfElseExtImpl<condition, T1, T2>::type {};

template<bool condition, class T1, class T2>
using IfElseExt = typename IfElseExt_t<condition, T1, T2>::type;
//--------------------------------------------------------------------------------
// And, Or, Not, Imply
//--------------------------------------------------------------------------------

template<class... Ts>
struct And_t : std::conjunction<Ts...> {};

template<class... Ts>
constexpr bool And = And_t<Ts...>::value;

template<class... Ts>
struct Or_t : std::disjunction<Ts...> {};

template<class... Ts>
constexpr bool Or = Or_t<Ts...>::value;

template<class T>
struct Not_t : std::negation<T> {};

template<class T>
constexpr bool Not = Not_t<T>::value;

// A => B
template<class A, class B>
using Imply_t = Or_t<Not_t<A>, B>;

template<class A, class B>
constexpr bool Imply = Imply_t<A, B>::value;
//--------------------------------------------------------------------------------
// areSame2
//--------------------------------------------------------------------------------

namespace detail {
template<class T, class U>
struct areSame2Impl : std::is_same<typename T::type, typename U::type> {};
} // namespace detail

template<class T, class U>
using areSame2_t = detail::areSame2Impl<T, U>;

template<class T, class U>
constexpr bool areSame2 = areSame2_t<T, U>::value;
//--------------------------------------------------------------------------------
// areSame
//--------------------------------------------------------------------------------

namespace detail {

template<class... Ts>
struct areSameImpl : std::false_type {};

template<class T1, class T2, class... Ts>
struct areSameImpl<T1, T2, Ts...>
    : And_t<areSame2_t<T1, T2>, areSameImpl<T2, Ts...>> {};

template<class T1>
struct areSameImpl<T1> : std::true_type {};

template<>
struct areSameImpl<> : std::true_type {};
} // namespace detail

template<class... Ts>
using areSame_t = detail::areSameImpl<Ts...>;

template<class... Ts>
constexpr bool areSame = areSame_t<Ts...>::value;
//--------------------------------------------------------------------------------
// areSameEs
//--------------------------------------------------------------------------------

template<auto... Es>
using areSameEs_t = areSame_t<decltype(Es)...>;

template<auto... Es>
constexpr bool areSameEs = areSameEs_t<Es...>::value;
//--------------------------------------------------------------------------------
// Type
//--------------------------------------------------------------------------------

template<class T>
struct Type_t {
  using type = T;
};
template<class T>
using Type = typename Type_t<T>::type;
//--------------------------------------------------------------------------------
// Value
//--------------------------------------------------------------------------------

template<class T, T x>
struct Value_t : std::integral_constant<T, x> {};
//--------------------------------------------------------------------------------
// isLess_t, isNotLess_t, isGreater_t, isNotGreater_t, isEqual_t
//--------------------------------------------------------------------------------

template<class T, class U>
struct isLess_t {
  static constexpr bool value = T::value < U::value;
};

template<class T, class U>
struct isNotLess_t {
  static constexpr bool value = T::value >= U::value;
};

template<class T, class U>
struct isGreater_t {
  static constexpr bool value = T::value > U::value;
};

template<class T, class U>
struct isNotGreater_t {
  static constexpr bool value = T::value <= U::value;
};

template<class T, class U>
struct isEqual_t {
  static constexpr bool value = T::value = U::value;
};
} // namespace Logic
} // namespace ext
