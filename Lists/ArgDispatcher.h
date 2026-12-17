#pragma once
#include "Builtins.h"
#include "Lists.h"
#include "Signature.h"
#include "Tuple.h"

#include <cstddef>

namespace ext {
namespace Fun {
//--------------------------------------------------------------------------------
// detail
//--------------------------------------------------------------------------------
namespace detail {
template<class Inds>
struct ApplyInds;

template<template<class U, U...> class L, int... Es>
struct ApplyInds<L<int, Es...>> {
#ifdef EXT_HAS_PACK_INDEXING
  EXT_PACK_INDEXING_BEGIN
  template<class F, class... Args>
  constexpr static decltype(auto) from_pack(F&& f, Args&&... args) {
    return static_cast<F&&>(f)(static_cast<Args...[Es]&&>(args...[Es])...);
  }

  template<auto f, class... Args>
  constexpr static decltype(auto) from_pack(Args&&... args) {
    return f(static_cast<Args...[Es]&&>(args...[Es])...);
  }
  EXT_PACK_INDEXING_END
#else
  template<class F, class... Args>
  constexpr static decltype(auto) from_pack(F&& f, Args&&... args) {
    using Refs = typename Values::Tuple<Args&&...>::Base;
    [[maybe_unused]] Refs refs{static_cast<Args&&>(args)...};
    return static_cast<F&&>(f)(Values::GetAs<Es>(static_cast<Refs&&>(refs))...);
  }

  template<auto f, class... Args>
  constexpr static decltype(auto) from_pack(Args&&... args) {
    using Refs = typename Values::Tuple<Args&&...>::Base;
    [[maybe_unused]] Refs refs{static_cast<Args&&>(args)...};
    return f(Values::GetAs<Es>(static_cast<Refs&&>(refs))...);
  }
#endif

  template<class F, class Tuple>
  constexpr static decltype(auto) from_tuple(F&& f, Tuple& data) {
    return static_cast<F&&>(f)(Values::GetAs<Es>(data)...);
  }

  template<auto f, class Tuple>
  constexpr static decltype(auto) from_tuple(Tuple& data) {
    return f(Values::GetAs<Es>(data)...);
  }
};

template<class Vals>
struct CallImplBind {
  template<class T>
  struct IndexOf : TL::fast::IndexOfFirst_t<Vals, T> {};
  template<class T>
  using IndicesOf = TL::fast::IndicesOf<Vals, T>;
};

template<class List>
using RemoveRefCV = TL::fast::Map<std::remove_cvref_t, List>;

template<class T>
using AddLRef = std::add_lvalue_reference_t<T>;

template<class T>
using AddConstLRef = std::add_lvalue_reference_t<std::add_const_t<T>>;

template<class Pair>
struct CanBind : Bool_t<std::is_convertible_v<TL::fast::Second<Pair>,
                                              TL::fast::First<Pair>>> {};

template<class FnArgs, class Vals, class Inds>
struct canBindAll
    : TL::fast::ifAll_t<
          CanBind, TL::fast::ZipSame<FnArgs, TL::fast::Slice<Vals, Inds>>> {};

template<int v>
constexpr int add(int x) noexcept {
  return x + v;
}
//--------------------------------------------------------------------------------
// AutoCallValues, AutoCallImpl
//--------------------------------------------------------------------------------
// AutoCallValues is instantiated once per call site and AutoCallImpl once per
// call site and signature: a parameter type is searched among the values once
// per call site, however many functions take it.

template<class... CleanVals>
struct IndexOfValue {
  template<class T>
  static constexpr int of =
      Logic::detail::indexOfFirst({EXT_IS_SAME(T, CleanVals)..., false});
};

template<class... Args>
struct AutoCallValues {
  using Index = IndexOfValue<std::remove_cvref_t<Args>...>;
  static constexpr bool areDistinct =
      TL::fast::hasNoDuplicates<TL::List<std::remove_cvref_t<Args>...>>;
  template<int ind, class P>
  static constexpr bool canBind =
      EXT_IS_CONVERTIBLE(builtin::PackAt<ind, Args...>, P);
};

enum class AutoCallMatch { Found, Missing, Repeated };

template<std::size_t nVals, int... inds>
constexpr AutoCallMatch matchOf(std::integer_sequence<int, inds...>) noexcept {
  const int indices[] = {inds..., 0};
  bool isTaken[nVals + 1] = {};
  AutoCallMatch match = AutoCallMatch::Found;
  for (std::size_t i = 0; i < sizeof...(inds); ++i) {
    if (indices[i] < 0) {
      return AutoCallMatch::Missing;
    }
    if (isTaken[indices[i]]) {
      match = AutoCallMatch::Repeated;
    }
    isTaken[indices[i]] = true;
  }
  return match;
}

template<class ValueSet, class Indices, class FnArgs>
struct canBindFound;

template<class ValueSet, int... inds, class... Ps>
struct canBindFound<ValueSet, std::integer_sequence<int, inds...>,
                    TL::List<Ps...>>
    : Bool_t<Logic::And<ValueSet::template canBind<inds, Ps>...>> {};

template<class Indices, class... Args>
struct AutoCallInvoke;

template<int... inds, class... Args>
struct AutoCallInvoke<std::integer_sequence<int, inds...>, Args...> {
  template<auto f>
  static constexpr bool isNothrowCall =
      noexcept(f(std::declval<builtin::PackAt<inds, Args...>>()...));

#ifdef EXT_HAS_PACK_INDEXING
  EXT_PACK_INDEXING_BEGIN
  template<class F>
  constexpr static decltype(auto) apply(F&& f, Args&&... args) {
    return static_cast<F&&>(f)(static_cast<Args...[inds]&&>(args...[inds])...);
  }

