#pragma once
#include "Lists.h"
#include "Signature.h"
#include "Tuple.h"

namespace ext {
namespace Fun {
//--------------------------------------------------------------------------------
// auto_call
//--------------------------------------------------------------------------------
namespace detail {
template<class TList>
struct Call_impl {};

template<template<class U, U...> class TList, int... Es>
struct Call_impl<TList<int, Es...>> {
  template<class F, class T>
  static auto exec(F&& f, T&& data) {
    return std::forward<F>(f)(Values::Get<Es>(std::forward<T>(data))...);
  }
};

template<class List>
struct CallImplBind {
  template<class T>
  struct IndexOf : TL::IndexOfFirst_t<List, T> {};
};

template<class List>
using RemoveRefCV = TL::Map<std::remove_cvref_t, List>;
} // namespace detail

template<class F, class... Args>
constexpr auto auto_call(F&& f, Args&&... args) {
  using ArgList = ArgsOf<F>;
  using CleanArgList = detail::RemoveRefCV<ArgList>;
  using List = TL::List<Args...>;
  using CleanList = detail::RemoveRefCV<List>;
  using IndList =
      TL::Map<detail::CallImplBind<CleanList>::template IndexOf, CleanArgList>;
  using EIndList = EL::FromTList<IndList, EL::List, int>;
  static_assert(TL::Size<CleanList> == TL::Size<TL::NoDuplicates<CleanList>>,
                "The arguments of auto_call MUST be of different type!");
  static_assert(TL::Size<CleanArgList> ==
                    TL::Size<TL::NoDuplicates<CleanArgList>>,
                "The arguments of the first argument of auto_call MUST be of "
                "different type!");
  static_assert(!EL::Contains<EIndList, -1>,
                "The types of the arguments of the first argument of auto_call "
                "MUST be among the types of the arguments of auto_call!");
  using Values::ForwardAsTuple;

  return detail::Call_impl<EIndList>::exec(
      std::forward<F>(f), ForwardAsTuple(std::forward<Args>(args)...));
}
//--------------------------------------------------------------------------------
// Dispatcher
//--------------------------------------------------------------------------------

template<class... Ts>
struct Dispatcher {
  using List = TL::List<Ts...>;
  using CleanList = detail::RemoveRefCV<List>;
  using Tuple = TL::Convert<CleanList, Values::Tuple>;
  static_assert(TL::Size<CleanList> == TL::Size<TL::NoDuplicates<CleanList>>,
                "The data in Dispatcher MUST be of different type!");

  Dispatcher(Ts&&... args) : data(std::move(args)...) {
  }

  template<class F>
  auto call(F&& f) {
    using ArgList = ArgsOf<F>;
    using CleanArgList = detail::RemoveRefCV<ArgList>;
    using IndList = TL::Map<detail::CallImplBind<CleanList>::template IndexOf,
                            CleanArgList>;
    using EIndList = EL::FromTList<IndList, EL::List, int>;
    static_assert(TL::Size<CleanArgList> ==
                      TL::Size<TL::NoDuplicates<CleanArgList>>,
                  "The arguments of the argument of call MUST be of "
                  "different type!");
    static_assert(
        !EL::Contains<EIndList, -1>,
        "The types of the arguments of the argument of call "
        "MUST be among the types of the values stored in Dispatcher!");
    return detail::Call_impl<EIndList>::exec(std::forward<F>(f), data);
  }

  Tuple data;
};
} // namespace Fun
} // namespace ext