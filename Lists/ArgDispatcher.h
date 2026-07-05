#pragma once
#include "Lists.h"
#include "Print.h"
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
  constexpr static auto exec(F&& f, T&& data) {
    return std::forward<F>(f)(Values::Get<Es>(std::forward<T>(data))...);
  }
};

template<class List>
struct CallImplBind {
  template<class T>
  struct IndexOf : TL::IndexOfFirst_t<List, T> {};
  template<class T>
  using IndicesOf = TL::IndicesOf<List, T>;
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
// auto_call_first
//--------------------------------------------------------------------------------

template<class F, class... Args>
constexpr auto auto_call_first(F&& f, Args&&... args) {
  using ArgList = ArgsOf<F>;
  using CleanArgList = detail::RemoveRefCV<ArgList>;
  using List = TL::List<Args...>;
  using CleanList = detail::RemoveRefCV<List>;
  using IndList =
      TL::Map<detail::CallImplBind<CleanList>::template IndexOf, CleanArgList>;
  using EIndList = EL::FromTList<IndList, EL::List, int>;
  static_assert(
      !EL::Contains<EIndList, -1>,
      "The types of the arguments of the first argument of auto_call_first "
      "MUST be among the types of the arguments of auto_call_first!");
  using Values::ForwardAsTuple;

  return detail::Call_impl<EIndList>::exec(
      std::forward<F>(f), ForwardAsTuple(std::forward<Args>(args)...));
}
//--------------------------------------------------------------------------------
// auto_call_ord
//--------------------------------------------------------------------------------

namespace detail {

template<class List>
struct CountMultImpl {
  using PList = TL::Enum<List>;
  template<class Pair>
  using Cut = TL::Head<List, TL::First<Pair>::value>;
  template<class Pair>
  using Mult = TL::Count_t<Cut<Pair>, TL::Second<Pair>>;
  using type = TL::Map<Mult, PList>;
};

template<class List>
using CountMult = typename CountMultImpl<List>::type;

template<class Pair>
using IndexT = EL::At_t<TL::Second<Pair>, TL::First<Pair>::value>;

template<class Pair>
using IndexGood =
    Logic::isLess_t<TL::First<Pair>::value, EL::Size<TL::Second<Pair>>>;
} // namespace detail

template<class F, class... Args>
constexpr auto auto_call_ord(F&& f, Args&&... args) {
  using ArgList = ArgsOf<F>;
  using CleanArgList = detail::RemoveRefCV<ArgList>;
  using List = TL::List<Args...>;
  using CleanList = detail::RemoveRefCV<List>;
  using MList = detail::CountMult<CleanArgList>;
  using OptionList =
      TL::Map<detail::CallImplBind<CleanList>::template IndicesOf,
              CleanArgList>;
  static_assert(TL::Size<MList> == TL::Size<CleanArgList>);
  using ZList = TL::Zip<MList, OptionList>;
  static_assert(TL::ifAll<detail::IndexGood, ZList>,
                "Not enough arguments for auto_call_ord!");
  using IndList = TL::Map<detail::IndexT, ZList>;
  using EIndList = EL::FromTList<IndList, EL::List, int>;
  static_assert(
      !EL::Contains<EIndList, -1>,
      "The types of the arguments of the first argument of auto_call_ord "
      "MUST be among the types of the arguments of auto_call_ord!");
  using Values::ForwardAsTuple;

  return detail::Call_impl<EIndList>::exec(
      std::forward<F>(f), ForwardAsTuple(std::forward<Args>(args)...));
}
//--------------------------------------------------------------------------------
// auto_call_since
//--------------------------------------------------------------------------------

namespace detail {
template<int v>
constexpr int add(int x) noexcept {
  return x + v;
}
} // namespace detail

template<int ind, class F, class... Args>
constexpr auto auto_call_since(F&& f, Args&&... args) {
  using ArgList = ArgsOf<F>;
  static_assert(ind >= 0, "The index of auto_call_since MUST be non-negative!");
  using RArgList = TL::Head<ArgList, ind>;
  using AArgList = TL::PopFront<ArgList, TL::Size<RArgList>>;
  using RIndList = EL::MakeList<int, 0, ind>;

  using CleanRArgList = detail::RemoveRefCV<RArgList>;
  using List = TL::List<Args...>;
  using CleanList = TL::PopFront<detail::RemoveRefCV<List>, TL::Size<RArgList>>;
  using IndList =
      TL::Map<detail::CallImplBind<CleanList>::template IndexOf, CleanRArgList>;
  using EIndList = EL::FromTList<IndList, EL::List, int>;
  using EIndList2 = EL::MapF<detail::add<TL::Size<RArgList>>, EIndList>;
  using FullList = EL::Merge2<RIndList, EIndList2>;
  static_assert(TL::Size<CleanList> == TL::Size<TL::NoDuplicates<CleanList>>,
                "The arguments of auto_call MUST be of different type!");
  static_assert(
      TL::Size<CleanRArgList> == TL::Size<TL::NoDuplicates<CleanRArgList>>,
      "The automatic arguments of the first argument of auto_call MUST be of "
      "different type!");
  static_assert(!EL::Contains<EIndList, -1>,
                "The types of the arguments of the first argument of auto_call "
                "MUST be among the types of the arguments of auto_call!");
  using Values::ForwardAsTuple;

  return detail::Call_impl<FullList>::exec(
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

  constexpr Dispatcher(Ts&&... args) : data(std::move(args)...) {
  }

  template<class F>
  constexpr auto call(F&& f) {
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
