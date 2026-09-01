#pragma once

#include "Lists.h"

namespace ext {
namespace MTL {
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
// Pair, List
//--------------------------------------------------------------------------------

template<class K, class V>
struct Pair {
  using Key = K;
  using Value = V;
};

using TL::List;
//--------------------------------------------------------------------------------
// isList
//--------------------------------------------------------------------------------

namespace detail {
template<class TList>
struct isListImpl : Bool_t<false> {};

template<template<class...> class TList, class... Ks, class... Vs>
struct isListImpl<TList<TList<Ks, Vs>...>> : Bool_t<true> {};
} // namespace detail

template<class TList>
struct isList_t : detail::isListImpl<TList> {};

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
                "The first argument of EmptyLike MUST be a Map of types!");
};

template<template<class...> class TList, class... Ks, class... Vs>
struct EmptyLikeImpl<TList<TList<Ks, Vs>...>> {
  using type = TList<>;
};
} // namespace detail

template<class TList>
struct EmptyLike_t : detail::EmptyLikeImpl<TList> {};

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

template<template<class...> class TList, class... K1s, class... V1s,
         class... K2s, class... V2s>
struct areSame2ListsImpl<TList<TList<K1s, V1s>...>, TList<TList<K2s, V2s>...>>
    : Bool_t<true> {};

} // namespace detail

template<class TList1, class TList2>
struct areSame2Lists_t : detail::areSame2ListsImpl<TList1, TList2> {};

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

template<template<class...> class TList, class... Ks, class... Vs>
struct areSameListsImpl<TList<TList<Ks, Vs>...>> : Bool_t<true> {};

template<>
struct areSameListsImpl<> : Bool_t<true> {};
} // namespace detail

template<class... TLists>
struct areSameLists_t : detail::areSameListsImpl<TLists...> {};

template<class... TLists>
constexpr bool areSameLists = areSameLists_t<TLists...>::value;

template<class... WLists>
struct areSameLists_w : areSameLists_t<typename WLists::type...> {};

template<class... WLists>
constexpr bool areSameLists_u = areSameLists_w<WLists...>::value;
//--------------------------------------------------------------------------------
// ListTemplate
//--------------------------------------------------------------------------------

using TL::ListTemplate_t;
using TL::ListTemplate_w;
//--------------------------------------------------------------------------------
// Convert
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, template<class...> class TList1>
struct ConvertImpl {
  static_assert(isList<TList>,
                "The first argument of Convert MUST be a map of types!");
};

template<template<class...> class TList, class... Ks, class... Vs,
         template<class...> class TList1>
struct ConvertImpl<TList<TList<Ks, Vs>...>, TList1> {
  using type = TList1<TList1<Ks, Vs>...>;
};
} // namespace detail

template<class TList, template<class...> class TList1>
struct Convert_t : detail::ConvertImpl<TList, TList1> {};

template<class TList, template<class...> class TList1>
using Convert = typename Convert_t<TList, TList1>::type;

template<class WList, class WList1>
struct Convert_w : Convert_t<typename WList::type, WList1::template type> {};

template<class WList, class WList1>
using Convert_u = typename Convert_w<WList, WList1>::type;

template<class TList>
struct ConvertToList_t : Convert_t<TList, TL::List> {};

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

using TL::Size;
using TL::Size_t;
using TL::Size_u;
using TL::Size_w;
//--------------------------------------------------------------------------------
// isEmpty
//--------------------------------------------------------------------------------

using TL::isEmpty;
using TL::isEmpty_t;
using TL::isEmpty_u;
using TL::isEmpty_w;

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

template<template<class...> class TList, class K1, class... Ks, class V1,
         class... Vs>
struct FrontImpl<TList<TList<K1, V1>, TList<Ks, Vs>...>, true> {
  using type = V1;
};
} // namespace detail

template<class TList>
struct Front_t : detail::FrontImpl<TList> {};

template<class TList>
using Front = typename Front_t<TList>::type;

template<class WList>
struct Front_w : Front_t<typename WList::type> {};

template<class WList>
using Front_u = typename Front_w<WList>::type;
//--------------------------------------------------------------------------------
// Reverse
//--------------------------------------------------------------------------------

using TL::Reverse;
using TL::Reverse_t;
using TL::Reverse_u;
using TL::Reverse_w;
//--------------------------------------------------------------------------------
// Back
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isNonEmptyList<TList>>
struct BackImpl {
  static_assert(isList<TList>, "The argument of Back MUST be a map of types!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The argument of Back MUST be non-empty!");
};

template<class TList>
struct BackImpl<TList, true> {
  using type = Front<Reverse<TList>>;
};
} // namespace detail

template<class TList>
struct Back_t : detail::BackImpl<TList> {};

template<class TList>
using Back = typename Back_t<TList>::type;

template<class WList>
struct Back_w : Back_t<typename WList::type> {};

template<class WList>
using Back_u = typename Back_w<WList>::type;
//--------------------------------------------------------------------------------
// PopFront1
//--------------------------------------------------------------------------------