  template<auto f>
  constexpr static decltype(auto) call(Args&&... args) {
    return f(static_cast<Args...[inds]&&>(args...[inds])...);
  }
  EXT_PACK_INDEXING_END
#else
  using Refs = typename Values::Tuple<Args&&...>::Base;

  template<class F>
  constexpr static decltype(auto) apply(F&& f, Args&&... args) {
    [[maybe_unused]] Refs refs{static_cast<Args&&>(args)...};
    return static_cast<F&&>(f)(
        Values::GetAs<inds>(static_cast<Refs&&>(refs))...);
  }

  template<auto f>
  constexpr static decltype(auto) call(Args&&... args) {
    [[maybe_unused]] Refs refs{static_cast<Args&&>(args)...};
    return f(Values::GetAs<inds>(static_cast<Refs&&>(refs))...);
  }
#endif
};

// Selected when a static assertion has failed: declared only, so that the call
// adds no errors of its own.
template<class... Args>
struct AutoCallNoInvoke {
  template<auto f>
  static constexpr bool isNothrowCall = true;

  template<class F>
  constexpr static ReturnOf<F> apply(F&& f, Args&&... args);

  template<auto f>
  constexpr static ReturnOf<decltype(f)> call(Args&&... args);
};

template<class ValueSet, class FnArgs>
struct AutoCallImpl;

template<class... Args, class... Ps>
struct AutoCallImpl<AutoCallValues<Args...>, TL::List<Ps...>> {
  using ValueSet = AutoCallValues<Args...>;
  using Index = typename ValueSet::Index;
  using Indices =
      std::integer_sequence<int,
                            Index::template of<std::remove_cvref_t<Ps>>...>;
  static constexpr AutoCallMatch match = matchOf<sizeof...(Args)>(Indices{});
  static_assert(ValueSet::areDistinct,
                "The supplied values of auto_call MUST be of different type!");
  static_assert(
      Logic::IfElse<
          match == AutoCallMatch::Missing,
          TL::fast::hasNoDuplicates_t<TL::List<std::remove_cvref_t<Ps>...>>,
          Bool_t<match != AutoCallMatch::Repeated>>::value,
      "The parameters of the function of auto_call MUST be of different type!");
  static_assert(match != AutoCallMatch::Missing,
                "The types of the parameters of the function of auto_call "
                "MUST be among the types of the supplied values!");
  static constexpr bool canBind =
      Logic::IfElse<match == AutoCallMatch::Missing, Bool_t<true>,
                    canBindFound<ValueSet, Indices, TL::List<Ps...>>>::value;
  static_assert(canBind, "The selected values of auto_call MUST be "
                         "initializable as the function parameters!");
  static constexpr bool isCallable = match != AutoCallMatch::Missing && canBind;

