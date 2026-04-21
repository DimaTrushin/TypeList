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
  using T = decltype(x);
  using U = decltype(y);

public:
  static constexpr bool value = std::is_same_v<T, U> && (x == y);
};
} // namespace detail

template<auto x, auto y>
using Equal_t = detail::EqualImpl<x, y>;

template<auto x, auto y>
constexpr bool Equal = Equal_t<x, y>::value;

template<auto x>
constexpr bool equal(auto y) {
  using T = std::remove_cv_t<decltype(x)>;
  using U = std::remove_cv_t<decltype(y)>;
  return std::is_same_v<T, U> && (x == y);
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
struct isListImpl : std::false_type {};

template<template<auto...> class TList, auto... Es>
struct isListImpl<TList<Es...>> : std::true_type {};
} // namespace detail

template<class TList>
struct isList_t : detail::isListImpl<TList> {};

template<class TList>
constexpr bool isList = isList_t<TList>::value;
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
using EmptyLike = typename detail::EmptyLikeImpl<TList>::type;
//--------------------------------------------------------------------------------
// areSame2Lists
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct areSame2ListsImpl : std::false_type {};

template<template<auto...> class TList, auto... T1s, auto... T2s>
struct areSame2ListsImpl<TList<T1s...>, TList<T2s...>> : std::true_type {};

} // namespace detail

template<class TList1, class TList2>
struct areSame2Lists_t : detail::areSame2ListsImpl<TList1, TList2> {};

template<class TList1, class TList2>
constexpr bool areSame2Lists = areSame2Lists_t<TList1, TList2>::value;
//--------------------------------------------------------------------------------
// areSameLists
//--------------------------------------------------------------------------------

namespace detail {

template<class... Ts>
struct areSameListsImpl : std::false_type {};

template<class TList, class... TLists>
struct areSameListsImpl<TList, TLists...> {
private:
  template<class T>
  using isAsFirstOne = areSame2Lists_t<TList, T>;
  using areAllSame = And_w<isAsFirstOne<TLists>...>;

public:
  static constexpr bool value = areAllSame::value;
};

template<template<auto...> class TList, auto... Es>
struct areSameListsImpl<TList<Es...>> : std::true_type {};

template<>
struct areSameListsImpl<> : std::true_type {};
} // namespace detail

template<class... TLists>
struct areSameLists_t : detail::areSameListsImpl<TLists...> {};

template<class... TLists>
constexpr bool areSameLists = areSameLists_t<TLists...>::value;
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
using Convert = typename detail::ConvertImpl<TList, TList1>::type;

template<class TList>
using ConvertToList = Convert<TList, List>;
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
using Append = typename detail::AppendImpl<TList, Es...>::type;

template<class TList, auto... Es>
using PushBack = Append<TList, Es...>;
//--------------------------------------------------------------------------------
// Reverse
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct ReverseImpl;
}

template<class TList>
using Reverse = typename detail::ReverseImpl<TList>::type;

namespace detail {
template<class TList>
struct ReverseImpl {
  static_assert(isList<TList>,
                "The argument of Reverse MUST be an element list!");
};

template<template<auto...> class TList, auto E1, auto... Es>
struct ReverseImpl<TList<E1, Es...>> {
  using type = Append<Reverse<TList<Es...>>, E1>;
};

template<template<auto...> class TList>
struct ReverseImpl<TList<>> {
  using type = TList<>;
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
using Prepend1 = typename detail::Prepend1Impl<E, TList>::type;

template<auto E, class TList>
using PushFront1 = Prepend1<E, TList>;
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
using Prepend = typename detail::PrependImpl<TList, Es...>::type;

template<class TList, auto... Es>
using PushFront = Prepend<TList, Es...>;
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
using Merge2 = typename detail::Merge2Impl<TList1, TList2>::type;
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
using Merge =
    typename detail::MergeImpl<detail::MergeCheck<TLists...>, TLists...>::type;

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
// Size
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct SizeImpl {
  static_assert(isList<TList>, "The argument of Size MUST be an element list!");
};

template<template<auto...> class TList, auto... Es>
struct SizeImpl<TList<Es...>> {
  static constexpr int value = sizeof...(Es);
};
} // namespace detail

template<class TList>
using Size_t = detail::SizeImpl<TList>;

template<class TList>
constexpr int Size = Size_t<TList>::value;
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
struct isEmptyImpl<TList, true> {
  static constexpr bool value = Size<TList> == 0;
};
} // namespace detail

template<class TList>
using isEmpty_t = detail::isEmptyImpl<TList>;

template<class TList>
constexpr bool isEmpty = isEmpty_t<TList>::value;

template<class TList>
using isEmptyList_t = And_w<isList_t<TList>, isEmpty_t<TList>>;

