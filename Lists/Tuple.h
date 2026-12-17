#pragma once

#include "Lists.h"

#include <concepts>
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
  static constexpr int value = ind;
  using type = T;
  T data;
};

// g++ does not build a [[no_unique_address]] member in place (CWG2403):
// only an empty element is one.
template<int ind, class T>
  requires(EXT_IS_EMPTY(T))
struct Node<ind, T> {
  using value_type = int;
  static constexpr int value = ind;
  using type = T;

  constexpr Node() = default;

  template<class Arg>
    requires(!EXT_IS_SAME(std::remove_cvref_t<Arg>, Node))
  constexpr Node(Arg&& argument) noexcept(
      std::is_nothrow_constructible_v<T, Arg&&>)
      : data(static_cast<Arg&&>(argument)) {
  }

  [[no_unique_address]] T data;
};

// Whether the Node N is built by the brace init from an Arg: not through an
// explicit constructor of the element, nor by narrowing.
template<class N, class Arg>
concept isBuiltFrom =
    requires(Arg&& argument) { N{static_cast<Arg&&>(argument)}; } &&
    (std::is_reference_v<typename N::type> ||
     requires { typename N::type{std::declval<Arg>()}; });

template<class List, class... Ts>
struct TupleImpl {
  static_assert(Logic::False<List>, "Internal error of Tuple!");
};

template<template<class U, U...> class List, int... inds, class... Ts>
struct TupleImpl<List<int, inds...>, Ts...> : Node<inds, Ts>... {
  constexpr TupleImpl() = default;

  template<class... Args>
    requires(sizeof...(Args) == sizeof...(Ts)) &&
            (isBuiltFrom<Node<inds, Ts>, Args> && ...)
  explicit constexpr TupleImpl(Args&&... args) noexcept(
      (std::is_nothrow_constructible_v<Ts, Args&&> && ...))
      : Node<inds, Ts>{static_cast<Args&&>(args)}... {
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
  using TupleType = Tuple;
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
  return Tuple<std::unwrap_ref_decay_t<Ts>...>(static_cast<Ts&&>(args)...);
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
struct TypeAtCheck_t
    : Logic::And_w<isTuple_t<T>, Bool_t<ind >= 0>,
                   Logic::isLess_w<Int_t<ind>, TL::fast::Size_t<T>>> {};

template<class T, int ind, bool isCorrect = TypeAtCheck_t<T, ind>::value>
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
  return T(static_cast<Args&&>(args)...);
}
//--------------------------------------------------------------------------------
// GetAs, Get
//--------------------------------------------------------------------------------

// GetAs<ind, T>: the element ind, of type T. With T given, the element is
// not looked up among all the elements of the Tuple, as Get<ind> does at
// every call, and the type of the Tuple is not a template parameter.
template<int ind, class T>
constexpr T& GetAs(detail::Node<ind, T>& t) noexcept {
  return t.data;
}

template<int ind, class T>
constexpr const T& GetAs(const detail::Node<ind, T>& t) noexcept {
  return t.data;
}

template<int ind, class T>
constexpr T&& GetAs(detail::Node<ind, T>&& t) noexcept {
  return static_cast<T&&>(t.data);
}

template<int ind, class T>
constexpr const T&& GetAs(const detail::Node<ind, T>&& t) noexcept {
  return static_cast<const T&&>(t.data);
}

namespace detail {
// The index of the only element of type T, deduced from its base Node, or -1
// if T is not there or is there more than once. Declared only: it is named
// in unevaluated operands.
template<class T, int ind>
Int_t<ind> IndexOfNode(const Node<ind, T>&) noexcept;

template<class T>
Int_t<-1> IndexOfNode(...) noexcept;

// A Tuple or a class derived from it, found through the inherited TupleType
// and not by deducing the pack of the base: Get must not deduce it per call.
template<class Tup>
concept TupleOrDerived =
    isTuple<typename std::remove_cvref_t<Tup>::TupleType> &&
    EXT_IS_BASE_OF(typename std::remove_cvref_t<Tup>::TupleType,
                   std::remove_cvref_t<Tup>);
} // namespace detail

template<int ind, class Tup>
  requires detail::TupleOrDerived<Tup>
constexpr decltype(auto) Get(Tup&& t) noexcept {
  static_assert(0 <= ind, "The index of Get MUST be non-negative!");
  static_assert(ind < std::remove_cvref_t<Tup>::size,
                "The index of Get MUST be in range of the Tuple!");
  return GetAs<ind>(static_cast<Tup&&>(t));
}

template<class T, class Tup>
  requires detail::TupleOrDerived<Tup>
constexpr decltype(auto) Get(Tup&& t) noexcept {
  constexpr int ind = decltype(detail::IndexOfNode<T>(t))::value;
  if constexpr (ind >= 0) {
    return GetAs<ind, T>(static_cast<Tup&&>(t));
  } else {
    constexpr bool isInTuple =
        TL::fast::Contains<typename std::remove_cvref_t<Tup>::TupleType, T>;
    static_assert(isInTuple, "The type T MUST be in the tuple!");
    static_assert(!isInTuple, "The type T MUST be in the tuple only once!");
  }
}

template<std::size_t ind, class Tup>
  requires detail::TupleOrDerived<Tup>
constexpr decltype(auto) get(Tup&& t) noexcept {
  static_assert(ind < std::remove_cvref_t<Tup>::size,
                "The index of get MUST be in range of the Tuple!");
  return GetAs<static_cast<int>(ind)>(static_cast<Tup&&>(t));
}
//--------------------------------------------------------------------------------
// operator==
//--------------------------------------------------------------------------------

template<class... Ts>
  requires(std::equality_comparable<Ts> && ...)
constexpr bool operator==(const Tuple<Ts...>& left, const Tuple<Ts...>& right) {
  return [&left, &right]<std::size_t... inds>(std::index_sequence<inds...>) {
    return ((GetAs<static_cast<int>(inds), Ts>(left) ==
             GetAs<static_cast<int>(inds), Ts>(right)) &&
            ...);
  }(std::index_sequence_for<Ts...>{});
}
//--------------------------------------------------------------------------------
// Apply
//--------------------------------------------------------------------------------

namespace detail {
template<template<auto> class F, class T, auto t>
struct ApplyImpl {
  static_assert(TL::fast::isList<T>,
                "The second element of Apply MUST be of Tuple-like type!");
};

template<template<auto> class F, class... Ts, template<class...> class Tuple,
         auto t>
struct ApplyImpl<F, Tuple<Ts...>, t> {
  template<std::size_t... es>
  static constexpr auto expand(std::index_sequence<es...>) {
    return Tuple<std::remove_cv_t<
        decltype(F<(static_cast<const Node<static_cast<int>(es), Ts>&>(t)
                        .data)>::value)>...>(
        F<(static_cast<const Node<static_cast<int>(es), Ts>&>(t)
               .data)>::value...);
  }