using TL::PopFront1;
using TL::PopFront1_t;
using TL::PopFront1_u;
using TL::PopFront1_w;
//--------------------------------------------------------------------------------
// PopFront
//--------------------------------------------------------------------------------

using TL::PopFront;
using TL::PopFront_t;
using TL::PopFront_u;
using TL::PopFront_w;
//--------------------------------------------------------------------------------
// Keys
//--------------------------------------------------------------------------------

namespace detail {
template<class TList>
struct KeysImpl {
  static_assert(isList<TList>,
                "The first argument of Keys MUST be a map of types!");
};

template<template<class...> class TList, class... Ks, class... Vs>
struct KeysImpl<TList<TList<Ks, Vs>...>> {
  using type = TList<Ks...>;
};
} // namespace detail

template<class TList>
struct Keys_t : detail::KeysImpl<TList> {};

template<class TList>
using Keys = typename Keys_t<TList>::type;

template<class WList>
struct Keys_w : Keys_t<typename WList::type> {};

template<class WList>
using Keys_u = typename Keys_w<WList>::type;
//--------------------------------------------------------------------------------
// Values
//--------------------------------------------------------------------------------

namespace detail {
template<class TList>
struct ValuesImpl {
  static_assert(isList<TList>,
                "The first argument of Values MUST be a map of types!");
};

template<template<class...> class TList, class... Ks, class... Vs>
struct ValuesImpl<TList<TList<Ks, Vs>...>> {
  using type = TList<Vs...>;
};
} // namespace detail

template<class TList>
struct Values_t : detail::ValuesImpl<TList> {};

template<class TList>
using Values = typename Values_t<TList>::type;

template<class WList>
struct Values_w : Values_t<typename WList::type> {};

template<class WList>
using Values_u = typename Values_w<WList>::type;
//--------------------------------------------------------------------------------
// PopBack1
//--------------------------------------------------------------------------------

using TL::PopBack1;
using TL::PopBack1_t;
using TL::PopBack1_u;
using TL::PopBack1_w;
//--------------------------------------------------------------------------------
// PopBack
//--------------------------------------------------------------------------------

using TL::PopBack;
using TL::PopBack_t;
using TL::PopBack_u;
using TL::PopBack_w;
//--------------------------------------------------------------------------------
// Count
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class Key, bool isCorrect = isList<TList>>
struct CountImpl {
  static_assert(isList<TList>,
                "The first argument of Count MUST be a map of types!");
};

template<class TList, class Key>
struct CountImpl<TList, Key, true> : TL::Count_t<Keys<TList>, Key> {};
} // namespace detail

template<class TList, class Key>
struct Count_t : detail::CountImpl<TList, Key> {};

template<class TList, class Key>
constexpr int Count = Count_t<TList, Key>::value;

template<class WList, class WKey>
struct Count_w : Count_t<typename WList::type, typename WKey::type> {};

template<class WList, class WKey>
constexpr int Count_u = Count_w<WList, WKey>::value;
//--------------------------------------------------------------------------------
// Contains
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class Key, bool isCorrect = isList<TList>>
struct ContainsImpl {
  static_assert(isList<TList>,
                "The first argument of Contains MUST be a map of types!");
};

template<class TList, class Key>
struct ContainsImpl<TList, Key, true> : TL::Contains_t<Keys<TList>, Key> {};
} // namespace detail

template<class TList, class Key>
struct Contains_t : detail::ContainsImpl<TList, Key> {};

template<class TList, class Key>
constexpr bool Contains = Contains_t<TList, Key>::value;

template<class WList, class WKey>
struct Contains_w : Contains_t<typename WList::type, typename WKey::type> {};

template<class WList, class WKey>
constexpr bool Contains_u = Contains_w<WList, WKey>::value;
//--------------------------------------------------------------------------------
// At
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class Key>
struct AtCheckImpl : isList_t<TList> {};

template<class TList, class Key>
constexpr bool AtCheck = AtCheckImpl<TList, Key>::value;

template<class TList, class Key, bool isCorrect = AtCheck<TList, Key>>
struct AtImpl {
  static_assert(isList<TList>,
                "The first argument of At MUST be a map with types!");
};

template<class TList, class Key>
struct AtImpl<TList, Key, true> {
  static constexpr int ind = TL::IndexOfFirst<Keys<TList>, Key>;
  using type =
      IfElse_u<ind == -1, EmptyLike_t<TList>, TL::At_t<Values<TList>, ind>>;
};
} // namespace detail

template<class TList, class Key>
struct At_t : detail::AtImpl<TList, Key> {};

template<class TList, class Key>
using At = typename At_t<TList, Key>::type;

template<class WList, class WIndex>
struct At_w : At_t<typename WList::type, typename WIndex::type> {};

template<class WList, class WIndex>
using At_u = typename At_w<WList, WIndex>::type;
//--------------------------------------------------------------------------------
// Erase
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class Key, bool isCorrect = isList<TList>>
struct EraseImpl {
  static_assert(isList<TList>,
                "First argument of EraseAll MUST be a map of types!");
};

