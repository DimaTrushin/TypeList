#pragma once

#include "AListBasic.h"
#include "Alias.h"
#include "EListBasic.h"
#include "TListBasic.h"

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

template<auto E, class F, class... Args>
constexpr void invoke_elem(F&& f, Args&&... args) {
  if constexpr (requires { f.template operator()<E>(args...); }) {
    f.template operator()<E>(args...);
  } else if constexpr (requires { f(E, args...); }) {
    f(E, args...);
  } else {
    static_assert(false,
                  "The callable of For/ForEach MUST be invocable as "
                  "f.template operator()<E>(args...) or as f(E, args...)!");
  }
}

template<class T, class F, class... Args>
constexpr void invoke_type(F&& f, Args&&... args) {
  if constexpr (requires { f.template operator()<T>(args...); }) {
    f.template operator()<T>(args...);
  } else {
    static_assert(false,
                  "The callable of ForEach on a type list MUST have a "
                  "templated call operator template<class T> operator()(...)!");
  }
}

template<auto... Es>
struct ValueDo {
  template<template<auto> class F, class... Args>
  static constexpr void Do([[maybe_unused]] Args&&... args) {
    (F<Es>()(args...), ...);
  }

  template<class F, class... Args>
  static constexpr void Do([[maybe_unused]] F&& f,
                           [[maybe_unused]] Args&&... args) {
    (invoke_elem<Es>(f, args...), ...);
  }
};

template<class... Ts>
struct TypeDo {
  template<template<class> class F, class... Args>
  static constexpr void Do([[maybe_unused]] Args&&... args) {
    (F<Ts>()(args...), ...);
  }

  template<class F, class... Args>
  static constexpr void Do([[maybe_unused]] F&& f,
                           [[maybe_unused]] Args&&... args) {
    (invoke_type<Ts>(f, args...), ...);
  }
};

template<class TList>
struct ForImpl {
  static_assert(EL::fast::isList<TList>, "Internal error of For Loop!");
};

template<template<class U, U...> class TList, int... Es>
struct ForImpl<TList<int, Es...>> : ValueDo<Es...> {};
} // namespace detail

namespace fast {
template<From from, To to, Step step = Step{1}>
struct For : detail::ForImpl<EL::fast::MakeList<int, from, to, step>> {};

template<To to>
struct For<From{0}, to, Step{1}>
    : detail::ForImpl<EL::fast::MakeList0<int, to>> {};
} // namespace fast

template<From from, To to, Step step = Step{1}>
struct For : detail::ForImpl<EL::MakeList<int, from, to, step>> {};
//--------------------------------------------------------------------------------
// ForEach
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct ForEachImpl {
  static_assert(EL::fast::isList<TList> || AL::fast::isList<TList> ||
                    TL::fast::isList<TList>,
                "The argument of ForEach MUST be an element list, an auto "
                "list, or a type list!");
};

template<template<class U, U...> class TList, class T, T... Es>
struct ForEachImpl<TList<T, Es...>> : ValueDo<Es...> {};

template<template<auto...> class TList, auto... Es>
struct ForEachImpl<TList<Es...>> : ValueDo<Es...> {};

template<template<class...> class TList, class... Ts>
struct ForEachImpl<TList<Ts...>> : TypeDo<Ts...> {};
} // namespace detail

template<class TList>
struct ForEach : detail::ForEachImpl<std::remove_cv_t<TList>> {};
} // namespace Loop
} // namespace ext
