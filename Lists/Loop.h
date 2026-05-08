#pragma once

#include "AListBasic.h"
#include "Alias.h"
#include "EListBasic.h"
#include "TListBasic.h"

#include <utility>

namespace ext {
namespace Loop {
//--------------------------------------------------------------------------------
// From, To, Step
//--------------------------------------------------------------------------------

using From = AliasE<int, struct FromForLoopTag>;
using To = AliasE<int, struct ToForLoopTag>;
using Step = AliasE<int, struct StepForLoopTag>;
//--------------------------------------------------------------------------------
// For
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct ForImpl {
  static_assert(ext::EL::isList<TList>, "Internal error of For Loop!");
};

template<template<class U, U...> class TList, int... Es>
struct ForImpl<TList<int, Es...>> {
  template<template<int> class F, class... Args>
  static constexpr void Do(Args&&... args) {
    (F<Es>()(std::forward<Args>(args)...), ...);
  }
  template<auto f, class... Args>
  static constexpr void Do(Args&&... args) {
    (f(Es, std::forward<Args>(args)...), ...);
  }
  template<class F, class... Args>
  static constexpr void Do(Args&&... args) {
    (F()(Es, std::forward<Args>(args)...), ...);
  }
};
} // namespace detail

template<From from, To to, Step step = Step{1}>
struct For : detail::ForImpl<ext::EL::MakeList<int, from, to, step>> {};
//--------------------------------------------------------------------------------
// ForEach
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct ForEachImpl {
  static_assert(
      EL::isList<TList> || AL::isList<TList> || TL::isList<TList>,
      "The argument of ForEach MUST be either an element list or a type list!");
};

template<template<class U, U...> class TList, class T, T... Es>
struct ForEachImpl<TList<T, Es...>> {
  template<template<T> class F, class... Args>
  static constexpr void Do(Args&&... args) {
    (F<Es>()(std::forward<Args>(args)...), ...);
  }
  template<class F, class... Args>
  static constexpr void Do(Args&&... args) {
    (F()(Es, std::forward<Args>(args)...), ...);
  }
  template<auto f, class... Args>
  static constexpr void Do(Args&&... args) {
    (f(Es, std::forward<Args>(args)...), ...);
  }
};

template<template<auto...> class TList, auto... Es>
struct ForEachImpl<TList<Es...>> {
  template<template<auto> class F, class... Args>
  static constexpr void Do(Args&&... args) {
    (F<Es>()(std::forward<Args>(args)...), ...);
  }
  template<class F, class... Args>
  static constexpr void Do(Args&&... args) {
    (F()(Es, std::forward<Args>(args)...), ...);
  }
  template<auto F, class... Args>
  static constexpr void Do(Args&&... args) {
    (F(Es, std::forward<Args>(args)...), ...);
  }
};

template<template<class...> class TList, class... Ts>
struct ForEachImpl<TList<Ts...>> {
  template<template<class> class F, class... Args>
  static constexpr void Do(Args&&... args) {
    (F<Ts>()(std::forward<Args>(args)...), ...);
  }
};
} // namespace detail

template<class TList>
struct ForEach : detail::ForEachImpl<TList> {};
} // namespace Loop
} // namespace ext