template<class TList>
constexpr bool isEmptyList = isEmptyList_t<TList>::value;

template<class TList>
using isNonEmptyList_t = And_w<isList_t<TList>, Not_w<isEmpty_t<TList>>>;

template<class TList>
constexpr bool isNonEmptyList = isNonEmptyList_t<TList>::value;
//--------------------------------------------------------------------------------
// Front
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct Access1CheckImpl : isNonEmptyList_t<TList> {};

template<class TList>
constexpr bool Access1Check = Access1CheckImpl<TList>::value;

template<class TList, bool isCorrect = Access1Check<TList>>
struct FrontImpl {
  static_assert(isList<TList>,
                "The argument of Front MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The argument of Front MUST be non-empty!");
};

template<template<auto...> class TList, auto E1, auto... Es>
struct FrontImpl<TList<E1, Es...>, true> {
  static constexpr auto value = E1;
};
} // namespace detail

template<class TList>
constexpr auto Front = detail::FrontImpl<TList>::value;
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
using PopFront1 = typename detail::PopFront1Impl<TList>::type;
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
using PopFront = typename detail::PopFrontImpl<TList, size>::type;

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
// Back
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = Access1Check<TList>>
struct BackImpl {
  static_assert(isList<TList>, "The argument of Back MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The argument of Back MUST be non-empty!");
};

template<class TList>
struct BackImpl<TList, true> {
  static constexpr auto value = Front<Reverse<TList>>;
};
} // namespace detail

template<class TList>
constexpr auto Back = detail::BackImpl<TList>::value;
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
using PopBack1 = typename detail::PopBack1Impl<TList>::type;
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
using PopBack = typename detail::PopBackImpl<TList, size>::type;
//--------------------------------------------------------------------------------
// Slice
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, int begin, int end>
struct SliceCheckImpl
    : And_w<isList_t<TList>, Bool_t<(begin >= 0 && end >= 0)>,
            isNotGreater_w<Int_t<begin + end>, Size_t<TList>>> {};

template<class TList, int begin, int end>
constexpr bool SliceCheck = SliceCheckImpl<TList, begin, end>::value;

template<class TList, int begin, int end,
         bool isCorrect = SliceCheck<TList, begin, end>>
struct SliceImpl {
  static_assert(isList<TList>,
                "The first argument of Slice MUST be an element list!");
  static_assert(begin >= 0,
                "The second argument of Slice MUST be non-negative!");
  static_assert(end >= 0, "The third argument of Slice MUST be non-negative!");
  static_assert(Imply_u<isList_t<TList>,
                        isNotGreater_w<Int_t<begin + end>, Size_t<TList>>>,
                "The amount of deleted elements in Slice MUST be not greater "
                "than the size of the element list!");
};

template<class TList, int begin, int end>
struct SliceImpl<TList, begin, end, true> {
  using type = PopBack<PopFront<TList, begin>, end>;
};
} // namespace detail

template<class TList, int begin, int end>
using Slice = typename detail::SliceImpl<TList, begin, end>::type;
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
};
} // namespace detail

template<class TList, int index>
constexpr auto At = detail::AtImpl<TList, index>::value;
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
  using type = decltype(At<TList, index>);
};
} // namespace detail

template<class TList, int index>
using TypeAt_t = detail::TypeAtImpl<TList, index>;

template<class TList, int index>
using TypeAt = typename TypeAt_t<TList, index>::type;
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
using MapF = typename detail::MapFImpl<TF, TList>::type;

template<template<auto> class TF, class TList>
using MapT = typename detail::MapTImpl<TF, TList>::type;

template<class F, class TList>
using MapC = typename detail::MapCImpl<F, TList>::type;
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
constexpr auto FoldLF = detail::FoldLFImpl<Op, E0, TList>::value;

template<template<auto, auto> class Op, auto E0, class TList>
constexpr auto FoldLT = detail::FoldLTImpl<Op, E0, TList>::value;

template<class Op, auto E0, class TList>
constexpr auto FoldLC = detail::FoldLCImpl<Op, E0, TList>::value;

template<auto Op, class TList>
constexpr auto FoldL0F = detail::FoldL0FImpl<Op, TList>::value;

template<template<auto, auto> class Op, class TList>
constexpr auto FoldL0T = detail::FoldL0TImpl<Op, TList>::value;

template<class Op, class TList>
constexpr auto FoldL0C = detail::FoldL0CImpl<Op, TList>::value;

