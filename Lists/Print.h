#pragma once

#include "TypeName.h"

namespace ext {
using Values::StringLiteral;

template<StringLiteral name>
struct Out;

template<class T>
constexpr Out<TypeName::brief<T>()> Print;

template<class T>
constexpr Out<TypeName::full<T>()> PrintFull;

namespace detail {
template<StringLiteral name>
[[nodiscard]] constexpr int printw() noexcept {
  return 0;
}
} // namespace detail

template<class T>
constexpr void print() {
  detail::printw<TypeName::brief<T>()>();
}

template<class T>
constexpr void printFull() {
  detail::printw<TypeName::full<T>()>();
}
} // namespace ext