template<class TList, class Key>
struct EraseImpl<TList, Key, true> {
  static constexpr int ind = TL::IndexOfFirst<Keys<TList>, Key>;
  using type = IfElse_u<ind == -1, Type_t<TList>, TL::Erase1At_t<TList, ind>>;
};
} // namespace detail

template<class TList, class Key>
struct Erase_t : detail::EraseImpl<TList, Key> {};

template<class TList, class Key>
using Erase = typename Erase_t<TList, Key>::type;

template<class WList, class WKey>
struct Erase_w : Erase_t<typename WList::type, typename WKey::type> {};

template<class WList, class WKey>
using Erase_u = typename Erase_w<WList, WKey>::type;
//--------------------------------------------------------------------------------
// Append = Push
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class Key, class Value, bool isCorrect = isList<TList>>
struct AppendImpl {
  static_assert(isList<TList>,
                "First argument of EraseAll MUST be a map of types!");
};

template<class TList, class Key, class Value>
struct AppendImpl<TList, Key, Value, true> {
private:
  using Pair0 = TL::List<Key, Value>;
  using Pair1 = TL::ConvertLike<Pair0, TList>;

public:
  using type = IfElse<Contains<TList, Key>, TList, TL::Append<TList, Pair1>>;
};
} // namespace detail

template<class TList, class Key, class Value>
struct Append_t : detail::AppendImpl<TList, Key, Value> {};

template<class TList, class Key, class Value>
using Append = typename Append_t<TList, Key, Value>::type;

template<class TList, class WKey, class WValue>
struct Append_w : Append_t<TList, typename WKey::type, typename WValue::type> {
};

template<class TList, class WKey, class WValue>
using Append_u = typename Append_w<TList, WKey, WValue>::type;

template<class TList, class Key, class Value>
struct Push_t : detail::AppendImpl<TList, Key, Value> {};

template<class TList, class Key, class Value>
using Push = typename Push_t<TList, Key, Value>::type;

template<class TList, class WKey, class WValue>
struct Push_w : Push_t<TList, typename WKey::type, typename WValue::type> {};

template<class TList, class WKey, class WValue>
using Push_u = typename Push_w<TList, WKey, WValue>::type;
//--------------------------------------------------------------------------------
// Set
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class Key, class Value, bool isCorrect = isList<TList>>
struct SetImpl {
  static_assert(isList<TList>,
                "The first argument of EraseAll MUST be a map of types!");
};
template<class TList, class Key, class Value>
struct SetImpl<TList, Key, Value, true> {
  template<class List1, class Key1, class Value1>
  struct SetExisting_t {
    static constexpr int ind = TL::IndexOfFirst<Keys<List1>, Key1>;
    using Head = TL::Head<List1, ind>;
    using Tail = TL::PopFront<List1, ind + 1>;

    using Pair0 = TL::List<Key1, Value1>;
    using Pair1 = TL::ConvertLike<Pair0, List1>;
    using Middle = TL::ConvertLike<TL::List<Pair1>, List1>;
    using type = TL::Merge<Head, Middle, Tail>;
  };
  using type = IfElse_u<Contains<TList, Key>, SetExisting_t<TList, Key, Value>,
                        Append_t<TList, Key, Value>>;
};
} // namespace detail

template<class TList, class Key, class Value>
struct Set_t : detail::SetImpl<TList, Key, Value> {};

template<class TList, class Key, class Value>
using Set = typename Set_t<TList, Key, Value>::type;

template<class WList, class WKey, class WValue>
struct Set_w
    : Set_t<typename WList::type, typename WKey::type, typename WValue::type> {
};

template<class WList, class WKey, class WValue>
using Set_u = typename Set_w<WList, WKey, WValue>::type;
//--------------------------------------------------------------------------------
// Slice
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class KList,
         bool isCorrect = (isList<TList> && TL::isList<KList>)>
struct SliceImpl {
  static_assert(isList<TList>,
                "The first argument of EraseAll MUST be a map of types!");
  static_assert(TL::isList<KList>,
                "The second argument of EraseAll MUST be a type list!");
};

template<class TList, class KList>
struct SliceImpl<TList, KList, true> {
  using TKList = TL::ConvertLike<KList, TList>;
  template<class Key>
  struct ExtractExisting {
    static constexpr int ind = TL::IndexOfFirst<Keys<TList>, Key>;
    using type = TL::Slice<TList, EL::List<int, ind>>;
  };
  template<class Key>
  struct Extract_t {
    using type = IfElse_u<Contains<TList, Key>, ExtractExisting<Key>,
                          TL::EmptyLike_t<TList>>;
  };
  template<class Key>
  using Extract = typename Extract_t<Key>::type;
  using type = TL::Merge<TL::Map<Extract, TKList>>;
};
} // namespace detail

template<class TList, class KList>
struct Slice_t : detail::SliceImpl<TList, KList> {};

template<class TList, class KList>
using Slice = typename Slice_t<TList, KList>::type;

template<class WList, class WKList>
struct Slice_w : Slice_t<typename WList::type, typename WKList::type> {};

template<class WList, class WKList>
using Slice_u = typename Slice_w<WList, WKList>::type;
} // namespace MTL
} // namespace ext
