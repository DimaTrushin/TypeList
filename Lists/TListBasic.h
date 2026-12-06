#pragma once

#include "AListBasic.h"
#include "Builtins.h"
#include "EListBasic.h"
#include "Values.h"

#include <array>
#include <bit>
#include <limits>
#include <type_traits>
#include <utility>

namespace ext {
namespace TL {
//--------------------------------------------------------------------------------
// Logic
//--------------------------------------------------------------------------------
namespace Logic = ext::Logic;

using Logic::IfElse;
using Logic::IfElse_t;
using Logic::IfElse_u;
using Logic::IfElse_v;
using Logic::IfElse_w;

using Logic::And;
using Logic::And_t;
using Logic::And_u;
using Logic::And_w;

using Logic::Or;
using Logic::Or_t;
using Logic::Or_u;
using Logic::Or_w;

using Logic::Not;
using Logic::Not_t;
using Logic::Not_u;
using Logic::Not_w;

using Logic::Imply;
using Logic::Imply_t;
using Logic::Imply_u;
using Logic::Imply_w;

namespace detail {
using Logic::False;
}

using Logic::areSame2;
using Logic::areSame2_t;
using Logic::areSame2_u;
using Logic::areSame2_w;

using Logic::areSame;
using Logic::areSame_t;
using Logic::areSame_u;
using Logic::areSame_w;

using Values::Bool_t;
using Values::Int_t;
using Values::Type_t;
using Values::Value_t;

using Logic::areEqualValues_u;
using Logic::areEqualValues_w;
using Logic::isGreater_u;
using Logic::isGreater_w;
using Logic::isLess_u;
using Logic::isLess_w;
using Logic::isNotGreater_u;
using Logic::isNotGreater_w;
using Logic::isNotLess_u;
using Logic::isNotLess_w;

//--------------------------------------------------------------------------------
// isList
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct isListImpl : Bool_t<false> {};

template<template<class...> class TList, class... Ts>
struct isListImpl<TList<Ts...>> : Bool_t<true> {};
} // namespace detail

namespace fast {
template<class TList>
struct isList_t : detail::isListImpl<TList> {};

template<class TList>
constexpr bool isList = isList_t<TList>::value;

template<class WList>
struct isList_w : isList_t<typename WList::type> {};

template<class WList>
constexpr bool isList_u = isList_w<WList>::value;
} // namespace fast

template<class TList>
struct isList_t : detail::isListImpl<std::remove_cv_t<TList>> {};

template<class TList>
constexpr bool isList = isList_t<TList>::value;

template<class WList>
struct isList_w : isList_t<typename WList::type> {};

template<class WList>
constexpr bool isList_u = isList_w<WList>::value;
//--------------------------------------------------------------------------------
// EmptyLike
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct EmptyLikeImpl {
  static_assert(fast::isList<TList>,
                "The first argument of EmptyLike MUST be a type list!");
  using type = void;
};

template<template<class...> class TList, class... Ts>
struct EmptyLikeImpl<TList<Ts...>> {
  using type = TList<>;
};
} // namespace detail

namespace fast {
template<class TList>
struct EmptyLike_t : detail::EmptyLikeImpl<TList> {};

template<class TList>
using EmptyLike = typename EmptyLike_t<TList>::type;

template<class WList>
struct EmptyLike_w : EmptyLike_t<typename WList::type> {};

template<class WList>
using EmptyLike_u = typename EmptyLike_w<WList>::type;
} // namespace fast

template<class TList>
struct EmptyLike_t : detail::EmptyLikeImpl<std::remove_cv_t<TList>> {};

template<class TList>
using EmptyLike = typename EmptyLike_t<TList>::type;

template<class WList>
struct EmptyLike_w : EmptyLike_t<typename WList::type> {};

template<class WList>
using EmptyLike_u = typename EmptyLike_w<WList>::type;
//--------------------------------------------------------------------------------
// areSame2Lists
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct areSame2ListsImpl : Bool_t<false> {};

template<template<class...> class TList, class... T1s, class... T2s>
struct areSame2ListsImpl<TList<T1s...>, TList<T2s...>> : Bool_t<true> {};

} // namespace detail

namespace fast {
template<class TList1, class TList2>
struct areSame2Lists_t : detail::areSame2ListsImpl<TList1, TList2> {};

template<class TList1, class TList2>
constexpr bool areSame2Lists = areSame2Lists_t<TList1, TList2>::value;

template<class WList1, class WList2>
struct areSame2Lists_w
    : areSame2Lists_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
constexpr bool areSame2Lists_u = areSame2Lists_w<WList1, WList2>::value;
} // namespace fast

template<class TList1, class TList2>
struct areSame2Lists_t : detail::areSame2ListsImpl<std::remove_cv_t<TList1>,
                                                   std::remove_cv_t<TList2>> {};

template<class TList1, class TList2>
constexpr bool areSame2Lists = areSame2Lists_t<TList1, TList2>::value;

template<class WList1, class WList2>
struct areSame2Lists_w
    : areSame2Lists_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
constexpr bool areSame2Lists_u = areSame2Lists_w<WList1, WList2>::value;
//--------------------------------------------------------------------------------
// areSameLists
//--------------------------------------------------------------------------------

namespace detail {

template<template<class...> class TList>
struct ListKind;

struct NoListKind;

template<class T>
struct ListKindOf {
  using type = NoListKind;
};

template<template<class...> class TList, class... Ts>
struct ListKindOf<TList<Ts...>> {
  using type = ListKind<TList>;
};

template<class... Kinds>
struct areSameListKinds : Bool_t<true> {};

template<class Kind, class... Kinds>
struct areSameListKinds<Kind, Kinds...>
    : Bool_t<!EXT_IS_SAME(Kind, NoListKind) &&
             And<EXT_IS_SAME(Kind, Kinds)...>> {};

template<class Kind>
struct areSameListKinds<Kind> : Bool_t<true> {};

template<class... TLists>
struct areSameListsImpl
    : areSameListKinds<typename ListKindOf<TLists>::type...> {};
} // namespace detail

namespace fast {
template<class... TLists>
struct areSameLists_t : detail::areSameListsImpl<TLists...> {};

template<class... TLists>
constexpr bool areSameLists = areSameLists_t<TLists...>::value;

template<class... WLists>
struct areSameLists_w : areSameLists_t<typename WLists::type...> {};

template<class... WLists>
constexpr bool areSameLists_u = areSameLists_w<WLists...>::value;
} // namespace fast

template<class... TLists>
struct areSameLists_t : detail::areSameListsImpl<std::remove_cv_t<TLists>...> {
};

template<class... TLists>
constexpr bool areSameLists = areSameLists_t<TLists...>::value;

template<class... WLists>
struct areSameLists_w : areSameLists_t<typename WLists::type...> {};

template<class... WLists>
constexpr bool areSameLists_u = areSameLists_w<WLists...>::value;
//--------------------------------------------------------------------------------
// ListTemplate
//--------------------------------------------------------------------------------

namespace detail {
template<class TList>
struct ListTemplateImpl {
  static_assert(fast::isList<TList>,
                "The argument of ListTemplate MUST be a type list!");
};

template<template<class...> class TList, class... Ts>
struct ListTemplateImpl<TList<Ts...>> {
  template<class... Us>
  using type = TList<Us...>;
};
} // namespace detail

namespace fast {
template<class TList>
struct ListTemplate_t : detail::ListTemplateImpl<TList> {};

template<class WList>
struct ListTemplate_w : ListTemplate_t<typename WList::type> {};
} // namespace fast

template<class TList>
struct ListTemplate_t : detail::ListTemplateImpl<std::remove_cv_t<TList>> {};

template<class WList>
struct ListTemplate_w : ListTemplate_t<typename WList::type> {};
//--------------------------------------------------------------------------------
// Convert
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, template<class...> class TList1>
struct ConvertImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Convert MUST be a type list!");
  using type = void;
};

template<template<class...> class TList, class... Ts,
         template<class...> class TList1>
struct ConvertImpl<TList<Ts...>, TList1> {
  using type = TList1<Ts...>;
};

struct ListConverter {
  template<class... Ts>
  using type = List<Ts...>;
};
} // namespace detail

namespace fast {
template<class TList, template<class...> class TList1 = List>
struct Convert_t : detail::ConvertImpl<TList, TList1> {};

template<class TList, template<class...> class TList1 = List>
using Convert = typename Convert_t<TList, TList1>::type;

template<class WList, class WList1 = detail::ListConverter>
struct Convert_w : Convert_t<typename WList::type, WList1::template type> {};

template<class WList, class WList1 = detail::ListConverter>
using Convert_u = typename Convert_w<WList, WList1>::type;

template<class TList>
struct ConvertToList_t : Convert_t<TList, List> {};

template<class TList>
using ConvertToList = typename ConvertToList_t<TList>::type;

template<class WList>
struct ConvertToList_w : Convert_w<WList, detail::ListConverter> {};

template<class WList>
using ConvertToList_u = typename ConvertToList_w<WList>::type;
} // namespace fast

template<class TList, template<class...> class TList1 = List>
struct Convert_t : detail::ConvertImpl<std::remove_cv_t<TList>, TList1> {};

template<class TList, template<class...> class TList1 = List>
using Convert = typename Convert_t<TList, TList1>::type;

template<class WList, class WList1 = detail::ListConverter>
struct Convert_w : Convert_t<typename WList::type, WList1::template type> {};

template<class WList, class WList1 = detail::ListConverter>
using Convert_u = typename Convert_w<WList, WList1>::type;

template<class TList>
struct ConvertToList_t : Convert_t<TList, List> {};

template<class TList>
using ConvertToList = typename ConvertToList_t<TList>::type;

template<class WList>
struct ConvertToList_w : Convert_w<WList, detail::ListConverter> {};

template<class WList>
using ConvertToList_u = typename ConvertToList_w<WList>::type;
//--------------------------------------------------------------------------------
// ConvertLike
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class NList>
struct ConvertLikeImpl {
  static_assert(fast::isList<TList>,
                "The first argument of ConvertLike MUST be a type list!");
  static_assert(fast::isList<NList>,
                "The second argument of ConvertLike MUST be a type list!");
  using type = void;
};

template<template<class...> class TList, class... Ts1,
         template<class...> class NList, class... Ts2>
struct ConvertLikeImpl<TList<Ts1...>, NList<Ts2...>> {
  using type = NList<Ts1...>;
};
} // namespace detail

namespace fast {
template<class TList, class NList>
struct ConvertLike_t : detail::ConvertLikeImpl<TList, NList> {};

template<class TList, class NList>
using ConvertLike = typename ConvertLike_t<TList, NList>::type;

template<class WList, class WNList>
struct ConvertLike_w
    : ConvertLike_t<typename WList::type, typename WNList::type> {};

template<class WList, class WNList>
using ConvertLike_u = typename ConvertLike_w<WList, WNList>::type;
} // namespace fast

template<class TList, class NList>
struct ConvertLike_t : detail::ConvertLikeImpl<std::remove_cv_t<TList>,
                                               std::remove_cv_t<NList>> {};

template<class TList, class NList>
using ConvertLike = typename ConvertLike_t<TList, NList>::type;

template<class WList, class WNList>
struct ConvertLike_w
    : ConvertLike_t<typename WList::type, typename WNList::type> {};

template<class WList, class WNList>
using ConvertLike_u = typename ConvertLike_w<WList, WNList>::type;
//--------------------------------------------------------------------------------
// MakeLike
//--------------------------------------------------------------------------------

namespace detail {

template<bool isCorrect, class TList, class... Ts>
struct MakeLikeImpl {
  static_assert(fast::isList<TList>,
                "The first argument of MakeLike MUST be a type list!");
  using type = void;
};

template<class TList, class... Ts>
struct MakeLikeImpl<true, TList, Ts...> {
  using type = fast::ConvertLike<List<Ts...>, TList>;
};
} // namespace detail

