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

#if defined(__cpp_pack_indexing)
    template<class F, class... Args>
    constexpr static auto exec(F&& f, Args&&... args) {
        return std::forward<F>(f)(std::forward<Args...[Es]>(args...[Es])...);
    }
#endif
    template<class F, class T>
    constexpr static auto exect(F&& f, T&& data) {
        return std::forward<F>(f)(Values::Get<Es>(std::forward<T>(data))...);
    }
};

template<class List>
struct CallImplBind {
    template<class T>
    struct IndexOf : TL::fast::IndexOfFirst_t<List, T> {};
    template<class T>
    using IndicesOf = TL::fast::IndicesOf<List, T>;
};

template<class List>
using RemoveRefCV = TL::fast::Map<std::remove_cvref_t, List>;
} // namespace detail

template<class F, class... Args>
constexpr auto auto_call(F&& f, Args&&... args) {
    using ArgList = ArgsOf<F>;
    using CleanArgList = detail::RemoveRefCV<ArgList>;
    using List = TL::List<Args...>;
    using CleanList = detail::RemoveRefCV<List>;
    using IndList =
        TL::fast::Map<detail::CallImplBind<CleanList>::template IndexOf,
                      CleanArgList>;

    using EIndList = EL::fast::FromTList<IndList, EL::List, int>;
    static_assert(TL::fast::Size<CleanList> ==
                      TL::fast::Size<TL::fast::NoDuplicates<CleanList>>,
                  "The arguments of auto_call MUST be of different type!");
    static_assert(TL::fast::Size<CleanArgList> ==
                      TL::fast::Size<TL::fast::NoDuplicates<CleanArgList>>,
                  "The arguments of the first argument of auto_call MUST be of "
                  "different type!");
    static_assert(!EL::fast::Contains<EIndList, -1>,
                  "The types of the arguments of the first argument of auto_call "
                  "MUST be among the types of the arguments of auto_call!");
    using Values::ForwardAsTuple;

#if defined(__cpp_pack_indexing)
    return detail::Call_impl<EIndList>::exec(std::forward<F>(f),
                                             std::forward<Args>(args)...);
#else
    return detail::Call_impl<EIndList>::exect(
        std::forward<F>(f), ForwardAsTuple(std::forward<Args>(args)...));
#endif
}
//--------------------------------------------------------------------------------
// auto_call<>
//--------------------------------------------------------------------------------

namespace detail {
template<auto f, class TList>
struct CallT_impl {};

template<auto f, template<class U, U...> class TList, int... Es>
struct CallT_impl<f, TList<int, Es...>> {
#if defined(__cpp_pack_indexing)
    template<class... Args>
    constexpr static auto exec(Args&&... args) {
        return f(std::forward<Args...[Es]>(args...[Es])...);
    }
#endif
    template<class T>
    constexpr static auto exect(T&& data) {
        return f(Values::Get<Es>(std::forward<T>(data))...);
    }
};
} // namespace detail

