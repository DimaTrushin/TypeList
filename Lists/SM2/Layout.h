#pragma once

#include "../Logic.h"
#include "../TListBasic.h"
#include "../Tuple.h"

#include <cstddef>
#include <tuple>
#include <type_traits>
#include <utility>

namespace ext {
namespace SM2 {
namespace detail {
//------------------------------------------------------------------------------
// Alignment-sorted product (decision 45): declaration index is the key of
// access; the bases are ordered by alignof, then sizeof, then index.
//------------------------------------------------------------------------------

template<int index, class T>
struct RegionSlot {
  T value;

  RegionSlot() = default;

  template<class Arg>
  explicit RegionSlot(Arg&& arg) noexcept(
      std::is_nothrow_constructible_v<T, Arg&&>)
      : value(static_cast<Arg&&>(arg)) {
  }
};

template<int index, class T>
  requires(EXT_IS_EMPTY(T) && std::is_default_constructible_v<T>)
struct RegionSlot<index, T> {
  [[no_unique_address]] T value{};

  RegionSlot() = default;

  template<class Arg>
  explicit RegionSlot(Arg&& arg) noexcept(
      std::is_nothrow_constructible_v<T, Arg&&>)
      : value(static_cast<Arg&&>(arg)) {
  }
};

template<class Indices, class Types>
struct SortedProductImpl;

template<template<class U, U...> class List, int... is, class... Ts>
struct SortedProductImpl<List<int, is...>, TL::List<Ts...>>
    : RegionSlot<is, Ts>... {
  SortedProductImpl() = default;

  template<class... Args>
  explicit SortedProductImpl(Args&&... args) noexcept(
      (std::is_nothrow_constructible_v<Ts, Args&&> && ...))
      : RegionSlot<is, Ts>(static_cast<Args&&>(args))... {
  }
};

template<class... Ts>
constexpr Logic::detail::Array<unsigned long long, sizeof...(Ts)>
alignmentKeys() noexcept {
  constexpr std::size_t n = sizeof...(Ts);
  Logic::detail::Array<unsigned long long, n> keys{};
  constexpr std::size_t aligns[] = {alignof(Ts)...,};
  constexpr std::size_t sizes[] = {sizeof(Ts)...,};
  for (std::size_t i = 0; i < n; ++i) {
    keys[i] = (~aligns[i] << 32) ^ (sizes[i] << 8) ^ i;
  }
  return keys;
}

template<class... Ts>
constexpr Logic::detail::Array<int, sizeof...(Ts)>
sortedDeclIndices() noexcept {
  constexpr std::size_t n = sizeof...(Ts);
  if constexpr (n == 0) {
    return {};
  } else {
    constexpr auto keys = alignmentKeys<Ts...>();
    constexpr auto entries = Logic::detail::sortedEntries(keys);
    Logic::detail::Array<int, n> order{};
    for (std::size_t i = 0; i < n; ++i)
      order[i] = entries[i].index;
    return order;
  }
}

template<class Order, class... Ts>
struct ProductByOrder;

template<template<class U, U...> class List, int... order, class... Ts>
struct ProductByOrder<List<int, order...>, Ts...> {
  using Types = TL::List<Ts...>;

  template<int i>
  using At = TL::fast::At<Types, i>;

  using type =
      SortedProductImpl<List<int, order...>, TL::List<At<order>...>>;
};

template<class... Ts>
struct SortedProductTypes {
  static constexpr auto order = sortedDeclIndices<Ts...>();

  template<std::size_t... is>
  static constexpr auto indices(std::index_sequence<is...>) {
    return EL::List<int, int(order[is])...>{};
  }

  using Order =
      decltype(indices(std::make_index_sequence<sizeof...(Ts)>{}));
  using type = typename ProductByOrder<Order, Ts...>::type;
};

template<>
struct SortedProductTypes<> {
  struct type {};
};

template<class... Ts>
class SortedProduct : public SortedProductTypes<Ts...>::type {
  using Base = typename SortedProductTypes<Ts...>::type;
  using Types = TL::List<Ts...>;

public:
  using Base::Base;

  template<int i>
  using At = TL::fast::At<Types, i>;

  // auto: g++-14 rejects __type_pack_element in a function signature.
  template<int i>
  auto& at() & noexcept {
    using T = At<i>;
    return static_cast<RegionSlot<i, T>&>(*this).value;
  }

  template<int i>
  const auto& at() const& noexcept {
    using T = At<i>;
    return static_cast<const RegionSlot<i, T>&>(*this).value;
  }

  template<int i>
  auto&& at() && noexcept {
    using T = At<i>;
    return static_cast<T&&>(static_cast<RegionSlot<i, T>&>(*this).value);
  }
};

template<class... Ts>
struct DeclPack {
  using Types = TL::List<Ts...>;
  Values::Tuple<Ts&&...> values;

  template<int i>
  auto&& take() noexcept {
    using Arg = TL::fast::At<Types, i>;
    return static_cast<Arg&&>(Values::GetAs<i, Arg&&>(values));
  }
};

template<std::size_t... is, class... Ts>
SortedProduct<Ts...>
productFromSorted(std::index_sequence<is...>, DeclPack<Ts...>&& pack) noexcept(
    (std::is_nothrow_move_constructible_v<Ts> && ...)) {
  constexpr auto order = sortedDeclIndices<Ts...>();
  return SortedProduct<Ts...>(pack.template take<int(order[is])>()...);
}

// Build a sorted product from values in declaration order.
template<class... Ts>
SortedProduct<Ts...> productFromDecl(Ts&&... values) noexcept(
    (std::is_nothrow_constructible_v<Ts, Ts&&> && ...)) {
  if constexpr (sizeof...(Ts) == 0) {
    return {};
  } else {
    return productFromSorted(
        std::make_index_sequence<sizeof...(Ts)>{},
        DeclPack<Ts...>{
            Values::ForwardAsTuple(static_cast<Ts&&>(values)...)});
  }
}
} // namespace detail
} // namespace SM2
} // namespace ext