namespace fast {
template<class TList, class... Ts>
struct MakeLike_t : detail::MakeLikeImpl<true, TList, Ts...> {};

template<class TList, class... Ts>
using MakeLike = typename MakeLike_t<TList, Ts...>::type;

template<class WList, class... WTs>
struct MakeLike_w : MakeLike_t<typename WList::type, typename WTs::type...> {};

template<class WList, class... WTs>
using MakeLike_u = typename MakeLike_w<WList, WTs...>::type;
} // namespace fast

template<class TList, class... Ts>
struct MakeLike_t
    : detail::MakeLikeImpl<isList<TList>, std::remove_cv_t<TList>, Ts...> {};

template<class TList, class... Ts>
using MakeLike = typename MakeLike_t<TList, Ts...>::type;

template<class WList, class... WTs>
struct MakeLike_w : MakeLike_t<typename WList::type, typename WTs::type...> {};

template<class WList, class... WTs>
using MakeLike_u = typename MakeLike_w<WList, WTs...>::type;
//--------------------------------------------------------------------------------
// Size
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct SizeImpl {
  static_assert(fast::isList<TList>,
                "The argument of Size MUST be a type list!");
};

template<template<class...> class TList, class... Ts>
struct SizeImpl<TList<Ts...>> : Int_t<sizeof...(Ts)> {};

} // namespace detail

namespace fast {
template<class TList>
struct Size_t : detail::SizeImpl<TList> {};

template<class TList>
constexpr int Size = Size_t<TList>::value;

template<class WList>
struct Size_w : Size_t<typename WList::type> {};

template<class WList>
constexpr int Size_u = Size_w<WList>::value;
} // namespace fast

template<class TList>
struct Size_t : detail::SizeImpl<std::remove_cv_t<TList>> {};

template<class TList>
constexpr int Size = Size_t<TList>::value;

template<class WList>
struct Size_w : Size_t<typename WList::type> {};

template<class WList>
constexpr int Size_u = Size_w<WList>::value;
//--------------------------------------------------------------------------------
// isEmpty
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct isEmptyImpl {
  static_assert(fast::isList<TList>,
                "The argument of isEmpty MUST be a type list!");
};

template<template<class...> class TList, class... Ts>
struct isEmptyImpl<TList<Ts...>> : Bool_t<(sizeof...(Ts) == 0)> {};
} // namespace detail

namespace fast {
template<class TList>
struct isEmpty_t : detail::isEmptyImpl<TList> {};

template<class TList>
constexpr bool isEmpty = isEmpty_t<TList>::value;

template<class WList>
struct isEmpty_w : isEmpty_t<typename WList::type> {};

template<class WList>
constexpr bool isEmpty_u = isEmpty_w<WList>::value;

template<class TList>
struct isEmptyList_t : And_w<fast::isList_t<TList>, fast::isEmpty_t<TList>> {};

template<class TList>
constexpr bool isEmptyList = isEmptyList_t<TList>::value;

template<class WList>
struct isEmptyList_w : isEmptyList_t<typename WList::type> {};

template<class WList>
constexpr bool isEmptyList_u = isEmptyList_w<WList>::value;

template<class TList>
struct isNonEmptyList_t
    : And_w<fast::isList_t<TList>, Not_w<fast::isEmpty_t<TList>>> {};

template<class TList>
constexpr bool isNonEmptyList = isNonEmptyList_t<TList>::value;

template<class WList>
struct isNonEmptyList_w : isNonEmptyList_t<typename WList::type> {};

template<class WList>
constexpr bool isNonEmptyList_u = isNonEmptyList_w<WList>::value;
} // namespace fast

template<class TList>
struct isEmpty_t : detail::isEmptyImpl<std::remove_cv_t<TList>> {};

template<class TList>
constexpr bool isEmpty = isEmpty_t<TList>::value;

template<class WList>
struct isEmpty_w : isEmpty_t<typename WList::type> {};

template<class WList>
constexpr bool isEmpty_u = isEmpty_w<WList>::value;

template<class TList>
struct isEmptyList_t : And_w<isList_t<TList>, isEmpty_t<TList>> {};

template<class TList>
constexpr bool isEmptyList = isEmptyList_t<TList>::value;

template<class WList>
struct isEmptyList_w : isEmptyList_t<typename WList::type> {};

template<class WList>
constexpr bool isEmptyList_u = isEmptyList_w<WList>::value;

template<class TList>
struct isNonEmptyList_t : And_w<isList_t<TList>, Not_w<isEmpty_t<TList>>> {};

template<class TList>
constexpr bool isNonEmptyList = isNonEmptyList_t<TList>::value;

template<class WList>
struct isNonEmptyList_w : isNonEmptyList_t<typename WList::type> {};

template<class WList>
constexpr bool isNonEmptyList_u = isNonEmptyList_w<WList>::value;
//--------------------------------------------------------------------------------
// Front
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct FrontImpl {
  static_assert(fast::isList<TList>,
                "The argument of Front MUST be a type list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The argument of Front MUST be non-empty!");
  using type = void;
};

template<template<class...> class TList, class T1, class... Ts>
struct FrontImpl<TList<T1, Ts...>> {
  using type = T1;
};
} // namespace detail

namespace fast {
template<class TList>
struct Front_t : detail::FrontImpl<TList> {};

template<class TList>
using Front = typename Front_t<TList>::type;

template<class WList>
struct Front_w : Front_t<typename WList::type> {};

template<class WList>
using Front_u = typename Front_w<WList>::type;
} // namespace fast

template<class TList>
struct Front_t : detail::FrontImpl<std::remove_cv_t<TList>> {};

template<class TList>
using Front = typename Front_t<TList>::type;

template<class WList>
struct Front_w : Front_t<typename WList::type> {};

template<class WList>
using Front_u = typename Front_w<WList>::type;
//--------------------------------------------------------------------------------
// PopFront1
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct PopFront1Impl {
  static_assert(fast::isList<TList>,
                "The argument of PopFront1 MUST be a type list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The argument of PopFront1 MUST be non-empty!");
  using type = void;
};

template<template<class...> class TList, class T1, class... Ts>
struct PopFront1Impl<TList<T1, Ts...>> {
  using type = TList<Ts...>;
};
} // namespace detail

namespace fast {
template<class TList>
struct PopFront1_t : detail::PopFront1Impl<TList> {};

template<class TList>
using PopFront1 = typename PopFront1_t<TList>::type;

template<class WList>
struct PopFront1_w : PopFront1_t<typename WList::type> {};

template<class WList>
using PopFront1_u = typename PopFront1_w<WList>::type;
} // namespace fast

template<class TList>
struct PopFront1_t : detail::PopFront1Impl<std::remove_cv_t<TList>> {};

template<class TList>
using PopFront1 = typename PopFront1_t<TList>::type;

template<class WList>
struct PopFront1_w : PopFront1_t<typename WList::type> {};

template<class WList>
using PopFront1_u = typename PopFront1_w<WList>::type;
//--------------------------------------------------------------------------------
// Append = PushBack
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class... Ts>
struct AppendImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Append MUST be a type list!");
  using type = void;
};

template<template<class...> class TList, class... Ts, class... T1s>
struct AppendImpl<TList<Ts...>, T1s...> {
  using type = TList<Ts..., T1s...>;
};
} // namespace detail

namespace fast {
template<class TList, class... Ts>
struct Append_t : detail::AppendImpl<TList, Ts...> {};

template<class TList, class... Ts>
using Append = typename Append_t<TList, Ts...>::type;

template<class WList, class... Ws>
struct Append_w : Append_t<typename WList::type, typename Ws::type...> {};

template<class WList, class... Ws>
using Append_u = typename Append_w<WList, Ws...>::type;

template<class TList, class... Ts>
using PushBack_t = Append_t<TList, Ts...>;

template<class TList, class... Ts>
using PushBack = Append<TList, Ts...>;

template<class TList, class... Ts>
using PushBack_w = Append_w<TList, Ts...>;

template<class TList, class... Ts>
using PushBack_u = Append_u<TList, Ts...>;
} // namespace fast

template<class TList, class... Ts>
struct Append_t : detail::AppendImpl<std::remove_cv_t<TList>, Ts...> {};

template<class TList, class... Ts>
using Append = typename Append_t<TList, Ts...>::type;

template<class WList, class... Ws>
struct Append_w : Append_t<typename WList::type, typename Ws::type...> {};

template<class WList, class... Ws>
using Append_u = typename Append_w<WList, Ws...>::type;

template<class TList, class... Ts>
using PushBack_t = Append_t<TList, Ts...>;

template<class TList, class... Ts>
using PushBack = Append<TList, Ts...>;

template<class TList, class... Ts>
using PushBack_w = Append_w<TList, Ts...>;

template<class TList, class... Ts>
using PushBack_u = Append_u<TList, Ts...>;
//--------------------------------------------------------------------------------
// Prepend1
//--------------------------------------------------------------------------------

namespace detail {
template<class T, class TList>
struct Prepend1Impl {
  static_assert(fast::isList<TList>,
                "The second argument of Prepend1 MUST be a type list!");
  using type = void;
};

template<class T, template<class...> class TList, class... Ts>
struct Prepend1Impl<T, TList<Ts...>> {
  using type = TList<T, Ts...>;
};
} // namespace detail

namespace fast {
template<class T, class TList>
struct Prepend1_t : detail::Prepend1Impl<T, TList> {};

template<class T, class TList>
using Prepend1 = typename Prepend1_t<T, TList>::type;

template<class W, class WList>
struct Prepend1_w : Prepend1_t<typename W::type, typename WList::type> {};

template<class W, class WList>
using Prepend1_u = typename Prepend1_w<W, WList>::type;

template<class T, class TList>
using PushFront1_t = Prepend1_t<T, TList>;

template<class T, class TList>
using PushFront1 = Prepend1<T, TList>;

template<class W, class WList>
using PushFront1_w = Prepend1_w<W, WList>;

template<class W, class WList>
using PushFront1_u = Prepend1_u<W, WList>;
} // namespace fast

template<class T, class TList>
struct Prepend1_t : detail::Prepend1Impl<T, std::remove_cv_t<TList>> {};

template<class T, class TList>
using Prepend1 = typename Prepend1_t<T, TList>::type;

template<class W, class WList>
struct Prepend1_w : Prepend1_t<typename W::type, typename WList::type> {};

template<class W, class WList>
using Prepend1_u = typename Prepend1_w<W, WList>::type;

template<class T, class TList>
using PushFront1_t = Prepend1_t<T, TList>;

template<class T, class TList>
using PushFront1 = Prepend1<T, TList>;

template<class W, class WList>
using PushFront1_w = Prepend1_w<W, WList>;

template<class W, class WList>
using PushFront1_u = Prepend1_u<W, WList>;
//--------------------------------------------------------------------------------
// Merge2
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct Merge2Impl {
  static_assert(fast::isList<TList1>,
                "The first argument of Merge2 MUST be a type list!");
  static_assert(fast::isList<TList2>,
                "The second argument of Merge2 MUST be a type list!");
  static_assert(Imply_u<And_w<fast::isList_t<TList1>, fast::isList_t<TList2>>,
                        fast::areSame2Lists_t<TList1, TList2>>,
                "The first and second arguments of Merge2 MUST use "
                "the same list template!");
  using type = void;
};

template<template<class...> class TList, class... T1s, class... T2s>
struct Merge2Impl<TList<T1s...>, TList<T2s...>> {
  using type = TList<T1s..., T2s...>;
};
} // namespace detail

namespace fast {
template<class TList1, class TList2>
struct Merge2_t : detail::Merge2Impl<TList1, TList2> {};

template<class TList1, class TList2>
using Merge2 = typename Merge2_t<TList1, TList2>::type;

template<class WList1, class WList2>
struct Merge2_w : Merge2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using Merge2_u = typename Merge2_w<WList1, WList2>::type;
} // namespace fast

template<class TList1, class TList2>
struct Merge2_t
    : detail::Merge2Impl<std::remove_cv_t<TList1>, std::remove_cv_t<TList2>> {};

template<class TList1, class TList2>
using Merge2 = typename Merge2_t<TList1, TList2>::type;

