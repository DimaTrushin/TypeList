#pragma once

#include "Values.h"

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

using Logic::Bool_t;
using Logic::Type_t;
using Logic::Value_t;
using Values::Int_t;

using Logic::isEqual_u;
using Logic::isEqual_w;
using Logic::isGreater_u;
using Logic::isGreater_w;
using Logic::isLess_u;
using Logic::isLess_w;
using Logic::isNotGreater_u;
using Logic::isNotGreater_w;
using Logic::isNotLess_u;
using Logic::isNotLess_w;
//--------------------------------------------------------------------------------
// Pair, List
//--------------------------------------------------------------------------------

template<class T, class U>
struct Pair {
  using First = T;
  using Second = U;
};

template<class... Ts>
struct List {};
//--------------------------------------------------------------------------------
// isList
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct isListImpl : Bool_t<false> {};

template<template<class...> class TList, class... Ts>
struct isListImpl<TList<Ts...>> : Bool_t<true> {};
} // namespace detail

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
  static_assert(isList<TList>,
                "The first argument of EmptyLike MUST be a type list!");
};

template<template<class...> class TList, class... Ts>
struct EmptyLikeImpl<TList<Ts...>> {
  using type = TList<>;
};
} // namespace detail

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

template<class... Ts>
struct areSameListsImpl : Bool_t<false> {};

template<class TList1, class... TLists>
struct areSameListsImpl<TList1, TLists...> {
  template<class T>
  using isAsFirstOne = areSame2Lists_t<TList1, T>;
  using areAllSame = And_w<isAsFirstOne<TLists>...>;
  using value_type = bool;
  static constexpr value_type value = areAllSame::value;
};

template<template<class...> class TList, class... Ts>
struct areSameListsImpl<TList<Ts...>> : Bool_t<true> {};

template<>
struct areSameListsImpl<> : Bool_t<true> {};
} // namespace detail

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
  static_assert(isList<TList>,
                "The argument of ListTemplate MUST be a type list!");
};

template<template<class...> class TList, class... Ts>
struct ListTemplateImpl<TList<Ts...>> {
  template<class... Us>
  using type = TList<Us...>;
};

} // namespace detail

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
  static_assert(isList<TList>,
                "The first argument of Convert MUST be a type list!");
};

template<template<class...> class TList, class... Ts,
         template<class...> class TList1>
struct ConvertImpl<TList<Ts...>, TList1> {
  using type = TList1<Ts...>;
};
} // namespace detail

template<class TList, template<class...> class TList1>
struct Convert_t : detail::ConvertImpl<std::remove_cv_t<TList>, TList1> {};

template<class TList, template<class...> class TList1>
using Convert = typename Convert_t<TList, TList1>::type;

template<class WList, class WList1>
struct Convert_w : Convert_t<typename WList::type, WList1::template type> {};

template<class WList, class WList1>
using Convert_u = typename Convert_w<WList, WList1>::type;

template<class TList>
struct ConvertToList_t : Convert_t<TList, List> {};

template<class TList>
using ConvertToList = typename ConvertToList_t<TList>::type;

namespace detail {

struct ListConverter {
  template<class... Ts>
  using type = List<Ts...>;
};
} // namespace detail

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
  using type = Convert<TList, ListTemplate_t<NList>::template type>;
};
} // namespace detail

template<class TList, class NList>
struct ConvertLike_t : detail::ConvertLikeImpl<TList, NList> {};

template<class TList, class NList>
using ConvertLike = typename ConvertLike_t<TList, NList>::type;

template<class WList, class WNList>
struct ConvertLike_w
    : ConvertLike_t<typename WList::type, typename WNList::type> {};

template<class WList, class WNList>
using ConvertLike_u = typename ConvertLike_w<WList, WNList>::type;
//--------------------------------------------------------------------------------
// Size
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct SizeImpl {
  static_assert(isList<TList>, "The argument of Size MUST be a type list!");
};

template<template<class...> class TList, class... Ts>
struct SizeImpl<TList<Ts...>> : Int_t<sizeof...(Ts)> {};

} // namespace detail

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

template<class TList, bool isCorrect = isList<TList>>
struct isEmptyImpl {
  static_assert(isList<TList>,
                "The first argument of isEmpty MUST be a type list!");
};

template<class TList>
struct isEmptyImpl<TList, true> : Bool_t<(Size<TList> == 0)> {};
} // namespace detail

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

template<class TList, bool isCorrect = isNonEmptyList<TList>>
struct FrontImpl {
  static_assert(isList<TList>, "The argument of Front MUST be a type list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The argument of Front MUST be non-empty!");
};

template<template<class...> class TList, class T1, class... Ts>
struct FrontImpl<TList<T1, Ts...>, true> {
  using type = T1;
};
} // namespace detail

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

template<class TList, bool isCorrect = isNonEmptyList<TList>>
struct PopFront1Impl {
  static_assert(isList<TList>,
                "The argument of PopFront1 MUST be a type list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The argument of PopFront1 MUST be non-empty!");
};

template<template<class...> class TList, class T1, class... Ts>
struct PopFront1Impl<TList<T1, Ts...>, true> {
  using type = TList<Ts...>;
};
} // namespace detail

template<class TList>
struct PopFront1_t : detail::PopFront1Impl<std::remove_cv_t<TList>> {};

template<class TList>
using PopFront1 = typename PopFront1_t<TList>::type;

template<class WList>
struct PopFront1_w : PopFront1_t<typename WList::type> {};

template<class WList>
using PopFront1_u = typename PopFront1_w<WList>::type;
//--------------------------------------------------------------------------------
// PopFront
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, int size>
struct PopCheckImpl : And_w<isList_t<TList>,
                            And_w<Bool_t<(size >= 0)>,
                                  isNotGreater_w<Int_t<size>, Size_t<TList>>>> {
};

template<class TList, int size>
constexpr bool PopCheck = PopCheckImpl<TList, size>::value;

template<class TList, int size, bool isCorrect = PopCheck<TList, size>>
struct PopFrontImpl;
} // namespace detail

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
  static_assert(isList<TList>,
                "The first argument of PopFront MUST be a type list!");
  static_assert(size >= 0,
                "The second argument of PopFront MUST be non-negative!");
  static_assert(
      Imply_u<isList_t<TList>, isNotGreater_w<Int_t<size>, Size_t<TList>>>,
      "The second argument of PopFront MUST be not greater "
      "than the size of the type list!");
};

template<class TList, int size>
struct PopFrontImpl<TList, size, true> {
  using type = PopFront<PopFront1<TList>, size - 1>;
};

template<class TList>
struct PopFrontImpl<TList, 0, true> {
  using type = TList;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Append = PushBack
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class... Ts>
struct AppendImpl {
  static_assert(isList<TList>,
                "The first argument of Append MUST be a type list!");
};

template<template<class...> class TList, class... Ts, class... T1s>
struct AppendImpl<TList<Ts...>, T1s...> {
  using type = TList<Ts..., T1s...>;
};
} // namespace detail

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
// Reverse
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isList<TList>>
struct ReverseImpl;
}

