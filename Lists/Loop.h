#pragma once

#include "Alias.h"
#include "EListBasic.h"

#include <utility>

namespace ext {
namespace Loop {
//--------------------------------------------------------------------------------
// From, To, Step
//--------------------------------------------------------------------------------

using From = AliasE<int, struct FromSizeTTag>;
using To = AliasE<int, struct ToSizeTTag>;
using Step = AliasE<int, struct StepSizeTTag>;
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
  static void Do(Args&&... args) {
    (F<Es>()(std::forward<Args>(args)...), ...);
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
struct ForEachImpl {};

template<template<class U, U...> class TList, class T, T... Es>
struct ForEachImpl<TList<T, Es...>> {
  template<template<T> class F, class... Args>
  static void Do(Args&&... args) {
    (F<Es>()(std::forward<Args>(args)...), ...);
  }
  template<class F, class... Args>
  static void Do(Args&&... args) {
    (F()(Es, std::forward<Args>(args)...), ...);
  }
  template<auto F, class... Args>
  static void Do(Args&&... args) {
    (F(Es, std::forward<Args>(args)...), ...);
  }
};

template<template<auto...> class TList, auto... Es>
struct ForEachImpl<TList<Es...>> {
  template<template<auto> class F, class... Args>
  static void Do(Args&&... args) {
    (F<Es>()(std::forward<Args>(args)...), ...);
  }
  template<class F, class... Args>
  static void Do(Args&&... args) {
    (F()(Es, std::forward<Args>(args)...), ...);
  }
  template<auto F, class... Args>
  static void Do(Args&&... args) {
    (F(Es, std::forward<Args>(args)...), ...);
  }
};

template<template<class...> class TList, class... Ts>
struct ForEachImpl<TList<Ts...>> {
  template<template<class> class F, class... Args>
  static void Do(Args&&... args) {
    (F<Ts>()(std::forward<Args>(args)...), ...);
  }
};
} // namespace detail

template<class TList>
struct ForEach : detail::ForEachImpl<TList> {};
} // namespace Loop
} // namespace ext