template<class WList1, class WList2>
struct Merge2_w : Merge2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using Merge2_u = typename Merge2_w<WList1, WList2>::type;
//--------------------------------------------------------------------------------
// Map
//--------------------------------------------------------------------------------

namespace detail {

template<template<class> class F, class TList>
struct MapImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Map MUST be a type list!");
  using type = void;
};

template<template<class> class F, template<class...> class TList, class... Ts>
struct MapImpl<F, TList<Ts...>> {
  using type = TList<F<Ts>...>;
};
} // namespace detail

namespace fast {
template<template<class> class TF, class TList>
struct Map_t : detail::MapImpl<TF, TList> {};

template<template<class> class TF, class TList>
using Map = typename Map_t<TF, TList>::type;

template<class WF, class WList>
struct Map_w : Map_t<WF::template type, typename WList::type> {};

template<class WF, class WList>
using Map_u = typename Map_w<WF, WList>::type;
} // namespace fast

template<template<class> class TF, class TList>
struct Map_t : detail::MapImpl<TF, std::remove_cv_t<TList>> {};

template<template<class> class TF, class TList>
using Map = typename Map_t<TF, TList>::type;

template<class WF, class WList>
struct Map_w : Map_t<WF::template type, typename WList::type> {};

template<class WF, class WList>
using Map_u = typename Map_w<WF, WList>::type;
//--------------------------------------------------------------------------------
// MakeSeq0
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct TransformToTypeImpl {};

template<template<class U, U...> class TList, class T, T... inds>
struct TransformToTypeImpl<TList<T, inds...>> {
  using type = List<Values::Value_t<T, inds>...>;
};

template<class TList>
using TransformToType = typename TransformToTypeImpl<TList>::type;

template<class T, T size>
struct MakeSeq0Impl {
  using IList = std::make_integer_sequence<T, size>;
  using type = TransformToType<IList>;
};
} // namespace detail

namespace fast {
template<class T, T size>
struct MakeSeq0_t : detail::MakeSeq0Impl<T, size> {};

template<class T, T size>
using MakeSeq0 = typename MakeSeq0_t<T, size>::type;

template<class WT, class Wsize>
struct MakeSeq0_w : MakeSeq0_t<typename WT::type, Wsize::value> {};

template<class WT, class Wsize>
using MakeSeq0_u = typename MakeSeq0_w<WT, Wsize>::type;
} // namespace fast

template<class T, T size>
struct MakeSeq0_t : detail::MakeSeq0Impl<T, size> {};

template<class T, T size>
using MakeSeq0 = typename MakeSeq0_t<T, size>::type;

template<class WT, class Wsize>
struct MakeSeq0_w : MakeSeq0_t<typename WT::type, Wsize::value> {};

template<class WT, class Wsize>
using MakeSeq0_u = typename MakeSeq0_w<WT, Wsize>::type;
//--------------------------------------------------------------------------------
// MakeSeq
//--------------------------------------------------------------------------------

namespace detail {

template<class T, T begin, T end, T step, bool = std::is_signed_v<T>>
struct MakeSeqDirectionOkImpl : Bool_t<(begin == end) || (end > begin)> {};

template<class T, T begin, T end, T step>
struct MakeSeqDirectionOkImpl<T, begin, end, step, true>
    : Bool_t<(begin == end) || ((end > begin) == (step > T{0}))> {};

template<class T, T step, bool = std::is_signed_v<T>>
struct MakeSeqStepOkImpl : Bool_t<true> {};

template<class T, T step>
struct MakeSeqStepOkImpl<T, step, true>
    : Bool_t<step != std::numeric_limits<T>::min()> {};

template<class T, T begin, T end, T step>
constexpr bool CheckMakeSeq =
    (step != T{0}) && MakeSeqStepOkImpl<T, step>::value &&
    MakeSeqDirectionOkImpl<T, begin, end, step>::value;

template<class T, T begin, T end, T step>
constexpr T makeSeqSize() {
  if (begin == end)
    return T{0};

  using U = std::make_unsigned_t<T>;
  U dist;
  U mag;
  if constexpr (std::is_signed_v<T>) {
    if (step > T{0}) {
      dist = static_cast<U>(end) - static_cast<U>(begin);
      mag = static_cast<U>(step);
    } else {
      dist = static_cast<U>(begin) - static_cast<U>(end);
      mag = static_cast<U>(0) - static_cast<U>(step);
    }
  } else {
    dist = static_cast<U>(end) - static_cast<U>(begin);
    mag = static_cast<U>(step);
  }
  return static_cast<T>(dist / mag + U(dist % mag != 0));
}

template<class T, T begin, T end, T step,
         bool isCorrect = CheckMakeSeq<T, begin, end, step>>
struct MakeSeqImpl {
  static_assert(step != T{0},
                "The step parameter of MakeSeq MUST be non-zero!");
  static_assert(Imply_u<Bool_t<step != T{0}>, MakeSeqStepOkImpl<T, step>>,
                "A signed step equal to numeric_limits<T>::min() is "
                "unsupported!");
  static_assert(Imply_u<Bool_t<step != T{0}>,
                        MakeSeqDirectionOkImpl<T, begin, end, step>>,
                "If begin < end the step MUST be positive, and if begin > end "
                "the step MUST be negative!");
  using type = void;
};

template<class T, T begin, T end, T step>
struct MakeSeqImpl<T, begin, end, step, true> {
  static constexpr T size = makeSeqSize<T, begin, end, step>();
  using Inds = MakeSeq0<T, size>;
  template<class U>
  struct AppT {
    using type = Values::Value_t<T, U::value * step + begin>;
  };
  template<class U>
  using App = typename AppT<U>::type;
  using type = Map<App, Inds>;
};
} // namespace detail

namespace fast {
template<class T, T begin, T end, T step = 1>
struct MakeSeq_t : detail::MakeSeqImpl<T, begin, end, step, true> {};

template<class T, T begin, T end, T step = 1>
using MakeSeq = typename MakeSeq_t<T, begin, end, step>::type;

template<class WT, class Wbegin, class Wend,
         class Wstep = Values::Value_t<typename Wbegin::value_type, 1>>
struct MakeSeq_w
    : MakeSeq_t<typename WT::type, Wbegin::value, Wend::value, Wstep::value> {};

template<class WT, class Wbegin, class Wend,
         class Wstep = Values::Value_t<typename Wbegin::value_type, 1>>
using MakeSeq_u = typename MakeSeq_w<WT, Wbegin, Wend, Wstep>::type;
} // namespace fast

template<class T, T begin, T end, T step = 1>
struct MakeSeq_t : detail::MakeSeqImpl<T, begin, end, step> {};

template<class T, T begin, T end, T step = 1>
using MakeSeq = typename MakeSeq_t<T, begin, end, step>::type;

template<class WT, class Wbegin, class Wend,
         class Wstep = Values::Value_t<typename Wbegin::value_type, 1>>
struct MakeSeq_w
    : MakeSeq_t<typename WT::type, Wbegin::value, Wend::value, Wstep::value> {};

template<class WT, class Wbegin, class Wend,
         class Wstep = Values::Value_t<typename Wbegin::value_type, 1>>
using MakeSeq_u = typename MakeSeq_w<WT, Wbegin, Wend, Wstep>::type;
//--------------------------------------------------------------------------------
// BoxSetOf
//--------------------------------------------------------------------------------
// Instantiated once per list, so that a query on the list is one builtin.
// Box<T> is a base of the set exactly when T is in the list, and an ambiguous
// one, to which the set is not convertible, exactly when T occurs in it more
// than once. Box<T> is formed for any T, also void, a reference or a function.

