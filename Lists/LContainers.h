#pragma once

namespace ext {
namespace EL {
//--------------------------------------------------------------------------------
// Pair, List
//--------------------------------------------------------------------------------

template<auto x, auto y>
struct Pair {
  static constexpr auto first = x;
  static constexpr auto second = y;
};

template<class T, T... Es>
struct List {
  using value_type = T;
};
} // namespace EL
namespace AL {
//--------------------------------------------------------------------------------
// List
//--------------------------------------------------------------------------------

template<auto...>
struct List {};
} // namespace AL
namespace TL {
//--------------------------------------------------------------------------------
// Pair, List
//--------------------------------------------------------------------------------

template<auto x, class U>
struct Pair {
  static constexpr auto first = x;
  using Second = U;
};

template<class... Ts>
struct List {};
} // namespace TL
} // namespace ext
