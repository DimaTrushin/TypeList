#ifndef TYPELIST_H
#define TYPELIST_H

#include "NullType.h"

#include <type_traits>

namespace NSLibrary {
//--------------------------------------------------------------------------------
// TypeSeq
//--------------------------------------------------------------------------------

template<class... TTypes>
struct TypeSeq {};

//--------------------------------------------------------------------------------
// TypeList
//--------------------------------------------------------------------------------
// Empty TypeList is always NullType
// Non empty TypeList always has a non NullType Head
//--------------------------------------------------------------------------------

template<class THead, class TTail>
struct TypeList {
  using Head = THead;
  using Tail = TTail;
};

using EmptyTypeList = NullType;
//--------------------------------------------------------------------------------

namespace TL {
//--------------------------------------------------------------------------------
// And
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {

template<bool... TConds>
struct AndImpl;

template<>
struct AndImpl<> {
  static constexpr bool value = true;
};

template<bool TCond1, bool... TConds>
struct AndImpl<TCond1, TConds...> {
  static constexpr bool value = TCond1 && AndImpl<TConds...>::value;
};
} // namespace NSTypeListDetail

template<bool... TConds>
constexpr bool And = NSTypeListDetail::AndImpl<TConds...>::value;
//--------------------------------------------------------------------------------
// Or
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {

template<bool... TConds>
struct OrImpl;

template<>
struct OrImpl<> {
  static constexpr bool value = false;
};

template<bool TCond1, bool... TConds>
struct OrImpl<TCond1, TConds...> {
  static constexpr bool value = TCond1 || OrImpl<TConds...>::value;
};
} // namespace NSTypeListDetail

template<bool... TConds>
constexpr bool Or = NSTypeListDetail::OrImpl<TConds...>::value;
//--------------------------------------------------------------------------------
// isTypeList
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {
template<class TType>
struct isTypeListImpl {
  static constexpr bool value = false;
};

template<>
struct isTypeListImpl<NullType> {
  static constexpr bool value = true;
};

template<class THead, class TTail>
struct isTypeListImpl<TypeList<THead, TTail>> {
  static constexpr bool value = true;
};
} // namespace NSTypeListDetail

template<class TType>
constexpr bool isTypeList = NSTypeListDetail::isTypeListImpl<TType>::value;

template<class... TType>
constexpr bool areAllTypeLists = And<isTypeList<TType>...>;

template<class... TType>
constexpr bool isAtLeastOneTypeList = Or<isTypeList<TType>...>;
//--------------------------------------------------------------------------------
// isTypeSeq
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {
template<class TType>
struct isTypeSeqImpl {
  static constexpr bool value = false;
};

template<class... TTypes>
struct isTypeSeqImpl<TypeSeq<TTypes...>> {
  static constexpr bool value = true;
};
} // namespace NSTypeListDetail

template<class TType>
constexpr bool isTypeSeq = NSTypeListDetail::isTypeSeqImpl<TType>::value;

template<class... TType>
constexpr bool areAllTypeSeqs = And<isTypeSeq<TType>...>;

template<class... TType>
constexpr bool isAtLeastOneTypeSeq = Or<isTypeSeq<TType>...>;
//--------------------------------------------------------------------------------
// MakeTypeList
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {
template<class... TTypes>
struct MakeTypeListImpl;

template<class TType, class... TTypes>
struct MakeTypeListImpl<TType, TTypes...> {
  using Result = TypeList<TType, typename MakeTypeListImpl<TTypes...>::Result>;
};

template<class TType>
struct MakeTypeListImpl<TType> {
  using Result = TypeList<TType, NullType>;
};

template<>
struct MakeTypeListImpl<> {
  using Result = EmptyTypeList;
};
} // namespace NSTypeListDetail

template<class... TTypes>
using MakeTypeList =
    typename NSTypeListDetail::MakeTypeListImpl<TTypes...>::Result;
//--------------------------------------------------------------------------------
// MakeTypeListN
//--------------------------------------------------------------------------------
// Make a TypeList populated with TSize copies of the same type TType
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {
template<class TType, unsigned int TSize>
struct MakeTypeListNImpl {
  using Result =
      TypeList<TType, typename MakeTypeListNImpl<TType, TSize - 1>::Result>;
};

template<class TType>
struct MakeTypeListNImpl<TType, 0> {
  using Result = EmptyTypeList;
};
} // namespace NSTypeListDetail

template<class TType, unsigned int TSize>
using MakeTypeListN =
    typename NSTypeListDetail::MakeTypeListNImpl<TType, TSize>::Result;
//--------------------------------------------------------------------------------
// Seq2List
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {

template<class TTypeSeq>
struct Seq2ListImpl {
  static_assert(isTypeSeq<TTypeSeq>, "Argument of Seq2List MUST be TypeSeq!");
};

template<class... TTypes>
struct Seq2ListImpl<TypeSeq<TTypes...>> {
  using Result = MakeTypeList<TTypes...>;
};
} // namespace NSTypeListDetail

template<class TTypeSeq>
using Seq2List = typename NSTypeListDetail::Seq2ListImpl<TTypeSeq>::Result;
//--------------------------------------------------------------------------------
// MergeSeq
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {
template<class TSeq1, class TSeq2>
struct MergeSeqImpl {
  static_assert(areAllTypeSeqs<TSeq1, TSeq2>,
                "Arguments of MergeSeq MUST be TypeSeq!");
};

template<class... TTypes1, class... TTypes2>
struct MergeSeqImpl<TypeSeq<TTypes1...>, TypeSeq<TTypes2...>> {
  using Result = TypeSeq<TTypes1..., TTypes2...>;
};
} // namespace NSTypeListDetail

template<class TSeq1, class TSeq2>
using MergeSeq = typename NSTypeListDetail::MergeSeqImpl<TSeq1, TSeq2>::Result;
//--------------------------------------------------------------------------------
// List2Seq
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {
template<class TList>
struct List2SeqImpl {
  static_assert(isTypeList<TList>, "Argument of List2Seq MUST be TypeList!");
};

template<>
struct List2SeqImpl<NullType> {
  using Result = TypeSeq<>;
};

template<class THead, class TTail>
struct List2SeqImpl<TypeList<THead, TTail>> {
  using Result = MergeSeq<TypeSeq<THead>, typename List2SeqImpl<TTail>::Result>;
};
} // namespace NSTypeListDetail

template<class TList>
using List2Seq = typename NSTypeListDetail::List2SeqImpl<TList>::Result;
//--------------------------------------------------------------------------------
// MakeTypeSeqN
//--------------------------------------------------------------------------------
// Make a TypeSeq populated with TSize copies of the same type TType
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {
template<class TType, unsigned int TSize>
struct MakeTypeSeqNImpl {
  using Result = List2Seq<MakeTypeListN<TType, TSize>>;
};
} // namespace NSTypeListDetail

template<class TType, unsigned int TSize>
using MakeTypeSeqN =
    typename NSTypeListDetail::MakeTypeSeqNImpl<TType, TSize>::Result;
//--------------------------------------------------------------------------------
// Length
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {
template<class TList>
struct LengthImpl {
  static_assert(isTypeList<TList>, "Argument of Length MUST be TypeList!");
};

template<>
struct LengthImpl<NullType> {
  static constexpr int value = 0;
};

template<class THead, class TTail>
struct LengthImpl<TypeList<THead, TTail>> {
  static constexpr int value = 1 + LengthImpl<TTail>::value;
};
} // namespace NSTypeListDetail

template<class TList>
constexpr int Length = NSTypeListDetail::LengthImpl<TList>::value;
//--------------------------------------------------------------------------------
// isEmpty
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {
template<class TList>
struct isEmptyImpl {
  static_assert(isTypeList<TList>, "Argument of isEmpty MUST be TypeList!");
};

template<>
struct isEmptyImpl<NullType> {
  static constexpr bool value = true;
};

template<class THead, class TTail>
struct isEmptyImpl<TypeList<THead, TTail>> {
  static constexpr bool value = false;
};
} // namespace NSTypeListDetail

template<class TList>
constexpr bool isEmpty = NSTypeListDetail::isEmptyImpl<TList>::value;
//--------------------------------------------------------------------------------
// TypeAt
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {
template<class TList, unsigned int TIndex>
struct TypeAtImpl {
  static_assert(isTypeList<TList>,
                "First Argument of TypeAt MUST be TypeList!");
};

template<unsigned int TIndex>
struct TypeAtImpl<NullType, TIndex> {
  static_assert(TIndex < 0, "Index of TypeAt is out of bounds!");
};

template<class THead, class TTail>
struct TypeAtImpl<TypeList<THead, TTail>, 0> {
  using Result = THead;
};

template<class THead, class TTail, unsigned int TIndex>
struct TypeAtImpl<TypeList<THead, TTail>, TIndex> {
  using Result = typename TypeAtImpl<TTail, TIndex - 1>::Result;
};
} // namespace NSTypeListDetail

template<class TList, unsigned int TIndex>
using TypeAt = typename NSTypeListDetail::TypeAtImpl<TList, TIndex>::Result;
//--------------------------------------------------------------------------------
// IndexOf
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {
template<class TList, class TType>
struct IndexOfImpl {
  static_assert(isTypeList<TList>,
                "First Argument of IndexOf MUST be TypeList!");
};

template<class TType>
struct IndexOfImpl<NullType, TType> {
  static constexpr int value = -1;
};

template<class TType, class TTail>
struct IndexOfImpl<TypeList<TType, TTail>, TType> {
  static constexpr int value = 0;
};

template<class THead, class TTail, class TType>
struct IndexOfImpl<TypeList<THead, TTail>, TType> {
private:
  static constexpr int temp = IndexOfImpl<TTail, TType>::value;

public:
  static constexpr int value = (temp == -1 ? -1 : 1 + temp);
};
} // namespace NSTypeListDetail

template<class TList, class TType>
constexpr int IndexOf = NSTypeListDetail::IndexOfImpl<TList, TType>::value;
//--------------------------------------------------------------------------------
// Contains
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {
template<class TList, class TType>
struct ContainsImpl {
  static_assert(isTypeList<TList>,
                "First Argument of Contains MUST be TypeList!");
};

template<class TType>
struct ContainsImpl<NullType, TType> {
  static constexpr bool value = false;
};

template<class THead, class TTail, class TType>
struct ContainsImpl<TypeList<THead, TTail>, TType> {
  static constexpr bool value = IndexOf<TypeList<THead, TTail>, TType> != -1;
};
} // namespace NSTypeListDetail

template<class TList, class TType>
constexpr bool Contains = NSTypeListDetail::ContainsImpl<TList, TType>::value;
//--------------------------------------------------------------------------------
// Append
//--------------------------------------------------------------------------------
// Merges two TypeLists
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {
template<class TList1, class TList2,
         bool areLists = areAllTypeLists<TList1, TList2>>
struct AppendImpl {
  static_assert(areLists, "All Arguments of Append MUST be TypeList!");
};

template<class TList2>
struct AppendImpl<NullType, TList2, true> {
  using Result = TList2;
};

template<class THead, class TTail, class TList2>
struct AppendImpl<TypeList<THead, TTail>, TList2, true> {
  using Result = TypeList<THead, typename AppendImpl<TTail, TList2>::Result>;
};
} // namespace NSTypeListDetail

template<class TList, class TType>
using Append = typename NSTypeListDetail::AppendImpl<TList, TType>::Result;
//--------------------------------------------------------------------------------
// Merge
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {

template<bool areAllLists, class... TLists>
struct MergeImpl {
  static_assert(areAllLists, "All Arguments of Merge MUST be TypeList!");
};

template<>
struct MergeImpl<true> {
  using Result = NullType;
};

template<class TList>
struct MergeImpl<true, TList> {
  using Result = TList;
};

template<class TList1, class... TLists>
struct MergeImpl<true, TList1, TLists...> {
  using Result = Append<TList1, typename MergeImpl<true, TLists...>::Result>;
};
} // namespace NSTypeListDetail

template<class... TLists>
using Merge = typename NSTypeListDetail::MergeImpl<areAllTypeLists<TLists...>,
                                                   TLists...>::Result;

//--------------------------------------------------------------------------------
// PushFront
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {

template<class TList, class TType, bool isList = isTypeList<TList>>
struct PushFrontImpl {
  static_assert(isList, "First Argument of PushFront MUST be TypeList!");
};

template<class TList, class TType>
struct PushFrontImpl<TList, TType, true> {
  using Result = TypeList<TType, TList>;
};
} // namespace NSTypeListDetail

template<class TList, class TType>
using PushFront =
    typename NSTypeListDetail::PushFrontImpl<TList, TType>::Result;
//--------------------------------------------------------------------------------
// PushBack
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {

template<class TList, class TType, bool isList = isTypeList<TList>>
struct PushBackImpl {
  static_assert(isList, "First Argument of PushBack MUST be TypeList!");
};

template<class TList, class TType>
struct PushBackImpl<TList, TType, true> {
  using Result = Append<TList, MakeTypeList<TType>>;
};
} // namespace NSTypeListDetail

template<class TList, class TType>
using PushBack = typename NSTypeListDetail::PushBackImpl<TList, TType>::Result;
//--------------------------------------------------------------------------------
// Erase
//--------------------------------------------------------------------------------
// Erase first entry of a type if any
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {
template<class TList, class TType>
struct EraseImpl {
  static_assert(isTypeList<TList>, "First Argument of Erase MUST be TypeList!");
};

template<class TType>
struct EraseImpl<NullType, TType> {
  using Result = NullType;
};

template<class TType, class TTail>
struct EraseImpl<TypeList<TType, TTail>, TType> {
  using Result = TTail;
};

template<class THead, class TTail, class TType>
struct EraseImpl<TypeList<THead, TTail>, TType> {
  using Result = TypeList<THead, typename EraseImpl<TTail, TType>::Result>;
};
} // namespace NSTypeListDetail

template<class TList, class TType>
using Erase = typename NSTypeListDetail::EraseImpl<TList, TType>::Result;
//--------------------------------------------------------------------------------
// EraseAll
//--------------------------------------------------------------------------------
// Erase all entries of a type
//--------------------------------------------------------------------------------
namespace NSTypeListDetail {
template<class TList, class TType>
struct EraseAllImpl {
  static_assert(isTypeList<TList>,
                "First Argument of EraseAll MUST be TypeList!");
};

template<class TType>
struct EraseAllImpl<NullType, TType> {
  using Result = NullType;
};

template<class TType, class TTail>
struct EraseAllImpl<TypeList<TType, TTail>, TType> {
  using Result = typename EraseAllImpl<TTail, TType>::Result;
};

template<class THead, class TTail, class TType>
struct EraseAllImpl<TypeList<THead, TTail>, TType> {
  using Result = TypeList<THead, typename EraseAllImpl<TTail, TType>::Result>;
};
} // namespace NSTypeListDetail

template<class TList, class TType>
using EraseAll = typename NSTypeListDetail::EraseAllImpl<TList, TType>::Result;
//--------------------------------------------------------------------------------
// NoDuplicates
//--------------------------------------------------------------------------------
namespace NSTypeListDetail {
template<class TList>
struct NoDuplicatesImpl {
  static_assert(isTypeList<TList>,
                "Argument of NoDuplicates MUST be TypeList!");
};

template<>
struct NoDuplicatesImpl<NullType> {
  using Result = NullType;
};

template<class THead, class TTail>
struct NoDuplicatesImpl<TypeList<THead, TTail>> {
private:
  using GoodTail = typename NoDuplicatesImpl<TTail>::Result;
  using GoodTailWithoutHead = Erase<GoodTail, THead>;

public:
  using Result = TypeList<THead, GoodTailWithoutHead>;
};
} // namespace NSTypeListDetail

template<class TList>
using NoDuplicates = typename NSTypeListDetail::NoDuplicatesImpl<TList>::Result;
//--------------------------------------------------------------------------------
// Replace
//--------------------------------------------------------------------------------
// Replace first entry of TToReplace with TToReplaceWith
//--------------------------------------------------------------------------------
namespace NSTypeListDetail {
template<class TList, class TToReplace, class TToReplaceWith>
struct ReplaceImpl {
  static_assert(isTypeList<TList>,
                "First Argument of Replace MUST be TypeList!");
};

template<class TToReplace, class TToReplaceWith>
struct ReplaceImpl<NullType, TToReplace, TToReplaceWith> {
  using Result = NullType;
};

template<class TToReplace, class TTail, class TToReplaceWith>
struct ReplaceImpl<TypeList<TToReplace, TTail>, TToReplace, TToReplaceWith> {
  using Result = TypeList<TToReplaceWith, TTail>;
};

template<class THead, class TTail, class TToReplace, class TToReplaceWith>
struct ReplaceImpl<TypeList<THead, TTail>, TToReplace, TToReplaceWith> {
  using Result =
      TypeList<THead,
               typename ReplaceImpl<TTail, TToReplace, TToReplaceWith>::Result>;
};
} // namespace NSTypeListDetail

template<class TList, class TToReplace, class TToReplaceWith>
using Replace = typename NSTypeListDetail::ReplaceImpl<TList, TToReplace,
                                                       TToReplaceWith>::Result;
//--------------------------------------------------------------------------------
// ReplaceAll
//--------------------------------------------------------------------------------
// Replace all entries of TToReplace with TToReplaceWith
//--------------------------------------------------------------------------------
namespace NSTypeListDetail {
template<class TList, class TToReplace, class TToReplaceWith>
struct ReplaceAllImpl {
  static_assert(isTypeList<TList>,
                "First Argument of ReplaceAll MUST be TypeList!");
};

template<class TToReplace, class TToReplaceWith>
struct ReplaceAllImpl<NullType, TToReplace, TToReplaceWith> {
  using Result = NullType;
};

template<class TToReplace, class TTail, class TToReplaceWith>
struct ReplaceAllImpl<TypeList<TToReplace, TTail>, TToReplace, TToReplaceWith> {
  using Result =
      TypeList<TToReplaceWith, typename ReplaceAllImpl<TTail, TToReplace,
                                                       TToReplaceWith>::Result>;
};

template<class THead, class TTail, class TToReplace, class TToReplaceWith>
struct ReplaceAllImpl<TypeList<THead, TTail>, TToReplace, TToReplaceWith> {
  using Result =
      TypeList<THead, typename ReplaceAllImpl<TTail, TToReplace,
                                              TToReplaceWith>::Result>;
};
} // namespace NSTypeListDetail

template<class TList, class TToReplace, class TToReplaceWith>
using ReplaceAll =
    typename NSTypeListDetail::ReplaceAllImpl<TList, TToReplace,
                                              TToReplaceWith>::Result;
//--------------------------------------------------------------------------------
// Map
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {

template<template<class> class TF, class TList>
struct MapImpl {
  static_assert(isTypeList<TList>, "Second Argument of Map MUST be TypeList!");
};

template<template<class> class TF>
struct MapImpl<TF, NullType> {
  using Result = NullType;
};

template<template<class> class TF, class THead, class TTail>
struct MapImpl<TF, TypeList<THead, TTail>> {
  using Result = TypeList<TF<THead>, typename MapImpl<TF, TTail>::Result>;
};

template<template<class> class TF, class THead>
struct MapImpl<TF, TypeList<THead, NullType>> {
  using Result = TypeList<TF<THead>, NullType>;
};
} // namespace NSTypeListDetail

template<template<class> class TF, class TList>
using Map = typename NSTypeListDetail::MapImpl<TF, TList>::Result;
//--------------------------------------------------------------------------------
// PowerSet
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {

template<class TList>
struct PowerSetImpl;

template<>
struct PowerSetImpl<NullType> {
  using Result = TypeList<NullType, NullType>;
};

template<class THead, class TTail>
struct PowerSetImpl<TypeList<THead, TTail>> {
private:
  using TailPowerSet = typename PowerSetImpl<TTail>::Result;

  template<class TList>
  struct AddHeadHelper {
    using Result = PushFront<TList, THead>;
  };
  template<class T>
  using AddHeader = typename AddHeadHelper<T>::Result;

  using HeadWithOthers = Map<AddHeader, TailPowerSet>;

public:
  using Result = Append<HeadWithOthers, TailPowerSet>;
};
} // namespace NSTypeListDetail

template<class TList>
using PowerSet = typename NSTypeListDetail::PowerSetImpl<TList>::Result;
//--------------------------------------------------------------------------------
// PairSet
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {

template<class TList, bool isList = isTypeList<TList>>
struct PairSetImpl {
  static_assert(isList, "Argument of PairSet MUST be TypeList!");
};

template<>
struct PairSetImpl<NullType, true> {
  using Result = NullType;
};

template<class THead, class TTail>
struct PairSetImpl<TypeList<THead, TTail>, true> {
private:
  using TailPairs = typename PairSetImpl<TTail>::Result;

  template<class TType>
  struct AddHeadFrontHelper {
    using Result = MakeTypeList<THead, TType>;
  };
  template<class T>
  using AddHeadFront = typename AddHeadFrontHelper<T>::Result;

  using HeadListPairs = Map<AddHeadFront, TypeList<THead, TTail>>;

  template<class TType>
  struct AddHeadBackHelper {
    using Result = MakeTypeList<TType, THead>;
  };
  template<class T>
  using AddHeadBack = typename AddHeadBackHelper<T>::Result;

  using TailHeadPairs = Map<AddHeadBack, TTail>;

public:
  using Result = Merge<HeadListPairs, TailHeadPairs, TailPairs>;
};
} // namespace NSTypeListDetail

template<class TList>
using PairSet = typename NSTypeListDetail::PairSetImpl<TList>::Result;
//--------------------------------------------------------------------------------
// SymPairSet
//--------------------------------------------------------------------------------

namespace NSTypeListDetail {

template<class TList, bool isList = isTypeList<TList>>
struct SymPairSetImpl {
  static_assert(isList, "Argument of SymPairSet MUST by TypeList!");
};

template<>
struct SymPairSetImpl<NullType, true> {
  using Result = NullType;
};

template<class THead, class TTail>
struct SymPairSetImpl<TypeList<THead, TTail>, true> {
private:
  using SymTailPairs = typename SymPairSetImpl<TTail, true>::Result;