  using Invoke = Logic::IfElse<isCallable, AutoCallInvoke<Indices, Args...>,
                               AutoCallNoInvoke<Args...>>;
};

template<class F>
concept isCallableWithoutObject =
    !std::is_member_pointer_v<std::remove_cvref_t<F>>;
} // namespace detail
//--------------------------------------------------------------------------------
// auto_call
//--------------------------------------------------------------------------------

template<class F, class... Args>
  requires detail::isCallableWithoutObject<F>
constexpr decltype(auto) auto_call(F&& f, Args&&... args) {
  using Impl = detail::AutoCallImpl<detail::AutoCallValues<Args...>, ArgsOf<F>>;
  return Impl::Invoke::apply(static_cast<F&&>(f), static_cast<Args&&>(args)...);
}
//--------------------------------------------------------------------------------
// auto_call<>
//--------------------------------------------------------------------------------

template<auto f, class... Args>
  requires detail::isCallableWithoutObject<decltype(f)>
constexpr decltype(auto) auto_call(Args&&... args) {
  using Impl = detail::AutoCallImpl<detail::AutoCallValues<Args...>,
                                    ArgsOf<decltype(f)>>;
  return Impl::Invoke::template call<f>(static_cast<Args&&>(args)...);
}
//--------------------------------------------------------------------------------
// isNothrowAutoCall<f, Args...>
//--------------------------------------------------------------------------------
// Whether auto_call<f>(args...), with Args as deduced by that call, throws
// nothing, the initialization of the parameters of f included: a parameter
// taken by value is copied by the caller, outside a noexcept f.

template<auto f, class... Args>
constexpr bool isNothrowAutoCall =
    detail::AutoCallImpl<detail::AutoCallValues<Args...>, ArgsOf<decltype(f)>>::
        Invoke::template isNothrowCall<f>;
//--------------------------------------------------------------------------------
// auto_call_first_unused
//--------------------------------------------------------------------------------

namespace detail {

template<class List>
struct CountMultImpl {
  using PList = TL::fast::Enum<List>;
  template<class Pair>
  using Cut = TL::fast::Head<List, TL::fast::First<Pair>::value>;
  template<class Pair>
  using Mult = TL::fast::Count_t<Cut<Pair>, TL::fast::Second<Pair>>;
  using type = TL::fast::Map<Mult, PList>;
};

template<class List>
using CountMult = typename CountMultImpl<List>::type;

template<class Pair>
using IndexT =
    EL::fast::At_t<TL::fast::Second<Pair>, TL::fast::First<Pair>::value>;

template<class Pair>
using IndexGood = Logic::isLess_t<TL::fast::First<Pair>::value,
                                  EL::fast::Size<TL::fast::Second<Pair>>>;

template<bool enough, class FnArgs, class Vals, class ZList>
struct FirstUnusedCall {
  template<class F, class... Args>
  static constexpr void from_pack(F&&, Args&&...) {
  }
  template<auto f, class... Args>
  static constexpr void from_pack_f(Args&&...) {
  }
};

template<class FnArgs, class Vals, class ZList>
struct FirstUnusedCall<true, FnArgs, Vals, ZList> {
  using IndList = TL::fast::Map<IndexT, ZList>;
  using EIndList = EL::fast::FromTList<IndList, EL::List, int>;
  static_assert(
      !EL::fast::Contains<EIndList, -1>,
      "The types of the parameters of the function of auto_call_first_unused "
      "MUST be among the types of the supplied values!");
  static_assert(
      canBindAll<FnArgs, Vals, EIndList>::value,
      "The selected values of auto_call_first_unused MUST be initializable as "
      "the function parameters!");

  template<class F, class... Args>
  static constexpr decltype(auto) from_pack(F&& f, Args&&... args) {
    return ApplyInds<EIndList>::from_pack(static_cast<F&&>(f),
                                          static_cast<Args&&>(args)...);
  }