template<class TList>
struct Reverse_t : detail::ReverseImpl<std::remove_cv_t<TList>> {};

template<class TList>
using Reverse = typename Reverse_t<TList>::type;

template<class WList>
struct Reverse_w : Reverse_t<typename WList::type> {};

template<class WList>
using Reverse_u = typename Reverse_w<WList>::type;

namespace detail {

template<class TList, bool isCorrect>
struct ReverseImpl {
  static_assert(isList<TList>, "The argument of Reverse MUST be a type list!");
};

template<class TList>
struct ReverseImpl<TList, true> {
  using type = IfElse_u<isEmpty<TList>, Type_t<TList>,
                        Append_w<Reverse_w<PopFront_t<TList>>, Front_t<TList>>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Prepend1
//--------------------------------------------------------------------------------

namespace detail {
template<class T, class TList, bool isCorrect = isList<TList>>
struct Prepend1Impl {
  static_assert(isList<TList>,
                "The second argument of Prepend1 MUST be a type list!");
};

template<class TList, class T>
struct Prepend1Impl<T, TList, true> {
  using type = Reverse<Append<Reverse<TList>, T>>;
};
} // namespace detail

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
// Prepend = PushFront
//--------------------------------------------------------------------------------

namespace detail {

template<class T, class... Ts>
struct PrependImpl;
}

template<class... Ts>
struct Prepend_t : detail::PrependImpl<Ts...> {};

template<class... Ts>
using Prepend = typename Prepend_t<Ts...>::type;

template<class... WTs>
struct Prepend_w : Prepend_t<typename WTs::type...> {};

template<class... WTs>
using Prepend_u = typename Prepend_w<WTs...>::type;

namespace detail {

template<class T, class... Ts>
struct PrependImpl {
  using type = Prepend1<T, Prepend<Ts...>>;
};

template<class TList>
struct PrependImpl<TList> {
  static_assert(isList<TList>,
                "The last argument of Prepend MUST be a type list!");
};

template<template<class...> class TList, class... Ts>
struct PrependImpl<TList<Ts...>> {
  using type = TList<Ts...>;
};

template<template<class...> class TList, class... Ts>
struct PrependImpl<const TList<Ts...>> {
  using type = TList<Ts...>;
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
// Merge2
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct Merge2Impl {
  static_assert(isList<TList1>,
                "The first argument of Merge Must be a type list!");
  static_assert(isList<TList2>,
                "The second argument of Merge Must be a type list!");
  static_assert(Imply_u<And_w<isList_t<TList1>, isList_t<TList2>>,
                        areSame2Lists_t<TList1, TList2>>,
                "The arguments of Merge MUST be the same type lists!");
};

template<template<class...> class TList, class... T1s, class... T2s>
struct Merge2Impl<TList<T1s...>, TList<T2s...>> {
  using type = TList<T1s..., T2s...>;
};
} // namespace detail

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
// Merge
//--------------------------------------------------------------------------------

namespace detail {

template<class... TLists>
struct MergeCheck_t : areSameLists_t<TLists...> {};

template<class... TLists>
constexpr bool MergeCheck = MergeCheck_t<TLists...>::value;

template<bool isCorrect, class... TLists>
struct MergeImpl;
} // namespace detail

template<class... TLists>
struct Merge_t : detail::MergeImpl<detail::MergeCheck<TLists...>,
                                   std::remove_cv_t<TLists>...> {};

template<class... TLists>
using Merge = typename Merge_t<TLists...>::type;

template<class... WLists>
struct Merge_w : Merge_t<WLists...> {};

template<class... WLists>
using Merge_u = typename Merge_w<WLists...>::type;

namespace detail {

template<bool isCorrect, class... TLists>
struct MergeImpl {
  static_assert(And_u<isList_t<TLists>...>,
                "All arguments of Merge MUST be type lists!");
  static_assert(Imply_u<And_w<isList_t<TLists>...>, areSameLists_t<TLists...>>,
                "All areguments of Merge MUST be the same type lists!");
};

template<class TList1, class TList2, class... TLists>
struct MergeImpl<true, TList1, TList2, TLists...> {
  using type =
      typename MergeImpl<true, Merge2<TList1, TList2>, TLists...>::type;
};

template<class TList>
struct MergeImpl<true, TList> {
  using type = TList;
};

template<>
struct MergeImpl<true> {
  using type = List<>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Back
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isNonEmptyList<TList>>
struct BackImpl {
  static_assert(isList<TList>, "The argument of Back MUST be a type list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The argument of Back MUST be non-empty!");
};

template<class TList>
struct BackImpl<TList, true> {
  using type = Front<Reverse<TList>>;
};
} // namespace detail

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

template<class TList, bool isCorrect = isNonEmptyList<TList>>
struct PopBack1Impl {
  static_assert(isList<TList>, "The argument of PopBack1 MUST be a type list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The argument of PopBack1 MUST be non-empty!");
};

template<class TList>
struct PopBack1Impl<TList, true> {
  using type = Reverse<PopFront1<Reverse<TList>>>;
};
} // namespace detail

template<class TList>
struct PopBack1_t : detail::PopBack1Impl<std::remove_cv_t<TList>> {};

template<class TList>
using PopBack1 = typename PopBack1_t<TList>::type;

template<class WList>
struct PopBack1_w : PopBack1_t<typename WList::type> {};

template<class WList>
using PopBack1_u = typename PopBack1_w<WList>::type;
//--------------------------------------------------------------------------------
// PopBack
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, int size, bool isCorrect = PopCheck<TList, size>>
struct PopBackImpl {
  static_assert(isList<TList>,
                "The first argument of PopBack MUST be a type list!");
  static_assert(size >= 0,
                "The second argument of PopBack MUST be non-negative!");
  static_assert(
      Imply_u<isList_t<TList>, isNotGreater_w<Int_t<size>, Size_t<TList>>>,
      "The second argument of PopBack MUST be non-greater than the "
      "size of the type list!");
};

template<class TList, int size>
struct PopBackImpl<TList, size, true> {
  using type = Reverse<PopFront<Reverse<TList>, size>>;
};
} // namespace detail

template<class TList, int size = 1>
struct PopBack_t : detail::PopBackImpl<std::remove_cv_t<TList>, size> {};

template<class TList, int size = 1>
using PopBack = typename PopBack_t<TList, size>::type;

template<class WList, class WSize = Int_t<1>>
struct PopBack_w : PopBack_t<typename WList::type, WSize::value> {};

template<class WList, class WSize = Int_t<1>>
using PopBack_u = typename PopBack_w<WList, WSize>::type;
//--------------------------------------------------------------------------------
// MakeLike
//--------------------------------------------------------------------------------

namespace detail {
template<class TList>
struct MakeLikeCheckImpl {
  template<class TList1>
  struct isLastList_t : isList_t<Back<TList1>> {};

