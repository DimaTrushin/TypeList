#pragma once

#include <type_traits>
#include <utility>

namespace ext {
namespace detail {
namespace EAlias {

template<class T, class Tag>
struct Enum {
  enum type : T;
};
} // namespace EAlias
} // namespace detail

template<class T, class Tag>
using AliasE = typename detail::EAlias::Enum<T, Tag>::type;

template<class T, class Tag>
struct Alias {
  constexpr explicit Alias(const T& value) noexcept(
      std::is_nothrow_copy_constructible_v<T>)
      : value(value) {
  }

  constexpr explicit Alias(T&& value) noexcept(
      std::is_nothrow_move_constructible_v<T>)
      : value(std::move(value)) {
  }

  constexpr operator const T&() const noexcept {
    return value;
  }

  T value;
};

template<class T, class Tag>
  requires std::is_scalar_v<T>
struct Alias<T, Tag> {
  constexpr explicit Alias(T value) noexcept : value(value) {
  }

  constexpr operator T() const noexcept {
    return value;
  }

  T value;
};
} // namespace ext