  template<class TType>
  struct AddHeadFrontHelper {
    using Result = MakeTypeList<THead, TType>;
  };
  template<class T>
  using AddHeadFront = typename AddHeadFrontHelper<T>::Result;

  using HeadWithTail = Map<AddHeadFront, TypeList<THead, TTail>>;

public:
  using Result = Append<HeadWithTail, SymTailPairs>;
};
} // namespace NSTypeListDetail

template<class TList>
using SymPairSet = typename NSTypeListDetail::SymPairSetImpl<TList>::Result;
//--------------------------------------------------------------------------------
// Print
//--------------------------------------------------------------------------------
// Prints a List or a Sequence as a error message
//--------------------------------------------------------------------------------

namespace Msg {
template<class... T>
struct TypeSeq;

template<class... T>
struct TypeList;
} // namespace Msg

namespace NSTypeListDetail {
template<class TFlag, class... T>
struct PrintImpl : Msg::TypeList<T...> {};

template<class TSeq>
struct PrintSeq {
  static_assert(isTypeSeq<TSeq>, "Argument of PrintSeq MUST be TypeSeq!");
};

template<class... TTypes>
struct PrintSeq<TypeSeq<TTypes...>> : Msg::TypeSeq<TTypes...> {};

template<class TSeq>
struct PrintSeqAsList;

template<class... TTypes>
struct PrintSeqAsList<TypeSeq<TTypes...>> : Msg::TypeList<TTypes...> {};

template<class TList, class TFlag = void>
struct PrintList {
  static_assert(isTypeList<TList>, "Argument of PrintList MUST by TypeList!");
};

template<class THead, class TTail>
struct PrintList<TypeList<THead, TTail>, void>
    : PrintSeqAsList<TL::List2Seq<TypeList<THead, TTail>>> {};

template<class TFlag>
struct PrintList<NullType, TFlag> : PrintImpl<TFlag> {};
} // namespace NSTypeListDetail

template<class TSeq>
using PrintSeq = NSTypeListDetail::PrintSeq<TSeq>;

template<class TList>
using PrintList = NSTypeListDetail::PrintList<TList>;
//--------------------------------------------------------------------------------
} // namespace TL
} // namespace NSLibrary
#endif // TYPELIST_H