  using value_type = bool;
  static constexpr value_type value =
      Logic::And_u<isNonEmptyList_t<TList>, isLastList_t<TList>>;
};
template<class TList>
constexpr bool MakeLikeCheck = MakeLikeCheckImpl<TList>::value;

template<class TList, bool isCorrect = MakeLikeCheck<TList>>
struct MakeLikeImpl {
  static_assert(!isEmpty<TList>,
                "MakeLike MUST contain at least one argument!");
  static_assert(isList<Back<TList>>,
                "The last argument of MakeLike MUST be a type list!");
};

template<class TList>
struct MakeLikeImpl<TList, true> {
  using NList = Back<TList>;
  using ArgList = PopBack<TList>;
  using type = ConvertLike<ArgList, NList>;
};
} // namespace detail

template<class... Ts>
struct MakeLike_t : detail::MakeLikeImpl<List<Ts...>> {};

template<class... Ts>
using MakeLike = typename MakeLike_t<Ts...>::type;

template<class... WTs>
struct MakeLike_w : MakeLike_t<typename WTs::type...> {};

template<class... WTs>
using MakeLike_u = typename MakeLike_w<WTs...>::type;
//--------------------------------------------------------------------------------
// Head
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, int size>
struct HeadCheckImpl : Bool_t<(isList<TList> && size >= 0)> {};

template<class TList, int size>
constexpr bool HeadCheck = HeadCheckImpl<TList, size>::value;

template<class TList, int size, bool isCorrect = HeadCheck<TList, size>>
struct HeadImpl {
  static_assert(isList<TList>,
                "The first argument of Head MUST be a type list!");
  static_assert(size >= 0, "The second argument of Head MUST be non-negative!");
};

template<class TList, int size>
struct HeadImpl<TList, size, true> {
private:
  static constexpr int cut = (size <= Size<TList> ? Size<TList> - size : 0);

public:
  using type = PopBack<TList, cut>;
};
} // namespace detail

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
  static_assert(isList<TList>,
                "The first argument of Tail MUST be a type list!");
  static_assert(size >= 0, "The second argument of Tail MUST be non-negative!");
};

template<class TList, int size>
struct TailImpl<TList, size, true> {
  using type = Reverse<Head<Reverse<TList>, size>>;
};
} // namespace detail

template<class TList, int size>
struct Tail_t : detail::TailImpl<std::remove_cv_t<TList>, size> {};

template<class TList, int size>
using Tail = typename Tail_t<TList, size>::type;

template<class WList, class WSize>
struct Tail_w : Tail_t<typename WList::type, WSize::value> {};

template<class WList, class WSize>
using Tail_u = typename Tail_w<WList, WSize>::type;
//--------------------------------------------------------------------------------
// At, First, Second
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, int index>
struct AtCheckImpl : And_w<isList_t<TList>, Bool_t<index >= 0>,
                           isLess_w<Int_t<index>, Size_t<TList>>> {};

template<class TList, int index>
constexpr bool AtCheck = AtCheckImpl<TList, index>::value;

template<class TList, int index, bool isCorrect = AtCheck<TList, index>>
struct AtImpl {
  static_assert(isList<TList>, "The first argument of At MUST be a type list!");
  static_assert(index >= 0, "The second argument of At MUST be non-negative!");
  static_assert(Imply_u<isList_t<TList>, isLess_w<Int_t<index>, Size_t<TList>>>,
                "The second argument of At MUST be strictly smaller than the "
                "size of the type list!");
};

template<class TList, int index>
struct AtImpl<TList, index, true> {
  using List = Convert<TList, TL::List>;
  using type = Front<PopFront<List, index>>;
};
} // namespace detail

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
// Map
//--------------------------------------------------------------------------------

namespace detail {

template<template<class> class F, class TList>
struct MapImpl {
  static_assert(isList<TList>,
                "The second argument of Map MUST be a type list!");
};

template<template<class> class F, template<class...> class TList, class... Ts>
struct MapImpl<F, TList<Ts...>> {
  using type = TList<F<Ts>...>;
};
} // namespace detail

template<template<class> class TF, class TList>
struct Map_t : detail::MapImpl<TF, std::remove_cv_t<TList>> {};

template<template<class> class TF, class TList>
using Map = typename Map_t<TF, TList>::type;

template<class WF, class WList>
struct Map_w : Map_t<WF::template type, typename WList::type> {};

template<class WF, class WList>
using Map_u = typename Map_w<WF, WList>::type;
//--------------------------------------------------------------------------------
// FoldL/FoldL0
//--------------------------------------------------------------------------------

namespace detail {

template<template<class, class> class Op, class T0, class TList>
struct FoldLImpl;

template<template<class, class> class Op, class TList,
         bool isCorrect = isNonEmptyList<TList>>
struct FoldL0Impl;
} // namespace detail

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
  static_assert(isList<TList>,
                "The third argument of FoldL MUST be a type list!");
};

template<template<class, class> class Op, class T0,
         template<class...> class TList, class T1, class... Ts>
struct FoldLImpl<Op, T0, TList<T1, Ts...>> {
  using type = FoldL<Op, Op<T0, T1>, TList<Ts...>>;
};

template<template<class, class> class Op, class T0,
         template<class...> class TList>
struct FoldLImpl<Op, T0, TList<>> {
  using type = T0;
};

template<template<class, class> class Op, class TList, bool isCorrect>
struct FoldL0Impl {
  static_assert(isList<TList>,
                "The second argument of FoldL0 MUST be a type list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of FoldL0 MUST be non-empty!");
};

template<template<class, class> class Op, class TList>
struct FoldL0Impl<Op, TList, true> {
  using type = FoldL<Op, Front<TList>, PopFront<TList>>;
};
} // namespace detail

template<template<class, class> class Op, class TList>
struct Reduce_t : FoldL0_t<Op, TList> {};

template<template<class, class> class Op, class TList>
using Reduce = typename Reduce_t<Op, TList>::type;

template<class WOp, class WList>
struct Reduce_w : FoldL0_w<WOp, WList> {};

template<class WOp, class WList>
using Reduce_u = typename Reduce_w<WOp, WList>::type;
//--------------------------------------------------------------------------------
// FoldR/FoldR0
//--------------------------------------------------------------------------------

namespace detail {

template<template<class, class> class Op, class TList, class Tn>
struct FoldRImpl;

template<template<class, class> class Op, class TList,
         bool isCorrect = isNonEmptyList<TList>>
struct FoldR0Impl;
} // namespace detail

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
struct FoldR0_t : detail::FoldR0Impl<Op, TList> {};

template<template<class, class> class Op, class TList>
using FoldR0 = typename FoldR0_t<Op, TList>::type;

template<class WOp, class WList>
struct FoldR0_w : FoldR0_t<WOp::template type, typename WList::type> {};

template<class WOp, class WList>
using FoldR0_u = typename FoldR0_w<WOp, WList>::type;