namespace detail {

template<class T>
struct Box {};

template<std::size_t index, class T>
struct IndexedBox : Box<T> {};

template<class Indices, class... Ts>
struct BoxSet;

template<std::size_t... inds, class... Ts>
struct BoxSet<std::index_sequence<inds...>, Ts...> : IndexedBox<inds, Ts>... {
};

template<class TList>
struct BoxSetOf;

template<template<class...> class TList, class... Ts>
struct BoxSetOf<TList<Ts...>> {
  using type = BoxSet<std::index_sequence_for<Ts...>, Ts...>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// typeKey, TypeGroupsOf, searchOf
//--------------------------------------------------------------------------------
// A query on a BoxSet walks all of its bases, and the queries for a type that
// occurs many times cost clang cubic time, so that a test of every element of
// a list costs at least quadratic time. A list without duplicates is told by
// the size of its BoxSet. A list with duplicates is grouped by type instead,
// once, in a hash table of the hashes of the names of its types. Equal types
// have equal names. Distinct types MAY have equal names too (gcc names unnamed
// classes alike), so that the types are compared by the addresses of their
// keys. If too many distinct types have equal hashes, the grouping is
// unresolved and the BoxSet is used.

namespace detail {

struct NameHash {
  unsigned long long hash;
  int size;
};

// The types of the result and of the parameter are not aliases: gcc appends
// the aliases of the signature to the name.
template<class T>
constexpr NameHash nameHashOf(int begin) noexcept {
#if defined(_MSC_VER) && !defined(__clang__)
  constexpr auto& name = __FUNCSIG__;
#elif defined(__clang__) || defined(__GNUC__)
  constexpr auto& name = __PRETTY_FUNCTION__;
#else
  constexpr auto& name = "";
#endif
  constexpr int size = int(sizeof(name)) - 1;
  unsigned long long hash = 14695981039346656037ULL;
  for (int i = begin < size ? begin : size; i < size; ++i) {
    hash = (hash ^ static_cast<unsigned char>(name[i])) * 1099511628211ULL;
  }
  return {hash, size};
}

// The part of the names before the type: the name ends with "void]" for void.
inline constexpr int namePrefixSize = nameHashOf<void>(0).size - 5;

struct TypeKey {
  unsigned long long hash;
  const void* id;
};

// The address of the hash identifies the type. Every hash is a constant
// evaluation of its own: clang counts the steps of the immediate invocations
// in an initializer together, so that long names of thousands of types
// exceed the limit of steps.
template<class T>
constexpr unsigned long long typeHash = nameHashOf<T>(namePrefixSize).hash;

enum class Grouping { resolved, unresolved };

template<std::size_t n>
struct TypeGroups {
  // The index of the first element of the type of every element.
  std::array<int, n> firsts;
  Grouping grouping;
};

// A linear probing table of the first elements of the types. Built-in arrays,
// since every call of std::array::operator[] is counted as steps of the
// constant evaluator too.
template<std::size_t n>
constexpr TypeGroups<n> typeGroups(const TypeKey (&keys)[n]) noexcept {
  constexpr std::size_t mask = std::bit_ceil(2 * n) - 1;
  int slots[mask + 1]{};
  int firsts[n]{};
  const std::size_t maxCollisions = 8 * n + 4096;
  std::size_t collisions = 0;
  for (std::size_t i = 0; i < n; ++i) {
    const unsigned long long hash = keys[i].hash;
    std::size_t slot = (hash ^ hash >> 32) & mask;
    while (slots[slot] != 0 && keys[slots[slot] - 1].id != keys[i].id) {
      if (++collisions > maxCollisions) {
        return {{}, Grouping::unresolved};
      }
      slot = (slot + 1) & mask;
    }
    if (slots[slot] == 0) {
      slots[slot] = int(i) + 1;
    }
    firsts[i] = slots[slot] - 1;
  }
  TypeGroups<n> groups{{}, Grouping::resolved};
  for (std::size_t i = 0; i < n; ++i) {
    groups.firsts[i] = firsts[i];
  }
  return groups;
}

template<class... TLists>
struct TypeGroupsOf;

template<template<class...> class L, class... Ts>
struct TypeGroupsOf<L<Ts...>> {
  static constexpr TypeGroups<sizeof...(Ts)> groups =
      typeGroups<sizeof...(Ts)>({TypeKey{typeHash<Ts>, &typeHash<Ts>}...});
};

template<template<class...> class L, class... Ts,
         template<class...> class R, class... Rs>
struct TypeGroupsOf<L<Ts...>, R<Rs...>> : TypeGroupsOf<List<Ts..., Rs...>> {};

template<std::size_t n>
constexpr bool areFirsts(const std::array<int, n>& firstsOf) noexcept {
  const std::array<int, n> firsts = firstsOf;
  for (std::size_t i = 0; i < n; ++i) {
    if (firsts[i] != int(i)) {
      return false;
    }
  }
  return true;
}

// The mask of the first elements of their types.
template<std::size_t n>
constexpr std::array<bool, n + 1> firstsMask(
    const std::array<int, n>& firstsOf) noexcept {
  const std::array<int, n> firsts = firstsOf;
  std::array<bool, n + 1> mask{};
  for (std::size_t i = 0; i < n; ++i) {
    mask[i] = firsts[i] == int(i);
  }
  return mask;
}

// The mask of the first size elements left after the removal of the first k
// elements of every type, where k is the number of the elements of the type
// after them.
template<std::size_t size, std::size_t n>
constexpr std::array<bool, size + 1> typesRemainderMask(
    const std::array<int, n>& firstsOf) noexcept {
  const std::array<int, n> firsts = firstsOf;
  int removals[size + 1]{};
  for (std::size_t i = size; i < n; ++i) {
    if (std::size_t(firsts[i]) < size) {
      ++removals[firsts[i]];
    }
  }
  std::array<bool, size + 1> mask{};
  for (std::size_t i = 0; i < size; ++i) {
    const std::size_t first = std::size_t(firsts[i]);
    mask[i] = removals[first] == 0;
    removals[first] -= !mask[i];
  }
  return mask;
}

enum class Search { distinct, boxSet, typeGroups };

// Below the groups sizes a BoxSet costs less than the type groups, also with
// duplicates: uniqueGroupsSize for hasNoDuplicates, firstsGroupsSize for the
// first occurrences, diffGroupsSize for Diff. Below distinctDiffSize of either
// list, Diff of a list without duplicates costs less with a BoxSet. The layout
// of a BoxSet costs gcc more than quadratic time in the number of the
// occurrences of a type, so that gcc lays out sets below layoutSize only.
#if defined(__clang__)
inline constexpr std::size_t layoutSize =
    std::numeric_limits<std::size_t>::max();
inline constexpr std::size_t uniqueGroupsSize = 32;
inline constexpr std::size_t firstsGroupsSize = 16;
inline constexpr std::size_t distinctDiffSize = 384;
#else
inline constexpr std::size_t layoutSize = 512;
inline constexpr std::size_t uniqueGroupsSize = layoutSize;
inline constexpr std::size_t firstsGroupsSize = 64;
inline constexpr std::size_t distinctDiffSize = layoutSize;
#endif
inline constexpr std::size_t diffGroupsSize = 16;

// The search is selected by classes, not by constexpr functions: gcc -g
// spends time on the name of every function specialized on a list.
template<Search search>
using SearchIs = Value_t<Search, search>;

enum class Layout { compact, spread };

// Two empty base subobjects of one type have distinct addresses, so that the
// set of a list with duplicates is larger than one byte. The set of a list
// without duplicates is one byte where empty bases share an address (not on
// MSVC).
template<class TList>
struct LayoutOf
    : Value_t<Layout, sizeof(typename BoxSetOf<TList>::type) == 1
                          ? Layout::compact
                          : Layout::spread> {};

template<Layout layout, class Compact, class Spread>
struct ByLayout : Compact {};

template<class Compact, class Spread>
struct ByLayout<Layout::spread, Compact, Spread> : Spread {};

template<class TList, class Compact, class Spread>
struct ByLayoutOf : ByLayout<LayoutOf<TList>::value, Compact, Spread> {};

template<Grouping grouping>
struct ByGrouping : SearchIs<Search::typeGroups> {};

template<>
struct ByGrouping<Grouping::unresolved> : SearchIs<Search::boxSet> {};

template<class Groups>
struct ByGroupingOf : ByGrouping<Groups::groups.grouping> {};

template<class Groups, std::size_t size, std::size_t groupsSize>
using GroupedSearch =
    std::conditional_t<(size < groupsSize), SearchIs<Search::boxSet>,
                       ByGroupingOf<Groups>>;

// The search for the duplicates in TList, which has size elements, with type
// groups from groupsSize elements.
template<class TList, std::size_t size, std::size_t groupsSize>
using SearchOf = std::conditional_t<
    (size < layoutSize),
    ByLayoutOf<TList, SearchIs<Search::distinct>,
               GroupedSearch<TypeGroupsOf<TList>, size, groupsSize>>,
    GroupedSearch<TypeGroupsOf<TList>, size, groupsSize>>;

// The search for the elements of TList, which has size elements, in RList,
// which has restSize elements.
template<class TList, class RList, std::size_t size, std::size_t restSize>
using DiffSearchOf = std::conditional_t<
    (size < layoutSize && restSize < layoutSize &&
     (size < distinctDiffSize || restSize < distinctDiffSize)),
    ByLayoutOf<TList, SearchIs<Search::boxSet>,
               GroupedSearch<TypeGroupsOf<TList, RList>, size,
                             diffGroupsSize>>,
    GroupedSearch<TypeGroupsOf<TList, RList>, size, diffGroupsSize>>;
} // namespace detail
//--------------------------------------------------------------------------------
// Count
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T>
struct CountImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Count MUST be a type list!");
};

template<template<class...> class TList, class... Ts, class T>
struct CountImpl<TList<Ts...>, T> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::countOf({false, EXT_IS_SAME(T, Ts)...});
};
} // namespace detail

namespace fast {
template<class TList, class T>
struct Count_t : detail::CountImpl<TList, T> {};

template<class TList, class T>
constexpr int Count = Count_t<TList, T>::value;

template<class WList, class WE>
struct Count_w : Count_t<typename WList::type, typename WE::type> {};

template<class WList, class WE>
constexpr int Count_u = Count_w<WList, WE>::value;
} // namespace fast

template<class TList, class T>
struct Count_t : detail::CountImpl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
constexpr int Count = Count_t<TList, T>::value;

template<class WList, class WE>
struct Count_w : Count_t<typename WList::type, typename WE::type> {};

template<class WList, class WE>
constexpr int Count_u = Count_w<WList, WE>::value;
//--------------------------------------------------------------------------------
// CountIf
//--------------------------------------------------------------------------------

namespace detail {
template<template<class> class P, class TList>
struct CountIfImpl {
  static_assert(fast::isList<TList>,
                "The second argument of CountIf MUST be a type list!");
};

template<template<class> class P, template<class...> class TList, class... Ts>
struct CountIfImpl<P, TList<Ts...>> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::countOf({false, bool(P<Ts>::value)...});
};
} // namespace detail

namespace fast {
template<template<class> class P, class TList>
struct CountIf_t : detail::CountIfImpl<P, TList> {};

template<template<class> class P, class TList>
constexpr int CountIf = CountIf_t<P, TList>::value;

template<class WP, class WList>
struct CountIf_w : CountIf_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr int CountIf_u = CountIf_w<WP, WList>::value;
} // namespace fast

template<template<class> class P, class TList>
struct CountIf_t : detail::CountIfImpl<P, std::remove_cv_t<TList>> {};

template<template<class> class P, class TList>
constexpr int CountIf = CountIf_t<P, TList>::value;

template<class WP, class WList>
struct CountIf_w : CountIf_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr int CountIf_u = CountIf_w<WP, WList>::value;
//--------------------------------------------------------------------------------
// Contains
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, bool isCorrect = fast::isList<TList>>
struct ContainsImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Contains MUST be a type list!");
};

// Not specialized on the pack, so that a query does not deduce it again.
template<class TList, class T>
struct ContainsImpl<TList, T, true>
    : Bool_t<EXT_IS_BASE_OF(Box<T>, typename BoxSetOf<TList>::type)> {};
} // namespace detail

namespace fast {
template<class TList, class T>
struct Contains_t : detail::ContainsImpl<TList, T> {};

template<class TList, class T>
constexpr bool Contains = Contains_t<TList, T>::value;

template<class WList, class WE>
struct Contains_w : Contains_t<typename WList::type, typename WE::type> {};

template<class WList, class WE>
constexpr bool Contains_u = Contains_w<WList, WE>::value;
} // namespace fast

template<class TList, class T>
struct Contains_t : detail::ContainsImpl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
constexpr bool Contains = Contains_t<TList, T>::value;

template<class WList, class WE>
struct Contains_w : Contains_t<typename WList::type, typename WE::type> {};

template<class WList, class WE>
constexpr bool Contains_u = Contains_w<WList, WE>::value;
//--------------------------------------------------------------------------------
// hasNoDuplicates
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct hasNoDuplicatesImpl {
  static_assert(fast::isList<TList>,
                "The argument of hasNoDuplicates MUST be a type list!");
};

// The set is a parameter, so that an element of the expansion does not form
// the list again.
template<class Set, class... Ts>
constexpr bool areBoxesUnique =
    Logic::And<EXT_IS_CONVERTIBLE(Set*, Box<Ts>*)...>;

template<Search search, class TList>
struct AreTypesUnique;

template<template<class...> class TList, class... Ts>
struct AreTypesUnique<Search::boxSet, TList<Ts...>>
    : Bool_t<areBoxesUnique<typename BoxSetOf<TList<Ts...>>::type, Ts...>> {};

template<class TList>
struct AreTypesUnique<Search::distinct, TList> : Bool_t<true> {};

template<class TList>
struct AreTypesUnique<Search::typeGroups, TList>
    : Bool_t<areFirsts(TypeGroupsOf<TList>::groups.firsts)> {};

template<template<class...> class TList, class... Ts>
struct hasNoDuplicatesImpl<TList<Ts...>>
    : AreTypesUnique<
          SearchOf<TList<Ts...>, sizeof...(Ts), uniqueGroupsSize>::value,
          TList<Ts...>> {};
} // namespace detail

namespace fast {
template<class TList>
struct hasNoDuplicates_t : detail::hasNoDuplicatesImpl<TList> {};

template<class TList>
constexpr bool hasNoDuplicates = hasNoDuplicates_t<TList>::value;

template<class WList>
struct hasNoDuplicates_w : hasNoDuplicates_t<typename WList::type> {};

template<class WList>
constexpr bool hasNoDuplicates_u = hasNoDuplicates_w<WList>::value;
} // namespace fast

template<class TList>
struct hasNoDuplicates_t
    : detail::hasNoDuplicatesImpl<std::remove_cv_t<TList>> {};

template<class TList>
constexpr bool hasNoDuplicates = hasNoDuplicates_t<TList>::value;

template<class WList>
struct hasNoDuplicates_w : hasNoDuplicates_t<typename WList::type> {};

template<class WList>
constexpr bool hasNoDuplicates_u = hasNoDuplicates_w<WList>::value;
//--------------------------------------------------------------------------------
// ZipSame
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct ZipSameCheck_t
    : Imply_w<
          And_w<fast::isList_t<TList1>, fast::isList_t<TList2>>,
          And_w<fast::areSame2Lists_t<TList1, TList2>,
                areEqualValues_w<fast::Size_t<TList1>, fast::Size_t<TList2>>>> {
};

template<class TList1, class TList2>
constexpr bool ZipSameCheck = ZipSameCheck_t<TList1, TList2>::value;

template<class TList1, class TList2,
         bool isCorrect = ZipSameCheck<TList1, TList2>>
struct ZipSameImpl {
  static_assert(fast::isList<TList1>,
                "The first argument of ZipSame MUST be a type list!");
  static_assert(fast::isList<TList2>,
                "The second argument of ZipSame MUST be a type list!");
  static_assert(Imply_u<And_w<fast::isList_t<TList1>, fast::isList_t<TList2>>,
                        fast::areSame2Lists_t<TList1, TList2>>,
                "The arguments of ZipSame MUST use the same list template!");
  static_assert(
      Imply_u<And_w<fast::isList_t<TList1>, fast::isList_t<TList2>>,
              areEqualValues_w<fast::Size_t<TList1>, fast::Size_t<TList2>>>,
      "The arguments of ZipSame MUST be type lists of the same size!");
  using type = void;
};