namespace detail {

template<auto Op, auto E0, class TList>
struct FoldLFImpl {
  static_assert(isList<TList>,
                "The third argument of FoldL MUST be an element list!");
};

template<auto Op, auto E0, template<auto...> class TList, auto E1, auto... Es>
struct FoldLFImpl<Op, E0, TList<E1, Es...>> {
  static constexpr auto value = FoldLF<Op, Op(E0, E1), TList<Es...>>;
};

template<auto Op, class T, T E0, template<auto...> class TList>
struct FoldLFImpl<Op, E0, TList<>> {
  static constexpr T value = E0;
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
};

template<class T, template<auto, auto> class Op, T E0,
         template<auto...> class TList>
struct FoldLTImpl<Op, E0, TList<>> {
  static constexpr T value = E0;
};

template<class Op, auto E0, class TList>
struct FoldLCImpl {
  static_assert(isList<TList>,
                "The third argument of FoldL MUST be an element list!");
};

template<class Op, auto E0, template<auto...> class TList, auto E1, auto... Es>
struct FoldLCImpl<Op, E0, TList<E1, Es...>> {
  static constexpr auto value = FoldLC<Op, Op()(E0, E1), TList<Es...>>;
};

template<class T, class Op, T E0, template<auto...> class TList>
struct FoldLCImpl<Op, E0, TList<>> {
  static constexpr T value = E0;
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
};
} // namespace detail

template<auto Op, class TList>
constexpr auto ReduceF = FoldL0F<Op, TList>;

template<template<auto, auto> class Op, class TList>
constexpr auto ReduceT = FoldL0T<Op, TList>;

template<class Op, class TList>
constexpr auto ReduceC = FoldL0C<Op, TList>;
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
constexpr auto FoldRF = detail::FoldRFImpl<Op, TList, En>::value;

template<template<auto, auto> class Op, class TList, auto En>
constexpr auto FoldRT = detail::FoldRTImpl<Op, TList, En>::value;

template<class Op, class TList, auto En>
constexpr auto FoldRC = detail::FoldRCImpl<Op, TList, En>::value;

template<auto Op, class TList>
constexpr auto FoldR0F = detail::FoldR0FImpl<Op, TList>::value;

template<template<auto, auto> class Op, class TList>
constexpr auto FoldR0T = detail::FoldR0TImpl<Op, TList>::value;

template<class Op, class TList>
constexpr auto FoldR0C = detail::FoldR0CImpl<Op, TList>::value;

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
};

template<auto Op, class T, T En, template<auto...> class TList>
struct FoldRFImpl<Op, TList<>, En> {
  static constexpr T value = En;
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
};

template<class T, template<auto, auto> class Op, T En,
         template<auto...> class TList>
struct FoldRTImpl<Op, TList<>, En> {
  static constexpr T value = En;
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
};

template<class T, class Op, T En, template<auto...> class TList>
struct FoldRCImpl<Op, TList<>, En> {
  static constexpr T value = En;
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
  static constexpr int value = FoldLF<add, 0, CountList>;
};
} // namespace detail

template<class TList, auto E>
using Count_t = detail::CountImpl<TList, E>;

template<class TList, auto E>
constexpr int Count = Count_t<TList, E>::value;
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
struct ContainsImpl<TList, E, true> {
  static constexpr bool value = Count<TList, E> > 0;
};
} // namespace detail

template<class TList, auto E>
using Contains_t = detail::ContainsImpl<TList, E>;

template<class TList, auto E>
constexpr bool Contains = Contains_t<TList, E>::value;
//--------------------------------------------------------------------------------
// IndexOfFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E>
struct IndexOfFirstImpl;
}

template<class TList, auto E>
using IndexOfFirst_t = detail::IndexOfFirstImpl<TList, E>;

template<class TList, auto E>
constexpr int IndexOfFirst = IndexOfFirst_t<TList, E>::value;

namespace detail {

template<class TList, auto E>
struct IndexOfFirstImpl {
  static_assert(isList<TList>,
                "First argument of IndexOfFirst MUST be an element list!");
};

template<template<auto...> class TList, auto E1, auto... Es, auto E>
struct IndexOfFirstImpl<TList<E1, Es...>, E> {
private:
  static constexpr int temp = IndexOfFirst<TList<Es...>, E>;

public:
  static constexpr int value =
      (Equal<E1, E> ? 0 : (temp == -1 ? -1 : 1 + temp));
};

template<template<auto...> class TList, auto E>
struct IndexOfFirstImpl<TList<>, E> {
  static constexpr int value = -1;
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
  static constexpr int value = (reverse == -1 ? -1 : Size<TList> - 1 - reverse);
};
} // namespace detail

template<class TList, auto E>
using IndexOfLast_t = detail::IndexOfLastImpl<TList, E>;

template<class TList, auto E>
constexpr int IndexOfLast = IndexOfLast_t<TList, E>::value;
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