namespace detail {

template<template<class, class> class Op, class TList, class Tn>
struct FoldRImpl {
  static_assert(isList<TList>,
                "The second argument of FoldR MUST be a type list!");
};

template<template<class, class> class Op, class Tn,
         template<class...> class TList, class T1, class... Ts>
struct FoldRImpl<Op, TList<T1, Ts...>, Tn> {
private:
  using List = TList<T1, Ts...>;

public:
  using type = FoldR<Op, PopBack<List>, Op<Back<List>, Tn>>;
};

template<template<class, class> class Op, class Tn,
         template<class...> class TList>
struct FoldRImpl<Op, TList<>, Tn> {
  using type = Tn;
};

template<template<class, class> class Op, class TList, bool isCorrect>
struct FoldR0Impl {
  static_assert(isList<TList>,
                "The second argument of FoldR0 MUST be a type list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of FoldR0 MUST be non-empty!");
};

template<template<class, class> class Op, class TList>
struct FoldR0Impl<Op, TList, true> {
  using type = FoldR<Op, PopBack<TList>, Back<TList>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Count
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, bool isCorrect = isList<TList>>
struct CountImpl {
  static_assert(isList<TList>,
                "The first argument of Count MUST be a type list!");
};

template<class TList, class T>
struct CountImpl<TList, T, true> {
private:
  template<class U>
  using CharT = areSame2_t<T, U>;

  using CountList = Map<CharT, TList>;

  template<class U1, class U2>
  struct Add_t {
    using type = Int_t<int(U1::value) + int(U2::value)>;
  };

  template<class U1, class U2>
  using Add = typename Add_t<U1, U2>::type;

public:
  using value_type = int;
  static constexpr value_type value = FoldL<Add, Int_t<0>, CountList>::value;
};
} // namespace detail

template<class TList, class T>
struct Count_t : detail::CountImpl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
constexpr int Count = Count_t<TList, T>::value;

template<class WList, class WE>
struct Count_w : Count_t<typename WList::type, typename WE::type> {};

template<class WList, class WE>
constexpr int Count_u = Count_w<WList, WE>::value;
//--------------------------------------------------------------------------------
// Contains
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, bool isCorrect = isList<TList>>
struct ContainsImpl {
  static_assert(isList<TList>,
                "The first argument of Contains MUST be a type list!");
};

template<class TList, class T>
struct ContainsImpl<TList, T, true> : Bool_t<(Count<TList, T> > 0)> {};
} // namespace detail

template<class TList, class T>
struct Contains_t : detail::ContainsImpl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
constexpr bool Contains = Contains_t<TList, T>::value;

template<class WList, class WE>
struct Contains_w : Contains_t<typename WList::type, typename WE::type> {};

template<class WList, class WE>
constexpr bool Contains_u = Contains_w<WList, WE>::value;
//--------------------------------------------------------------------------------
// IndexOfFirstIf
//--------------------------------------------------------------------------------

namespace detail {

template<template<class> class P, class TList, bool isCorrect = isList<TList>>
struct IndexOfFirstIfImpl;
}

template<template<class> class P, class TList>
struct IndexOfFirstIf_t
    : detail::IndexOfFirstIfImpl<P, std::remove_cv_t<TList>> {};

template<template<class> class P, class TList>
constexpr int IndexOfFirstIf = IndexOfFirstIf_t<P, TList>::value;

template<class WP, class WList>
struct IndexOfFirstIf_w
    : IndexOfFirstIf_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr int IndexOfFirstIf_u = IndexOfFirstIf_w<WP, WList>::value;