template<template<class...> class TList, class... T1s, class... T2s>
struct ZipSameImpl<TList<T1s...>, TList<T2s...>, true> {
  using type = TList<TList<T1s, T2s>...>;
};
} // namespace detail

namespace fast {
template<class TList1, class TList2>
struct ZipSame_t : detail::ZipSameImpl<TList1, TList2, true> {};

template<class TList1, class TList2>
using ZipSame = typename ZipSame_t<TList1, TList2>::type;

template<class WList1, class WList2>
struct ZipSame_w : ZipSame_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using ZipSame_u = typename ZipSame_w<WList1, WList2>::type;
} // namespace fast

template<class TList1, class TList2>
struct ZipSame_t
    : detail::ZipSameImpl<std::remove_cv_t<TList1>, std::remove_cv_t<TList2>> {
};

template<class TList1, class TList2>
using ZipSame = typename ZipSame_t<TList1, TList2>::type;

template<class WList1, class WList2>
struct ZipSame_w : ZipSame_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using ZipSame_u = typename ZipSame_w<WList1, WList2>::type;
//--------------------------------------------------------------------------------
// Enum
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct EnumImpl {
  static_assert(fast::isList<TList>,
                "The argument of Enum MUST be a type list!");
  using type = void;
};

template<template<class...> class TList, class... Ts>
struct EnumImpl<TList<Ts...>> {
private:
  using List = TList<Ts...>;
  using Indices = fast::Convert<fast::MakeSeq0<int, fast::Size<List>>, TList>;

public:
  using type = fast::ZipSame<Indices, List>;
};
} // namespace detail

namespace fast {
template<class TList>
struct Enum_t : detail::EnumImpl<TList> {};

template<class TList>
using Enum = typename Enum_t<TList>::type;

template<class WList>
struct Enum_w : Enum_t<typename WList::type> {};

template<class WList>
using Enum_u = typename Enum_w<WList>::type;
} // namespace fast

template<class TList>
struct Enum_t : detail::EnumImpl<std::remove_cv_t<TList>> {};

template<class TList>
using Enum = typename Enum_t<TList>::type;

template<class WList>
struct Enum_w : Enum_t<typename WList::type> {};

template<class WList>
using Enum_u = typename Enum_w<WList>::type;
//--------------------------------------------------------------------------------
// FoldL/FoldL0
//--------------------------------------------------------------------------------

namespace detail {

template<template<class, class> class Op, class T0, class TList>
struct FoldLImpl;

template<template<class, class> class Op, class TList>
struct FoldL0Impl;
} // namespace detail

namespace fast {
template<template<class, class> class Op, class E0, class TList>
struct FoldL_t : detail::FoldLImpl<Op, E0, TList> {};

template<template<class, class> class Op, class E0, class TList>
using FoldL = typename FoldL_t<Op, E0, TList>::type;

template<class WOp, class WE0, class WList>
struct FoldL_w
    : FoldL_t<WOp::template type, typename WE0::type, typename WList::type> {};

template<class WOp, class WE0, class WList>
using FoldL_u = typename FoldL_w<WOp, WE0, WList>::type;

template<template<class, class> class Op, class TList>
struct FoldL0_t : detail::FoldL0Impl<Op, TList> {};

template<template<class, class> class Op, class TList>
using FoldL0 = typename FoldL0_t<Op, TList>::type;

template<class WOp, class WList>
struct FoldL0_w : FoldL0_t<WOp::template type, typename WList::type> {};

template<class WOp, class WList>
using FoldL0_u = typename FoldL0_w<WOp, WList>::type;

} // namespace fast

template<template<class, class> class Op, class E0, class TList>
struct FoldL_t : detail::FoldLImpl<Op, E0, std::remove_cv_t<TList>> {};

template<template<class, class> class Op, class E0, class TList>
using FoldL = typename FoldL_t<Op, E0, TList>::type;

template<class WOp, class WE0, class WList>
struct FoldL_w
    : FoldL_t<WOp::template type, typename WE0::type, typename WList::type> {};

template<class WOp, class WE0, class WList>
using FoldL_u = typename FoldL_w<WOp, WE0, WList>::type;

template<template<class, class> class Op, class TList>
struct FoldL0_t : detail::FoldL0Impl<Op, std::remove_cv_t<TList>> {};

template<template<class, class> class Op, class TList>
using FoldL0 = typename FoldL0_t<Op, TList>::type;

template<class WOp, class WList>
struct FoldL0_w : FoldL0_t<WOp::template type, typename WList::type> {};

template<class WOp, class WList>
using FoldL0_u = typename FoldL0_w<WOp, WList>::type;

namespace detail {

template<template<class, class> class Op, class T0, class TList>
struct FoldLImpl {
  static_assert(fast::isList<TList>,
                "The third argument of FoldL MUST be a type list!");
  using type = void;
};

template<template<class, class> class Op>
struct BindBinOp {

  template<class T1>
  struct Comb_t {
    using type = T1;
    template<class T2>
    constexpr auto operator+(const Comb_t<T2>&) const noexcept {
      return Comb_t<Op<T1, T2>>{};
    }
  };
  template<class T>
  static constexpr Comb_t<T> comb_t = {};
};

template<template<class, class> class Op, class T0,
         template<class...> class TList, class... Ts>
struct FoldLImpl<Op, T0, TList<Ts...>> {
  using Bind = BindBinOp<Op>;
  template<class T>
  static constexpr auto comb_t = Bind::template comb_t<T>;
  static constexpr auto res = (comb_t<T0> + ... + comb_t<Ts>);
  using WR = std::remove_cv_t<decltype(res)>;
  using R = typename WR::type;
  using type = R;
};

template<template<class, class> class Op, class TList>
struct FoldL0Impl {
  static_assert(fast::isList<TList>,
                "The second argument of FoldL0 MUST be a type list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The second argument of FoldL0 MUST be non-empty!");
  using type = void;
};

template<template<class, class> class Op, template<class...> class TList,
         class T1, class... Ts>
struct FoldL0Impl<Op, TList<T1, Ts...>> {
  using type = fast::FoldL<Op, T1, TList<Ts...>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// ifAll
//--------------------------------------------------------------------------------

namespace detail {
template<template<class> class P, class TList>
struct ifAllImpl {
  static_assert(fast::isList<TList>,
                "The second argument of ifAll MUST be a type list!");
};

template<template<class> class P, template<class...> class TList, class... Ts>
struct ifAllImpl<P, TList<Ts...>>
    : Bool_t<Logic::And<bool(P<Ts>::value)...>> {};
} // namespace detail

namespace fast {
template<template<class> class P, class TList>
struct ifAll_t : detail::ifAllImpl<P, TList> {};

template<template<class> class P, class TList>
constexpr bool ifAll = ifAll_t<P, TList>::value;

template<class WP, class WList>
struct ifAll_w : ifAll_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifAll_u = ifAll_w<WP, WList>::value;
} // namespace fast

template<template<class> class P, class TList>
struct ifAll_t : detail::ifAllImpl<P, std::remove_cv_t<TList>> {};

template<template<class> class P, class TList>
constexpr bool ifAll = ifAll_t<P, TList>::value;

template<class WP, class WList>
struct ifAll_w : ifAll_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifAll_u = ifAll_w<WP, WList>::value;
//--------------------------------------------------------------------------------
// ifExists
//--------------------------------------------------------------------------------

namespace detail {
template<template<class> class P, class TList>
struct ifExistsImpl {
  static_assert(fast::isList<TList>,
                "The second argument of ifExists MUST be a type list!");
};

template<template<class> class P, template<class...> class TList, class... Ts>
struct ifExistsImpl<P, TList<Ts...>>
    : Bool_t<Logic::Or<bool(P<Ts>::value)...>> {};
} // namespace detail

namespace fast {
template<template<class> class P, class TList>
struct ifExists_t : detail::ifExistsImpl<P, TList> {};

template<template<class> class P, class TList>
constexpr bool ifExists = ifExists_t<P, TList>::value;

template<class WP, class WList>
struct ifExists_w : ifExists_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifExists_u = ifExists_w<WP, WList>::value;
} // namespace fast

template<template<class> class P, class TList>
struct ifExists_t : detail::ifExistsImpl<P, std::remove_cv_t<TList>> {};

template<template<class> class P, class TList>
constexpr bool ifExists = ifExists_t<P, TList>::value;

template<class WP, class WList>
struct ifExists_w : ifExists_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifExists_u = ifExists_w<WP, WList>::value;
//--------------------------------------------------------------------------------
// ifNone
//--------------------------------------------------------------------------------

namespace detail {
template<template<class> class P, class TList>
struct ifNoneImpl {
  static_assert(fast::isList<TList>,
                "The second argument of ifNone MUST be a type list!");
};

template<template<class> class P, template<class...> class TList, class... Ts>
struct ifNoneImpl<P, TList<Ts...>>
    : Bool_t<!Logic::Or<bool(P<Ts>::value)...>> {};
} // namespace detail

namespace fast {
template<template<class> class P, class TList>
struct ifNone_t : detail::ifNoneImpl<P, TList> {};

template<template<class> class P, class TList>
constexpr bool ifNone = ifNone_t<P, TList>::value;

template<class WP, class WList>
struct ifNone_w : ifNone_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifNone_u = ifNone_w<WP, WList>::value;
} // namespace fast

template<template<class> class P, class TList>
struct ifNone_t : detail::ifNoneImpl<P, std::remove_cv_t<TList>> {};

template<template<class> class P, class TList>
constexpr bool ifNone = ifNone_t<P, TList>::value;

template<class WP, class WList>
struct ifNone_w : ifNone_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifNone_u = ifNone_w<WP, WList>::value;
//--------------------------------------------------------------------------------
// At, First, Second
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, int index>
struct AtCheckImpl : And_w<fast::isList_t<TList>, Bool_t<index >= 0>,
                           isLess_w<Int_t<index>, fast::Size_t<TList>>> {};

template<class TList, int index>
constexpr bool AtCheck = AtCheckImpl<TList, index>::value;

template<class TList, int index, bool isCorrect = AtCheck<TList, index>>
struct AtImpl {
  static_assert(fast::isList<TList>,
                "The first argument of At MUST be a type list!");
  static_assert(index >= 0, "The second argument of At MUST be non-negative!");
  static_assert(Imply_u<fast::isList_t<TList>,
                        isLess_w<Int_t<index>, fast::Size_t<TList>>>,
                "The second argument of At MUST be strictly smaller than the "
                "size of the type list!");
  using type = void;
};

template<class TList>
struct DerivedFrom {};

template<template<class...> class TList, class... Ts>
struct DerivedFrom<TList<Ts...>> : Ts... {};

// Instantiated once per list, so that every index is an alias substitution.
// Neither TList nor any other instance of its template is instantiated: it
// MAY be declared only, final or constrained.
template<class TList>
struct PackOf;

template<template<class...> class TList, class... Ts>
struct PackOf<TList<Ts...>> : builtin::PackIndexer<Ts...> {};

template<class TList, int index>
struct AtImpl<TList, index, true> {
  using type = typename PackOf<TList>::template at<index>;
};

template<class TList>
struct PickerOf;

template<template<class...> class TList, class... Ts>
struct PickerOf<TList<Ts...>> {
  template<int... inds>
  using type = typename PackOf<TList<Ts...>>::template pick<
      TList, std::size_t(inds)...>;
};

template<int... inds>
using IntList = EL::List<int, inds...>;

// The elements of TList at the true elements of the mask.
template<auto& mask, class TList>
using Pick = typename Logic::detail::Kept<mask>::template Apply<
    PickerOf<TList>::template type>;

template<auto& mask>
using KeptIndices =
    typename Logic::detail::Kept<mask>::template Apply<IntList>;
} // namespace detail

namespace fast {
template<class TList, int index>
struct At_t : detail::AtImpl<TList, index, true> {};

template<class TList, int index>
using At = typename At_t<TList, index>::type;

template<class WList, class WIndex>
struct At_w : At_t<typename WList::type, WIndex::value> {};

template<class WList, class WIndex>
using At_u = typename At_w<WList, WIndex>::type;

template<class TList>
struct First_t : At_t<TList, 0> {};

template<class TList>
using First = typename First_t<TList>::type;

template<class WList>
struct First_w : First_t<typename WList::type> {};

template<class WList>
using First_u = typename First_w<WList>::type;

template<class TList>
struct Second_t : At_t<TList, 1> {};

template<class TList>
using Second = typename Second_t<TList>::type;

template<class WList>
struct Second_w : Second_t<typename WList::type> {};

template<class WList>
using Second_u = typename Second_w<WList>::type;
} // namespace fast

template<class TList, int index>
struct At_t : detail::AtImpl<std::remove_cv_t<TList>, index> {};

template<class TList, int index>
using At = typename At_t<TList, index>::type;

template<class WList, class WIndex>
struct At_w : At_t<typename WList::type, WIndex::value> {};

template<class WList, class WIndex>
using At_u = typename At_w<WList, WIndex>::type;

template<class TList>
struct First_t : At_t<TList, 0> {};

template<class TList>
using First = typename First_t<TList>::type;

template<class WList>
struct First_w : First_t<typename WList::type> {};

template<class WList>
using First_u = typename First_w<WList>::type;

template<class TList>
struct Second_t : At_t<TList, 1> {};

template<class TList>
using Second = typename Second_t<TList>::type;

template<class WList>
struct Second_w : Second_t<typename WList::type> {};

template<class WList>
using Second_u = typename Second_w<WList>::type;
//--------------------------------------------------------------------------------
// Slice
//--------------------------------------------------------------------------------

namespace detail {
template<auto x>
struct IsInt : Bool_t<areSame2<std::remove_cv_t<decltype(x)>, int>> {};

template<class TList, class IList>
struct SliceCheckImpl : Bool_t<false> {};

template<template<class...> class TList, class... Ts,
         template<class U, U...> class IList, int... inds>
struct SliceCheckImpl<TList<Ts...>, IList<int, inds...>>
    : Bool_t<Logic::And<(0 <= inds && inds < int(sizeof...(Ts)))...>> {};

template<template<class...> class TList, class... Ts,
         template<auto...> class IList, int... inds>
struct SliceCheckImpl<TList<Ts...>, IList<inds...>>
    : Bool_t<Logic::And<(0 <= inds && inds < int(sizeof...(Ts)))...>> {};

template<class TList, class IList>
struct SliceCheck_t : SliceCheckImpl<TList, IList> {};

template<class TList, class IList>
constexpr bool SliceCheck = SliceCheck_t<TList, IList>::value;

template<class TList, class IList, bool isCorrect = SliceCheck<TList, IList>>
struct SliceImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Slice MUST be a type list!");
  static_assert(
      EL::fast::isList<IList> || AL::fast::isList<IList>,
      "The second argument of Slice MUST be an element list of integers!");
  static_assert(Imply_u<EL::fast::isList_t<IList>,
                        areSame2_w<Type_t<int>, EL::fast::TypeOf_t<IList>>>,
                "The type of indices MUST be int!");
  static_assert(
      Imply_u<AL::fast::isList_t<IList>, AL::fast::ifAllT_t<IsInt, IList>>,
      "The type of indices MUST be int!");
  static_assert(
      Imply_u<
          And_w<fast::isList_t<TList>,
                Or_w<And_w<EL::fast::isList_t<IList>,
                           areSame2_w<Type_t<int>, EL::fast::TypeOf_t<IList>>>,
                     And_w<AL::fast::isList_t<IList>,
                           AL::fast::ifAllT_t<IsInt, IList>>>>,
          SliceCheck_t<TList, IList>>,
      "The indices in the second argument of Slice MUST be in bounds [0, "
      "Size(List)) where List is the first argument!");
  using type = void;
};

template<class TList, template<class U, U...> class EList, int... inds>
struct SliceImpl<TList, EList<int, inds...>, true> {
  using type = typename PickerOf<TList>::template type<inds...>;
};

template<class TList, template<auto...> class EList, int... inds>
struct SliceImpl<TList, EList<inds...>, true> {
  using type = typename PickerOf<TList>::template type<inds...>;
};
} // namespace detail