  template<auto f, class... Args>
  static constexpr decltype(auto) from_pack_f(Args&&... args) {
    return ApplyInds<EIndList>::template from_pack<f>(
        static_cast<Args&&>(args)...);
  }
};
} // namespace detail

template<class F, class... Args>
  requires detail::isCallableWithoutObject<F>
constexpr decltype(auto) auto_call_first_unused(F&& f, Args&&... args) {
  using FnArgs = ArgsOf<F>;
  using CleanFnArgs = detail::RemoveRefCV<FnArgs>;
  using Vals = TL::List<Args...>;
  using CleanVals = detail::RemoveRefCV<Vals>;
  using Occurs = detail::CountMult<CleanFnArgs>;
  using OptionList =
      TL::fast::Map<detail::CallImplBind<CleanVals>::template IndicesOf,
                    CleanFnArgs>;
  static_assert(TL::fast::Size<Occurs> == TL::fast::Size<CleanFnArgs>);
  using ZList = TL::fast::ZipSame<Occurs, OptionList>;
  constexpr bool enough = TL::fast::ifAll<detail::IndexGood, ZList>;
  static_assert(enough, "Not enough values for auto_call_first_unused!");
  return detail::FirstUnusedCall<enough, FnArgs, Vals, ZList>::from_pack(
      static_cast<F&&>(f), static_cast<Args&&>(args)...);
}
//--------------------------------------------------------------------------------
// auto_call_first_unused<>
//--------------------------------------------------------------------------------

template<auto f, class... Args>
  requires detail::isCallableWithoutObject<decltype(f)>
constexpr decltype(auto) auto_call_first_unused(Args&&... args) {
  using FnArgs = ArgsOf<decltype(f)>;
  using CleanFnArgs = detail::RemoveRefCV<FnArgs>;
  using Vals = TL::List<Args...>;
  using CleanVals = detail::RemoveRefCV<Vals>;
  using Occurs = detail::CountMult<CleanFnArgs>;
  using OptionList =
      TL::fast::Map<detail::CallImplBind<CleanVals>::template IndicesOf,
                    CleanFnArgs>;
  static_assert(TL::fast::Size<Occurs> == TL::fast::Size<CleanFnArgs>);
  using ZList = TL::fast::ZipSame<Occurs, OptionList>;
  constexpr bool enough = TL::fast::ifAll<detail::IndexGood, ZList>;
  static_assert(enough, "Not enough values for auto_call_first_unused!");
  return detail::FirstUnusedCall<enough, FnArgs, Vals, ZList>::
      template from_pack_f<f>(static_cast<Args&&>(args)...);
}
//--------------------------------------------------------------------------------
// auto_call_since
//--------------------------------------------------------------------------------

template<int ind, class F, class... Args>
  requires detail::isCallableWithoutObject<F>
constexpr decltype(auto) auto_call_since(F&& f, Args&&... args) {
  using FnArgs = ArgsOf<F>;
  static_assert(ind >= 0, "The index of auto_call_since MUST be non-negative!");
  using HeadFnArgs = TL::fast::Head<FnArgs, ind>;
  static constexpr int HeadN = TL::fast::Size<HeadFnArgs>;
  static_assert(ind == HeadN,
                "The index of auto_call_since MUST NOT exceed the number of "
                "function parameters!");
  using TailFnArgs = TL::fast::PopFront<FnArgs, HeadN>;
  using HeadInds = EL::fast::MakeList0<int, HeadN>;

  using CleanTailFnArgs = detail::RemoveRefCV<TailFnArgs>;
  using Vals = TL::List<Args...>;
  static_assert(HeadN <= TL::fast::Size<Vals>,
                "The index of auto_call_since MUST NOT exceed the number of "
                "supplied values!");
  using CleanTailVals = TL::fast::PopFront<detail::RemoveRefCV<Vals>, HeadN>;
  using IndList =
      TL::fast::Map<detail::CallImplBind<CleanTailVals>::template IndexOf,
                    CleanTailFnArgs>;
  using EIndList = EL::fast::FromTList<IndList, EL::List, int>;
  using ShiftedInds = EL::fast::MapF<detail::add<HeadN>, EIndList>;
  using FullInds = EL::fast::Merge2<HeadInds, ShiftedInds>;
  static_assert(
      TL::fast::hasNoDuplicates<CleanTailVals>,
      "The supplied values starting from the index of auto_call_since MUST "
      "be of different type!");
  static_assert(
      TL::fast::hasNoDuplicates<CleanTailFnArgs>,
      "The parameters starting from the index of the function MUST be of "
      "different type!");
  static_assert(
      !EL::fast::Contains<EIndList, -1>,
      "The types of the parameters starting from the index of the function "
      "MUST be among the types of the supplied values starting from the "
      "index of auto_call_since!");
  static_assert(detail::canBindAll<FnArgs, Vals, FullInds>::value,
                "The selected values of auto_call_since MUST be initializable "
                "as the function parameters!");
  return detail::ApplyInds<FullInds>::from_pack(static_cast<F&&>(f),
                                                static_cast<Args&&>(args)...);
}
//--------------------------------------------------------------------------------
// auto_call_since<>
//--------------------------------------------------------------------------------

template<int ind, auto f, class... Args>
  requires detail::isCallableWithoutObject<decltype(f)>
constexpr decltype(auto) auto_call_since(Args&&... args) {
  using FnArgs = ArgsOf<decltype(f)>;
  static_assert(ind >= 0, "The index of auto_call_since MUST be non-negative!");
  using HeadFnArgs = TL::fast::Head<FnArgs, ind>;
  static constexpr int HeadN = TL::fast::Size<HeadFnArgs>;
  static_assert(ind == HeadN,
                "The index of auto_call_since MUST NOT exceed the number of "
                "function parameters!");
  using TailFnArgs = TL::fast::PopFront<FnArgs, HeadN>;
  using HeadInds = EL::fast::MakeList0<int, HeadN>;

  using CleanTailFnArgs = detail::RemoveRefCV<TailFnArgs>;
  using Vals = TL::List<Args...>;
  static_assert(HeadN <= TL::fast::Size<Vals>,
                "The index of auto_call_since MUST NOT exceed the number of "
                "supplied values!");
  using CleanTailVals = TL::fast::PopFront<detail::RemoveRefCV<Vals>, HeadN>;
  using IndList =
      TL::fast::Map<detail::CallImplBind<CleanTailVals>::template IndexOf,
                    CleanTailFnArgs>;
  using EIndList = EL::fast::FromTList<IndList, EL::List, int>;
  using ShiftedInds = EL::fast::MapF<detail::add<HeadN>, EIndList>;
  using FullInds = EL::fast::Merge2<HeadInds, ShiftedInds>;
  static_assert(
      TL::fast::hasNoDuplicates<CleanTailVals>,
      "The supplied values starting from the index of auto_call_since MUST "
      "be of different type!");
  static_assert(
      TL::fast::hasNoDuplicates<CleanTailFnArgs>,
      "The parameters starting from the index of the function MUST be of "
      "different type!");
  static_assert(
      !EL::fast::Contains<EIndList, -1>,
      "The types of the parameters starting from the index of the function "
      "MUST be among the types of the supplied values starting from the "
      "index of auto_call_since!");
  static_assert(detail::canBindAll<FnArgs, Vals, FullInds>::value,
                "The selected values of auto_call_since MUST be initializable "
                "as the function parameters!");
  return detail::ApplyInds<FullInds>::template from_pack<f>(
      static_cast<Args&&>(args)...);
}
//--------------------------------------------------------------------------------
// Dispatcher
//--------------------------------------------------------------------------------

template<class... Ts>
struct Dispatcher {
  using Vals = TL::List<Ts...>;
  using CleanVals = detail::RemoveRefCV<Vals>;
  using Tuple = TL::fast::Convert<CleanVals, Values::Tuple>;
  using StoredRefs = TL::fast::Map<detail::AddLRef, CleanVals>;
  using StoredConstRefs = TL::fast::Map<detail::AddConstLRef, CleanVals>;
  static_assert(TL::fast::hasNoDuplicates<CleanVals>,
                "The data in Dispatcher MUST be of different type!");