  static constexpr auto value =
      expand(std::make_index_sequence<sizeof...(Ts)>{});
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
// Declared only. The Node of an index is deduced from the Tuple at once: the
// type at the index is not looked up in the pack, which costs the whole pack
// per index without builtins.
template<int ind, class T>
const Node<ind, T>& nodeOf(const Node<ind, T>& node) noexcept;

template<template<auto> class F, class T, auto t>
struct FilterImpl {
  static_assert(TL::fast::isList<T>,
                "The second element of Filter MUST be of Tuple-like type!");
};

template<template<auto> class F, class... Ts, template<class...> class Tuple,
         auto t>
struct FilterImpl<F, Tuple<Ts...>, t> {
  template<std::size_t... es>
  static constexpr Logic::detail::Array<bool, sizeof...(Ts) + 1>
  maskOf(std::index_sequence<es...>) {
    return {static_cast<bool>(
                F<(static_cast<const Node<static_cast<int>(es), Ts>&>(t)
                       .data)>::value)...,
            false};
  }

  static constexpr Logic::detail::Array<bool, sizeof...(Ts) + 1> mask =
      maskOf(std::make_index_sequence<sizeof...(Ts)>{});

  template<int... ks>
  using KeptIndices = std::integer_sequence<int, ks...>;

  template<class... KeptNodes>
  static constexpr auto make() {
    return Tuple<std::decay_t<typename KeptNodes::type>...>(
        static_cast<const KeptNodes&>(t).data...);
  }

  template<int... ks>
  static constexpr auto expand(std::integer_sequence<int, ks...>) {
    return make<std::remove_cvref_t<decltype(nodeOf<ks>(t))>...>();
  }

  static constexpr auto value =
      expand(typename Logic::detail::Kept<mask>::template Apply<KeptIndices>{});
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