template<auto f, class... Args>
constexpr auto auto_call(Args&&... args) {
    using ArgList = ArgsOf<decltype(f)>;
    using CleanArgList = detail::RemoveRefCV<ArgList>;
    using List = TL::List<Args...>;
    using CleanList = detail::RemoveRefCV<List>;
    using IndList =
        TL::fast::Map<detail::CallImplBind<CleanList>::template IndexOf,
                      CleanArgList>;

    using EIndList = EL::fast::FromTList<IndList, EL::List, int>;
    static_assert(TL::fast::Size<CleanList> ==
                      TL::fast::Size<TL::fast::NoDuplicates<CleanList>>,
                  "The arguments of auto_call MUST be of different type!");
    static_assert(TL::fast::Size<CleanArgList> ==
                      TL::fast::Size<TL::fast::NoDuplicates<CleanArgList>>,
                  "The arguments of the first argument of auto_call MUST be of "
                  "different type!");
    static_assert(!EL::fast::Contains<EIndList, -1>,
                  "The types of the arguments of the first argument of auto_call "
                  "MUST be among the types of the arguments of auto_call!");
    using Values::ForwardAsTuple;

#if defined(__cpp_pack_indexing)
    return detail::CallT_impl<f, EIndList>::exec(std::forward<Args>(args)...);
#else
    return detail::CallT_impl<f, EIndList>::exect(
        ForwardAsTuple(std::forward<Args>(args)...));
#endif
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
        TL::fast::Map<detail::CallImplBind<CleanList>::template IndexOf,
                      CleanArgList>;
    using EIndList = EL::fast::FromTList<IndList, EL::List, int>;
    static_assert(
        !EL::fast::Contains<EIndList, -1>,
        "The types of the arguments of the first argument of auto_call_first "
        "MUST be among the types of the arguments of auto_call_first!");
    using Values::ForwardAsTuple;

#if defined(__cpp_pack_indexing)
#else
#endif
    return detail::Call_impl<EIndList>::exect(
        std::forward<F>(f), ForwardAsTuple(std::forward<Args>(args)...));
}
//--------------------------------------------------------------------------------
// auto_call_first<>
//--------------------------------------------------------------------------------

template<auto f, class... Args>
constexpr auto auto_call_first(Args&&... args) {
    using ArgList = ArgsOf<decltype(f)>;
    using CleanArgList = detail::RemoveRefCV<ArgList>;
    using List = TL::List<Args...>;
    using CleanList = detail::RemoveRefCV<List>;
    using IndList =
        TL::fast::Map<detail::CallImplBind<CleanList>::template IndexOf,
                      CleanArgList>;
    using EIndList = EL::fast::FromTList<IndList, EL::List, int>;
    static_assert(
        !EL::fast::Contains<EIndList, -1>,
        "The types of the arguments of the first argument of auto_call_first "
        "MUST be among the types of the arguments of auto_call_first!");
    using Values::ForwardAsTuple;

#if defined(__cpp_pack_indexing)
#else
#endif
    return detail::CallT_impl<f, EIndList>::exect(
        ForwardAsTuple(std::forward<Args>(args)...));
}
//--------------------------------------------------------------------------------
// auto_call_ord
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
} // namespace detail

template<class F, class... Args>
constexpr auto auto_call_ord(F&& f, Args&&... args) {
    using ArgList = ArgsOf<F>;
    using CleanArgList = detail::RemoveRefCV<ArgList>;
    using List = TL::List<Args...>;
    using CleanList = detail::RemoveRefCV<List>;
    using MList = detail::CountMult<CleanArgList>;
    using OptionList =
        TL::fast::Map<detail::CallImplBind<CleanList>::template IndicesOf,
                      CleanArgList>;
    static_assert(TL::fast::Size<MList> == TL::fast::Size<CleanArgList>);
    using ZList = TL::fast::ZipSame<MList, OptionList>;
    static_assert(TL::fast::ifAll<detail::IndexGood, ZList>,
                  "Not enough arguments for auto_call_ord!");
    using IndList = TL::fast::Map<detail::IndexT, ZList>;
    using EIndList = EL::fast::FromTList<IndList, EL::List, int>;
    static_assert(
        !EL::fast::Contains<EIndList, -1>,
        "The types of the arguments of the first argument of auto_call_ord "
        "MUST be among the types of the arguments of auto_call_ord!");
    using Values::ForwardAsTuple;

#if defined(__cpp_pack_indexing)
    return detail::Call_impl<EIndList>::exec(std::forward<F>(f),
                                             std::forward<Args>(args)...);
#else
    return detail::Call_impl<EIndList>::exect(
        std::forward<F>(f), ForwardAsTuple(std::forward<Args>(args)...));
#endif
}
//--------------------------------------------------------------------------------
// auto_call_ord<>
//--------------------------------------------------------------------------------

