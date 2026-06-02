#pragma once

#include "Logic.h"

namespace ext {
namespace AL {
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
// Equal
//--------------------------------------------------------------------------------

namespace detail {

template<auto x, auto y>
struct EqualImpl {
private:
  using T = Values::TypeOf<x>;
  using U = Values::TypeOf<y>;

public:
  using value_type = bool;
  static constexpr value_type value = areSame2<T, U> && (x == y);
};
} // namespace detail

template<auto x, auto y>
struct Equal_t : detail::EqualImpl<x, y> {};

template<auto x, auto y>
constexpr bool Equal = Equal_t<x, y>::value;

template<class Wx, class Wy>
struct Equal_w : Equal_t<Wx::value, Wy::value> {};

template<class Wx, class Wy>
constexpr bool Equal_u = Equal_w<Wx, Wy>::value;

template<auto x>
constexpr bool equal(auto y) {
  using T = Values::TypeOf<x>;
  using U = std::remove_cv_t<decltype(y)>;
  return areSame2<T, U> && (x == y);
}
//--------------------------------------------------------------------------------
// List
//--------------------------------------------------------------------------------

template<auto...>
struct List {};
//--------------------------------------------------------------------------------
// isList
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct isListImpl : Bool_t<false> {};

template<template<auto...> class TList, auto... Es>
struct isListImpl<TList<Es...>> : Bool_t<true> {};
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

template<template<auto...> class TList, auto... Es>
struct EmptyLikeImpl<TList<Es...>> {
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

template<template<auto...> class TList, auto... T1s, auto... T2s>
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

template<class TList, class... TLists>
struct areSameListsImpl<TList, TLists...> {
private:
  template<class T>
  using isAsFirstOne = areSame2Lists_t<TList, T>;
  using areAllSame = And_w<isAsFirstOne<TLists>...>;

public:
  using value_type = bool;
  static constexpr value_type value = areAllSame::value;
};

template<template<auto...> class TList, auto... Es>
struct areSameListsImpl<TList<Es...>> : Bool_t<true> {};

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
                "The argument of ListTemplate MUST be an element list!");
};

template<template<auto...> class TList, auto... Es>
struct ListTemplateImpl<TList<Es...>> {
  template<auto... Ns>
  using type = TList<Ns...>;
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

template<class TList, template<auto...> class TList1>
struct ConvertImpl {
  static_assert(isList<TList>,
                "The first argument of Convert MUST be an element list!");
};

template<template<auto...> class TList, auto... Es,
         template<auto...> class TList1>
struct ConvertImpl<TList<Es...>, TList1> {
  using type = TList1<Es...>;
};
} // namespace detail

template<class TList, template<auto...> class TList1>
struct Convert_t : detail::ConvertImpl<std::remove_cv_t<TList>, TList1> {};

template<class TList, template<auto...> class TList1>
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
  template<auto... Es>
  using type = List<Es...>;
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
  static_assert(isList<TList>, "The argument of Size MUST be an element list!");
};

template<template<auto...> class TList, auto... Es>
struct SizeImpl<TList<Es...>> : Int_t<sizeof...(Es)> {};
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
                "The first argument of isEmpty MUST be an element list!");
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
  static_assert(isList<TList>,
                "The argument of Front MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The argument of Front MUST be non-empty!");
};

template<template<auto...> class TList, auto E1, auto... Es>
struct FrontImpl<TList<E1, Es...>, true> {
  static constexpr auto value = E1;
  using value_type = Values::TypeOf<value>;
};
} // namespace detail

template<class TList>
struct Front_t : detail::FrontImpl<std::remove_cv_t<TList>> {};

template<class TList>
constexpr auto Front = Front_t<TList>::value;

template<class WList>
struct Front_w : Front_t<typename WList::type> {};

template<class WList>
constexpr auto Front_u = Front_w<WList>::value;
//--------------------------------------------------------------------------------
// PopFront1
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct Pop1CheckImpl : isNonEmptyList_t<TList> {};

template<class TList>
constexpr bool Pop1Check = Pop1CheckImpl<TList>::value;

template<class TList, bool isCorrect = Pop1Check<TList>>
struct PopFront1Impl {
  static_assert(isList<TList>,
                "The argument of PopFront1 MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The argument of PopFront1 MUST be non-empty!");
};

template<template<auto...> class TList, auto E1, auto... Es>
struct PopFront1Impl<TList<E1, Es...>, true> {
  using type = TList<Es...>;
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
                "The first argument of PopFront MUST be an element list!");
  static_assert(size >= 0,
                "The second argument of PopFront MUST be non-negative!");
  static_assert(
      Imply_u<isList_t<TList>, isNotGreater_w<Int_t<size>, Size_t<TList>>>,
      "The second argument of PopFront MUST be not greater "
      "than the size of the element list!");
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

template<class TList, auto... Es>
struct AppendImpl {
  static_assert(isList<TList>,
                "The first argument of Append MUST be an element list!");
};

template<template<auto...> class TList, auto... E1s, auto... E2s>
struct AppendImpl<TList<E1s...>, E2s...> {
  using type = TList<E1s..., E2s...>;
};
} // namespace detail

template<class TList, auto... Es>
struct Append_t : detail::AppendImpl<std::remove_cv_t<TList>, Es...> {};

template<class TList, auto... Es>
using Append = typename Append_t<TList, Es...>::type;

template<class WList, class... Ws>
struct Append_w : Append_t<typename WList::type, Ws::value...> {};

template<class WList, class... Ws>
using Append_u = typename Append_w<WList, Ws...>::type;

template<class TList, auto... Es>
using PushBack_t = Append_t<TList, Es...>;

template<class TList, auto... Es>
using PushBack = Append<TList, Es...>;

template<class WList, class... Ws>
using PushBack_w = Append_w<WList, Ws...>;

template<class WList, class... Ws>
using PushBack_u = Append_u<WList, Ws...>;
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
  static_assert(isList<TList>,
                "The argument of Reverse MUST be an element list!");
};

template<class TList>
struct ReverseImpl<TList, true> {
  using type = IfElse_u<isEmpty<TList>, Type_t<TList>,
                        Append_w<Reverse_w<PopFront_t<TList>>, Front_t<TList>>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Prepend1 = PushFront1
//--------------------------------------------------------------------------------

namespace detail {

template<auto E, class TList, bool isCorrect = isList<TList>>
struct Prepend1Impl {
  static_assert(isList<TList>,
                "The first argument of Prepend MUST be an element list!");
};

template<auto E, class TList>
struct Prepend1Impl<E, TList, true> {
  using type = Reverse<Append<Reverse<TList>, E>>;
};
} // namespace detail

template<auto E, class TList>
struct Prepend1_t : detail::Prepend1Impl<E, std::remove_cv_t<TList>> {};

template<auto E, class TList>
using Prepend1 = typename Prepend1_t<E, TList>::type;

template<class W, class WList>
struct Prepend1_w : Prepend1_t<W::value, typename WList::type> {};

template<class W, class WList>
using Prepend1_u = typename Prepend1_w<W, WList>::type;

template<auto E, class TList>
using PushFront1_t = Prepend1_t<E, TList>;

template<auto E, class TList>
using PushFront1 = Prepend1<E, TList>;

template<class W, class WList>
using PushFront1_w = Prepend1_w<W, WList>;

template<class W, class WList>
using PushFront1_u = Prepend1_u<W, WList>;
//--------------------------------------------------------------------------------
// Prepend = PushFront
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto... Es>
struct PrependImpl {
  static_assert(isList<TList>,
                "The first argument of Prepend MUST be an element list!");
};

template<template<auto...> class TList, auto... E1s, auto... E2s>
struct PrependImpl<TList<E1s...>, E2s...> {
  using type = TList<E2s..., E1s...>;
};
} // namespace detail