namespace detail {

template<template<class> class P, class TList, bool>
struct IndexOfFirstIfImpl {
  static_assert(isList<TList>,
                "First argument of IndexOfFirst MUST be a type list!");
};

template<template<class> class P, class TList>
struct IndexOfFirstIfImpl<P, TList, true> {
private:
  template<class List, template<class> class R>
  struct IndexOfFirstIfNonEmpty_t {
    static constexpr int temp = IndexOfFirstIf<R, PopFront<List>>;
    using value_type = int;
    static constexpr value_type value =
        (R<Front<List>>::value ? 0 : (temp == -1 ? -1 : 1 + temp));
  };

public:
  using value_type = int;
  static constexpr value_type value =
      IfElse_v<isEmpty<TList>, Int_t<-1>, IndexOfFirstIfNonEmpty_t<TList, P>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// IndexOfLastIf
//--------------------------------------------------------------------------------

namespace detail {

template<template<class> class P, class TList, bool isCorrect = isList<TList>>
struct IndexOfLastIfImpl {
  static_assert(isList<TList>,
                "First argument of IndexOfLast MUST be a type list!");
};

template<template<class> class P, class TList>
struct IndexOfLastIfImpl<P, TList, true> {
private:
  static constexpr int reverse = IndexOfFirstIf<P, Reverse<TList>>;

public:
  using value_type = int;
  static constexpr value_type value =
      (reverse == -1 ? -1 : Size<TList> - 1 - reverse);
};
} // namespace detail

template<template<class> class P, class TList>
struct IndexOfLastIf_t : detail::IndexOfLastIfImpl<P, std::remove_cv_t<TList>> {
};

template<template<class> class P, class TList>
constexpr int IndexOfLastIf = IndexOfLastIf_t<P, TList>::value;

template<class WP, class WList>
struct IndexOfLastIf_w
    : IndexOfLastIf_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr int IndexOfLastIf_u = IndexOfLastIf_w<WP, WList>::value;
//--------------------------------------------------------------------------------
// IndexOfFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, bool isCorrect = isList<TList>>
struct IndexOfFirstImpl;
}

template<class TList, class T>
struct IndexOfFirst_t : detail::IndexOfFirstImpl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
constexpr int IndexOfFirst = IndexOfFirst_t<TList, T>::value;

template<class WList, class WT>
struct IndexOfFirst_w
    : IndexOfFirst_t<typename WList::type, typename WT::type> {};

template<class WList, class WT>
constexpr int IndexOfFirst_u = IndexOfFirst_w<WList, WT>::value;

namespace detail {

template<class TList, class T, bool>
struct IndexOfFirstImpl {
  static_assert(isList<TList>,
                "First argument of IndexOfFirst MUST be a type list!");
};

template<class TList, class T>
struct IndexOfFirstImpl<TList, T, true> {
private:
  template<class List, class R>
  struct IndexOfFirstNonEmpty_t {
    static constexpr int temp = IndexOfFirst<PopFront<List>, R>;
    using value_type = int;
    static constexpr value_type value =
        (areSame2<Front<List>, R> ? 0 : (temp == -1 ? -1 : 1 + temp));
  };

public:
  using value_type = int;
  static constexpr value_type value =
      IfElse_v<isEmpty<TList>, Int_t<-1>, IndexOfFirstNonEmpty_t<TList, T>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// IndexOfLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, bool isCorrect = isList<TList>>
struct IndexOfLastImpl {
  static_assert(isList<TList>,
                "First argument of IndexOfLast MUST be a type list!");
};

template<class TList, class T>
struct IndexOfLastImpl<TList, T, true> {
private:
  static constexpr int reverse = IndexOfFirst<Reverse<TList>, T>;

public:
  using value_type = int;
  static constexpr value_type value =
      (reverse == -1 ? -1 : Size<TList> - 1 - reverse);
};
} // namespace detail

template<class TList, class T>
struct IndexOfLast_t : detail::IndexOfLastImpl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
constexpr int IndexOfLast = IndexOfLast_t<TList, T>::value;

template<class WList, class WT>
struct IndexOfLast_w : IndexOfLast_t<typename WList::type, typename WT::value> {
};

template<class WList, class WT>
constexpr int IndexOfLast_u = IndexOfLast_w<WList, WT>::value;
//--------------------------------------------------------------------------------
// Filter
//--------------------------------------------------------------------------------

namespace detail {

template<template<class> class P, class... Ts>
struct isPredicate_t : And_w<Values::hasValueOfType_t<P<Ts>, bool>...> {};

template<template<class> class P, class TList>
struct isPredicateOnList_t : Bool_t<false> {};

template<template<class> class P, template<class...> class TList, class... Ts>
struct isPredicateOnList_t<P, TList<Ts...>> : isPredicate_t<P, Ts...> {};

template<template<class> class P, class TList>
constexpr bool isPredicateOnList = isPredicateOnList_t<P, TList>::value;

template<template<class> class P, class TList,
         bool isCorrect = isPredicateOnList<P, TList>>
struct FilterImpl {
  static_assert(isList<TList>,
                "The second argument of Filter MUST be a type list!");
  static_assert(isPredicateOnList<P, TList>,
                "The first argument of Filter MUST be a Predicate on types!");
};

template<template<class> class P, template<class...> class TList, class... Ts>
struct FilterImpl<P, TList<Ts...>, true> {
  using type = Merge<IfElse<P<Ts>::value, TList<Ts>, TList<>>...>;
};

template<template<class> class P, template<class...> class TList>
struct FilterImpl<P, TList<>, true> {
  using type = TList<>;
};
} // namespace detail

template<template<class> class P, class TList>
struct Filter_t : detail::FilterImpl<P, std::remove_cv_t<TList>> {};

template<template<class> class P, class TList>
using Filter = typename Filter_t<P, TList>::type;

template<class WP, class WList>
struct Filter_w : Filter_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
using Filter_u = typename Filter_w<WP, WList>::type;
//--------------------------------------------------------------------------------
// ifAll
//--------------------------------------------------------------------------------

namespace detail {
template<template<class> class P, class TList, bool isCorrect = isList<TList>>
struct ifAllImpl {
  static_assert(isList<TList>,
                "The second argument of ifAll MUST be a type list!");
};

template<template<class> class P, class TList>
struct ifAllImpl<P, TList, true>
    : FoldL<Logic::And2_w, Bool_t<true>, Map<P, TList>> {};

} // namespace detail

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
template<template<class> class P, class TList, bool isCorrect = isList<TList>>
struct ifExistsImpl {
  static_assert(isList<TList>,
                "The second argument of ifExists MUST be a type list!");
};

template<template<class> class P, class TList>
struct ifExistsImpl<P, TList, true>
    : FoldL<Logic::Or2_w, Bool_t<false>, Map<P, TList>> {};
} // namespace detail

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
// Need to define operations on functions and predicates in all three forms
template<template<class> class P>
struct NotT {
  template<class T>
  using type = Not_t<P<T>::value>;
};

template<template<class> class P, class TList, bool isCorrect = isList<TList>>
struct ifNoneImpl {
  static_assert(isList<TList>,
                "The second argument of ifNone MUST be a type list!");
};

template<template<class> class P, class TList>
struct ifNoneImpl<P, TList, true>
    : ifAll_t<detail::NotT<P>::template type, TList> {};
} // namespace detail

template<template<class> class P, class TList>
struct ifNone_t : detail::ifNoneImpl<P, std::remove_cv_t<TList>> {};

template<template<class> class P, class TList>
constexpr bool ifNone = ifNone_t<P, TList>::value;

template<class WP, class WList>
struct ifNone_w : ifNone_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifNone_u = ifNone_w<WP, WList>::value;
//--------------------------------------------------------------------------------
// Join
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct JoinCheck_t {
  using IsList = isList_t<TList>;
  using AreElementsLists = ifAll_t<isList_t, TList>;
  template<class T>
  using isLikeMainList = areSame2Lists_t<T, TList>;
  using AreAllListsSame = ifAll_t<isLikeMainList, TList>;
  using IsCorrect = And_w<IsList, AreElementsLists, AreAllListsSame>;
  using value_type = bool;
  static constexpr value_type value = IsCorrect::value;
};

template<class TList>
constexpr bool JoinCheck = JoinCheck_t<TList>::value;

template<class TList, bool isCorrect = JoinCheck<TList>>
struct JoinImpl {
  static_assert(isList<TList>, "The argument of Join MUST be a type list!");
  static_assert(Imply_u<isList_t<TList>, ifAll_t<isList_t, TList>>,
                "The argument of Join MUST be a list of type lists!");
  static_assert(Imply_u<And_w<isList_t<TList>, ifAll_t<isList_t, TList>>,
                        typename JoinCheck_t<TList>::AreAllListsSame>,
                "The elements of the argument of Join MUST be type lists of "
                "the same type as the argument of Join!");
};

template<class TList>
struct JoinImpl<TList, true> {
  using type = FoldL<Merge2, EmptyLike<TList>, TList>;
};
} // namespace detail

template<class TList>
struct Join_t : detail::JoinImpl<std::remove_cv_t<TList>> {};

template<class TList>
using Join = typename Join_t<TList>::type;

template<class WList>
struct Join_w : Join_t<typename WList::type> {};

template<class WList>
using Join_u = typename Join_w<WList>::type;
//--------------------------------------------------------------------------------
// EraseFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, bool isCorrect = isList<TList>>
struct EraseFirstImpl;
}

template<class TList, class T>
struct EraseFirst_t : detail::EraseFirstImpl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
using EraseFirst = typename EraseFirst_t<TList, T>::type;

template<class WList, class WT>
struct EraseFirst_w : EraseFirst_t<typename WList::type, typename WT::type> {};

template<class WList, class WT>
using EraseFirst_u = typename EraseFirst_w<WList, WT>::type;