template<auto f, class... Args>
constexpr auto auto_call_ord(Args&&... args) {
    using ArgList = ArgsOf<decltype(f)>;
    using CleanArgList = detail::RemoveRefCV<ArgList>;
    using List = TL::List<Args...>;
    using CleanList = detail::RemoveRefCV<List>;
    using MList = detail::CountMult<CleanArgList>;
    using OptionList =
        TL::fast::Map<detail::CallImplBind<CleanList>::template IndicesOf,
                      CleanArgList>;
    static_assert(TL::fast::Size<MList> == TL::fast::Size<CleanArgList>);
    using ZList = TL::fast::ZipSame<MList, OptionList>;
    static_assert(TL::fast::ifAll<detail::IndexGood, ZList>,
                  "Not enough arguments for auto_call_ord!");
    using IndList = TL::fast::Map<detail::IndexT, ZList>;
    using EIndList = EL::fast::FromTList<IndList, EL::List, int>;
    static_assert(
        !EL::fast::Contains<EIndList, -1>,
        "The types of the arguments of the first argument of auto_call_ord "
        "MUST be among the types of the arguments of auto_call_ord!");
    using Values::ForwardAsTuple;

#if defined(__cpp_pack_indexing)
    return detail::CallT_impl<f, EIndList>::exec(std::forward<Args>(args)...);
#else
    return detail::CallT_impl<f, EIndList>::exect(
        ForwardAsTuple(std::forward<Args>(args)...));
#endif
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
    using RArgList = TL::fast::Head<ArgList, ind>;
    using AArgList = TL::fast::PopFront<ArgList, TL::fast::Size<RArgList>>;
    using RIndList = EL::fast::MakeList0<int, ind>;

    using CleanRArgList = detail::RemoveRefCV<RArgList>;
    using List = TL::List<Args...>;
    using CleanList =
        TL::fast::PopFront<detail::RemoveRefCV<List>, TL::fast::Size<RArgList>>;
    using IndList =
        TL::fast::Map<detail::CallImplBind<CleanList>::template IndexOf,
                      CleanRArgList>;
    using EIndList = EL::fast::FromTList<IndList, EL::List, int>;
    using EIndList2 =
        EL::fast::MapF<detail::add<TL::fast::Size<RArgList>>, EIndList>;
    using FullList = EL::fast::Merge2<RIndList, EIndList2>;
    static_assert(TL::fast::Size<CleanList> ==
                      TL::fast::Size<TL::fast::NoDuplicates<CleanList>>,
                  "The arguments of auto_call MUST be of different type!");
    static_assert(
        TL::fast::Size<CleanRArgList> ==
            TL::fast::Size<TL::fast::NoDuplicates<CleanRArgList>>,
        "The automatic arguments of the first argument of auto_call MUST be of "
        "different type!");
    static_assert(!EL::fast::Contains<EIndList, -1>,
                  "The types of the arguments of the first argument of auto_call "
                  "MUST be among the types of the arguments of auto_call!");
    using Values::ForwardAsTuple;

#if defined(__cpp_pack_indexing)
    return detail::Call_impl<FullList>::exec(std::forward<F>(f),
                                             std::forward<Args>(args)...);
#else
    return detail::Call_impl<FullList>::exect(
        std::forward<F>(f), ForwardAsTuple(std::forward<Args>(args)...));
#endif
}
//--------------------------------------------------------------------------------
// auto_call_since<>
//--------------------------------------------------------------------------------