template<class TList, auto... Es>
struct Prepend_t : detail::PrependImpl<std::remove_cv_t<TList>, Es...> {};

template<class TList, auto... Es>
using Prepend = typename Prepend_t<TList, Es...>::type;

template<class WList, class... Ws>
struct Prepend_w : Prepend_t<typename WList::type, Ws::value...> {};

template<class WList, class... Ws>
using Prepend_u = typename Prepend_w<WList, Ws...>::type;

template<class TList, auto... Es>
using PushFront_t = Prepend_t<TList, Es...>;

template<class TList, auto... Es>
using PushFront = Prepend<TList, Es...>;

template<class WList, class... Ws>
using PushFront_w = Prepend_w<WList, Ws...>;

template<class WList, class... Ws>
using PushFront_u = Prepend_u<WList, Ws...>;
//--------------------------------------------------------------------------------
// Merge2
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct Merge2Impl {
  static_assert(isList<TList1>,
                "The first argument of Merge MUST be an element list!");
  static_assert(isList<TList2>,
                "The second argument of Merge MUST be an element list!");
  static_assert(Imply_u<And_w<isList_t<TList1>, isList_t<TList2>>,
                        areSame2Lists_t<TList1, TList2>>,
                "The first and the second arguments of Merge MUST be "
                "the same element lists!");
};

template<template<auto...> class TList, auto... E1s, auto... E2s>
struct Merge2Impl<TList<E1s...>, TList<E2s...>> {
  using type = TList<E1s..., E2s...>;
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
struct Merge_t
    : detail::MergeImpl<detail::MergeCheck<std::remove_cv_t<TLists>...>,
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
                "All arguments of Merge MUST be element lists!");
  static_assert(Imply_u<And_w<isList_t<TLists>...>, areSameLists_t<TLists...>>,
                "All arguments of Merge MUST be the same element lists!");
  static_assert(sizeof...(TLists) > 0,
                "You MUST provide at least one list to Merge!");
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
} // namespace detail
//--------------------------------------------------------------------------------
// Back
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isNonEmptyList<TList>>
struct BackImpl {
  static_assert(isList<TList>, "The argument of Back MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The argument of Back MUST be non-empty!");
};

template<class TList>
struct BackImpl<TList, true> {
  static constexpr auto value = Front<Reverse<TList>>;
  using value_type = Values::TypeOf<value>;
};
} // namespace detail

template<class TList>
struct Back_t : detail::BackImpl<std::remove_cv_t<TList>> {};

template<class TList>
constexpr auto Back = Back_t<TList>::value;

template<class WList>
struct Back_w : Back_t<typename WList::type> {};

template<class WList>
constexpr auto Back_u = Back_w<WList>::value;
//--------------------------------------------------------------------------------
// PopBack1
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = Pop1Check<TList>>
struct PopBack1Impl {
  static_assert(isList<TList>,
                "The argument of PopBack1 MUST be an element list!");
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
                "The first argument of PopBack MUST be an element list!");
  static_assert(size >= 0,
                "The second argument of PopBack MUST be non-negative!");
  static_assert(
      Imply_u<isList_t<TList>, isNotGreater_w<Int_t<size>, Size_t<TList>>>,
      "The second argument of PopBack MUST be non-greater than the "
      "size of the element list!");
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
template<bool isCorrect, class TList, auto... Es>
struct MakeLikeImpl {
  static_assert(isList<TList>,
                "The first argument of MakeList MUST be an element list!");
};

template<class TList, auto... Es>
struct MakeLikeImpl<true, TList, Es...> {
  using type = ConvertLike<List<Es...>, TList>;
};
} // namespace detail

template<class TList, auto... Es>
struct MakeLike_t
    : detail::MakeLikeImpl<isList<TList>, std::remove_cv_t<TList>, Es...> {};

template<class TList, auto... Es>
using MakeLike = typename MakeLike_t<TList, Es...>::type;

template<class WList, class... WEs>
struct MakeLike_w : MakeLike_t<typename WList::type, WEs::value...> {};

template<class WList, class... WEs>
using MakeLike_u = typename MakeLike_w<WList, WEs...>::type;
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
                "The first argument of Head MUST be an element list!");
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
                "The first argument of Tail MUST be an element list!");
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
// At
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, int index>
struct AtCheckImpl : And_w<isList_t<TList>, Bool_t<index >= 0>,
                           isLess_w<Int_t<index>, Size_t<TList>>> {};

template<class TList, int index>
constexpr bool AtCheck = AtCheckImpl<TList, index>::value;

template<class TList, int index, bool isCorrect = AtCheck<TList, index>>
struct AtImpl {
  static_assert(isList<TList>,
                "The first argument of At MUST be an element list!");
  static_assert(index >= 0, "The second argument of At MUST be non-negative!");
  static_assert(Imply_u<isList_t<TList>, isLess_w<Int_t<index>, Size_t<TList>>>,
                "The second argument of At MUST be strictly smaller than the "
                "size of the element list!");
};

template<class TList, int index>
struct AtImpl<TList, index, true> {
  static constexpr auto value = Front<PopFront<TList, index>>;
  using value_type = Values::TypeOf<value>;
};
} // namespace detail

template<class TList, int index>
struct At_t : detail::AtImpl<std::remove_cv_t<TList>, index> {};

template<class TList, int index>
constexpr auto At = At_t<TList, index>::value;

template<class WList, class WIndex>
struct At_w : At_t<typename WList::type, WIndex::value> {};

template<class WList, class WIndex>
constexpr auto At_u = At_w<WList, WIndex>::value;
//--------------------------------------------------------------------------------
// TypeAt
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, int index, bool isCorrect = AtCheck<TList, index>>
struct TypeAtImpl {
  static_assert(isList<TList>,
                "The first argument of TypeAt MUST be an element list!");
  static_assert(index >= 0, "The second argument of At MUST be non-negative!");
  static_assert(
      Imply_u<isList_t<TList>, isLess_w<Int_t<index>, Size_t<TList>>>,
      "The second argument of TypeAt MUST be strictly smaller than the "
      "size of the element list!");
};

template<class TList, int index>
struct TypeAtImpl<TList, index, true> {
  using type = Values::TypeOf<At<TList, index>>;
};
} // namespace detail

template<class TList, int index>
using TypeAt_t = detail::TypeAtImpl<std::remove_cv_t<TList>, index>;

template<class TList, int index>
using TypeAt = typename TypeAt_t<TList, index>::type;

template<class WList, class WIndex>
struct TypeAt_w : TypeAt_t<typename WList::type, WIndex::value> {};

template<class WList, class WIndex>
using TypeAt_u = typename TypeAt_w<WList, WIndex>::type;
//--------------------------------------------------------------------------------
// Map
//--------------------------------------------------------------------------------

namespace detail {

template<auto F, class TList>
struct MapFImpl {
  static_assert(isList<TList>,
                "The second argument of Map MUST be an element list!");
};

template<auto F, template<auto...> class TList, auto... Es>
struct MapFImpl<F, TList<Es...>> {
  using type = TList<F(Es)...>;
};

template<template<auto> class F, class TList>
struct MapTImpl {
  static_assert(isList<TList>,
                "The second argument of Map MUST be an element list!");
};

template<template<auto> class F, template<auto...> class TList, auto... Es>
struct MapTImpl<F, TList<Es...>> {
  using type = TList<F<Es>::value...>;
};

template<class F, class TList>
struct MapCImpl {
  static_assert(isList<TList>,
                "The second argument of Map MUST be an element list!");
};

template<class F, template<auto...> class TList, auto... Es>
struct MapCImpl<F, TList<Es...>> {
  using type = TList<F()(Es)...>;
};
} // namespace detail

