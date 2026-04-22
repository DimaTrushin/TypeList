#pragma once
#include <type_traits>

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
  static_assert(std::is_scalar_v<T>,
                "The type of Alias MUST be a scalar type!");

  constexpr explicit Alias(T value) noexcept : value_(value) {
  }

  constexpr operator T() const noexcept {
    return value_;
  }

private:
  T value_;
};
} // namespace ext