template<auto f, int ind, class... Args>
constexpr auto auto_call_since(Args&&... args) {
    using ArgList = ArgsOf<decltype(f)>;
    static_assert(ind >= 0, "The index of auto_call_since MUST be non-negative!");
    using RArgList = TL::fast::Head<ArgList, ind>;
    using AArgList = TL::fast::PopFront<ArgList, TL::fast::Size<RArgList>>;
    using RIndList = EL::fast::MakeList0<int, ind>;

    using CleanRArgList = detail::RemoveRefCV<RArgList>;
    using List = TL::List<Args...>;
    using CleanList =
        TL::fast::PopFront<detail::RemoveRefCV<List>, TL::fast::Size<RArgList>>;
    using IndList =
        TL::fast::Map<detail::CallImplBind<CleanList>::template IndexOf,
                      CleanRArgList>;
    using EIndList = EL::fast::FromTList<IndList, EL::List, int>;
    using EIndList2 =
        EL::fast::MapF<detail::add<TL::fast::Size<RArgList>>, EIndList>;
    using FullList = EL::fast::Merge2<RIndList, EIndList2>;
    static_assert(TL::fast::Size<CleanList> ==
                      TL::fast::Size<TL::fast::NoDuplicates<CleanList>>,
                  "The arguments of auto_call MUST be of different type!");
    static_assert(
        TL::fast::Size<CleanRArgList> ==
            TL::fast::Size<TL::fast::NoDuplicates<CleanRArgList>>,
        "The automatic arguments of the first argument of auto_call MUST be of "
        "different type!");
    static_assert(!EL::fast::Contains<EIndList, -1>,
                  "The types of the arguments of the first argument of auto_call "
                  "MUST be among the types of the arguments of auto_call!");
    using Values::ForwardAsTuple;

#if defined(__cpp_pack_indexing)
    return detail::CallT_impl<f, FullList>::exec(std::forward<Args>(args)...);
#else
    return detail::CallT_impl<f, FullList>::exect(
        ForwardAsTuple(std::forward<Args>(args)...));
#endif
}
//--------------------------------------------------------------------------------
// Dispatcher
//--------------------------------------------------------------------------------

template<class... Ts>
struct Dispatcher {
    using List = TL::List<Ts...>;
    using CleanList = detail::RemoveRefCV<List>;
    using Tuple = TL::fast::Convert<CleanList, Values::Tuple>;
    static_assert(TL::fast::Size<CleanList> ==
                      TL::fast::Size<TL::fast::NoDuplicates<CleanList>>,
                  "The data in Dispatcher MUST be of different type!");

    constexpr Dispatcher(Ts&&... args) : data(std::move(args)...) {
    }

    template<class F>
    constexpr auto call(F&& f) {
        using ArgList = ArgsOf<F>;
        using CleanArgList = detail::RemoveRefCV<ArgList>;
        using IndList =
            TL::fast::Map<detail::CallImplBind<CleanList>::template IndexOf,
                          CleanArgList>;
        using EIndList = EL::fast::FromTList<IndList, EL::List, int>;
        static_assert(TL::fast::Size<CleanArgList> ==
                          TL::fast::Size<TL::fast::NoDuplicates<CleanArgList>>,
                      "The arguments of the argument of call MUST be of "
                      "different type!");
        static_assert(
            !EL::fast::Contains<EIndList, -1>,
            "The types of the arguments of the argument of call "
            "MUST be among the types of the values stored in Dispatcher!");
        return detail::Call_impl<EIndList>::exect(std::forward<F>(f), data);
    }

    template<auto f>
    constexpr auto call() {
        using ArgList = ArgsOf<decltype(f)>;
        using CleanArgList = detail::RemoveRefCV<ArgList>;
        using IndList =
            TL::fast::Map<detail::CallImplBind<CleanList>::template IndexOf,
                          CleanArgList>;
        using EIndList = EL::fast::FromTList<IndList, EL::List, int>;
        static_assert(TL::fast::Size<CleanArgList> ==
                          TL::fast::Size<TL::fast::NoDuplicates<CleanArgList>>,
                      "The arguments of the argument of call MUST be of "
                      "different type!");
        static_assert(
            !EL::fast::Contains<EIndList, -1>,
            "The types of the arguments of the argument of call "
            "MUST be among the types of the values stored in Dispatcher!");
        return detail::CallT_impl<f, EIndList>::exect(data);
    }

    Tuple data;
};
} // namespace Fun
} // namespace ext