namespace fast {
template<class TList, class IList>
struct Slice_t : detail::SliceImpl<TList, IList, true> {};

template<class TList, class IList>
using Slice = typename Slice_t<TList, IList>::type;

template<class WList, class WIList>
struct Slice_w : Slice_t<typename WList::type, typename WIList::type> {};

template<class WList, class WIList>
using Slice_u = typename Slice_w<WList, WIList>::type;
} // namespace fast

template<class TList, class IList>
struct Slice_t
    : detail::SliceImpl<std::remove_cv_t<TList>, std::remove_cv_t<IList>> {};

template<class TList, class IList>
using Slice = typename Slice_t<TList, IList>::type;

template<class WList, class WIList>
struct Slice_w : Slice_t<typename WList::type, typename WIList::type> {};

template<class WList, class WIList>
using Slice_u = typename Slice_w<WList, WIList>::type;
//--------------------------------------------------------------------------------
// Merge
//--------------------------------------------------------------------------------

namespace detail {

template<class... TLists>
struct MergeCheck_t : fast::areSameLists_t<TLists...> {};

template<bool isCorrect, class... TLists>
struct MergeImpl;
} // namespace detail

namespace fast {
template<class... TLists>
struct Merge_t : detail::MergeImpl<true, TLists...> {};

template<class... TLists>
using Merge = typename Merge_t<TLists...>::type;

template<class... WLists>
struct Merge_w : Merge_t<typename WLists::type...> {};

template<class... WLists>
using Merge_u = typename Merge_w<WLists...>::type;
} // namespace fast

template<class... TLists>
struct Merge_t
    : detail::MergeImpl<
          detail::MergeCheck_t<std::remove_cv_t<TLists>...>::value,
          std::remove_cv_t<TLists>...> {};

template<class... TLists>
using Merge = typename Merge_t<TLists...>::type;

template<class... WLists>
struct Merge_w : Merge_t<typename WLists::type...> {};

template<class... WLists>
using Merge_u = typename Merge_w<WLists...>::type;

namespace detail {

template<bool isCorrect, class... TLists>
struct MergeImpl {
  static_assert(And<fast::isList<TLists>...>,
                "All arguments of Merge MUST be type lists!");
  static_assert(Imply_u<And_t<fast::isList<TLists>...>,
                        fast::areSameLists_t<TLists...>>,
                "All arguments of Merge MUST use the same list template!");
  static_assert(sizeof...(TLists) > 0,
                "You MUST provide at least one list to Merge!");
  using type = void;
};

// The join of the lists of a list of lists.
template<class Lists>
struct JoinOf;

template<template<class...> class Lists, class... Ls>
struct JoinOf<Lists<Ls...>> {
  using type = Logic::detail::JoinLists<fast::Merge2, Ls...>;
};

template<class TList, class... TLists>
struct MergeImpl<true, TList, TLists...> {
  using type = Logic::detail::JoinLists<fast::Merge2, TList, TLists...>;
};

template<>
struct MergeImpl<true> {
  using type = List<>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Filter
//--------------------------------------------------------------------------------

namespace detail {

template<template<class> class P, class... Ts>
struct isPredicate_t
    : Bool_t<Logic::And<Values::hasValueOfType<P<Ts>, bool>...>> {};

template<template<class> class P, class TList>
struct isPredicateOnList_t : Bool_t<false> {};

template<template<class> class P, template<class...> class TList, class... Ts>
struct isPredicateOnList_t<P, TList<Ts...>> : isPredicate_t<P, Ts...> {};

template<template<class> class P, class TList>
constexpr bool isPredicateOnList = isPredicateOnList_t<P, TList>::value;

template<template<class> class P, class TList,
         bool isCorrect = isPredicateOnList<P, TList>>
struct FilterImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Filter MUST be a type list!");
  static_assert(Imply_u<fast::isList_t<TList>, isPredicateOnList_t<P, TList>>,
                "The first argument of Filter MUST be a Predicate on types!");
  using type = void;
};

template<template<class> class P, template<class...> class TList, class... Ts>
struct FilterImpl<P, TList<Ts...>, true> {
  static constexpr std::array<bool, sizeof...(Ts) + 1> mask = {
      bool(P<Ts>::value)..., false};
  using type = Pick<mask, TList<Ts...>>;
};
} // namespace detail

namespace fast {
template<template<class> class P, class TList>
struct Filter_t : detail::FilterImpl<P, TList, true> {};

template<template<class> class P, class TList>
using Filter = typename Filter_t<P, TList>::type;

template<class WP, class WList>
struct Filter_w : Filter_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
using Filter_u = typename Filter_w<WP, WList>::type;
} // namespace fast

template<template<class> class P, class TList>
struct Filter_t : detail::FilterImpl<P, std::remove_cv_t<TList>> {};

template<template<class> class P, class TList>
using Filter = typename Filter_t<P, TList>::type;

template<class WP, class WList>
struct Filter_w : Filter_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
using Filter_u = typename Filter_w<WP, WList>::type;
//--------------------------------------------------------------------------------
// Cut
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class IList>
struct CutCheckImpl {

  using value_type = bool;
  static constexpr bool value = And_u<
      fast::isList_t<TList>,
      Or_w<And_w<EL::fast::isList_t<IList>,
                 areSame2_w<Type_t<int>, EL::fast::TypeOf_t<IList>>>,
           And_w<AL::fast::isList_t<IList>, AL::fast::ifAllT_t<IsInt, IList>>>>;
};

template<class TList, class IList>
constexpr bool CutCheck = CutCheckImpl<TList, IList>::value;

template<class TList, class IList, bool isEList = EL::fast::isList<IList>,
         bool isCorrect = CutCheck<TList, IList>>
struct CutImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Cut MUST be a type list!");
  static_assert(
      EL::fast::isList<IList> || AL::fast::isList<IList>,
      "The second argument of Cut MUST be an element list of integers!");
  static_assert(Imply_u<EL::fast::isList_t<IList>,
                        areSame2_w<Type_t<int>, EL::fast::TypeOf_t<IList>>>,
                "The type of indices MUST be int!");
  static_assert(
      Imply_u<AL::fast::isList_t<IList>, AL::fast::ifAllT_t<IsInt, IList>>,
      "The type of indices MUST be int!");
  using type = void;
};

// Out of bounds indices are ignored.
template<class TList, template<class U, U...> class EList, int... inds>
struct CutImpl<TList, EList<int, inds...>, true, true> {
  static constexpr auto mask =
      Logic::detail::cutMask<fast::Size<TList>, inds...>();
  using type = Pick<mask, TList>;
};

template<class TList, template<auto...> class AList, auto... inds>
struct CutImpl<TList, AList<inds...>, false, true> {
  static constexpr auto mask =
      Logic::detail::cutMask<fast::Size<TList>, int(inds)...>();
  using type = Pick<mask, TList>;
};
} // namespace detail

namespace fast {
template<class TList, class IList>
struct Cut_t : detail::CutImpl<TList, IList, EL::fast::isList<IList>, true> {};

template<class TList, class IList>
using Cut = typename Cut_t<TList, IList>::type;

template<class WList, class WIList>
struct Cut_w : Cut_t<typename WList::type, typename WIList::type> {};

template<class WList, class WIList>
using Cut_u = typename Cut_w<WList, WIList>::type;

template<class TList, class IList>
using EraseAt_t = Cut_t<TList, IList>;

template<class TList, class IList>
using EraseAt = Cut<TList, IList>;

template<class WList, class WIList>
using EraseAt_w = Cut_w<WList, WIList>;

template<class WList, class WIList>
using EraseAt_u = Cut_u<WList, WIList>;
} // namespace fast

template<class TList, class IList>
struct Cut_t
    : detail::CutImpl<std::remove_cv_t<TList>, std::remove_cv_t<IList>> {};

template<class TList, class IList>
using Cut = typename Cut_t<TList, IList>::type;

template<class WList, class WIList>
struct Cut_w : Cut_t<typename WList::type, typename WIList::type> {};

template<class WList, class WIList>
using Cut_u = typename Cut_w<WList, WIList>::type;