template<auto TF, class TList>
struct MapF_t : detail::MapFImpl<TF, std::remove_cv_t<TList>> {};

template<auto TF, class TList>
using MapF = typename MapF_t<TF, TList>::type;

template<class WF, class WList>
struct MapF_w : MapF_t<WF::value, typename WList::type> {};

template<class WF, class WList>
using MapF_u = typename MapF_w<WF, WList>::type;

template<template<auto> class TF, class TList>
struct MapT_t : detail::MapTImpl<TF, std::remove_cv_t<TList>> {};

template<template<auto> class TF, class TList>
using MapT = typename MapT_t<TF, TList>::type;

template<class WF, class WList>
struct MapT_w : MapT_t<WF::template type, typename WList::type> {};

template<class WF, class WList>
using MapT_u = typename MapT_w<WF, WList>::type;

template<class TF, class TList>
struct MapC_t : detail::MapCImpl<TF, std::remove_cv_t<TList>> {};

template<class TF, class TList>
using MapC = typename MapC_t<TF, TList>::type;

template<class WF, class WList>
struct MapC_w : MapC_t<typename WF::type, typename WList::type> {};

template<class WF, class WList>
using MapC_u = typename MapC_w<WF, WList>::type;
//--------------------------------------------------------------------------------
// FoldL/FoldL0
//--------------------------------------------------------------------------------

namespace detail {

template<auto Op, auto E0, class TList>
struct FoldLFImpl;

template<template<auto, auto> class Op, auto E0, class TList>
struct FoldLTImpl;

template<class Op, auto E0, class TList>
struct FoldLCImpl;

template<auto Op, class TList, bool isCorrect = isNonEmptyList<TList>>
struct FoldL0FImpl;

template<template<auto, auto> class Op, class TList,
         bool isCorrect = isNonEmptyList<TList>>
struct FoldL0TImpl;

template<class Op, class TList, bool isCorrect = isNonEmptyList<TList>>
struct FoldL0CImpl;
} // namespace detail

template<auto Op, auto E0, class TList>
struct FoldLF_t : detail::FoldLFImpl<Op, E0, std::remove_cv_t<TList>> {};

template<auto Op, auto E0, class TList>
constexpr auto FoldLF = FoldLF_t<Op, E0, TList>::value;

template<class WOp, class WE0, class WList>
struct FoldLF_w : FoldLF_t<WOp::value, WE0::value, typename WList::type> {};

template<class WOp, class WE0, class WList>
constexpr auto FoldLF_u = FoldLF_w<WOp, WE0, WList>::value;

template<template<auto, auto> class Op, auto E0, class TList>
struct FoldLT_t : detail::FoldLTImpl<Op, E0, std::remove_cv_t<TList>> {};

template<template<auto, auto> class Op, auto E0, class TList>
constexpr auto FoldLT = FoldLT_t<Op, E0, TList>::value;

template<class WOp, class WE0, class WList>
struct FoldLT_w
    : FoldLT_t<WOp::template type, WE0::value, typename WList::type> {};

template<class WOp, class WE0, class WList>
constexpr auto FoldLT_u = FoldLT_w<WOp, WE0, WList>::value;

template<class Op, auto E0, class TList>
struct FoldLC_t : detail::FoldLCImpl<Op, E0, std::remove_cv_t<TList>> {};

template<class Op, auto E0, class TList>
constexpr auto FoldLC = FoldLC_t<Op, E0, TList>::value;

template<class WOp, class WE0, class WList>
struct FoldLC_w
    : FoldLC_t<typename WOp::type, WE0::value, typename WList::type> {};

template<class WOp, class WE0, class WList>
constexpr auto FoldLC_u = FoldLC_w<WOp, WE0, WList>::value;

template<auto Op, class TList>
struct FoldL0F_t : detail::FoldL0FImpl<Op, std::remove_cv_t<TList>> {};

template<auto Op, class TList>
constexpr auto FoldL0F = FoldL0F_t<Op, TList>::value;

template<class WOp, class WList>
struct FoldL0F_w : FoldL0F_t<WOp::value, typename WList::type> {};

template<class WOp, class WList>
constexpr auto FoldL0F_u = FoldL0F_w<WOp, WList>::value;

template<template<auto, auto> class Op, class TList>
struct FoldL0T_t : detail::FoldL0TImpl<Op, std::remove_cv_t<TList>> {};

template<template<auto, auto> class Op, class TList>
constexpr auto FoldL0T = FoldL0T_t<Op, TList>::value;

template<class WOp, class WList>
struct FoldL0T_w : FoldL0T_t<WOp::template type, typename WList::type> {};

template<class WOp, class WList>
constexpr auto FoldL0T_u = FoldL0T_w<WOp, WList>::value;

template<class Op, class TList>
struct FoldL0C_t : detail::FoldL0CImpl<Op, std::remove_cv_t<TList>> {};

template<class Op, class TList>
constexpr auto FoldL0C = FoldL0C_t<Op, TList>::value;

template<class WOp, class WList>
struct FoldL0C_w : FoldL0C_t<typename WOp::type, typename WList::type> {};

template<class WOp, class WList>
constexpr auto FoldL0C_u = FoldL0C_w<WOp, WList>::value;

namespace detail {

template<auto Op, auto E0, class TList>
struct FoldLFImpl {
  static_assert(isList<TList>,
                "The third argument of FoldL MUST be an element list!");
};

template<auto Op, auto E0, template<auto...> class TList, auto E1, auto... Es>
struct FoldLFImpl<Op, E0, TList<E1, Es...>> {
  static constexpr auto value = FoldLF<Op, Op(E0, E1), TList<Es...>>;
  using value_type = Values::TypeOf<value>;
};

template<auto Op, class T, T E0, template<auto...> class TList>
struct FoldLFImpl<Op, E0, TList<>> {
  static constexpr T value = E0;
  using value_type = T;
};

template<template<auto, auto> class Op, auto E0, class TList>
struct FoldLTImpl {
  static_assert(isList<TList>,
                "The third argument of FoldL MUST be an element list!");
};

template<template<auto, auto> class Op, auto E0, template<auto...> class TList,
         auto E1, auto... Es>
struct FoldLTImpl<Op, E0, TList<E1, Es...>> {
  static constexpr auto value = FoldLT<Op, Op<E0, E1>::value, TList<Es...>>;
  using value_type = Values::TypeOf<value>;
};

template<class T, template<auto, auto> class Op, T E0,
         template<auto...> class TList>
struct FoldLTImpl<Op, E0, TList<>> {
  static constexpr T value = E0;
  using value_type = T;
};

template<class Op, auto E0, class TList>
struct FoldLCImpl {
  static_assert(isList<TList>,
                "The third argument of FoldL MUST be an element list!");
};

template<class Op, auto E0, template<auto...> class TList, auto E1, auto... Es>
struct FoldLCImpl<Op, E0, TList<E1, Es...>> {
  static constexpr auto value = FoldLC<Op, Op()(E0, E1), TList<Es...>>;
  using value_type = Values::TypeOf<value>;
};

template<class T, class Op, T E0, template<auto...> class TList>
struct FoldLCImpl<Op, E0, TList<>> {
  static constexpr T value = E0;
  using value_type = T;
};

template<auto Op, class TList, bool isCorrect>
struct FoldL0FImpl {
  static_assert(isList<TList>,
                "The second argument of FoldL0 MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of FoldL0 MUST be non-empty!");
};

template<auto Op, class TList>
struct FoldL0FImpl<Op, TList, true> {
  static constexpr auto value = FoldLF<Op, Front<TList>, PopFront<TList>>;
  using value_type = Values::TypeOf<value>;
};

template<template<auto, auto> class Op, class TList, bool isCorrect>
struct FoldL0TImpl {
  static_assert(isList<TList>,
                "The second argument of FoldL0 MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of FoldL0 MUST be non-empty!");
};

template<template<auto, auto> class Op, class TList>
struct FoldL0TImpl<Op, TList, true> {
  static constexpr auto value = FoldLT<Op, Front<TList>, PopFront<TList>>;
  using value_type = Values::TypeOf<value>;
};

template<class Op, class TList, bool isCorrect>
struct FoldL0CImpl {
  static_assert(isList<TList>,
                "The second argument of FoldL0 MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of FoldL0 MUST be non-empty!");
};

template<class Op, class TList>
struct FoldL0CImpl<Op, TList, true> {
  static constexpr auto value = FoldLC<Op, Front<TList>, PopFront<TList>>;
  using value_type = Values::TypeOf<value>;
};
} // namespace detail