  template<class... Args>
    requires(sizeof...(Args) == sizeof...(Ts)) &&
            (std::is_constructible_v<Ts, Args> && ...)
  constexpr Dispatcher(Args&&... args) : data(static_cast<Args&&>(args)...) {
  }

  template<class F>
    requires detail::isCallableWithoutObject<F>
  constexpr decltype(auto) call(F&& f) {
    using Inds = typename CallCheck<F, StoredRefs>::EIndList;
    return detail::ApplyInds<Inds>::from_tuple(static_cast<F&&>(f), data);
  }

  template<class F>
    requires detail::isCallableWithoutObject<F>
  constexpr decltype(auto) call(F&& f) const {
    using Inds = typename CallCheck<F, StoredConstRefs>::EIndList;
    return detail::ApplyInds<Inds>::from_tuple(static_cast<F&&>(f), data);
  }

  template<auto f>
    requires detail::isCallableWithoutObject<decltype(f)>
  constexpr decltype(auto) call() {
    using Inds = typename CallCheck<decltype(f), StoredRefs>::EIndList;
    return detail::ApplyInds<Inds>::template from_tuple<f>(data);
  }

  template<auto f>
    requires detail::isCallableWithoutObject<decltype(f)>
  constexpr decltype(auto) call() const {
    using Inds = typename CallCheck<decltype(f), StoredConstRefs>::EIndList;
    return detail::ApplyInds<Inds>::template from_tuple<f>(data);
  }

  Tuple data;

private:
  template<class Fn, class BindVals>
  struct CallCheck {
    using FnArgs = ArgsOf<Fn>;
    using CleanFnArgs = detail::RemoveRefCV<FnArgs>;
    using EIndList = EL::fast::FromTList<
        TL::fast::Map<detail::CallImplBind<CleanVals>::template IndexOf,
                      CleanFnArgs>,
        EL::List, int>;
    static_assert(
        TL::fast::hasNoDuplicates<CleanFnArgs>,
        "The parameters of the function of call MUST be of different type!");
    static_assert(
        !EL::fast::Contains<EIndList, -1>,
        "The types of the parameters of the function of call "
        "MUST be among the types of the values stored in Dispatcher!");
    static_assert(detail::canBindAll<FnArgs, BindVals, EIndList>::value,
                  "The stored values of Dispatcher MUST be initializable as "
                  "the function parameters!");
  };
};

template<class... Args>
Dispatcher(Args&&...) -> Dispatcher<std::remove_cvref_t<Args>...>;
} // namespace Fun
} // namespace ext