template<class TList, class IList>
using EraseAt_t = Cut_t<TList, IList>;

template<class TList, class IList>
using EraseAt = Cut<TList, IList>;

template<class WList, class WIList>
using EraseAt_w = Cut_w<WList, WIList>;

template<class WList, class WIList>
using EraseAt_u = Cut_u<WList, WIList>;
//--------------------------------------------------------------------------------
// Reverse
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct ReverseImpl;
}

namespace fast {
template<class TList>
struct Reverse_t : detail::ReverseImpl<TList> {};

template<class TList>
using Reverse = typename Reverse_t<TList>::type;

template<class WList>
struct Reverse_w : Reverse_t<typename WList::type> {};

template<class WList>
using Reverse_u = typename Reverse_w<WList>::type;
} // namespace fast

template<class TList>
struct Reverse_t : detail::ReverseImpl<std::remove_cv_t<TList>> {};

template<class TList>
using Reverse = typename Reverse_t<TList>::type;

template<class WList>
struct Reverse_w : Reverse_t<typename WList::type> {};

template<class WList>
using Reverse_u = typename Reverse_w<WList>::type;

namespace detail {

template<class TList>
struct ReverseImpl {
  static_assert(fast::isList<TList>,
                "The argument of Reverse MUST be a type list!");
  using type = void;
};

template<template<class...> class TList, class T1, class... Ts>
struct ReverseImpl<TList<T1, Ts...>> {
  using IList = EL::fast::MakeList<int, sizeof...(Ts), -1, -1>;
  using type = fast::Slice<TList<T1, Ts...>, IList>;
};

template<template<class...> class TList>
struct ReverseImpl<TList<>> {
  using type = TList<>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Back
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct BackImpl {
  static_assert(fast::isList<TList>,
                "The argument of Back MUST be a type list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The argument of Back MUST be non-empty!");
  using type = void;
};

template<template<class...> class TList, class T1, class... Ts>
struct BackImpl<TList<T1, Ts...>>
    : fast::At_t<TList<T1, Ts...>, sizeof...(Ts)> {};
} // namespace detail

namespace fast {
template<class TList>
struct Back_t : detail::BackImpl<TList> {};

template<class TList>
using Back = typename Back_t<TList>::type;

template<class WList>
struct Back_w : Back_t<typename WList::type> {};

template<class WList>
using Back_u = typename Back_w<WList>::type;
} // namespace fast

template<class TList>
struct Back_t : detail::BackImpl<std::remove_cv_t<TList>> {};

template<class TList>
using Back = typename Back_t<TList>::type;

template<class WList>
struct Back_w : Back_t<typename WList::type> {};

template<class WList>
using Back_u = typename Back_w<WList>::type;
//--------------------------------------------------------------------------------
// PopBack1
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct PopBack1Impl {
  static_assert(fast::isList<TList>,
                "The argument of PopBack1 MUST be a type list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The argument of PopBack1 MUST be non-empty!");
  using type = void;
};

template<template<class...> class TList, class T1, class... Ts>
struct PopBack1Impl<TList<T1, Ts...>> {
  using IList = EL::fast::MakeList0<int, int(sizeof...(Ts))>;
  using type = fast::Slice<TList<T1, Ts...>, IList>;
};
} // namespace detail

namespace fast {
template<class TList>
struct PopBack1_t : detail::PopBack1Impl<TList> {};

template<class TList>
using PopBack1 = typename PopBack1_t<TList>::type;

template<class WList>
struct PopBack1_w : PopBack1_t<typename WList::type> {};

template<class WList>
using PopBack1_u = typename PopBack1_w<WList>::type;
} // namespace fast

template<class TList>
struct PopBack1_t : detail::PopBack1Impl<std::remove_cv_t<TList>> {};

template<class TList>
using PopBack1 = typename PopBack1_t<TList>::type;

template<class WList>
struct PopBack1_w : PopBack1_t<typename WList::type> {};

template<class WList>
using PopBack1_u = typename PopBack1_w<WList>::type;
//--------------------------------------------------------------------------------
// Prepend = PushFront
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = And_u<isNonEmptyList_t<TList>,
                                             isList_w<Back_t<TList>>>>
struct PrependImpl;
}

namespace fast {
template<class... Ts>
struct Prepend_t : detail::PrependImpl<TL::List<Ts...>, true> {};

template<class... Ts>
using Prepend = typename Prepend_t<Ts...>::type;

template<class... WTs>
struct Prepend_w : Prepend_t<typename WTs::type...> {};

template<class... WTs>
using Prepend_u = typename Prepend_w<WTs...>::type;

template<class... Ts>
using PushFront_t = Prepend_t<Ts...>;

template<class... Ts>
using PushFront = Prepend<Ts...>;

template<class... WTs>
using PushFront_w = Prepend_w<WTs...>;

template<class... WTs>
using PushFront_u = Prepend_u<WTs...>;
} // namespace fast

template<class... Ts>
struct Prepend_t : detail::PrependImpl<TL::List<Ts...>> {};

template<class... Ts>
using Prepend = typename Prepend_t<Ts...>::type;

template<class... WTs>
struct Prepend_w : Prepend_t<typename WTs::type...> {};

template<class... WTs>
using Prepend_u = typename Prepend_w<WTs...>::type;

namespace detail {

template<class TList, class EList>
struct PrependHelper {
  static_assert(false, "Internal error of Prepend!");
};

template<template<class...> class TList, class... Ts,
         template<class...> class EList, class... Ts1>
struct PrependHelper<TList<Ts...>, EList<Ts1...>> {
  using type = TList<Ts1..., Ts...>;
};

template<class TList, bool isCorrect>
struct PrependImpl {
  static_assert(isNonEmptyList<TList>, "Internal error of Prepend!");
  static_assert(Imply_u<isNonEmptyList_t<TList>, isList_w<Back_t<TList>>>,
                "The last argument of Prepend MUST be a type list!");
  using type = void;
};

template<class TList>
struct PrependImpl<TList, true> {
  using MyList = std::remove_cv_t<fast::Back<TList>>;
  using Elements = fast::PopBack1<TList>;
  using type = typename PrependHelper<MyList, Elements>::type;
};
} // namespace detail

template<class... Ts>
using PushFront_t = Prepend_t<Ts...>;

template<class... Ts>
using PushFront = Prepend<Ts...>;

template<class... WTs>
using PushFront_w = Prepend_w<WTs...>;

template<class... WTs>
using PushFront_u = Prepend_u<WTs...>;
//--------------------------------------------------------------------------------
// FoldR/FoldR0
//--------------------------------------------------------------------------------

namespace detail {

template<template<class, class> class Op, class TList, class Tn>
struct FoldRImpl;

template<template<class, class> class Op, class TList>
struct FoldR0Impl;
} // namespace detail

namespace fast {
template<template<class, class> class Op, class TList, class Tn>
struct FoldR_t : detail::FoldRImpl<Op, TList, Tn> {};

template<template<class, class> class Op, class TList, class Tn>
using FoldR = typename FoldR_t<Op, TList, Tn>::type;

template<class WOp, class WList, class WTn>
struct FoldR_w
    : FoldR_t<WOp::template type, typename WList::type, typename WTn::type> {};

template<class WOp, class WList, class WEn>
using FoldR_u = typename FoldR_w<WOp, WList, WEn>::type;

template<template<class, class> class Op, class TList>
struct FoldR0_t : detail::FoldR0Impl<Op, TList> {};

template<template<class, class> class Op, class TList>
using FoldR0 = typename FoldR0_t<Op, TList>::type;

template<class WOp, class WList>
struct FoldR0_w : FoldR0_t<WOp::template type, typename WList::type> {};

template<class WOp, class WList>
using FoldR0_u = typename FoldR0_w<WOp, WList>::type;
} // namespace fast

template<template<class, class> class Op, class TList, class Tn>
struct FoldR_t : detail::FoldRImpl<Op, std::remove_cv_t<TList>, Tn> {};

template<template<class, class> class Op, class TList, class Tn>
using FoldR = typename FoldR_t<Op, TList, Tn>::type;

template<class WOp, class WList, class WTn>
struct FoldR_w
    : FoldR_t<WOp::template type, typename WList::type, typename WTn::type> {};

template<class WOp, class WList, class WEn>
using FoldR_u = typename FoldR_w<WOp, WList, WEn>::type;

template<template<class, class> class Op, class TList>
struct FoldR0_t : detail::FoldR0Impl<Op, std::remove_cv_t<TList>> {};

template<template<class, class> class Op, class TList>
using FoldR0 = typename FoldR0_t<Op, TList>::type;

template<class WOp, class WList>
struct FoldR0_w : FoldR0_t<WOp::template type, typename WList::type> {};

template<class WOp, class WList>
using FoldR0_u = typename FoldR0_w<WOp, WList>::type;

namespace detail {

template<template<class, class> class Op, class TList, class Tn>
struct FoldRImpl {
  static_assert(fast::isList<TList>,
                "The second argument of FoldR MUST be a type list!");
  using type = void;
};

template<template<class, class> class Op, class Tn,
         template<class...> class TList, class... Ts>
struct FoldRImpl<Op, TList<Ts...>, Tn> {
  using Bind = BindBinOp<Op>;
  template<class T>
  static constexpr auto comb_t = Bind::template comb_t<T>;
  static constexpr auto res = (comb_t<Ts> + ... + comb_t<Tn>);
  using WR = std::remove_cv_t<decltype(res)>;
  using R = typename WR::type;
  using type = R;
};

template<template<class, class> class Op, class TList>
struct FoldR0Impl {
  static_assert(fast::isList<TList>,
                "The second argument of FoldR0 MUST be a type list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The second argument of FoldR0 MUST be non-empty!");
  using type = void;
};

template<template<class, class> class Op, template<class...> class TList,
         class T1, class... Ts>
struct FoldR0Impl<Op, TList<T1, Ts...>> {
  using List = TList<T1, Ts...>;
  using type = fast::FoldR<Op, fast::PopBack1<List>, fast::Back<List>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Join
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct JoinCheck_t {
  using IsList = fast::isList_t<TList>;
  using AreElementsLists = fast::ifAll_t<isList_t, TList>;
  template<class T>
  using isLikeMainList = fast::areSame2Lists_t<T, fast::EmptyLike<TList>>;
  using AreAllListsSame = fast::ifAll_t<isLikeMainList, TList>;
  using IsCorrect = And_w<IsList, AreElementsLists, AreAllListsSame>;
};

template<class TList, bool isCorrect = JoinCheck_t<TList>::IsCorrect::value>
struct JoinImpl {
  static_assert(fast::isList<TList>,
                "The argument of Join MUST be a type list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::ifAll_t<isList_t, TList>>,
                "The argument of Join MUST be a list of type lists!");
  static_assert(
      Imply_u<And_w<fast::isList_t<TList>, fast::ifAll_t<isList_t, TList>>,
              typename JoinCheck_t<TList>::AreAllListsSame>,
      "The elements of the argument of Join MUST be type lists of "
      "the same type as the argument of Join!");
  using type = void;
};

template<class TList>
struct JoinImpl<TList, true> {
  using type = typename JoinOf<TList>::type;
};

template<template<class...> class TList>
struct JoinImpl<TList<>, true> {
  using type = TList<>;
};
} // namespace detail

namespace fast {
template<class TList>
struct Join_t : detail::JoinImpl<TList, true> {};

template<class TList>
using Join = typename Join_t<TList>::type;

template<class WList>
struct Join_w : Join_t<typename WList::type> {};

template<class WList>
using Join_u = typename Join_w<WList>::type;
} // namespace fast

template<class TList>
struct Join_t : detail::JoinImpl<std::remove_cv_t<TList>> {};

template<class TList>
using Join = typename Join_t<TList>::type;

template<class WList>
struct Join_w : Join_t<typename WList::type> {};

template<class WList>
using Join_u = typename Join_w<WList>::type;
//--------------------------------------------------------------------------------
// Head
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, int size>
struct HeadCheckImpl : Bool_t<(fast::isList<TList> && size >= 0)> {};

template<class TList, int size>
constexpr bool HeadCheck = HeadCheckImpl<TList, size>::value;

template<class TList, int size, bool isCorrect = HeadCheck<TList, size>>
struct HeadImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Head MUST be a type list!");
  static_assert(size >= 0, "The second argument of Head MUST be non-negative!");
  using type = void;
};