template<auto Op, class TList>
struct ReduceF_t : FoldL0F_t<Op, TList> {};

template<auto Op, class TList>
constexpr auto ReduceF = ReduceF_t<Op, TList>::value;

template<class WOp, class WList>
struct ReduceF_w : FoldL0F_w<WOp, WList> {};

template<class WOp, class WList>
constexpr auto ReduceF_u = ReduceF_w<WOp, WList>::value;

template<template<auto, auto> class Op, class TList>
struct ReduceT_t : FoldL0T_t<Op, TList> {};

template<template<auto, auto> class Op, class TList>
constexpr auto ReduceT = ReduceT_t<Op, TList>::value;

template<class WOp, class WList>
struct ReduceT_w : FoldL0T_w<WOp, WList> {};

template<class WOp, class WList>
constexpr auto ReduceT_u = ReduceT_w<WOp, WList>::value;

template<class Op, class TList>
struct ReduceC_t : FoldL0C_t<Op, TList> {};

template<class Op, class TList>
constexpr auto ReduceC = ReduceC_t<Op, TList>::value;

template<class WOp, class WList>
struct ReduceC_w : FoldL0C_w<WOp, WList> {};

template<class WOp, class WList>
constexpr auto ReduceC_u = ReduceC_w<WOp, WList>::value;
//--------------------------------------------------------------------------------
// FoldR/FoldR0
//--------------------------------------------------------------------------------

namespace detail {

template<auto Op, class TList, auto En>
struct FoldRFImpl;

template<template<auto, auto> class Op, class TList, auto En>
struct FoldRTImpl;

template<class Op, class TList, auto En>
struct FoldRCImpl;

template<auto Op, class TList, bool isCorrect = isNonEmptyList<TList>>
struct FoldR0FImpl;

template<template<auto, auto> class Op, class TList,
         bool isCorrect = isNonEmptyList<TList>>
struct FoldR0TImpl;

template<class Op, class TList, bool isCorrect = isNonEmptyList<TList>>
struct FoldR0CImpl;
} // namespace detail

template<auto Op, class TList, auto En>
struct FoldRF_t : detail::FoldRFImpl<Op, std::remove_cv_t<TList>, En> {};

template<auto Op, class TList, auto En>
constexpr auto FoldRF = FoldRF_t<Op, TList, En>::value;

template<class WOp, class WList, class WEn>
struct FoldRF_w : FoldRF_t<WOp::value, typename WList::type, WEn::value> {};

template<class WOp, class WList, class WEn>
constexpr auto FoldRF_u = FoldRF_w<WOp, WList, WEn>::value;

template<template<auto, auto> class Op, class TList, auto En>
struct FoldRT_t : detail::FoldRTImpl<Op, std::remove_cv_t<TList>, En> {};

template<template<auto, auto> class Op, class TList, auto En>
constexpr auto FoldRT = FoldRT_t<Op, TList, En>::value;

template<class WOp, class WList, class WEn>
struct FoldRT_w
    : FoldRT_t<WOp::template type, typename WList::type, WEn::value> {};

template<class WOp, class WList, class WEn>
constexpr auto FoldRT_u = FoldRT_w<WOp, WList, WEn>::value;

template<class Op, class TList, auto En>
struct FoldRC_t : detail::FoldRCImpl<Op, std::remove_cv_t<TList>, En> {};

template<class Op, class TList, auto En>
constexpr auto FoldRC = FoldRC_t<Op, TList, En>::value;

template<class WOp, class WList, class WEn>
struct FoldRC_w
    : FoldRC_t<typename WOp::type, typename WList::type, WEn::value> {};

template<class WOp, class WList, class WEn>
constexpr auto FoldRC_u = FoldRC_w<WOp, WList, WEn>::value;

template<auto Op, class TList>
struct FoldR0F_t : detail::FoldR0FImpl<Op, std::remove_cv_t<TList>> {};

template<auto Op, class TList>
constexpr auto FoldR0F = FoldR0F_t<Op, TList>::value;

template<class WOp, class WList>
struct FoldR0F_w : FoldR0F_t<WOp::value, typename WList::type> {};

template<class WOp, class WList>
constexpr auto FoldR0F_u = FoldR0F_w<WOp, WList>::value;

template<template<auto, auto> class Op, class TList>
struct FoldR0T_t : detail::FoldR0TImpl<Op, std::remove_cv_t<TList>> {};

template<template<auto, auto> class Op, class TList>
constexpr auto FoldR0T = FoldR0T_t<Op, TList>::value;

template<class WOp, class WList>
struct FoldR0T_w : FoldR0T_t<WOp::template type, typename WList::type> {};

template<class WOp, class WList>
constexpr auto FoldR0T_u = FoldR0T_w<WOp, WList>::value;

template<class Op, class TList>
struct FoldR0C_t : detail::FoldR0CImpl<Op, std::remove_cv_t<TList>> {};

template<class Op, class TList>
constexpr auto FoldR0C = FoldR0C_t<Op, TList>::value;

template<class WOp, class WList>
struct FoldR0C_w : FoldR0C_t<typename WOp::type, typename WList::type> {};

template<class WOp, class WList>
constexpr auto FoldR0C_u = FoldR0C_w<WOp, WList>::value;

