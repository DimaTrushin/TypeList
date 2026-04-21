#pragma once

#include "Logic.h"

#include <tuple>

namespace NSLibrary {

namespace AL {
//--------------------------------------------------------------------------------
// List
//--------------------------------------------------------------------------------

template<auto...>
struct List {};
template<class... Types>
struct ListT {};
//--------------------------------------------------------------------------------
// IfElse
//--------------------------------------------------------------------------------

using Logic::IfElse;
//--------------------------------------------------------------------------------
// And, Or
//--------------------------------------------------------------------------------
using Logic::And;
using Logic::And_t;

using Logic::Or;
using Logic::Or_t;

using Logic::Not;
using Logic::Not_t;
//--------------------------------------------------------------------------------
// isList
//--------------------------------------------------------------------------------

namespace NSListDetail {

template<class T>
struct isListImpl : std::false_type {};

template<template<auto...> class TList, auto... TElements>
struct isListImpl<TList<TElements...>> : std::true_type {};
} // namespace NSListDetail

template<class T>
struct isList_t : NSListDetail::isListImpl<T> {};

template<class T>
constexpr bool isList = NSListDetail::isListImpl<T>::value;
//--------------------------------------------------------------------------------
// areSame2
//--------------------------------------------------------------------------------

namespace NSListDetail {
template<class T1, class T2>
struct areSame2Impl : std::false_type {};

template<template<auto...> class TList, auto... TElements1, auto... TElements2>
struct areSame2Impl<TList<TElements1...>, TList<TElements2...>>
    : std::true_type {};

} // namespace NSListDetail

template<class T1, class T2>
struct areSame2_t : NSListDetail::areSame2Impl<T1, T2> {};

template<class T1, class T2>
constexpr bool areSame2 = areSame2_t<T1, T2>::value;
//--------------------------------------------------------------------------------
// areSame
//--------------------------------------------------------------------------------

namespace NSListDetail {

template<class... TElements>
struct areSameImpl : std::false_type {};

template<class TList, class... TLists>
struct areSameImpl<TList, TLists...> {
private:
  template<class T>
  using isAsFirstOne = areSame2_t<TList, T>;
  using areAllSame = And_t<isAsFirstOne<TLists>...>;

public:
  static constexpr bool value = areAllSame::value;
};

template<template<auto...> class TList, auto... TElements>
struct areSameImpl<TList<TElements...>> : std::true_type {};

template<>
struct areSameImpl<> : std::true_type {};
} // namespace NSListDetail

template<class... TElements>
struct areSame_t : NSListDetail::areSameImpl<TElements...> {};

template<class... TElements>
constexpr bool areSame = areSame_t<TElements...>::value;
//--------------------------------------------------------------------------------
// TypeOf
//--------------------------------------------------------------------------------

namespace NSListDetail {
template<class TList, int TIndex>
struct TypeOfImpl {
  static_assert(isList<TList>,
                "First argument of TypeOf MUST be an element list!");
};

template<template<auto...> class TList, auto Element, auto... Elements,
         int TIndex>
struct TypeOfImpl<TList<Element, Elements...>, TIndex> {
  static_assert(TIndex > 0,
                "Second argument of TypeOf MUST be a non-negative integer!");
  static_assert(TIndex < 1 + sizeof...(Elements),
                "Second argument of TypeOf is out of bounds!");
  using type = typename TypeOfImpl<TList<Elements...>, TIndex - 1>::type;
};

template<class Type, template<auto...> class TList, Type Element,
         auto... Elements>
struct TypeOfImpl<TList<Element, Elements...>, 0> {
  using type = Type;
};
} // namespace NSListDetail

template<class TList, int TIndex>
using TypeOf = typename NSListDetail::TypeOfImpl<TList, TIndex>::type;
//--------------------------------------------------------------------------------
// Convert
//--------------------------------------------------------------------------------

namespace NSListDetail {
template<class TList, template<auto...> class TNewList>
struct ConvertImpl {
  static_assert(isList<TList>,
                "First argument of Convert MUST be an element list!");
};

template<template<auto...> class TList, auto... TElements,
         template<auto...> class TNewList>
struct ConvertImpl<TList<TElements...>, TNewList> {
  using type = TNewList<TElements...>;
};

} // namespace NSListDetail

template<class TList, template<auto...> class TNewList>
using Convert = typename NSListDetail::ConvertImpl<TList, TNewList>::type;

template<class TList>
using ConvertToList = Convert<TList, List>;
//--------------------------------------------------------------------------------
// Append = PushBack
//--------------------------------------------------------------------------------
namespace NSListDetail {

template<class TList, auto... TElements>
struct AppendImpl {
  static_assert(isList<TList>,
                "First argument of Append MUST be an element list!");
};

template<template<auto...> class TList, auto... TElements1, auto... TElements2>
struct AppendImpl<TList<TElements1...>, TElements2...> {
  using type = TList<TElements1..., TElements2...>;
};
} // namespace NSListDetail

template<class TList, auto... TElements>
using Append = typename NSListDetail::AppendImpl<TList, TElements...>::type;

template<class TList, auto... TElements>
using PushBack = Append<TList, TElements...>;
//--------------------------------------------------------------------------------
// Prepend1 = PushFront1
//--------------------------------------------------------------------------------
namespace NSListDetail {

template<auto TElement, class TList>
struct Prepend1Impl {
  static_assert(isList<TList>,
                "First argument of Prepend MUST be an element list!");
};

template<template<auto...> class TList, auto TElement, auto... TElements>
struct Prepend1Impl<TElement, TList<TElements...>> {
  using type = TList<TElement, TElements...>;
};

} // namespace NSListDetail

template<auto TElement, class TList>
using Prepend1 = typename NSListDetail::Prepend1Impl<TElement, TList>::type;

template<auto TElement, class TList>
using PushFront1 = Prepend1<TElement, TList>;
//--------------------------------------------------------------------------------
// Prepend = PushFront
//--------------------------------------------------------------------------------

namespace NSListDetail {

template<class TList, auto... TElements>
struct PrependImpl {
  static_assert(isList<TList>,
                "First argument of Prepend MUST be an element list!");
};

template<template<auto...> class TList, auto... TElements1, auto... TElements2>
struct PrependImpl<TList<TElements1...>, TElements2...> {
  using type = TList<TElements2..., TElements1...>;
};
} // namespace NSListDetail

template<class TList, auto... TElements>
using Prepend = typename NSListDetail::PrependImpl<TList, TElements...>::type;

template<class TList, auto... TElements>
using PushFront = Prepend<TList, TElements...>;
//--------------------------------------------------------------------------------
// Merge2
//--------------------------------------------------------------------------------

namespace NSListDetail {

template<class T1, class T2>
struct Merge2Impl {
  static_assert(isList<T1>, "First argument of Merge MUST be an element list!");
  static_assert(isList<T2>,
                "Second argument of Merge MUST be an element list!");
  static_assert(areSame2<T1, T2>, "First and Second arguments of Merge MUST be "
                                  "the same element lists!");
};

template<template<auto...> class TList, auto... TElements1, auto... TElements2>
struct Merge2Impl<TList<TElements1...>, TList<TElements2...>> {
  using type = TList<TElements1..., TElements2...>;
};
} // namespace NSListDetail

template<class T1, class T2>
using Merge2 = typename NSListDetail::Merge2Impl<T1, T2>::type;
//--------------------------------------------------------------------------------
// Merge
//--------------------------------------------------------------------------------

namespace NSListDetail {

template<class... TLists>
struct MergeImpl {
  static_assert(And<isList_t<TLists>...>,
                "All arguments of Merge MUST be element lists!");
  static_assert(areSame<TLists...>,
                "All arguments of Merge MUST be the same element lists!");
  static_assert(sizeof...(TLists) > 0,
                "You MUST provide at least one list to Merge!");
};

template<template<auto...> class TList, auto... TElements1, auto... TElements2,
         class... TLists>
struct MergeImpl<TList<TElements1...>, TList<TElements2...>, TLists...> {
  using type =
      typename MergeImpl<TList<TElements1..., TElements2...>, TLists...>::type;
};

template<template<auto...> class TList, auto... TElements>
struct MergeImpl<TList<TElements...>> {
  using type = TList<TElements...>;
};
} // namespace NSListDetail

template<class... TLists>
using Merge = typename NSListDetail::MergeImpl<TLists...>::type;
//--------------------------------------------------------------------------------
// Size
//--------------------------------------------------------------------------------

namespace NSListDetail {
template<class T>
struct SizeImpl {
  static_assert(isList<T>, "Argument of Size MUST be an element list!");
};

template<template<auto...> class TList, auto... TElements>
struct SizeImpl<TList<TElements...>> {
  static constexpr int value = sizeof...(TElements);
};
} // namespace NSListDetail

template<class T>
constexpr int Size = NSListDetail::SizeImpl<T>::value;
//--------------------------------------------------------------------------------
// isEmpty
//--------------------------------------------------------------------------------

namespace NSListDetail {
template<class TList>
struct isEmptyImpl {
  static_assert(isList<TList>,
                "First argument of isEmpty MUST be an element list!");
};

template<template<auto...> class TList, auto... TElements>
struct isEmptyImpl<TList<TElements...>> {
  static constexpr bool value = Size<TList<TElements...>> == 0;
};
} // namespace NSListDetail

template<class TList>
constexpr bool isEmpty = NSListDetail::isEmptyImpl<TList>::value;
//--------------------------------------------------------------------------------
// ElementAt
//--------------------------------------------------------------------------------

namespace NSListDetail {

template<class TList, int TIndex>
struct isInBoundImpl {
  static constexpr bool value = (0 <= TIndex) && (TIndex < Size<TList>);
};

template<class TList, int TIndex>
constexpr bool isInBound = isInBoundImpl<TList, TIndex>::value;

template<class TList, int TIndex, bool isContainer = isList<TList>,
         bool inBound = isInBound<TList, TIndex>>
struct ElementAtImpl {
  static_assert(isList<TList>,
                "First Argument of ElementAt MUST be an element list!");
};

template<template<auto...> class TList, auto... TElements, int TIndex>
struct ElementAtImpl<TList<TElements...>, TIndex, true, false> {
  static_assert(TIndex >= 0,
                "Second argument of ElementAt MUST be non-negative!");
  static_assert(TIndex < Size<TList<TElements...>>,
                "Index of ElementAt is out of bounds!");
};

template<template<auto...> class TList, auto TElement1, auto... TElements,
         int TIndex>
struct ElementAtImpl<TList<TElement1, TElements...>, TIndex, true, true> {
  static_assert(TIndex > 0, "Internall Error in At!");
  static constexpr auto value =
      ElementAtImpl<TList<TElements...>, TIndex - 1, true, true>::value;
};

template<template<auto...> class TList, auto TElement1, auto... TElements>
struct ElementAtImpl<TList<TElement1, TElements...>, 0, true, true> {
  static constexpr auto value = TElement1;
};
} // namespace NSListDetail

template<class TList, int TIndex>
constexpr auto At = NSListDetail::ElementAtImpl<TList, TIndex>::value;
//--------------------------------------------------------------------------------
// IndexOf1
//--------------------------------------------------------------------------------

namespace NSListDetail {
template<class TList, auto TElement>
struct IndexOf1Impl {
  static_assert(isList<TList>,
                "First argument of IndexOf1 MUST be an element list!");
};

template<template<auto...> class TList, auto TElement1, auto... TElements,
         auto TElement>
struct IndexOf1Impl<TList<TElement1, TElements...>, TElement> {
private:
  static constexpr int temp =
      IndexOf1Impl<TList<TElements...>, TElement>::value;

public:
  static constexpr int value = (temp == -1 ? -1 : 1 + temp);
};

template<template<auto...> class TList, auto... TElements, auto TElement>
struct IndexOf1Impl<TList<TElement, TElements...>, TElement> {
  static constexpr int value = 0;
};

template<template<auto...> class TList, auto TElement>
struct IndexOf1Impl<TList<>, TElement> {
  static constexpr int value = -1;
};
} // namespace NSListDetail

template<class TList, auto TElement>
constexpr int IndexOf1 = NSListDetail::IndexOf1Impl<TList, TElement>::value;
//--------------------------------------------------------------------------------
// IndicesOf
//--------------------------------------------------------------------------------

namespace NSListDetail {

template<class TList, auto TElement, int TStart = 0>
struct IndicesOfImpl {
  static_assert(isList<TList>,
                "First argument of IndicesOf MUST be an element list!");
};

template<template<auto...> class TList, auto TElement1, auto... TElements,
         auto TElement, int TStart>
struct IndicesOfImpl<TList<TElement1, TElements...>, TElement, TStart> {
private:
  using TailList =
      typename IndicesOfImpl<TList<TElements...>, TElement, TStart + 1>::type;

public:
  using type = IfElse<(TElement1 == TElement), Merge2<TList<TStart>, TailList>,
                      TailList>;
};
template<template<auto...> class TList, auto TElement, int TStart>
struct IndicesOfImpl<TList<>, TElement, TStart> {
  using type = TList<>;
};

} // namespace NSListDetail

template<class TList, auto TElement>
using IndicesOf = typename NSListDetail::IndicesOfImpl<TList, TElement>::type;
//--------------------------------------------------------------------------------
// Contains
//--------------------------------------------------------------------------------

namespace NSListDetail {
template<class TList, auto TElement>
struct ContainsImpl {
  static_assert(isList<TList>,
                "First argument of Contains MUST be an element list!");
};
template<template<auto...> class TList, auto... TElements, auto TElement>
struct ContainsImpl<TList<TElements...>, TElement> {
  static constexpr bool value = IndexOf1<TList<TElements...>, TElement> != -1;
};
} // namespace NSListDetail

template<class TList, auto TElement>
constexpr bool Contains = NSListDetail::ContainsImpl<TList, TElement>::value;
//--------------------------------------------------------------------------------
// Erase1
//--------------------------------------------------------------------------------

namespace NSListDetail {

template<class TList, auto TElement>
struct Erase1Impl {
  static_assert(isList<TList>,
                "First argument of Erase1 MUST be an element list!");
};

template<template<auto...> class TList, auto TElement1, auto... TElements,
         auto TElement>
struct Erase1Impl<TList<TElement1, TElements...>, TElement> {
  using type =
      IfElse<(TElement1 == TElement), TList<TElements...>,
             Prepend1<TElement1, typename Erase1Impl<TList<TElements...>,
                                                     TElement>::type>>;
};

template<template<auto...> class TList, auto TElement>
struct Erase1Impl<TList<>, TElement> {
  using type = TList<>;
};
} // namespace NSListDetail

template<class TList, auto TElement>
using Erase1 = typename NSListDetail::Erase1Impl<TList, TElement>::type;
//--------------------------------------------------------------------------------
// EraseAll
//--------------------------------------------------------------------------------

namespace NSListDetail {
template<class TList, auto TElement>
struct EraseAllImpl {
  static_assert(isList<TList>,
                "First argument of EraseAll MUST be an element list!");
};

template<template<auto...> class TList, auto TElement1, auto... TElements,
         auto TElement>
struct EraseAllImpl<TList<TElement1, TElements...>, TElement> {
private:
  using Tail = typename EraseAllImpl<TList<TElements...>, TElement>::type;

public:
  using type = IfElse<(TElement1 == TElement), Tail, Prepend1<TElement1, Tail>>;
};

template<template<auto...> class TList, auto TElement>
struct EraseAllImpl<TList<>, TElement> {
  using type = TList<>;
};

} // namespace NSListDetail

template<class TList, auto TElement>
using EraseAll = typename NSListDetail::EraseAllImpl<TList, TElement>::type;
//--------------------------------------------------------------------------------
// NoDuplicates
//--------------------------------------------------------------------------------

namespace NSListDetail {

template<class TList>
struct NoDuplicatesImpl {
  static_assert(isList<TList>,
                "Argument of NoDuplicates MUST be an element list!");
};

template<template<auto...> class TList, auto TElement1, auto... TElements>
struct NoDuplicatesImpl<TList<TElement1, TElements...>> {
private:
  using GoodTail = typename NoDuplicatesImpl<TList<TElements...>>::type;
  using TailWithoutHead = Erase1<GoodTail, TElement1>;

public:
  using type = Prepend1<TElement1, TailWithoutHead>;
};

template<template<auto...> class TList>
struct NoDuplicatesImpl<TList<>> {
  using type = TList<>;
};

} // namespace NSListDetail

template<class TList>
using NoDuplicates = typename NSListDetail::NoDuplicatesImpl<TList>::type;
//--------------------------------------------------------------------------------
// Replace1
//--------------------------------------------------------------------------------

namespace NSListDetail {

template<class TList, auto TReplace, auto TReplaceWith>
struct Replace1Impl {
  static_assert(isList<TList>,
                "First argument of Replace1 MUST be an element list!");
};

template<template<auto...> class TList, auto TElement1, auto... TElements,
         auto TReplace, auto TReplaceWith>
struct Replace1Impl<TList<TElement1, TElements...>, TReplace, TReplaceWith> {
  using type = IfElse<
      (TElement1 == TReplace), TList<TReplaceWith, TElements...>,
      Prepend1<TElement1, typename Replace1Impl<TList<TElements...>, TReplace,
                                                TReplaceWith>::type>>;
};
template<template<auto...> class TList, auto TReplace, auto TReplaceWith>
struct Replace1Impl<TList<>, TReplace, TReplaceWith> {
  using type = TList<>;
};

} // namespace NSListDetail

template<class TList, auto TReplace, auto TReplaceWith>
using Replace1 =
    typename NSListDetail::Replace1Impl<TList, TReplace, TReplaceWith>::type;
//--------------------------------------------------------------------------------
// ReplaceAll
//--------------------------------------------------------------------------------

namespace NSListDetail {

template<class TList, auto TReplace, auto TReplaceWith>
struct ReplaceAllImpl {
  static_assert(isList<TList>,
                "First argument of ReplaceAll MUST be an element list!");
};

template<template<auto...> class TList, auto TElement1, auto... TElements,
         auto TReplace, auto TReplaceWith>
struct ReplaceAllImpl<TList<TElement1, TElements...>, TReplace, TReplaceWith> {
private:
  using Head =
      IfElse<(TElement1 == TReplace), TList<TReplaceWith>, TList<TElement1>>;
  using Tail = typename ReplaceAllImpl<TList<TElements...>, TReplace,
                                       TReplaceWith>::type;

public:
  using type = Merge2<Head, Tail>;
};

template<template<auto...> class TList, auto TReplace, auto TReplaceWith>
struct ReplaceAllImpl<TList<>, TReplace, TReplaceWith> {
  using type = TList<>;
};

} // namespace NSListDetail

template<class TList, auto TReplace, auto TReplaceWith>
using ReplaceAll =
    typename NSListDetail::ReplaceAllImpl<TList, TReplace, TReplaceWith>::type;
//--------------------------------------------------------------------------------
// Map
//--------------------------------------------------------------------------------

namespace NSListDetail {

template<auto TF, class TList>
struct MapImpl {
  static_assert(isList<TList>,
                "Second argument of Map MUST be an element list!");
};

template<auto TF, template<auto...> class TList, auto... TElements>
struct MapImpl<TF, TList<TElements...>> {
  using type = TList<TF(TElements)...>;
};

template<template<auto> class TF, class TList>
struct MapTImpl {
  static_assert(isList<TList>,
                "Second argument of Map MUST be an element list!");
};

template<template<auto> class TF, template<auto...> class TList,
         auto... TElements>
struct MapTImpl<TF, TList<TElements...>> {
  using type = TList<TF<TElements>::value...>;
};

} // namespace NSListDetail

template<auto TF, class TList>
using Map = typename NSListDetail::MapImpl<TF, TList>::type;

template<template<auto> class TF, class TList>
using MapT = typename NSListDetail::MapTImpl<TF, TList>::type;
//--------------------------------------------------------------------------------
// FoldL
//--------------------------------------------------------------------------------

namespace NSListDetail {
template<auto TBin, class TList>
struct FoldLImpl {
  static_assert(isList<TList>,
                "Second argument of FoldL MUST be an element list!");
};

template<template<auto...> class TList, auto TElement1, auto TElement2,
         auto... TElements, auto TBin>
struct FoldLImpl<TBin, TList<TElement1, TElement2, TElements...>> {
private:
  static constexpr auto head = TBin(TElement1, TElement2);

public:
  static constexpr auto value =
      FoldLImpl<TBin, TList<head, TElements...>>::value;
};

template<template<auto...> class TList, auto TElement1, auto TBin>
struct FoldLImpl<TBin, TList<TElement1>> {
  static constexpr auto value = TElement1;
};

template<template<auto...> class TList, auto TBin>
struct FoldLImpl<TBin, TList<>> {
  static_assert(Size<TList<>> > 0,
                "Second argument of FoldL MUST be non-empty element list!");
};

template<template<auto, auto> class TBin, class TList>
struct FoldLTImpl {
  static_assert(isList<TList>,
                "Second argument of FoldLT MUST be an element list!");
};

template<template<auto...> class TList, auto TElement1, auto TElement2,
         auto... TElements, template<auto, auto> class TBin>
struct FoldLTImpl<TBin, TList<TElement1, TElement2, TElements...>> {
private:
  static constexpr auto head = TBin<TElement1, TElement2>::value;

public:
  static constexpr auto value =
      FoldLTImpl<TBin, TList<head, TElements...>>::value;
};

template<template<auto...> class TList, auto TElement1,
         template<auto, auto> class TBin>
struct FoldLTImpl<TBin, TList<TElement1>> {
  static constexpr auto value = TElement1;
};

template<template<auto...> class TList, template<auto, auto> class TBin>
struct FoldLTImpl<TBin, TList<>> {
  static_assert(Size<TList<>> > 0,
                "Second argument of FoldLT MUST be non-empty element list!");
};
} // namespace NSListDetail

template<auto TBin, class TList>
constexpr auto FoldL = NSListDetail::FoldLImpl<TBin, TList>::value;

template<auto TBin, auto TElement, class TList>
constexpr auto FoldL0 = FoldL<TBin, PushBack<TList, TElement>>;

template<template<auto, auto> class TBin, class TList>
constexpr auto FoldLT = NSListDetail::FoldLTImpl<TBin, TList>::value;

template<template<auto, auto> class TBin, auto TElement, class TList>
constexpr auto FoldLT0 = FoldLT<TBin, PushBack<TList, TElement>>;
//--------------------------------------------------------------------------------
// FoldR
//--------------------------------------------------------------------------------

namespace NSListDetail {
template<auto TBin, class TList>
struct FoldRImpl {
  static_assert(isList<TList>,
                "Second argument of FoldR MUST be an element list!");
};

template<template<auto...> class TList, auto TElement1, auto TElement2,
         auto... TElements, auto TBin>
struct FoldRImpl<TBin, TList<TElement1, TElement2, TElements...>> {
private:
  static constexpr auto tail =
      FoldRImpl<TBin, TList<TElement2, TElements...>>::value;

public:
  static constexpr auto value = TBin(TElement1, tail);
};

template<template<auto...> class TList, auto TElement1, auto TBin>
struct FoldRImpl<TBin, TList<TElement1>> {
  static constexpr auto value = TElement1;
};

template<template<auto...> class TList, auto TBin>
struct FoldRImpl<TBin, TList<>> {
  static_assert(Size<TList<>> > 0,
                "Second argument of FoldR MUST be non-empty element list!");
};

template<template<auto, auto> class TBin, class TList>
struct FoldRTImpl {
  static_assert(isList<TList>,
                "Second argument of FoldRT MUST be an element list!");
};

template<template<auto...> class TList, auto TElement1, auto TElement2,
         auto... TElements, template<auto, auto> class TBin>
struct FoldRTImpl<TBin, TList<TElement1, TElement2, TElements...>> {
private:
  static constexpr auto tail =
      FoldRTImpl<TBin, TList<TElement2, TElements...>>::value;

public:
  static constexpr auto value = TBin<TElement1, tail>::value;
};

template<template<auto...> class TList, auto TElement1,
         template<auto, auto> class TBin>
struct FoldRTImpl<TBin, TList<TElement1>> {
  static constexpr auto value = TElement1;
};

template<template<auto...> class TList, template<auto, auto> class TBin>
struct FoldRTImpl<TBin, TList<>> {
  static_assert(Size<TList<>> > 0,
                "Second argument of FoldRT MUST be non-empty element list!");
};
} // namespace NSListDetail

template<auto TBin, class TList>
constexpr auto FoldR = NSListDetail::FoldRImpl<TBin, TList>::value;

template<auto TBin, auto TElement, class TList>
constexpr auto FoldR0 = FoldR<TBin, PushBack<TList, TElement>>;

template<template<auto, auto> class TBin, class TList>
constexpr auto FoldRT = NSListDetail::FoldRTImpl<TBin, TList>::value;

template<template<auto, auto> class TBin, auto TElement, class TList>
constexpr auto FoldRT0 = FoldRT<TBin, PushBack<TList, TElement>>;
////--------------------------------------------------------------------------------
//// PowerSet
////--------------------------------------------------------------------------------

// namespace NSListDetail {

// namespace NSTypeContainerDetail {

// template<template<class> class TF, class TList>
// struct MapTImpl {};

// template<template<class> class TF, template<class...> class TList,
//         class... TTypes>
// struct MapTImpl<TF, TList<TTypes...>> {
//  using type = TList<TF<TTypes>...>;
//};
//} // namespace NSTypeContainerDetail

// template<template<class> class TF, class TList>
// using MapT = typename NSTypeContainerDetail::MapTImpl<TF, TList>::type;

// namespace NSTypeContainerDetail {

// template<class T1, class T2>
// struct Merge2TImpl {};

// template<template<class...> class TList, class... TTypes1, class... TTypes2>
// struct Merge2TImpl<TList<TTypes1...>, TList<TTypes2...>> {
//  using type = TList<TTypes1..., TTypes2...>;
//};
//} // namespace NSTypeContainerDetail

// template<class T1, class T2>
// using Merge2T = typename NSTypeContainerDetail::Merge2TImpl<T1, T2>::type;

// template<class TList>
// struct PowerSetImpl {
//  static_assert(isList<TList>,
//                "Argument of PowerSet MUST be an element container!");
//};

// template<class Type, template<class, Type...> class TList, Type TElement,
//         Type... TElements>
// struct PowerSetImpl<TList<Type, TElement, TElements...>> {
// private:
//  using TailPowerSet = typename PowerSetImpl<TList<Type, TElements...>>::type;

//  template<class T>
//  using AddHeader = Prepend1<TElement, T>;

//  using HeadWithOthers = MapT<AddHeader, TailPowerSet>;

// public:
//  using type = Merge2T<HeadWithOthers, TailPowerSet>;
//};

// template<class Type, template<class, Type...> class TList>
// struct PowerSetImpl<TList<Type>> {
//  using type = ListT<TList<Type>>;
//};
//} // namespace NSListDetail

// template<class TList>
// using PowerSet = typename NSListDetail::PowerSetImpl<TList>::type;
////--------------------------------------------------------------------------------
//// PairSet
////--------------------------------------------------------------------------------

// namespace NSListDetail {

// template<class TList>
// struct PairSetImpl {
//  static_assert(isList<TList>,
//                "Argument of PairSet MUST be an element container!");
//};

// template<class Type, template<class, Type...> class TList, Type
// TElement,
//         Type... TElements>
// struct PairSetImpl<TList<Type, TElement, TElements...>> {
// private:
//  using TailPairs = typename PairSetImpl<TList<Type,
//  TElements...>>::type;

//  template<class T>
//  using AddHeadFront = Prepend1<TElement, T>;

//  using HeadListPairs =
//      MapT<AddHeadFront,
//           ListT<TList<Type, TElement>, TList<Type, TElements>...>>;

//  template<class T>
//  using AddHeadBack = Append<T, TElement>;

//  using TailHeadPairs =
//      MapT<AddHeadBack, ListT<TList<Type, TElements>...>>;

// public:
//  using type = Merge2T<Merge2T<HeadListPairs, TailHeadPairs>, TailPairs>;
//};

// template<class Type, template<class, Type...> class TList>
// struct PairSetImpl<TList<Type>> {
//  using type = ListT<>;
//};
//} // namespace NSListDetail

// template<class TList>
// using PairSet =
//    typename NSListDetail::PairSetImpl<TList>::type;
////--------------------------------------------------------------------------------
//// SymPairSet
////--------------------------------------------------------------------------------

// namespace NSListDetail {

// template<class TList>
// struct SymPairSetImpl {
//  static_assert(isList<TList>,
//                "Argument of SymPairSet MUST be an element container!");
//};

// template<class Type, template<class, Type...> class TList, Type
// TElement,
//         Type... TElements>
// struct SymPairSetImpl<TList<Type, TElement, TElements...>> {
// private:
//  using SymTailPairs =
//      typename SymPairSetImpl<TList<Type, TElements...>>::type;

//  template<class T>
//  using AddHeadFront = Prepend1<TElement, T>;

//  using HeadWithTail =
//      MapT<AddHeadFront,
//           ListT<TList<Type, TElement>, TList<Type, TElements>...>>;

// public:
//  using type = Merge2T<HeadWithTail, SymTailPairs>;
//};

// template<class Type, template<class, Type...> class TList>
// struct SymPairSetImpl<TList<Type>> {
//  using type = ListT<>;
//};

//} // namespace NSListDetail

// template<class TList>
// using SymPairSet =
//    typename NSListDetail::SymPairSetImpl<TList>::type;
} // namespace AL
} // namespace NSLibrary