namespace detail {

template<class TList, class T, bool isCorrect>
struct EraseFirstImpl {
  static_assert(isList<TList>,
                "First argument of EraseFirst MUST be a type list!");
};

template<class TList, class T>
struct EraseFirstImpl<TList, T, true> {
private:
  template<class List, class R>
  struct EraseFirstFromNonEmpty_t {
    using type = IfElse<areSame2<Front<List>, R>, PopFront<List>,
                        Prepend1<Front<List>, EraseFirst<PopFront<List>, R>>>;
  };

public:
  using type = IfElse_u<isEmpty<TList>, Type_t<TList>,
                        EraseFirstFromNonEmpty_t<TList, T>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// EraseLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, bool isCorrect = isList<TList>>
struct EraseLastImpl {
  static_assert(isList<TList>,
                "First argument of EraseLast MUST be a type list!");
};

template<class TList, class T>
struct EraseLastImpl<TList, T, true> {
  using type = Reverse<EraseFirst<Reverse<TList>, T>>;
};
} // namespace detail

template<class TList, class T>
struct EraseLast_t : detail::EraseLastImpl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
using EraseLast = typename EraseLast_t<TList, T>::type;

template<class WList, class WT>
struct EraseLast_w : EraseLast_t<typename WList::type, typename WT::type> {};

template<class WList, class WT>
using EraseLast_u = typename EraseLast_w<WList, WT>::type;
//--------------------------------------------------------------------------------
// EraseAll
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, bool isCorrect = isList<TList>>
struct EraseAllImpl {
  static_assert(isList<TList>,
                "First argument of EraseAll MUST be a type list!");
};

template<class TList, class T>
struct EraseAllImpl<TList, T, true> {
private:
  template<class U>
  using IsNotT_t = Not_w<areSame_t<U, T>>;

public:
  using type = Filter<IsNotT_t, TList>;
};
} // namespace detail

template<class TList, class T>
struct EraseAll_t : detail::EraseAllImpl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
using EraseAll = typename EraseAll_t<TList, T>::type;

template<class WList, class WT>
struct EraseAll_w : EraseAll_t<typename WList::type, typename WT::type> {};

template<class WList, class WT>
using EraseAll_u = typename EraseAll_w<WList, WT>::type;
//--------------------------------------------------------------------------------
// EraseAllIf
//--------------------------------------------------------------------------------

namespace detail {

template<template<class> class P, class TList, bool isCorrect = isList<TList>>
struct EraseAllIfImpl {
  static_assert(isList<TList>,
                "First argument of EraseAllIf MUST be a type list!");
};

template<template<class> class P, class TList>
struct EraseAllIfImpl<P, TList, true> {
private:
  template<class U>
  using NotP_t = Not_w<P<U>>;

public:
  using type = Filter<NotP_t, TList>;
};
} // namespace detail

template<template<class> class P, class TList>
struct EraseAllIf_t : detail::EraseAllIfImpl<P, std::remove_cv_t<TList>> {};

template<template<class> class P, class TList>
using EraseAllIf = typename EraseAllIf_t<P, TList>::type;

template<class WP, class WList>
struct EraseAllIf_w : EraseAllIf_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
using EraseAllIf_u = typename EraseAllIf_w<WP, WList>::type;
//--------------------------------------------------------------------------------
// Erase1At
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, int ind, bool isCorrect = (isList<TList> && ind >= 0)>
struct Erase1AtImpl {
  static_assert(isList<TList>,
                "The first argument of Erase1At MUST be a type lise!");
  static_assert(ind >= 0,
                "The second argument of Erase1At MUST be non-negative!");
};

template<class TList, int ind>
struct Erase1AtImpl<TList, ind, true> {
  using type =
      IfElse_u<(ind < Size<TList>),
               Merge2_w<Head_t<TList, ind>, PopFront_t<TList, ind + 1>>,
               Type_t<TList>>;
};
} // namespace detail

template<class TList, int ind>
struct Erase1At_t : detail::Erase1AtImpl<std::remove_cv_t<TList>, ind> {};

template<class TList, int ind>
using Erase1At = typename Erase1At_t<TList, ind>::type;

template<class WList, class WInd>
struct Erase1At_w : Erase1At_t<typename WList::type, WInd::value> {};

template<class WList, class WInd>
using Erase1At_u = typename Erase1At_w<WList, WInd>::type;
//--------------------------------------------------------------------------------
// Diff
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class RList>
struct DiffCheckImpl : Bool_t<false> {};

template<template<class...> class TList, class... T1s, class... T2s>
struct DiffCheckImpl<TList<T1s...>, TList<T2s...>> : Bool_t<true> {};

template<class TList, class RList>
constexpr bool DiffCheck = DiffCheckImpl<TList, RList>::value;

template<class TList, class RList, bool isCorrect = DiffCheck<TList, RList>>
struct DiffImpl;
} // namespace detail

template<class TList, class RList>
struct Diff_t
    : detail::DiffImpl<std::remove_cv_t<TList>, std::remove_cv_t<RList>> {};

template<class TList, class RList>
using Diff = typename Diff_t<TList, RList>::type;

template<class WList, class WRList>
struct Diff_w : Diff_t<typename WList::type, typename WRList::type> {};

template<class WList, class WRList>
using Diff_u = typename Diff_w<WList, WRList>::type;

