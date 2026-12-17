#pragma once

#include "AListBasic.h"
#include "Alias.h"
#include "EListBasic.h"
#include "TListBasic.h"

#include <cstddef>
#include <type_traits>

namespace ext {
namespace Loop {
//--------------------------------------------------------------------------------
// From, To, Step
//--------------------------------------------------------------------------------

template<class T>
constexpr bool isLoopIndex = std::is_integral_v<T> && !std::is_same_v<T, bool>;

template<class T>
  requires isLoopIndex<T>
using From = AliasE<T, struct FromForLoopTag>;

template<class T>
  requires isLoopIndex<T>
using To = AliasE<T, struct ToForLoopTag>;

template<class T>
  requires isLoopIndex<T>
using Step = AliasE<T, struct StepForLoopTag>;

using FromI = From<int>;
using ToI = To<int>;
using StepI = Step<int>;

using FromUI = From<unsigned int>;
using ToUI = To<unsigned int>;
using StepUI = Step<unsigned int>;

using FromCh = From<char>;
using ToCh = To<char>;
using StepCh = Step<char>;

using FromSz = From<std::size_t>;
using ToSz = To<std::size_t>;
using StepSz = Step<std::size_t>;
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

template<template<auto> class F, auto E, class... Args>
constexpr void invoke_f(Args&&... args) {
  if constexpr (requires { F<E>::operator()(args...); }) {
    F<E>::operator()(args...);
  } else {
    F<E>()(args...);
  }
}

template<template<class> class F, class T, class... Args>
constexpr void invoke_f(Args&&... args) {
  if constexpr (requires { F<T>::operator()(args...); }) {
    F<T>::operator()(args...);
  } else {
    F<T>()(args...);
  }
}

// A braced list, not a fold expression: clang rejects a fold of more than
// 2048 operands, and gcc compiles a long fold in quadratic time.
// A debug build keeps the array. gcc stores no elements of an empty class,
// and drops the whole array at -Og; clang compiles them slower than bools.
#if defined(__clang__)
using Unit = bool;
#else
struct Unit {};
#endif
using Sequenced = Unit[];

template<auto... Es>
struct ValueDo {
  template<template<auto> class F, class... Args>
  static constexpr void Do([[maybe_unused]] Args&&... args) {
    constexpr int staticCount = Logic::detail::countOf(
        {false, requires { F<Es>::operator()(args...); }...});
    if constexpr (staticCount == int(sizeof...(Es))) {
      static_cast<void>(Sequenced{
          Unit(), (static_cast<void>(F<Es>::operator()(args...)), Unit())...});
    } else if constexpr (staticCount == 0) {
      static_cast<void>(
          Sequenced{Unit(), (static_cast<void>(F<Es>()(args...)), Unit())...});
    } else {
      static_cast<void>(
          Sequenced{Unit(), (invoke_f<F, Es>(args...), Unit())...});
    }
  }

  template<class F, class... Args>
  static constexpr void Do([[maybe_unused]] F&& f,
                           [[maybe_unused]] Args&&... args) {
    constexpr int templateCount = Logic::detail::countOf(
        {false, requires { f.template operator()<Es>(args...); }...});
    if constexpr (templateCount == int(sizeof...(Es))) {
      static_cast<void>(Sequenced{
          Unit(),
          (static_cast<void>(f.template operator()<Es>(args...)), Unit())...});
    } else if constexpr (templateCount == 0 &&
                         requires {
                           Sequenced{Unit(),
                                     (static_cast<void>(f(Es, args...)),
                                      Unit())...};
                         }) {
      static_cast<void>(
          Sequenced{Unit(), (static_cast<void>(f(Es, args...)), Unit())...});
    } else {
      static_cast<void>(
          Sequenced{Unit(), (invoke_elem<Es>(f, args...), Unit())...});
    }
  }
};

template<class... Ts>
struct TypeDo {
  template<template<class> class F, class... Args>
  static constexpr void Do([[maybe_unused]] Args&&... args) {
    constexpr int staticCount = Logic::detail::countOf(
        {false, requires { F<Ts>::operator()(args...); }...});
    if constexpr (staticCount == int(sizeof...(Ts))) {
      static_cast<void>(Sequenced{
          Unit(), (static_cast<void>(F<Ts>::operator()(args...)), Unit())...});
    } else if constexpr (staticCount == 0) {
      static_cast<void>(
          Sequenced{Unit(), (static_cast<void>(F<Ts>()(args...)), Unit())...});
    } else {
      static_cast<void>(
          Sequenced{Unit(), (invoke_f<F, Ts>(args...), Unit())...});
    }
  }

