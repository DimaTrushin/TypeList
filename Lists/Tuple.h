#pragma once

#include "EListBasic.h"
#include "TListBasic.h"

#include <utility>

namespace ext {
namespace Values {
//--------------------------------------------------------------------------------
// Tuple
//--------------------------------------------------------------------------------
// STL version of tuple does not allow using tuple elements as template
// arguments, because of the private data. Therefore I need my own version of
// tuple

template<class... Ts>
struct Tuple;

template<class T>
struct Tuple<T> {
  constexpr Tuple(T value) : data(value) {
  }
  T data;
};

template<class T, class... Ts>
struct Tuple<T, Ts...> : Tuple<Ts...> {
  using Base = Tuple<Ts...>;
  constexpr Tuple(T value, Ts... values) : Base(values...), data(value) {
  }
  T data;
};
//--------------------------------------------------------------------------------
// Get
//--------------------------------------------------------------------------------

namespace detail {
template<class T, class... Ts>
constexpr Tuple<Ts...> DropFirst(const Tuple<T, Ts...>& t) {
  return t;
}
template<class T, class... Ts>
constexpr Tuple<Ts...> DropFirst(Tuple<T, Ts...>&& t) {
  return std::move(t);
}

template<int ind>
struct GetImpl {
  template<class T>
  constexpr auto operator()(T&& t) const noexcept {
    return GetImpl<ind - 1>()(DropFirst(std::forward<T>(t)));
  }
};

template<>
struct GetImpl<0> {
  template<class T>
  constexpr auto operator()(T&& t) const noexcept {
    return std::forward<T>(t).data;
  }
};
} // namespace detail

template<int ind, class T>
constexpr auto Get(T&& t) noexcept {
  return detail::GetImpl<ind>()(std::forward<T>(t));
}
//--------------------------------------------------------------------------------
// Apply
//--------------------------------------------------------------------------------

namespace detail {
template<template<auto> class F, class Ind, template<class...> class Tuple,
         auto t>
struct ApplyByIndicesImpl {
  static_assert(EL::isList<Ind>, "Internal error of Apply!");
};

template<template<auto> class F, template<class...> class Tuple, auto t,
         int... es>
struct ApplyByIndicesImpl<F, EL::List<int, es...>, Tuple, t> {
  static constexpr auto value =
      Tuple<decltype(F<Get<es>(t)>::value)...>(F<Get<es>(t)>::value...);
};

template<template<auto> class F, class Ind, template<class...> class Tuple,
         auto t>
constexpr auto ApplyByIndices = ApplyByIndicesImpl<F, Ind, Tuple, t>::value;

template<template<auto> class F, class T, auto t>
struct ApplyImpl {
  static_assert(TL::isList<T>,
                "The second element of Apply MUST be of Tuple-like type!");
};

template<template<auto> class F, class... Ts, template<class...> class Tuple,
         Tuple<Ts...> t>
struct ApplyImpl<F, Tuple<Ts...>, t> {
  using Indices = EL::MakeList<int, 0, TL::Size<Tuple<Ts...>>>;
  static constexpr auto value = ApplyByIndices<F, Indices, Tuple, t>;
  using value_type = TypeOf<value>;
  using type = value_type;
};
} // namespace detail

template<template<auto> class F, auto t>
constexpr auto Apply = detail::ApplyImpl<F, decltype(t), t>::value;

template<template<auto> class F, auto t>
using Apply_t = typename detail::ApplyImpl<F, decltype(t), t>::type;
} // namespace Values
} // namespace ext