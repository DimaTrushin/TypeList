#pragma once

#include "Lists.h"

#include <tuple>
#include <type_traits>
#include <utility>

namespace ext {
namespace Values {
//--------------------------------------------------------------------------------
// Tuple
//--------------------------------------------------------------------------------
// STL version of tuple does not allow using tuple elements as template
// arguments, because of the private data. Therefore I need my own version of
// tuple

namespace detail {
template<int ind, class T>
struct Node {
  using value_type = int;
  static constexpr value_type value = ind;
  using type = T;
  type data;
};

template<class List, class... Ts>
struct TupleImpl {
  static_assert(Logic::False<List>, "Internal error of Tuple!");
};

template<template<class U, U...> class List, int... inds, class... Ts>
struct TupleImpl<List<int, inds...>, Ts...> : Node<inds, Ts>... {
  constexpr TupleImpl() = default;

  template<class... Args>
    requires(sizeof...(Args) == sizeof...(Ts)) &&
            (std::is_constructible_v<Ts, Args &&> && ...)
  explicit constexpr TupleImpl(Args&&... args) noexcept(
      (std::is_nothrow_constructible_v<Ts, Args&&> && ...))
      : Node<inds, Ts>{std::forward<Args>(args)}... {
  }
};

template<template<class U, U...> class List>
struct TupleImpl<List<int>> {};
} // namespace detail

template<class... Ts>
struct Tuple
    : detail::TupleImpl<EL::fast::MakeList0<int, sizeof...(Ts)>, Ts...> {
  using Base =
      detail::TupleImpl<EL::fast::MakeList0<int, sizeof...(Ts)>, Ts...>;
  using Base::Base;
  static constexpr int size = sizeof...(Ts);
};
//--------------------------------------------------------------------------------
// MakeTuple
//--------------------------------------------------------------------------------

template<class... Ts>
constexpr Tuple<std::unwrap_ref_decay_t<Ts>...>
MakeTuple(Ts&&... args) noexcept(
    std::is_nothrow_constructible_v<Tuple<std::unwrap_ref_decay_t<Ts>...>,
                                    Ts&&...>) {
  return Tuple<std::unwrap_ref_decay_t<Ts>...>(std::forward<Ts>(args)...);
}
//--------------------------------------------------------------------------------
// isTuple
//--------------------------------------------------------------------------------

namespace detail {
template<class T>
struct isTupleImpl : Bool_t<false> {};

template<class... Ts>
struct isTupleImpl<Tuple<Ts...>> : Bool_t<true> {};
} // namespace detail

template<class T>
struct isTuple_t : detail::isTupleImpl<std::remove_cv_t<T>> {};

template<class T>
constexpr bool isTuple = isTuple_t<T>::value;

template<class WT>
struct isTuple_w : isTuple_t<typename WT::type> {};

template<class WT>
constexpr bool isTuple_u = isTuple_w<WT>::value;
//--------------------------------------------------------------------------------
// TypeAt
//--------------------------------------------------------------------------------

namespace detail {
template<class T, int ind>
struct TypeAtCheck_t {
  using IsTuple = isTuple_t<T>;
  using IsNonNegative = Bool_t<ind >= 0>;
  using IsBounded = Logic::isLess_w<Int_t<ind>, TL::fast::Size_t<T>>;
  using value_type = bool;
  static constexpr value_type value =
      Logic::And_u<IsTuple, IsNonNegative, IsBounded>;
};

template<class T, int ind>
constexpr bool TypeAtCheck = TypeAtCheck_t<T, ind>::value;

template<class T, int ind, bool isCorrect = TypeAtCheck<T, ind>>
struct TypeAtImpl {
  static_assert(isTuple<T>, "The first argument of TypeAt MUST be a Tuple!");
  static_assert(ind >= 0,
                "The second argument of TypeAt MUST be non-negative!");
  static_assert(
      Logic::Imply_u<isTuple_t<T>,
                     Logic::isLess_w<Int_t<ind>, TL::fast::Size_t<T>>>,
      "The second argument of TypeAt MUST be less than the amount of types in "
      "the Tuple!");
  using type = void;
};

template<class T, int ind>
struct TypeAtImpl<T, ind, true> {
  using type = TL::fast::At<T, ind>;
};
} // namespace detail

template<class T, int ind>
struct TypeAt_t : detail::TypeAtImpl<std::remove_cv_t<T>, ind> {};

template<class T, int ind>
using TypeAt = typename TypeAt_t<T, ind>::type;

template<class WT, class Wind>
struct TypeAt_w : TypeAt_t<typename WT::type, Wind::value> {};

template<class WT, class Wind>
using TypeAt_u = typename TypeAt_w<WT, Wind>::type;
//--------------------------------------------------------------------------------
// Forward, ForwardAsTuple
//--------------------------------------------------------------------------------

template<class T>
constexpr T&& Forward(std::remove_reference_t<T>& t) noexcept {
  return std::forward<T>(t);
}

template<class T>
constexpr T&& Forward(std::remove_reference_t<T>&& t) noexcept {
  return std::forward<T>(t);
}

template<class... Args>
constexpr Tuple<Args&&...> ForwardAsTuple(Args&&... args) noexcept {
  using T = Tuple<Args&&...>;
  return T(Forward<Args>(args)...);
}
//--------------------------------------------------------------------------------
// Get
//--------------------------------------------------------------------------------

namespace detail {
template<int ind, class T>
constexpr T& Get_Impl(Node<ind, T>& t) noexcept {
  return t.data;
}

template<int ind, class T>
constexpr const T& Get_Impl(const Node<ind, T>& t) noexcept {
  return t.data;
}

template<int ind, class T>
constexpr T&& Get_Impl(Node<ind, T>&& t) noexcept {
  return Forward<T>(t.data);
}

template<int ind, class T>
constexpr const T&& Get_Impl(const Node<ind, T>&& t) noexcept {
  return Forward<const T>(t.data);
}

template<class T, int ind>
constexpr T& Get_Impl(Node<ind, T>& t) noexcept {
  return t.data;
}

template<class T, int ind>
constexpr const T& Get_Impl(const Node<ind, T>& t) noexcept {
  return t.data;
}

template<class T, int ind>
constexpr T&& Get_Impl(Node<ind, T>&& t) noexcept {
  return Forward<T>(t.data);
}

template<class T, int ind>
constexpr const T&& Get_Impl(const Node<ind, T>&& t) noexcept {
  return Forward<const T>(t.data);
}
} // namespace detail

template<int ind, class... Ts>
constexpr TypeAt<Tuple<Ts...>, ind>& Get(Tuple<Ts...>& t) noexcept {
  static_assert(0 <= ind, "The index of Get MUST be non-negative!");
  static_assert(ind < Tuple<Ts...>::size,
                "The index of Get MUST be in range of the Tuple!");
  return detail::Get_Impl<ind>(t);
}

template<int ind, class... Ts>
constexpr const TypeAt<Tuple<Ts...>, ind>& Get(const Tuple<Ts...>& t) noexcept {
  static_assert(0 <= ind, "The index of Get MUST be non-negative!");
  static_assert(ind < Tuple<Ts...>::size,
                "The index of Get MUST be in range of the Tuple!");
  return detail::Get_Impl<ind>(t);
}

template<int ind, class... Ts>
constexpr TypeAt<Tuple<Ts...>, ind>&& Get(Tuple<Ts...>&& t) noexcept {
  static_assert(0 <= ind, "The index of Get MUST be non-negative!");
  static_assert(ind < Tuple<Ts...>::size,
                "The index of Get MUST be in range of the Tuple!");
  return detail::Get_Impl<ind>(std::move(t));
}

template<int ind, class... Ts>
constexpr const TypeAt<Tuple<Ts...>, ind>&&
Get(const Tuple<Ts...>&& t) noexcept {
  static_assert(0 <= ind, "The index of Get MUST be non-negative!");
  static_assert(ind < Tuple<Ts...>::size,
                "The index of Get MUST be in range of the Tuple!");
  return detail::Get_Impl<ind>(std::move(t));
}

template<class T, class... Ts>
constexpr T& Get(Tuple<Ts...>& t) noexcept {
  static_assert(TL::Contains<TL::List<Ts...>, T>,
                "The type T MUST be in the tuple!");
  return detail::Get_Impl<T>(t);
}

template<class T, class... Ts>
constexpr const T& Get(const Tuple<Ts...>& t) noexcept {
  static_assert(TL::Contains<TL::List<Ts...>, T>,
                "The type T MUST be in the tuple!");
  return detail::Get_Impl<T>(t);
}

template<class T, class... Ts>
constexpr T&& Get(Tuple<Ts...>&& t) noexcept {
  static_assert(TL::Contains<TL::List<Ts...>, T>,
                "The type T MUST be in the tuple!");
  return detail::Get_Impl<T>(std::move(t));
}

template<class T, class... Ts>
constexpr const T&& Get(const Tuple<Ts...>&& t) noexcept {
  static_assert(TL::Contains<TL::List<Ts...>, T>,
                "The type T MUST be in the tuple!");
  return detail::Get_Impl<T>(std::move(t));
}

template<std::size_t ind, class... Ts>
constexpr decltype(auto) get(Tuple<Ts...>& t) noexcept {
  return Get<static_cast<int>(ind)>(t);
}

template<std::size_t ind, class... Ts>
constexpr decltype(auto) get(const Tuple<Ts...>& t) noexcept {
  return Get<static_cast<int>(ind)>(t);
}

template<std::size_t ind, class... Ts>
constexpr decltype(auto) get(Tuple<Ts...>&& t) noexcept {
  return Get<static_cast<int>(ind)>(std::move(t));
}

template<std::size_t ind, class... Ts>
constexpr decltype(auto) get(const Tuple<Ts...>&& t) noexcept {
  return Get<static_cast<int>(ind)>(std::move(t));
}
//--------------------------------------------------------------------------------
// Apply
//--------------------------------------------------------------------------------

namespace detail {
template<template<auto> class F, class Ind, template<class...> class Tuple,
         auto t>
struct ApplyByIndicesImpl {
  static_assert(EL::fast::isList<Ind>, "Internal error of Apply!");
};

template<template<auto> class F, template<class...> class Tuple, auto t,
         int... es>
struct ApplyByIndicesImpl<F, EL::List<int, es...>, Tuple, t> {
  static constexpr auto value =
      Tuple<std::remove_cv_t<decltype(F<Get<es>(t)>::value)>...>(
          F<Get<es>(t)>::value...);
  using value_type = std::remove_cv_t<decltype(value)>;
};

template<template<auto> class F, class Ind, template<class...> class Tuple,
         auto t>
constexpr auto ApplyByIndices = ApplyByIndicesImpl<F, Ind, Tuple, t>::value;

template<template<auto> class F, class T, auto t>
struct ApplyImpl {
  static_assert(TL::fast::isList<T>,
                "The second element of Apply MUST be of Tuple-like type!");
};

template<template<auto> class F, class... Ts, template<class...> class Tuple,
         auto t>
struct ApplyImpl<F, Tuple<Ts...>, t> {
  using Indices = EL::fast::MakeList0<int, TL::fast::Size<Tuple<Ts...>>>;
  static constexpr auto value = ApplyByIndices<F, Indices, Tuple, t>;
  using value_type = TypeOf<value>;
  using type = value_type;
};
} // namespace detail

template<template<auto> class F, auto t>
using Apply_t =
    typename detail::ApplyImpl<F, std::remove_cv_t<decltype(t)>, t>::type;

template<template<auto> class F, auto t>
constexpr auto Apply =
    detail::ApplyImpl<F, std::remove_cv_t<decltype(t)>, t>::value;
//--------------------------------------------------------------------------------
// Filter
//--------------------------------------------------------------------------------

namespace detail {
template<auto x>
struct Identity {
  using value_type = decltype(x);
  static constexpr value_type value = x;
};

template<template<auto> class F, class Ind, template<class...> class Tuple,
         auto t>
struct FilterByIndicesImpl {
  static_assert(EL::fast::isList<Ind>, "Internal error of Filter!");
};

template<template<auto> class F, template<class...> class Tuple, auto t,
         int... es>
struct FilterByIndicesImpl<F, EL::List<int, es...>, Tuple, t> {
  using DIList = EL::List<int, (F<Get<es>(t)>::value ? es : -1)...>;
  using IList = EL::fast::EraseAll<DIList, -1>;
  using FT = ApplyByIndicesImpl<Identity, IList, Tuple, t>;
  static constexpr auto value = FT::value;
  using value_type = FT::value_type;
};

template<template<auto> class F, class Ind, template<class...> class Tuple,
         auto t>
constexpr auto FilterByIndices = FilterByIndicesImpl<F, Ind, Tuple, t>::value;

template<template<auto> class F, class T, auto t>
struct FilterImpl {
  static_assert(TL::fast::isList<T>,
                "The second element of Filter MUST be of Tuple-like type!");
};

template<template<auto> class F, class... Ts, template<class...> class Tuple,
         auto t>
struct FilterImpl<F, Tuple<Ts...>, t> {
  using Indices = EL::fast::MakeList0<int, TL::fast::Size<Tuple<Ts...>>>;
  static constexpr auto value = FilterByIndices<F, Indices, Tuple, t>;
  using value_type = TypeOf<value>;
  using type = value_type;
};
} // namespace detail

template<template<auto> class F, auto t>
using Filter_t =
    typename detail::FilterImpl<F, std::remove_cv_t<decltype(t)>, t>::type;

template<template<auto> class F, auto t>
constexpr auto Filter =
    detail::FilterImpl<F, std::remove_cv_t<decltype(t)>, t>::value;
} // namespace Values
} // namespace ext

template<class... Ts>
struct std::tuple_size<ext::Values::Tuple<Ts...>>
    : std::integral_constant<std::size_t, sizeof...(Ts)> {};

template<std::size_t I, class... Ts>
struct std::tuple_element<I, ext::Values::Tuple<Ts...>> {
  using type =
      ext::Values::TypeAt<ext::Values::Tuple<Ts...>, static_cast<int>(I)>;
};