namespace detail {

template<auto Op, class TList, auto En>
struct FoldRFImpl {
  static_assert(isList<TList>,
                "The second argument of FoldR MUST be an element list!");
};

template<auto Op, auto En, template<auto...> class TList, auto E1, auto... Es>
struct FoldRFImpl<Op, TList<E1, Es...>, En> {
private:
  using List = TList<E1, Es...>;

public:
  static constexpr auto value = FoldRF<Op, PopBack<List>, Op(Back<List>, En)>;
  using value_type = Values::TypeOf<value>;
};

template<auto Op, class T, T En, template<auto...> class TList>
struct FoldRFImpl<Op, TList<>, En> {
  static constexpr T value = En;
  using value_type = T;
};

template<template<auto, auto> class Op, class TList, auto En>
struct FoldRTImpl {
  static_assert(isList<TList>,
                "The third argument of FoldR MUST be an element list!");
};

template<template<auto, auto> class Op, auto En, template<auto...> class TList,
         auto E1, auto... Es>
struct FoldRTImpl<Op, TList<E1, Es...>, En> {
private:
  using List = TList<E1, Es...>;

public:
  static constexpr auto value =
      FoldRT<Op, PopBack<List>, Op<Back<List>, En>::value>;
  using value_type = Values::TypeOf<value>;
};

template<class T, template<auto, auto> class Op, T En,
         template<auto...> class TList>
struct FoldRTImpl<Op, TList<>, En> {
  static constexpr T value = En;
  using value_type = T;
};

template<class Op, class TList, auto En>
struct FoldRCImpl {
  static_assert(isList<TList>,
                "The third argument of FoldR MUST be an element list!");
};

template<class Op, auto En, template<auto...> class TList, auto E1, auto... Es>
struct FoldRCImpl<Op, TList<E1, Es...>, En> {
private:
  using List = TList<E1, Es...>;

public:
  static constexpr auto value = FoldRC<Op, PopBack<List>, Op()(Back<List>, En)>;
  using value_type = Values::TypeOf<value>;
};

template<class T, class Op, T En, template<auto...> class TList>
struct FoldRCImpl<Op, TList<>, En> {
  static constexpr T value = En;
  using value_type = T;
};

template<auto Op, class TList, bool isCorrect>
struct FoldR0FImpl {
  static_assert(isList<TList>,
                "The second argument of FoldR0 MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of FoldR0 MUST be non-empty!");
};

template<auto Op, class TList>
struct FoldR0FImpl<Op, TList, true> {
  static constexpr auto value = FoldRF<Op, PopBack<TList>, Back<TList>>;
  using value_type = Values::TypeOf<value>;
};

template<template<auto, auto> class Op, class TList, bool isCorrect>
struct FoldR0TImpl {
  static_assert(isList<TList>,
                "The second argument of FoldR0 MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of FoldR0 MUST be non-empty!");
};

template<template<auto, auto> class Op, class TList>
struct FoldR0TImpl<Op, TList, true> {
  static constexpr auto value = FoldRT<Op, PopBack<TList>, Back<TList>>;
  using value_type = Values::TypeOf<value>;
};

template<class Op, class TList, bool isCorrect>
struct FoldR0CImpl {
  static_assert(isList<TList>,
                "The second argument of FoldR0 MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of FoldR0 MUST be non-empty!");
};

template<class Op, class TList>
struct FoldR0CImpl<Op, TList, true> {
  static constexpr auto value = FoldRC<Op, PopBack<TList>, Back<TList>>;
  using value_type = Values::TypeOf<value>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Count
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = isList<TList>>
struct CountImpl {
  static_assert(isList<TList>,
                "The first argument of Count MUST be an element list!");
};

template<class TList, auto E>
struct CountImpl<TList, E, true> {
  template<auto x>
  using CharT = Int_t<int(Equal<x, E>)>;

  using CountList = MapT<CharT, TList>;

  static constexpr int add(int x, int y) {
    return x + y;
  }

public:
  using value_type = int;
  static constexpr value_type value = FoldLF<add, 0, CountList>;
};
} // namespace detail

template<class TList, auto E>
struct Count_t : detail::CountImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
constexpr int Count = Count_t<TList, E>::value;

template<class WList, class WE>
struct Count_w : Count_t<typename WList::type, WE::value> {};

template<class WList, class WE>
constexpr int Count_u = Count_w<WList, WE>::value;
//--------------------------------------------------------------------------------
// Contains
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = isList<TList>>
struct ContainsImpl {
  static_assert(isList<TList>,
                "The first argument of Contains MUST be an element list!");
};

template<class TList, auto E>
struct ContainsImpl<TList, E, true> : Bool_t<(Count<TList, E> > 0)> {};
} // namespace detail

template<class TList, auto E>
struct Contains_t : detail::ContainsImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
constexpr bool Contains = Contains_t<TList, E>::value;

template<class WList, class WE>
struct Contains_w : Contains_t<typename WList::type, WE::value> {};

template<class WList, class WE>
constexpr bool Contains_u = Contains_w<WList, WE>::value;
//--------------------------------------------------------------------------------
// IndexOfFirstIf
//--------------------------------------------------------------------------------

namespace detail {

template<auto f, class TList, bool isCorrect = isList<TList>>
struct IndexOfFirstIfFImpl;

template<template<auto> class F, class TList, bool isCorrect = isList<TList>>
struct IndexOfFirstIfTImpl;

template<class F, class TList, bool isCorrect = isList<TList>>
struct IndexOfFirstIfCImpl;
} // namespace detail

template<auto f, class TList>
struct IndexOfFirstIfF_t
    : detail::IndexOfFirstIfFImpl<f, std::remove_cv_t<TList>> {};

template<auto f, class TList>
constexpr int IndexOfFirstIfF = IndexOfFirstIfF_t<f, TList>::value;

template<class WF, class WList>
struct IndexOfFirstIfF_w : IndexOfFirstIfF_t<WF::value, typename WList::type> {
};

template<class WF, class WList>
constexpr int IndexOfFirstIfF_u = IndexOfFirstIfF_w<WF, WList>::value;

template<template<auto> class F, class TList>
struct IndexOfFirstIfT_t
    : detail::IndexOfFirstIfTImpl<F, std::remove_cv_t<TList>> {};

template<template<auto> class F, class TList>
constexpr int IndexOfFirstIfT = IndexOfFirstIfT_t<F, TList>::value;

template<class WF, class WList>
struct IndexOfFirstIfT_w
    : IndexOfFirstIfT_t<WF::template type, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfFirstIfT_u = IndexOfFirstIfT_w<WF, WList>::value;

template<class F, class TList>
struct IndexOfFirstIfC_t
    : detail::IndexOfFirstIfCImpl<F, std::remove_cv_t<TList>> {};

template<class F, class TList>
constexpr int IndexOfFirstIfC = IndexOfFirstIfC_t<F, TList>::value;

template<class WF, class WList>
struct IndexOfFirstIfC_w
    : IndexOfFirstIfC_t<typename WF::type, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfFirstIfC_u = IndexOfFirstIfC_w<WF, WList>::value;