template<class TList, int size>
struct HeadImpl<TList, size, true> {
  static constexpr int cut =
      (size <= fast::Size<TList> ? size : fast::Size<TList>);
  using IList = EL::fast::MakeList0<int, cut>;
  using type = fast::Slice<TList, IList>;
};
} // namespace detail

namespace fast {
template<class TList, int size>
struct Head_t : detail::HeadImpl<TList, size, true> {};

template<class TList, int size>
using Head = typename Head_t<TList, size>::type;

template<class WList, class WSize>
struct Head_w : Head_t<typename WList::type, WSize::value> {};

template<class WList, class WSize>
using Head_u = typename Head_w<WList, WSize>::type;
} // namespace fast

template<class TList, int size>
struct Head_t : detail::HeadImpl<std::remove_cv_t<TList>, size> {};

template<class TList, int size>
using Head = typename Head_t<TList, size>::type;

template<class WList, class WSize>
struct Head_w : Head_t<typename WList::type, WSize::value> {};

template<class WList, class WSize>
using Head_u = typename Head_w<WList, WSize>::type;
//--------------------------------------------------------------------------------
// Tail
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, int size, bool isCorrect = HeadCheck<TList, size>>
struct TailImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Tail MUST be a type list!");
  static_assert(size >= 0, "The second argument of Tail MUST be non-negative!");
  using type = void;
};

template<std::size_t>
using VoidPtr = const void*;

// The leading const void* parameters swallow the skipped elements, and the
// rest is deduced at once, not picked by an index each.
template<class Indices>
struct Skip;

template<std::size_t... skipped>
struct Skip<std::index_sequence<skipped...>> {
  template<template<class...> class TList, class... Rest>
  static std::type_identity<TList<Rest...>> rest(VoidPtr<skipped>...,
                                                 Box<Rest>*...);
};

template<template<class...> class TList, class... Ts, int size>
struct TailImpl<TList<Ts...>, size, true> {
  static constexpr int count = int(sizeof...(Ts));
  using Skipped = std::make_index_sequence<size <= count ? count - size : 0>;
  using type = typename decltype(Skip<Skipped>::template rest<TList>(
      static_cast<Box<Ts>*>(nullptr)...))::type;
};
} // namespace detail

namespace fast {
template<class TList, int size>
struct Tail_t : detail::TailImpl<TList, size, true> {};

template<class TList, int size>
using Tail = typename Tail_t<TList, size>::type;

template<class WList, class WSize>
struct Tail_w : Tail_t<typename WList::type, WSize::value> {};

template<class WList, class WSize>
using Tail_u = typename Tail_w<WList, WSize>::type;
} // namespace fast

template<class TList, int size>
struct Tail_t : detail::TailImpl<std::remove_cv_t<TList>, size> {};

template<class TList, int size>
using Tail = typename Tail_t<TList, size>::type;

template<class WList, class WSize>
struct Tail_w : Tail_t<typename WList::type, WSize::value> {};

template<class WList, class WSize>
using Tail_u = typename Tail_w<WList, WSize>::type;
//--------------------------------------------------------------------------------
// FoldL, FoldR and FoldR0 of long lists
//--------------------------------------------------------------------------------

namespace detail {
// clang rejects a fold expression of more than 2048 operands, so long lists
// are folded by chunks. Declared after Head and Tail, before any use. Both
// folds cut the chunks from the front: Head of a few elements and Tail of all
// but a few are cheap, while Head of all but a few costs the whole list.
constexpr int foldChunk = 256;

template<template<class, class> class Op, class T0,
         template<class...> class TList, class... Ts>
  requires(sizeof...(Ts) > foldChunk)
struct FoldLImpl<Op, T0, TList<Ts...>> {
  using List = TList<Ts...>;
  using First = fast::FoldL<Op, T0, fast::Head<List, foldChunk>>;
  using type =
      fast::FoldL<Op, First, fast::Tail<List, int(sizeof...(Ts)) - foldChunk>>;
};

template<template<class, class> class Op, class Tn,
         template<class...> class TList, class... Ts>
  requires(sizeof...(Ts) > foldChunk)
struct FoldRImpl<Op, TList<Ts...>, Tn> {
  using List = TList<Ts...>;
  using Rest =
      fast::FoldR<Op, fast::Tail<List, int(sizeof...(Ts)) - foldChunk>, Tn>;
  using type = fast::FoldR<Op, fast::Head<List, foldChunk>, Rest>;
};

template<template<class, class> class Op, template<class...> class TList,
         class T1, class... Ts>
  requires(sizeof...(Ts) > foldChunk)
struct FoldR0Impl<Op, TList<T1, Ts...>> {
  using List = TList<T1, Ts...>;
  using Rest =
      fast::FoldR0<Op, fast::Tail<List, int(sizeof...(Ts)) + 1 - foldChunk>>;
  using type = fast::FoldR<Op, fast::Head<List, foldChunk>, Rest>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// PopFront
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, int size>
struct PopCheckImpl
    : And_w<fast::isList_t<TList>,
            And_w<Bool_t<(size >= 0)>,
                  isNotGreater_w<Int_t<size>, fast::Size_t<TList>>>> {};

template<class TList, int size>
constexpr bool PopCheck = PopCheckImpl<TList, size>::value;

template<class TList, int size, bool isCorrect = PopCheck<TList, size>>
struct PopFrontImpl;
} // namespace detail

namespace fast {
template<class TList, int size = 1>
struct PopFront_t : detail::PopFrontImpl<TList, size, true> {};

template<class TList, int size = 1>
using PopFront = typename PopFront_t<TList, size>::type;

template<class WList, class WSize = Int_t<1>>
struct PopFront_w : PopFront_t<typename WList::type, WSize::value> {};

template<class WList, class WSize = Int_t<1>>
using PopFront_u = typename PopFront_w<WList, WSize>::type;
} // namespace fast

template<class TList, int size = 1>
struct PopFront_t : detail::PopFrontImpl<std::remove_cv_t<TList>, size> {};

template<class TList, int size = 1>
using PopFront = typename PopFront_t<TList, size>::type;

template<class WList, class WSize = Int_t<1>>
struct PopFront_w : PopFront_t<typename WList::type, WSize::value> {};

template<class WList, class WSize = Int_t<1>>
using PopFront_u = typename PopFront_w<WList, WSize>::type;

namespace detail {

template<class TList, int size, bool isCorrect>
struct PopFrontImpl {
  static_assert(fast::isList<TList>,
                "The first argument of PopFront MUST be a type list!");
  static_assert(size >= 0,
                "The second argument of PopFront MUST be non-negative!");
  static_assert(Imply_u<fast::isList_t<TList>,
                        isNotGreater_w<Int_t<size>, fast::Size_t<TList>>>,
                "The second argument of PopFront MUST be not greater "
                "than the size of the type list!");
  using type = void;
};

template<class TList, int size>
struct PopFrontImpl<TList, size, true> {
  using type = fast::Tail<TList, fast::Size<TList> - size>;
};

template<class TList>
struct PopFrontImpl<TList, 0, true> {
  using type = TList;
};
} // namespace detail
//--------------------------------------------------------------------------------
// PopBack
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, int size, bool isCorrect = PopCheck<TList, size>>
struct PopBackImpl {
  static_assert(fast::isList<TList>,
                "The first argument of PopBack MUST be a type list!");
  static_assert(size >= 0,
                "The second argument of PopBack MUST be non-negative!");
  static_assert(Imply_u<fast::isList_t<TList>,
                        isNotGreater_w<Int_t<size>, fast::Size_t<TList>>>,
                "The second argument of PopBack MUST not be greater "
                "than the size of the type list!");
  using type = void;
};

template<class TList, int size>
struct PopBackImpl<TList, size, true> {
  using type = fast::Head<TList, fast::Size<TList> - size>;
};
} // namespace detail

namespace fast {
template<class TList, int size = 1>
struct PopBack_t : detail::PopBackImpl<TList, size, true> {};

template<class TList, int size = 1>
using PopBack = typename PopBack_t<TList, size>::type;

template<class WList, class WSize = Int_t<1>>
struct PopBack_w : PopBack_t<typename WList::type, WSize::value> {};

template<class WList, class WSize = Int_t<1>>
using PopBack_u = typename PopBack_w<WList, WSize>::type;
} // namespace fast

template<class TList, int size = 1>
struct PopBack_t : detail::PopBackImpl<std::remove_cv_t<TList>, size> {};

template<class TList, int size = 1>
using PopBack = typename PopBack_t<TList, size>::type;

template<class WList, class WSize = Int_t<1>>
struct PopBack_w : PopBack_t<typename WList::type, WSize::value> {};

template<class WList, class WSize = Int_t<1>>
using PopBack_u = typename PopBack_w<WList, WSize>::type;
//--------------------------------------------------------------------------------
// Zip
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct ZipImpl {
  static_assert(fast::isList<TList1>,
                "The first argument of Zip MUST be a type list!");
  static_assert(fast::isList<TList2>,
                "The second argument of Zip MUST be a type list!");
  static_assert(Imply_u<And_w<fast::isList_t<TList1>, fast::isList_t<TList2>>,
                        fast::areSame2Lists_t<TList1, TList2>>,
                "The first and second arguments of Zip MUST be type lists "
                "that use the same list template!");
  using type = void;
};

template<template<class...> class TList, class... T1s, class... T2s>
struct ZipImpl<TList<T1s...>, TList<T2s...>> {
private:
  static constexpr int min =
      (sizeof...(T1s) < sizeof...(T2s) ? int(sizeof...(T1s))
                                       : int(sizeof...(T2s)));
  using List1 = TList<T1s...>;
  using List2 = TList<T2s...>;
  using List1Cut = fast::PopBack<List1, int(sizeof...(T1s)) - min>;
  using List2Cut = fast::PopBack<List2, int(sizeof...(T2s)) - min>;

public:
  using type = fast::ZipSame<List1Cut, List2Cut>;
};

} // namespace detail

namespace fast {
template<class TList1, class TList2>
struct Zip_t : detail::ZipImpl<TList1, TList2> {};

template<class TList1, class TList2>
using Zip = typename Zip_t<TList1, TList2>::type;

template<class WList1, class WList2>
struct Zip_w : Zip_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using Zip_u = typename Zip_w<WList1, WList2>::type;
} // namespace fast

template<class TList1, class TList2>
struct Zip_t
    : detail::ZipImpl<std::remove_cv_t<TList1>, std::remove_cv_t<TList2>> {};

template<class TList1, class TList2>
using Zip = typename Zip_t<TList1, TList2>::type;

template<class WList1, class WList2>
struct Zip_w : Zip_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using Zip_u = typename Zip_w<WList1, WList2>::type;
//--------------------------------------------------------------------------------
// Split
//--------------------------------------------------------------------------------

namespace detail {
template<class TList>
struct SplitImpl {
  static_assert(fast::isList<TList>,
                "The argument of Split MUST be a type list!");
  using type = void;
};

template<template<class...> class TList, class... Ts>
struct SplitImpl<TList<Ts...>> {
  using type = TList<TList<Ts>...>;
};
} // namespace detail

namespace fast {
template<class TList>
struct Split_t : detail::SplitImpl<TList> {};

template<class TList>
using Split = typename Split_t<TList>::type;

template<class WList>
struct Split_w : Split_t<typename WList::type> {};

template<class WList>
using Split_u = typename Split_w<WList>::type;
} // namespace fast

template<class TList>
struct Split_t : detail::SplitImpl<std::remove_cv_t<TList>> {};

template<class TList>
using Split = typename Split_t<TList>::type;

template<class WList>
struct Split_w : Split_t<typename WList::type> {};

template<class WList>
using Split_u = typename Split_w<WList>::type;
} // namespace TL
} // namespace ext