namespace detail {

template<class TList, class RList, bool isCorrect>
struct DiffImpl {
  static_assert(isList<TList>,
                "The first argument of Diff MUST be a type list!");
  static_assert(isList<RList>,
                "The second argument of Diff MUST be a type list!");
  static_assert(Imply_u<And_w<isList_t<TList>, isList_t<RList>>,
                        areSame2Lists_t<TList, RList>>,
                "The arguments of Diff MUST be the same type lists!");
};

template<class TList, class RList>
struct DiffImpl<TList, RList, true> {
private:
  template<class List1, class List2>
  struct DiffNonEmpty {
    using type = Diff<EraseLast<List1, Front<List2>>, PopFront<List2>>;
  };

public:
  using type =
      IfElse_u<isEmpty<RList>, Type_t<TList>, DiffNonEmpty<TList, RList>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Intersect
//--------------------------------------------------------------------------------

// TO DO
// with multiplicity

namespace detail {

template<class TList1, class TList2>
struct Intersect2Check_t {
  using value_type = bool;
  static constexpr value_type value =
      And_u<TL::isList_t<TList1>, TL::isList_t<TList2>,
            TL::areSame2Lists_t<TList1, TList2>>;
};

template<class TList1, class TList2>
constexpr bool Intersect2Check = Intersect2Check_t<TList1, TList2>::value;

template<class TList1, class TList2,
         bool isCorrect = Intersect2Check<TList1, TList2>>
struct Intersect2Impl {
  static_assert(TL::isList<TList1>,
                "The first argument of Intersect2 MUST be a type list!");
  static_assert(TL::isList<TList2>,
                "The second argument of Intersect2 MUST be a type list!");
  static_assert(
      Imply_u<And_w<TL::isList_t<TList1>, TL::isList_t<TList2>>,
              TL::areSame2Lists_t<TList1, TList2>>,
      "The arguments of Intersect2 MUST be type lists of the same kind!");
};

template<class TList1, class TList2>
struct Intersect2Impl<TList1, TList2, true> {
  template<class List1, class List2>
  struct Intersect2NonEmpty_t {
    using T = Front<List2>;
    using Tail = PopFront<List2>;
    using type =
        IfElse<TL::Contains<List1, T>,
               PushFront<T, typename Intersect2Impl<TL::EraseFirst<List1, T>,
                                                    Tail, true>::type>,
               typename Intersect2Impl<List1, Tail, true>::type>;
  };
  using type = IfElse_u<TL::isEmpty<TList2>, Type_t<TList2>,
                        Intersect2NonEmpty_t<TList1, TList2>>;
};
} // namespace detail

template<class TList1, class TList2>
struct Intersect2_t : detail::Intersect2Impl<TList1, TList2> {};

template<class TList1, class TList2>
using Intersect2 = typename Intersect2_t<TList1, TList2>::type;

template<class WList1, class WList2>
struct Intersect2_w
    : Intersect2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using Intersect2_u = typename Intersect2_w<WList1, WList2>::type;

//--------------------------------------------------------------------------------
// NoDuplicates
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isList<TList>>
struct NoDuplicatesImpl;
}

template<class TList>
struct NoDuplicates_t : detail::NoDuplicatesImpl<std::remove_cv_t<TList>> {};

template<class TList>
using NoDuplicates = typename NoDuplicates_t<TList>::type;

template<class WList>
struct NoDuplicates_w : NoDuplicates_t<typename WList::type> {};

template<class WList>
using NoDuplicates_u = typename NoDuplicates_w<WList>::type;

namespace detail {

template<class TList, bool isCorrect>
struct NoDuplicatesImpl {
  static_assert(isList<TList>,
                "The argument of NoDuplicates MUST be a type list!");
};

template<class TList>
struct NoDuplicatesImpl<TList, true> {
private:
  template<class List>
  struct NoDuplicatesInNonEmpty_t {
    using GoodTail = NoDuplicates<PopFront<List>>;
    using TailWithoutHead = EraseFirst<GoodTail, Front<List>>;
    using type = Prepend1<Front<List>, TailWithoutHead>;
  };

public:
  using type =
      IfElse_u<isEmpty<TList>, Type_t<TList>, NoDuplicatesInNonEmpty_t<TList>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// ReplaceFirst
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class T, class U, bool isCorrect = isList<TList>>
struct ReplaceFirstImpl;
}

template<class TList, class T, class U>
struct ReplaceFirst_t
    : detail::ReplaceFirstImpl<std::remove_cv_t<TList>, T, U> {};

template<class TList, class T, class U>
using ReplaceFirst = typename ReplaceFirst_t<TList, T, U>::type;

template<class WList, class WT, class WU>
struct ReplaceFirst_w : ReplaceFirst_t<typename WList::type, typename WT::type,
                                       typename WU::type> {};

template<class WList, class WT, class WU>
using ReplaceFirst_u = typename ReplaceFirst_w<WList, WT, WU>::type;

namespace detail {

template<class TList, class T, class U, bool isCorrect>
struct ReplaceFirstImpl {
  static_assert(isList<TList>,
                "The first argument of ReplaceFirst MUST be a type list!");
};

template<class TList, class T, class U>
struct ReplaceFirstImpl<TList, T, U, true> {
private:
  template<class List, class R, class S>
  struct ReplaceFromNonEmpty_t {
    using type =
        IfElse<areSame2<Front<List>, R>, Prepend1<S, PopFront<List>>,
               Prepend1<Front<List>, ReplaceFirst<PopFront<List>, R, S>>>;
  };

public:
  using type = IfElse_u<isEmpty<TList>, Type_t<TList>,
                        ReplaceFromNonEmpty_t<TList, T, U>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// ReplaceLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, class U, bool isCorrect = isList<TList>>
struct ReplaceLastImpl {
  static_assert(isList<TList>,
                "The first argument of ReplaceLast MUST be a type list!");
};

template<class TList, class T, class U>
struct ReplaceLastImpl<TList, T, U, true> {
  using type = Reverse<ReplaceFirst<Reverse<TList>, T, U>>;
};

} // namespace detail

template<class TList, class T, class U>
struct ReplaceLast_t : detail::ReplaceLastImpl<std::remove_cv_t<TList>, T, U> {
};

template<class TList, class T, class U>
using ReplaceLast = typename ReplaceLast_t<TList, T, U>::type;

template<class WList, class WT, class WU>
struct ReplaceLast_w : ReplaceLast_t<typename WList::type, typename WT::type,
                                     typename WU::type> {};

template<class WList, class WT, class WU>
using ReplaceLast_u = typename ReplaceLast_w<WList, WT, WU>::type;
//--------------------------------------------------------------------------------
// ReplaceAll
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, class U, bool isCorrect = isList<TList>>
struct ReplaceAllImpl {
  static_assert(isList<TList>,
                "The first argument of ReplaceAll MUST be a type list!");
};

template<class TList, class T, class U>
struct ReplaceAllImpl<TList, T, U, true> {
private:
  template<class Y>
  using ReplaceEToN = IfElse<areSame2<Y, T>, U, Y>;

public:
  using type = Map<ReplaceEToN, TList>;
};
} // namespace detail

template<class TList, class T, class U>
struct ReplaceAll_t : detail::ReplaceAllImpl<std::remove_cv_t<TList>, T, U> {};

template<class TList, class T, class U>
using ReplaceAll = typename ReplaceAll_t<TList, T, U>::type;

template<class WList, class WT, class WU>
struct ReplaceAll_w
    : ReplaceAll_t<typename WList::type, typename WT::type, typename WU::type> {
};

template<class WList, class WT, class WU>
using ReplaceAll_u = typename ReplaceAll_w<WList, WT, WU>::type;
//--------------------------------------------------------------------------------
// Find
//--------------------------------------------------------------------------------

// namespace detail {

// template<template<class, class> class P, class TList,
//          bool isCorrect = isNonEmptyList<TList>>
// struct FindImpl {
//   static_assert(isList<TList>,
//                 "The second argument of Find MUST be a type list!");
//   static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
//                 "The second argument of Find MUST be non-empty!");
// };

// template<template<class, class> class P, class TList>
// struct FindImpl<P, TList, true> {
//   using type = FoldL0<P, TList>;
// };
// } // namespace detail

// template<template<class, class> class P, class TList>
// struct Find_t : detail::FindImpl<P, TList> {};

// template<template<class, class> class P, class TList>
// using Find = typename Find_t<P, TList>::type;

// template<class WP, class WList>
// struct Find_w : Find_t<WP::template type, typename WList::type> {};

// template<class WP, class WList>
// using Find_u = typename Find_w<WP, WList>::type;
//--------------------------------------------------------------------------------
// Sort
//--------------------------------------------------------------------------------

namespace detail {

template<template<class, class> class P, class TList,
         bool isCorrect = isList<TList>>
struct SortImpl;
} // namespace detail

template<template<class, class> class P, class TList>
struct Sort_t : detail::SortImpl<P, std::remove_cv_t<TList>> {};

template<template<class, class> class P, class TList>
using Sort = typename Sort_t<P, TList>::type;

template<class WP, class WList>
struct Sort_w : Sort_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
using Sort_u = typename Sort_w<WP, WList>::type;

namespace detail {

template<template<class, class> class P, class TList, bool isCorrect>
struct SortImpl {
  static_assert(isList<TList>,
                "The second argument of Sort MUST be a type list!");
};

template<template<class, class> class P, class TList>
struct SortImpl<P, TList, true> {
private:
  template<template<class, class> class Pr, class List>
  struct SortNonEmpty_t {
    template<class T, class U>
    struct Min : IfElse<Pr<T, U>::value, T, U> {};
    using min = FoldL0<Min, List>;
    using Tail = EraseFirst<List, min>;
    using SortedTail = Sort<Pr, Tail>;
    using type = Prepend1<min, SortedTail>;
  };

public:
  using type =
      IfElse_u<isEmpty<TList>, Type_t<TList>, SortNonEmpty_t<P, TList>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Split
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, bool isCorrect = isList<TList>>
struct SplitImpl {
  static_assert(isList<TList>, "The argument of Split MUST be a type list!");
};

template<template<class...> class TList, class... Ts>
struct SplitImpl<TList<Ts...>, true> {
  using type = TList<TList<Ts>...>;
};
} // namespace detail

template<class TList>
struct Split_t : detail::SplitImpl<std::remove_cv_t<TList>> {};

template<class TList>
using Split = typename Split_t<TList>::type;

template<class WList>
struct Split_w : Split_t<typename WList::type> {};

template<class WList>
using Split_u = typename Split_w<WList>::type;
//--------------------------------------------------------------------------------
// PowerSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isList<TList>>
struct PowerSetImpl;
}

template<class TList>
struct PowerSet_t : detail::PowerSetImpl<std::remove_cv_t<TList>> {};

template<class TList>
using PowerSet = typename PowerSet_t<TList>::type;

template<class WList>
struct PowerSet_w : PowerSet_t<typename WList::type> {};

template<class WList>
using PowerSet_u = typename PowerSet_w<WList>::type;

namespace detail {

template<class TList, bool isCorrect>
struct PowerSetImpl {
  static_assert(isList<TList>, "The argument of PowerSet MUST be a type list!");
};

template<class TList>
struct PowerSetImpl<TList, true> {
private:
  template<class List>
  struct PowerSetNonEmpty_t {
  private:
    using TailPowerSet = PowerSet<PopFront<List>>;