namespace detail {

template<auto f, class TList, bool isCorrect>
struct IndexOfFirstIfFImpl {
  static_assert(isList<TList>,
                "The second argument of IndexOfFirst MUST be an element list!");
};

template<auto f, class TList>
struct IndexOfFirstIfFImpl<f, TList, true> {
private:
  template<auto g, class List>
  struct IndexOfFirstIfFNonEmpty_t {
    static constexpr int temp = IndexOfFirstIfF<g, PopFront<List>>;
    using value_type = int;
    static constexpr value_type value =
        (g(Front<List>) ? 0 : (temp == -1 ? -1 : 1 + temp));
  };

public:
  using value_type = int;
  static constexpr value_type value =
      IfElse_v<isEmpty<TList>, Int_t<-1>, IndexOfFirstIfFNonEmpty_t<f, TList>>;
};

template<template<auto> class F, class TList, bool isCorrect>
struct IndexOfFirstIfTImpl {
  static_assert(isList<TList>,
                "The second argument of IndexOfFirst MUST be an element list!");
};

template<template<auto> class F, class TList>
struct IndexOfFirstIfTImpl<F, TList, true> {
private:
  template<template<auto> class G, class List>
  struct IndexOfFirstIfTNonEmpty_t {
    static constexpr int temp = IndexOfFirstIfT<G, PopFront<List>>;
    using value_type = int;
    static constexpr value_type value =
        (G<Front<List>>::value ? 0 : (temp == -1 ? -1 : 1 + temp));
  };

public:
  using value_type = int;
  static constexpr value_type value =
      IfElse_v<isEmpty<TList>, Int_t<-1>, IndexOfFirstIfTNonEmpty_t<F, TList>>;
};

template<class F, class TList, bool isCorrect>
struct IndexOfFirstIfCImpl {
  static_assert(isList<TList>,
                "The second argument of IndexOfFirst MUST be an element list!");
};

template<class F, class TList>
struct IndexOfFirstIfCImpl<F, TList, true> {
private:
  template<class G, class List>
  struct IndexOfFirstIfCNonEmpty_t {
    static constexpr int temp = IndexOfFirstIfC<G, PopFront<List>>;
    using value_type = int;
    static constexpr value_type value =
        (G()(Front<List>) ? 0 : (temp == -1 ? -1 : 1 + temp));
  };

public:
  using value_type = int;
  static constexpr value_type value =
      IfElse_v<isEmpty<TList>, Int_t<-1>, IndexOfFirstIfCNonEmpty_t<F, TList>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// IndexOfLastIf
//--------------------------------------------------------------------------------

namespace detail {

template<auto f, class TList, bool isCorrect = isList<TList>>
struct IndexOfLastIfFImpl {
  static_assert(isList<TList>,
                "The second argument of IndexOfLast MUST be an element list!");
};

template<auto f, class TList>
struct IndexOfLastIfFImpl<f, TList, true> {
  static constexpr int reverse = IndexOfFirstIfF<f, Reverse<TList>>;

public:
  using value_type = int;
  static constexpr value_type value =
      (reverse == -1 ? -1 : Size<TList> - 1 - reverse);
};

template<template<auto> class F, class TList, bool isCorrect = isList<TList>>
struct IndexOfLastIfTImpl {
  static_assert(isList<TList>,
                "The second argument of IndexOfLast MUST be an element list!");
};

template<template<auto> class F, class TList>
struct IndexOfLastIfTImpl<F, TList, true> {
  static constexpr int reverse = IndexOfFirstIfT<F, Reverse<TList>>;

public:
  using value_type = int;
  static constexpr value_type value =
      (reverse == -1 ? -1 : Size<TList> - 1 - reverse);
};

template<class F, class TList, bool isCorrect = isList<TList>>
struct IndexOfLastIfCImpl {
  static_assert(isList<TList>,
                "The second argument of IndexOfLast MUST be an element list!");
};

template<class F, class TList>
struct IndexOfLastIfCImpl<F, TList, true> {
  static constexpr int reverse = IndexOfFirstIfC<F, Reverse<TList>>;

public:
  using value_type = int;
  static constexpr value_type value =
      (reverse == -1 ? -1 : Size<TList> - 1 - reverse);
};
} // namespace detail

template<auto f, class TList>
struct IndexOfLastIfF_t
    : detail::IndexOfLastIfFImpl<f, std::remove_cv_t<TList>> {};

template<auto f, class TList>
constexpr int IndexOfLastIfF = IndexOfLastIfF_t<f, TList>::value;

template<class WF, class WList>
struct IndexOfLastIfF_w : IndexOfLastIfF_t<WF::value, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfLastIfF_u = IndexOfLastIfF_w<WF, WList>::value;

template<template<auto> class F, class TList>
struct IndexOfLastIfT_t
    : detail::IndexOfLastIfTImpl<F, std::remove_cv_t<TList>> {};

template<template<auto> class F, class TList>
constexpr int IndexOfLastIfT = IndexOfLastIfT_t<F, TList>::value;

template<class WF, class WList>
struct IndexOfLastIfT_w
    : IndexOfLastIfT_t<WF::template type, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfLastIfT_u = IndexOfLastIfT_w<WF, WList>::value;

template<class F, class TList>
struct IndexOfLastIfC_t
    : detail::IndexOfLastIfCImpl<F, std::remove_cv_t<TList>> {};

template<class F, class TList>
constexpr int IndexOfLastIfC = IndexOfLastIfC_t<F, TList>::value;

template<class WF, class WList>
struct IndexOfLastIfC_w
    : IndexOfLastIfC_t<typename WF::type, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfLastIfC_u = IndexOfLastIfC_w<WF, WList>::value;
//--------------------------------------------------------------------------------
// IndexOfFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = isList<TList>>
struct IndexOfFirstImpl;
}

template<class TList, auto E>
struct IndexOfFirst_t : detail::IndexOfFirstImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
constexpr int IndexOfFirst = IndexOfFirst_t<TList, E>::value;

template<class WList, class WE>
struct IndexOfFirst_w : IndexOfFirst_t<typename WList::type, WE::value> {};

template<class WList, class WE>
constexpr int IndexOfFirst_u = IndexOfFirst_w<WList, WE>::value;

namespace detail {

template<class TList, auto E, bool isCorrect>
struct IndexOfFirstImpl {
  static_assert(isList<TList>,
                "First argument of IndexOfFirst MUST be an element list!");
};

template<class TList, auto E>
struct IndexOfFirstImpl<TList, E, true> {
private:
  template<class List, auto R>
  struct IndexOfFirstNonEmpty_t {
    static constexpr int temp = IndexOfFirst<PopFront<List>, R>;
    using value_type = int;
    static constexpr value_type value =
        (Equal<Front<List>, R> ? 0 : (temp == -1 ? -1 : 1 + temp));
  };

public:
  using value_type = int;
  static constexpr value_type value =
      IfElse_v<isEmpty<TList>, Int_t<-1>, IndexOfFirstNonEmpty_t<TList, E>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// IndexOfLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = isList<TList>>
struct IndexOfLastImpl {
  static_assert(isList<TList>,
                "First argument of IndexOfLast MUST be an element list!");
};

template<class TList, auto E>
struct IndexOfLastImpl<TList, E, true> {
  static constexpr int reverse = IndexOfFirst<Reverse<TList>, E>;

public:
  using value_type = int;
  static constexpr value_type value =
      (reverse == -1 ? -1 : Size<TList> - 1 - reverse);
};
} // namespace detail

template<class TList, auto E>
struct IndexOfLast_t : detail::IndexOfLastImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
constexpr int IndexOfLast = IndexOfLast_t<TList, E>::value;

template<class WList, class WE>
struct IndexOfLast_w : IndexOfLast_t<typename WList::type, WE::value> {};

template<class WList, class WE>
constexpr int IndexOfLast_u = IndexOfLast_w<WList, WE>::value;
//--------------------------------------------------------------------------------
// Filter
//--------------------------------------------------------------------------------

namespace detail {

template<auto P, class TList>
struct FilterFImpl {
  static_assert(isList<TList>,
                "The second argument of Filter MUST be an element list!");
};

template<auto P, template<auto...> class TList, auto... Es>
struct FilterFImpl<P, TList<Es...>> {
  using type = Merge<IfElse<P(Es), TList<Es>, TList<>>...>;
};
template<auto P, template<auto...> class TList>
struct FilterFImpl<P, TList<>> {
  using type = TList<>;
};

template<template<auto> class P, class TList>
struct FilterTImpl {
  static_assert(isList<TList>,
                "The second argument of Filter MUST be an element list!");
};

template<template<auto> class P, template<auto...> class TList, auto... Es>
struct FilterTImpl<P, TList<Es...>> {
  using type = Merge<IfElse<P<Es>::value, TList<Es>, TList<>>...>;
};

template<template<auto> class P, template<auto...> class TList>
struct FilterTImpl<P, TList<>> {
  using type = TList<>;
};

template<class P, class TList>
struct FilterCImpl {
  static_assert(isList<TList>,
                "The second argument of Filter MUST be an element list!");
};

template<class P, template<auto...> class TList, auto... Es>
struct FilterCImpl<P, TList<Es...>> {
  using type = Merge<IfElse<P()(Es), TList<Es>, TList<>>...>;
};

template<class P, template<auto...> class TList>
struct FilterCImpl<P, TList<>> {
  using type = TList<>;
};
} // namespace detail

template<auto P, class TList>
struct FilterF_t : detail::FilterFImpl<P, std::remove_cv_t<TList>> {};

template<auto P, class TList>
using FilterF = typename FilterF_t<P, TList>::type;

template<class WP, class WList>
struct FilterF_w : FilterF_t<WP::value, typename WList::type> {};

template<class WP, class WList>
using FilterF_u = typename FilterF_w<WP, WList>::type;

template<template<auto> class P, class TList>
struct FilterT_t : detail::FilterTImpl<P, std::remove_cv_t<TList>> {};

template<template<auto> class P, class TList>
using FilterT = typename FilterT_t<P, TList>::type;

template<class WP, class WList>
struct FilterT_w : FilterT_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
using FilterT_u = typename FilterT_w<WP, WList>::type;

template<class P, class TList>
struct FilterC_t : detail::FilterCImpl<P, std::remove_cv_t<TList>> {};

template<class P, class TList>
using FilterC = typename FilterC_t<P, TList>::type;

template<class WP, class WList>
struct FilterC_w : FilterC_t<typename WP::type, typename WList::type> {};

template<class WP, class WList>
using FilterC_u = typename FilterC_w<WP, WList>::type;
//--------------------------------------------------------------------------------
// ifAll
//--------------------------------------------------------------------------------

namespace detail {
template<auto P, class TList, bool isCorrect = isList<TList>>
struct ifAllFImpl {
  static_assert(isList<TList>,
                "The second argument of ifAll MUST be an element list!");
};

template<auto P, class TList>
struct ifAllFImpl<P, TList, true>
    : FoldLT_t<Logic::And2_t, true, MapF<P, TList>> {};

template<template<auto> class P, class TList, bool isCorrect = isList<TList>>
struct ifAllTImpl {
  static_assert(isList<TList>,
                "The second argument of ifAll MUST be an element list!");
};

template<template<auto> class P, class TList>
struct ifAllTImpl<P, TList, true>
    : FoldLT_t<Logic::And2_t, true, MapT<P, TList>> {};

template<class P, class TList, bool isCorrect = isList<TList>>
struct ifAllCImpl {
  static_assert(isList<TList>,
                "The second argument of ifAll MUST be an element list!");
};

template<class P, class TList>
struct ifAllCImpl<P, TList, true>
    : FoldLT_t<Logic::And2_t, true, MapC<P, TList>> {};
} // namespace detail

template<auto P, class TList>
struct ifAllF_t : detail::ifAllFImpl<P, std::remove_cv_t<TList>> {};

template<auto P, class TList>
constexpr bool ifAllF = ifAllF_t<P, TList>::value;

template<class WP, class WList>
struct ifAllF_w : ifAllF_t<WP::value, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifAllF_u = ifAllF_w<WP, WList>::value;

template<template<auto> class P, class TList>
struct ifAllT_t : detail::ifAllTImpl<P, std::remove_cv_t<TList>> {};

template<template<auto> class P, class TList>
constexpr bool ifAllT = ifAllT_t<P, TList>::value;

template<class WP, class WList>
struct ifAllT_w : ifAllT_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifAllT_u = ifAllT_w<WP, WList>::value;

template<class P, class TList>
struct ifAllC_t : detail::ifAllCImpl<P, std::remove_cv_t<TList>> {};

template<class P, class TList>
constexpr bool ifAllC = ifAllC_t<P, TList>::value;

template<class WP, class WList>
struct ifAllC_w : ifAllC_t<typename WP::type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifAllC_u = ifAllC_w<WP, WList>::value;
//--------------------------------------------------------------------------------
// ifExists
//--------------------------------------------------------------------------------

namespace detail {
template<auto P, class TList, bool isCorrect = isList<TList>>
struct ifExistsFImpl {
  static_assert(isList<TList>,
                "The second argument of ifExists MUST be an element list!");
};

template<auto P, class TList>
struct ifExistsFImpl<P, TList, true>
    : FoldLT_t<Logic::Or2_t, false, MapF<P, TList>> {};

template<template<auto> class P, class TList, bool isCorrect = isList<TList>>
struct ifExistsTImpl {
  static_assert(isList<TList>,
                "The second argument of ifExists MUST be an element list!");
};

template<template<auto> class P, class TList>
struct ifExistsTImpl<P, TList, true>
    : FoldLT_t<Logic::Or2_t, false, MapT<P, TList>> {};

template<class P, class TList, bool isCorrect = isList<TList>>
struct ifExistsCImpl {
  static_assert(isList<TList>,
                "The second argument of ifExists MUST be an element list!");
};

template<class P, class TList>
struct ifExistsCImpl<P, TList, true>
    : FoldLT_t<Logic::Or2_t, false, MapC<P, TList>> {};
} // namespace detail

template<auto P, class TList>
struct ifExistsF_t : detail::ifExistsFImpl<P, std::remove_cv_t<TList>> {};

template<auto P, class TList>
constexpr bool ifExistsF = ifExistsF_t<P, TList>::value;

template<class WP, class WList>
struct ifExistsF_w : ifExistsF_t<WP::value, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifExistsF_u = ifExistsF_w<WP, WList>::value;

template<template<auto> class P, class TList>
struct ifExistsT_t : detail::ifExistsTImpl<P, std::remove_cv_t<TList>> {};

template<template<auto> class P, class TList>
constexpr bool ifExistsT = ifExistsT_t<P, TList>::value;

template<class WP, class WList>
struct ifExistsT_w : ifExistsT_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifExistsT_u = ifExistsT_w<WP, WList>::value;

template<class P, class TList>
struct ifExistsC_t : detail::ifExistsCImpl<P, std::remove_cv_t<TList>> {};

template<class P, class TList>
constexpr bool ifExistsC = ifExistsC_t<P, TList>::value;

template<class WP, class WList>
struct ifExistsC_w : ifExistsC_t<typename WP::type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifExistsC_u = ifExistsC_w<WP, WList>::value;
//--------------------------------------------------------------------------------
// ifNone
//--------------------------------------------------------------------------------

namespace detail {

// Need to define operations on functions and predicates in all three forms
template<auto P>
struct NotF {
  template<auto value>
  using type = Not_t<P(value)>;
};

template<template<auto> class P>
struct NotT {
  template<auto value>
  using type = Not_t<P<value>::value>;
};

template<class P>
struct NotC {
  template<auto value>
  using type = Not_t<P()(value)>;
};

template<auto P, class TList, bool isCorrect = isList<TList>>
struct ifNoneFImpl {
  static_assert(isList<TList>,
                "The second argument of ifNone MUST be an element list!");
};

template<auto P, class TList>
struct ifNoneFImpl<P, TList, true>
    : ifAllT_t<detail::NotF<P>::template type, TList> {};

template<template<auto> class P, class TList, bool isCorrect = isList<TList>>
struct ifNoneTImpl {
  static_assert(isList<TList>,
                "The second argument of ifNone MUST be an element list!");
};

template<template<auto> class P, class TList>
struct ifNoneTImpl<P, TList, true>
    : ifAllT_t<detail::NotT<P>::template type, TList> {};

template<class P, class TList, bool isCorrect = isList<TList>>
struct ifNoneCImpl {
  static_assert(isList<TList>,
                "The second argument of ifNone MUST be an element list!");
};

template<class P, class TList>
struct ifNoneCImpl<P, TList, true>
    : ifAllT_t<detail::NotC<P>::template type, TList> {};
} // namespace detail

template<auto P, class TList>
struct ifNoneF_t : detail::ifNoneFImpl<P, std::remove_cv_t<TList>> {};

template<auto P, class TList>
constexpr bool ifNoneF = ifNoneF_t<P, TList>::value;

template<class WP, class WList>
struct ifNoneF_w : ifNoneF_t<WP::value, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifNoneF_u = ifNoneF_w<WP, WList>::value;

template<template<auto> class P, class TList>
struct ifNoneT_t : detail::ifNoneTImpl<P, std::remove_cv_t<TList>> {};

template<template<auto> class P, class TList>
constexpr bool ifNoneT = ifNoneT_t<P, TList>::value;

template<class WP, class WList>
struct ifNoneT_w : ifNoneT_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifNoneT_u = ifNoneT_w<WP, WList>::value;

template<class P, class TList>
struct ifNoneC_t : detail::ifNoneCImpl<P, std::remove_cv_t<TList>> {};

template<class P, class TList>
constexpr bool ifNoneC = ifNoneC_t<P, TList>::value;

template<class WP, class WList>
struct ifNoneC_w : ifNoneC_t<typename WP::type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifNoneC_u = ifNoneC_w<WP, WList>::value;
//--------------------------------------------------------------------------------
// EraseFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = isList<TList>>
struct EraseFirstImpl;
}

template<class TList, auto E>
struct EraseFirst_t : detail::EraseFirstImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
using EraseFirst = typename EraseFirst_t<TList, E>::type;

template<class WList, class WE>
struct EraseFirst_w : EraseFirst_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseFirst_u = typename EraseFirst_w<WList, WE>::type;

namespace detail {

template<class TList, auto E, bool isCorrect>
struct EraseFirstImpl {
  static_assert(isList<TList>,
                "First argument of EraseFirst MUST be an element list!");
};

template<class TList, auto E>
struct EraseFirstImpl<TList, E, true> {
  template<class List, auto R>
  struct EraseFirstFromNonEmpty_t {
    using type = IfElse<(Equal<Front<List>, R>), PopFront<List>,
                        Prepend1<Front<List>, EraseFirst<PopFront<List>, R>>>;
  };

public:
  using type = IfElse_u<isEmpty<TList>, Type_t<TList>,
                        EraseFirstFromNonEmpty_t<TList, E>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// EraseLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = isList<TList>>
struct EraseLastImpl {
  static_assert(isList<TList>,
                "First argument of EraseLast MUST be an element list!");
};

template<class TList, auto E>
struct EraseLastImpl<TList, E, true> {
  using type = Reverse<EraseFirst<Reverse<TList>, E>>;
};
} // namespace detail

template<class TList, auto E>
struct EraseLast_t : detail::EraseLastImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
using EraseLast = typename EraseLast_t<TList, E>::type;

template<class WList, class WE>
struct EraseLast_w : EraseLast_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseLast_u = typename EraseLast_w<WList, WE>::type;
//--------------------------------------------------------------------------------
// EraseAll
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = isList<TList>>
struct EraseAllImpl {
  static_assert(isList<TList>,
                "First argument of EraseAll MUST be an element list!");
};

template<class TList, auto E>
struct EraseAllImpl<TList, E, true> {
private:
  struct IsNotE {
    template<class T>
    constexpr bool operator()(T x) const {
      return !equal<E>(x);
    }
  };

public:
  using type = FilterC<IsNotE, TList>;
};
} // namespace detail

template<class TList, auto E>
struct EraseAll_t : detail::EraseAllImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
using EraseAll = typename EraseAll_t<TList, E>::type;

template<class WList, class WE>
struct EraseAll_w : EraseAll_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseAll_u = typename EraseAll_w<WList, WE>::type;
//--------------------------------------------------------------------------------
// Erase1At
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, int ind, bool isCorrect = (isList<TList> && ind >= 0)>
struct Erase1AtImpl {
  static_assert(isList<TList>,
                "The first argument of Erase1At MUST be an element lise!");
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

template<template<auto...> class TList, auto... E1s, auto... E2s>
struct DiffCheckImpl<TList<E1s...>, TList<E2s...>> : Bool_t<true> {};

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
                "The first argument of Diff MUST be an element list!");
  static_assert(isList<RList>,
                "The second argument of Diff MUST be an element list!");
  static_assert(Imply_u<And_w<isList_t<TList>, isList_t<RList>>,
                        areSame2Lists_t<TList, RList>>,
                "The arguments in Diff MUST be the same element lists!");
};