template<template<auto> class P, class TList>
struct FilterTImpl {
  static_assert(isList<TList>,
                "The second argument of Filter MUST be an element list!");
};

template<template<auto> class P, template<auto...> class TList, auto... Es>
struct FilterTImpl<P, TList<Es...>> {
  using type = Merge<IfElse<P<Es>::value, TList<Es>, TList<>>...>;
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
} // namespace detail

template<auto P, class TList>
using FilterF = typename detail::FilterFImpl<P, TList>::type;

template<template<auto> class P, class TList>
using FilterT = typename detail::FilterTImpl<P, TList>::type;

template<class P, class TList>
using FilterC = typename detail::FilterCImpl<P, TList>::type;
//--------------------------------------------------------------------------------
// EraseFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E>
struct EraseFirstImpl;
}

template<class TList, auto E>
using EraseFirst = typename detail::EraseFirstImpl<TList, E>::type;

namespace detail {

template<class TList, auto E>
struct EraseFirstImpl {
  static_assert(isList<TList>,
                "First argument of EraseFirst MUST be an element list!");
};

template<template<auto...> class TList, auto E1, auto... Es, auto E>
struct EraseFirstImpl<TList<E1, Es...>, E> {
  using type = IfElse<Equal<E1, E>, TList<Es...>,
                      Prepend1<E1, EraseFirst<TList<Es...>, E>>>;
};

template<template<auto...> class TList, auto E>
struct EraseFirstImpl<TList<>, E> {
  using type = TList<>;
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
using EraseLast = typename detail::EraseLastImpl<TList, E>::type;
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
using EraseAll = typename detail::EraseAllImpl<TList, E>::type;
//--------------------------------------------------------------------------------
// Find  /// This is not a good thing
//--------------------------------------------------------------------------------

// TO DO
// ??

//--------------------------------------------------------------------------------
// Sort  /// This is not a good thing
//--------------------------------------------------------------------------------

// TO DO
// ??

//--------------------------------------------------------------------------------
// Diff
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class RList>
struct DiffCheckImpl : std::false_type {};

template<template<auto...> class TList, auto... E1s, auto... E2s>
struct DiffCheckImpl<TList<E1s...>, TList<E2s...>> : std::true_type {};

template<class TList, class RList>
constexpr bool DiffCheck = DiffCheckImpl<TList, RList>::value;

template<class TList, class RList, bool isCorrect = DiffCheck<TList, RList>>
struct DiffImpl;
} // namespace detail

template<class TList, class RList>
using Diff = typename detail::DiffImpl<TList, RList>::type;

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
// NoDuplicates
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct NoDuplicatesImpl;
}

template<class TList>
using NoDuplicates = typename detail::NoDuplicatesImpl<TList>::type;

namespace detail {

template<class TList>
struct NoDuplicatesImpl {
  static_assert(isList<TList>,
                "The argument of NoDuplicates MUST be an element list!");
};

template<template<auto...> class TList, auto E1, auto... Es>
struct NoDuplicatesImpl<TList<E1, Es...>> {
private:
  using GoodTail = NoDuplicates<TList<Es...>>;
  using TailWithoutHead = EraseFirst<GoodTail, E1>;

public:
  using type = Prepend1<E1, TailWithoutHead>;
};

template<template<auto...> class TList>
struct NoDuplicatesImpl<TList<>> {
  using type = TList<>;
};

} // namespace detail

template<class TList>
using NoDuplicates = typename detail::NoDuplicatesImpl<TList>::type;
//--------------------------------------------------------------------------------
// ReplaceFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, auto N>
struct ReplaceFirstImpl;
}

template<class TList, auto E, auto N>
using ReplaceFirst = typename detail::ReplaceFirstImpl<TList, E, N>::type;

namespace detail {

template<class TList, auto E, auto N>
struct ReplaceFirstImpl {
  static_assert(isList<TList>,
                "The first argument of ReplaceFirst MUST be an element list!");
};

template<template<auto...> class TList, auto E1, auto... Es, auto E, auto N>
struct ReplaceFirstImpl<TList<E1, Es...>, E, N> {
  using type = IfElse<Equal<E1, E>, TList<N, Es...>,
                      Prepend1<E1, ReplaceFirst<TList<Es...>, E, N>>>;
};
template<template<auto...> class TList, auto E, auto N>
struct ReplaceFirstImpl<TList<>, E, N> {
  using type = TList<>;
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
using ReplaceLast = typename detail::ReplaceLastImpl<TList, E, N>::type;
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
  };

public:
  using type = MapT<ReplaceEToN, TList>;
};
} // namespace detail

template<class TList, auto E, auto N>
using ReplaceAll = typename detail::ReplaceAllImpl<TList, E, N>::type;
} // namespace AL
} // namespace ext