    template<class U>
    using AddHeader = Prepend1<Front<List>, U>;

    using HeadWithOthers = Map<AddHeader, TailPowerSet>;

  public:
    using type = Merge2<HeadWithOthers, TailPowerSet>;
  };

public:
  using type = IfElse_u<isEmpty<TList>,
                        PushFront_w<EmptyLike_t<TList>, EmptyLike_t<TList>>,
                        PowerSetNonEmpty_t<TList>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// PairSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isList<TList>>
struct PairSetImpl;
}

template<class TList>
struct PairSet_t : detail::PairSetImpl<std::remove_cv_t<TList>> {};

template<class TList>
using PairSet = typename PairSet_t<TList>::type;

template<class WList>
struct PairSet_w : PairSet_t<typename WList::type> {};

template<class WList>
using PairSet_u = typename PairSet_w<WList>::type;

namespace detail {

template<class TList, bool isCorrect>
struct PairSetImpl {
  static_assert(isList<TList>, "The argument of PairSet MUST be a type list!");
};

template<class TList>
struct PairSetImpl<TList, true> {
private:
  template<class T>
  struct Bind {
    template<class U>
    using PairWithT = TL::MakeLike<T, U, TList>;
    using type = TL::Map<PairWithT, TList>;
  };
  template<class T>
  using AllPairsWith = typename Bind<T>::type;

public:
  using type = TL::Map<AllPairsWith, TList>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// SymPairSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isList<TList>>
struct SymPairSetImpl;
}

template<class TList>
struct SymPairSet_t : detail::SymPairSetImpl<std::remove_cv_t<TList>> {};

template<class TList>
using SymPairSet = typename SymPairSet_t<TList>::type;

template<class WList>
struct SymPairSet_w : SymPairSet_t<typename WList::type> {};

template<class WList>
using SymPairSet_u = typename SymPairSet_w<WList>::type;

namespace detail {

template<class TList, bool isCorrect>
struct SymPairSetImpl {
  static_assert(isList<TList>,
                "The argument of SymPairSet MUST be a type list!");
};

template<class TList>
struct SymPairSetImpl<TList, true> {
private:
  template<class List>
  struct SymPairSetNonEmpty_t {
  private:
    using SymTailPairs = SymPairSet<PopFront<List>>;

    template<class U>
    using AddHeadFront = Prepend1<Front<List>, U>;

    using HeadWithTail = Map<AddHeadFront, Split<List>>;

  public:
    using type = Merge2<HeadWithTail, SymTailPairs>;
  };

public:
  using type =
      IfElse_u<isEmpty<TList>, EmptyLike_t<TList>, SymPairSetNonEmpty_t<TList>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// RemoveCVRec
//--------------------------------------------------------------------------------

namespace detail {
template<class T>
struct RemoveCVRecImpl;
}

template<class T>
struct RemoveCVRec_t : detail::RemoveCVRecImpl<T> {};

template<class T>
using RemoveCVRec = typename RemoveCVRec_t<T>::type;

template<class WT>
struct RemoveCVRec_w : RemoveCVRec_t<typename WT::type> {};

template<class WT>
using RemoveCVRec_u = typename RemoveCVRec_w<WT>::type;

namespace detail {
template<class T>
struct RemoveCVRecImpl {
  using type = std::remove_cv_t<T>;
};

template<template<class...> class TList, class... Ts>
struct RemoveCVRecImpl<const TList<Ts...>> {
  using type = TList<RemoveCVRec<Ts>...>;
};

template<template<class...> class TList, class... Ts>
struct RemoveCVRecImpl<TList<Ts...>> {
  using type = TList<RemoveCVRec<Ts>...>;
};

template<template<class...> class TList, class... Ts>
struct RemoveCVRecImpl<const volatile TList<Ts...>> {
  using type = TList<RemoveCVRec<Ts>...>;
};

template<template<class...> class TList, class... Ts>
struct RemoveCVRecImpl<volatile TList<Ts...>> {
  using type = TList<RemoveCVRec<Ts>...>;
};

template<template<class U, U...> class TList, class T, T... Es>
struct RemoveCVRecImpl<const TList<T, Es...>> {
  using type = TList<RemoveCVRec<T>, Es...>;
};

template<template<class U, U...> class TList, class T, T E, T... Es>
struct RemoveCVRecImpl<TList<T, E, Es...>> {
  using type = TList<RemoveCVRec<T>, E, Es...>;
};

template<template<class U, U...> class TList, class T, T E, T... Es>
struct RemoveCVRecImpl<const volatile TList<T, E, Es...>> {
  using type = TList<RemoveCVRec<T>, E, Es...>;
};

template<template<class U, U...> class TList, class T, T E, T... Es>
struct RemoveCVRecImpl<volatile TList<T, E, Es...>> {
  using type = TList<RemoveCVRec<T>, E, Es...>;
};
} // namespace detail
} // namespace TL
} // namespace ext