template<class TList, class RList>
struct DiffImpl<TList, RList, true> {
private:
  struct Holder {
    using type = TList;
  };
  template<class List1, class List2>
  struct DiffNonEmpty {
    using type = Diff<EraseLast<List1, Front<List2>>, PopFront<List2>>;
  };

public:
  using type = IfElse_u<isEmpty<RList>, Holder, DiffNonEmpty<TList, RList>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Intersect
//--------------------------------------------------------------------------------

// TO DO
// with multiplicity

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
                "The argument of NoDuplicates MUST be an element list!");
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

template<class TList, auto E, auto N, bool isCorrect = isList<TList>>
struct ReplaceFirstImpl;
}

template<class TList, auto E, auto N>
struct ReplaceFirst_t
    : detail::ReplaceFirstImpl<std::remove_cv_t<TList>, E, N> {};

template<class TList, auto E, auto N>
using ReplaceFirst = typename ReplaceFirst_t<TList, E, N>::type;

template<class WList, class WE, class WN>
struct ReplaceFirst_w
    : ReplaceFirst_t<typename WList::type, WE::value, WN::value> {};

template<class WList, class WE, class WN>
using ReplaceFirst_u = typename ReplaceFirst_w<WList, WE, WN>::type;
namespace detail {

template<class TList, auto E, auto N, bool isCorrect>
struct ReplaceFirstImpl {
  static_assert(isList<TList>,
                "The first argument of ReplaceFirst MUST be an element list!");
};

template<class TList, auto E, auto N>
struct ReplaceFirstImpl<TList, E, N, true> {
private:
  template<class List, auto R, auto S>
  struct ReplaceFromNonEmpty_t {
    using type =
        IfElse<(Front<List> == R), Prepend1<S, PopFront<List>>,
               Prepend1<Front<List>, ReplaceFirst<PopFront<List>, R, S>>>;
  };

public:
  using type = IfElse_u<isEmpty<TList>, Type_t<TList>,
                        ReplaceFromNonEmpty_t<TList, E, N>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// ReplaceLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, auto N, bool isCorrect = isList<TList>>
struct ReplaceLastImpl {
  static_assert(isList<TList>,
                "The first argument of ReplaceLast MUST be an element list!");
};

template<class TList, auto E, auto N>
struct ReplaceLastImpl<TList, E, N, true> {
  using type = Reverse<ReplaceFirst<Reverse<TList>, E, N>>;
};

} // namespace detail

template<class TList, auto E, auto N>
struct ReplaceLast_t : detail::ReplaceLastImpl<std::remove_cv_t<TList>, E, N> {
};

template<class TList, auto E, auto N>
using ReplaceLast = typename ReplaceLast_t<TList, E, N>::type;

template<class WList, class WE, class WN>
struct ReplaceLast_w
    : ReplaceLast_t<typename WList::type, WE::value, WN::value> {};

template<class WList, class WE, class WN>
using ReplaceLast_u = typename ReplaceLast_w<WList, WE, WN>::type;
//--------------------------------------------------------------------------------
// ReplaceAll
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, auto N, bool isCorrect = isList<TList>>
struct ReplaceAllImpl {
  static_assert(isList<TList>,
                "The first argument of ReplaceAll MUST be an element list!");
};

template<class TList, auto E, auto N>
struct ReplaceAllImpl<TList, E, N, true> {
private:
  template<auto x>
  struct ReplaceEToN {
    static constexpr auto value = (Equal<x, E> ? N : x);
    using value_type = Values::TypeOf<value>;
  };

public:
  using type = MapT<ReplaceEToN, TList>;
};
} // namespace detail

template<class TList, auto E, auto N>
struct ReplaceAll_t : detail::ReplaceAllImpl<std::remove_cv_t<TList>, E, N> {};

template<class TList, auto E, auto N>
using ReplaceAll = typename ReplaceAll_t<TList, E, N>::type;

template<class WList, class WE, class WN>
struct ReplaceAll_w : ReplaceAll_t<typename WList::type, WE::value, WN::value> {
};

template<class WList, class WE, class WN>
using ReplaceAll_u = typename ReplaceAll_w<WList, WE, WN>::type;
//--------------------------------------------------------------------------------
// Sort  /// This is not a good thing
//--------------------------------------------------------------------------------

// TO DO
// ??

} // namespace AL
} // namespace ext