  template<class F, class... Args>
  static constexpr void Do([[maybe_unused]] F&& f,
                           [[maybe_unused]] Args&&... args) {
    if constexpr (requires {
                    Sequenced{Unit(), (static_cast<void>(
                                           f.template operator()<Ts>(args...)),
                                       Unit())...};
                  }) {
      static_cast<void>(Sequenced{
          Unit(),
          (static_cast<void>(f.template operator()<Ts>(args...)), Unit())...});
    } else {
      static_cast<void>(
          Sequenced{Unit(), (invoke_type<Ts>(f, args...), Unit())...});
    }
  }
};

template<class TList>
struct ForImpl {
  static_assert(EL::fast::isList<TList>, "Internal error of For Loop!");
};

template<template<class U, U...> class TList, class T, T... Es>
struct ForImpl<TList<T, Es...>> : ValueDo<Es...> {};

template<class T>
consteval auto stepOne() {
  if constexpr (std::is_enum_v<T>) {
    return Step<std::underlying_type_t<T>>{1};
  } else {
    return 1;
  }
}

template<auto from>
constexpr auto step_one = stepOne<decltype(from)>();

template<bool Fast, bool Use0, class T, T from, T to, T step>
struct PickSeq;

template<class T, T from, T to, T step>
struct PickSeq<false, false, T, from, to, step> {
  using type = EL::MakeList<T, from, to, step>;
};

template<class T, T from, T to, T step>
struct PickSeq<false, true, T, from, to, step> {
  using type = EL::MakeList0<T, to>;
};

template<class T, T from, T to, T step>
struct PickSeq<true, false, T, from, to, step> {
  using type = EL::fast::MakeList<T, from, to, step>;
};

template<class T, T from, T to, T step>
struct PickSeq<true, true, T, from, to, step> {
  using type = EL::fast::MakeList0<T, to>;
};

template<bool Fast, auto from, auto to, auto step,
         bool IsEnum = std::is_enum_v<decltype(from)>>
struct ForSeq {
  static_assert(false, "The first argument of For MUST be From<T>!");
  using type = EL::List<int>;
};

template<class T, T from, T to, T step>
constexpr bool goesFromTo = from == to || (from < to) == (step > T{0});

template<bool Fast, class T, T from, T to, T step,
         bool ok = (step != T{0} && (Fast || goesFromTo<T, from, to, step>))>
struct ForSeqPick {
  static_assert(step != T{0}, "The step parameter of For MUST be non-zero!");
  static_assert(step == T{0} || goesFromTo<T, from, to, step>,
                "If From < To the step of For MUST be positive, and if "
                "From > To it MUST be negative!");
  using type = EL::List<T>;
};

template<bool Fast, class T, T from, T to, T step>
struct ForSeqPick<Fast, T, from, to, step, true> {
  using type = typename PickSeq<Fast, (from == T{0} && step == T{1}), T, from,
                                to, step>::type;
};

template<bool Fast, auto from, auto to, auto step>
struct ForSeq<Fast, from, to, step, true> {
  using T = std::underlying_type_t<decltype(from)>;
  static_assert(std::is_same_v<decltype(from), From<T>>,
                "The first argument of For MUST be From<T>!");
  static_assert(std::is_same_v<decltype(to), To<T>>,
                "The second argument of For MUST be To<T>!");
  static_assert(std::is_same_v<decltype(step), Step<T>>,
                "The third argument of For MUST be Step<T>!");
  static constexpr T f = static_cast<T>(from);
  static constexpr T t = static_cast<T>(to);
  static constexpr T s = static_cast<T>(step);
  using type = typename ForSeqPick<Fast, T, f, t, s>::type;
};
} // namespace detail

namespace fast {
template<auto from, auto to, auto step = detail::step_one<from>>
struct For
    : detail::ForImpl<typename detail::ForSeq<true, from, to, step>::type> {};
} // namespace fast

template<auto from, auto to, auto step = detail::step_one<from>>
struct For
    : detail::ForImpl<typename detail::ForSeq<false, from, to, step>::type> {};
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

namespace fast {
template<class TList>
struct ForEach : detail::ForEachImpl<std::remove_cv_t<TList>> {};
} // namespace fast

template<class TList>
struct ForEach : detail::ForEachImpl<std::remove_cv_t<TList>> {};
} // namespace Loop
} // namespace ext
