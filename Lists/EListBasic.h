#pragma once

#include "LContainers.h"
#include "Logic.h"
#include "Values.h"

#include <array>
#include <cstddef>
#include <limits>
#include <type_traits>
#include <utility>

namespace ext {
namespace EL {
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
// isList
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct isListImpl : Bool_t<false> {};

template<class T, template<class U, U...> class TList, T... Es>
struct isListImpl<TList<T, Es...>> : Bool_t<true> {};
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

template<class TList, class T>
struct EmptyLikeImpl {
  static_assert(fast::isList<TList>,
                "The first argument of EmptyLike MUST be an element list!");
  using type = void;
};

template<template<class U, U...> class TList, class R, R... Es, class T>
struct EmptyLikeImpl<TList<R, Es...>, T> {
  using type = TList<T>;
};
} // namespace detail

namespace fast {
template<class TList, class T>
struct EmptyLike_t : detail::EmptyLikeImpl<TList, T> {};

template<class TList, class T>
using EmptyLike = typename EmptyLike_t<TList, T>::type;

template<class WList, class WT>
struct EmptyLike_w : EmptyLike_t<typename WList::type, typename WT::type> {};

template<class WList, class WT>
using EmptyLike_u = typename EmptyLike_w<WList, WT>::type;
} // namespace fast

template<class TList, class T>
struct EmptyLike_t : detail::EmptyLikeImpl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
using EmptyLike = typename EmptyLike_t<TList, T>::type;

template<class WList, class WT>
struct EmptyLike_w : EmptyLike_t<typename WList::type, typename WT::type> {};

template<class WList, class WT>
using EmptyLike_u = typename EmptyLike_w<WList, WT>::type;
//--------------------------------------------------------------------------------
// areSame2Lists
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct areSame2ListsImpl : Bool_t<false> {};

template<template<class U, U...> class TList, class T1, T1... E1s, class T2,
         T2... E2s>
struct areSame2ListsImpl<TList<T1, E1s...>, TList<T2, E2s...>> : Bool_t<true> {
};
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

template<template<class U, U...> class TList>
struct ListKind;

struct NoListKind;

template<class T>
struct ListKindOf {
  using type = NoListKind;
};

template<template<class U, U...> class TList, class T, T... Es>
struct ListKindOf<TList<T, Es...>> {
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
// areSameType
//--------------------------------------------------------------------------------

namespace detail {

template<auto... Es>
struct areSameTypeImpl : Bool_t<false> {};

template<auto E, auto... Es>
struct areSameTypeImpl<E, Es...>
    : Bool_t<And<EXT_IS_SAME(decltype(E), decltype(Es))...>> {};

template<auto E>
struct areSameTypeImpl<E> : Bool_t<true> {};

template<>
struct areSameTypeImpl<> : Bool_t<true> {};

} // namespace detail

namespace fast {
template<auto... Es>
using areSameType_t = detail::areSameTypeImpl<Es...>;

template<auto... Es>
constexpr bool areSameType = areSameType_t<Es...>::value;

template<class... Ws>
struct areSameType_w : areSameType_t<Ws::value...> {};

template<class... Ws>
constexpr bool areSameType_u = areSameType_w<Ws...>::value;
} // namespace fast

template<auto... Es>
using areSameType_t = detail::areSameTypeImpl<Es...>;

template<auto... Es>
constexpr bool areSameType = areSameType_t<Es...>::value;

template<class... Ws>
struct areSameType_w : areSameType_t<Ws::value...> {};

template<class... Ws>
constexpr bool areSameType_u = areSameType_w<Ws...>::value;
//--------------------------------------------------------------------------------
// TypeOf
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct TypeOfImpl {
  static_assert(fast::isList<TList>,
                "The argument of TypeOf MUST be an element list!");
  using type = void;
};

template<class T, template<class U, U...> class TList, T... Es>
struct TypeOfImpl<TList<T, Es...>> {
  using type = T;
};
} // namespace detail

namespace fast {
template<class TList>
struct TypeOf_t : detail::TypeOfImpl<TList> {};

template<class TList>
using TypeOf = typename TypeOf_t<TList>::type;

template<class WList>
struct TypeOf_w : TypeOf_t<typename WList::type> {};

template<class WList>
using TypeOf_u = typename TypeOf_w<WList>::type;
} // namespace fast

template<class TList>
struct TypeOf_t : detail::TypeOfImpl<std::remove_cv_t<TList>> {};

template<class TList>
using TypeOf = typename TypeOf_t<TList>::type;

template<class WList>
struct TypeOf_w : TypeOf_t<typename WList::type> {};

template<class WList>
using TypeOf_u = typename TypeOf_w<WList>::type;
//--------------------------------------------------------------------------------
// ListTemplate
//--------------------------------------------------------------------------------

namespace detail {
template<class TList>
struct ListTemplateImpl {
  static_assert(fast::isList<TList>,
                "The argument of ListTemplate MUST be an element list!");
};

template<template<class U, U...> class TList, class T, T... Es>
struct ListTemplateImpl<TList<T, Es...>> {
  template<class U, U... Ns>
  using type = TList<U, Ns...>;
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

template<class TList, template<class U, U...> class TNewList>
struct ConvertImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Convert MUST be an element list!");
  using type = void;
};

template<class T, template<class U, U...> class TList, T... Es,
         template<class S, S...> class TList1>
struct ConvertImpl<TList<T, Es...>, TList1> {
  using type = TList1<T, Es...>;
};

struct ListConverter {
  template<class T, T... Es>
  using type = List<T, Es...>;
};
} // namespace detail

namespace fast {
template<class TList, template<class U, U...> class TList1 = List>
struct Convert_t : detail::ConvertImpl<TList, TList1> {};

template<class TList, template<class U, U...> class TList1 = List>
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

template<class TList, template<class U, U...> class TList1 = List>
struct Convert_t : detail::ConvertImpl<std::remove_cv_t<TList>, TList1> {};

template<class TList, template<class U, U...> class TList1 = List>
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
                "The first argument of ConvertLike MUST be an element list!");
  static_assert(fast::isList<NList>,
                "The second argument of ConvertLike MUST be an element list!");
  using type = void;
};

template<template<class U, U...> class TList, class T1, T1... Es1,
         template<class U, U...> class NList, class T2, T2... Es2>
struct ConvertLikeImpl<TList<T1, Es1...>, NList<T2, Es2...>> {
  using type = NList<T1, Es1...>;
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
template<class TList, class T, T... Es>
struct MakeLikeImpl {
  static_assert(fast::isList<TList>,
                "The first argument of MakeLike MUST be an element list!");
  using type = void;
};

template<class R, template<class U, U...> class TList, R... Dummy, class T,
         T... Es>
struct MakeLikeImpl<TList<R, Dummy...>, T, Es...> {
  using type = TList<T, Es...>;
};
} // namespace detail

namespace fast {
template<class TList, class T, T... Es>
struct MakeLike_t : detail::MakeLikeImpl<TList, T, Es...> {};

template<class TList, class T, T... Es>
using MakeLike = typename MakeLike_t<TList, T, Es...>::type;

template<class WList, class WT, class... WEs>
struct MakeLike_w
    : MakeLike_t<typename WList::type, typename WT::type, WEs::value...> {};

template<class WList, class WT, class... WEs>
using MakeLike_u = typename MakeLike_w<WList, WT, WEs...>::type;
} // namespace fast

template<class TList, class T, T... Es>
struct MakeLike_t : detail::MakeLikeImpl<std::remove_cv_t<TList>, T, Es...> {};

template<class TList, class T, T... Es>
using MakeLike = typename MakeLike_t<TList, T, Es...>::type;

template<class WList, class WT, class... WEs>
struct MakeLike_w
    : MakeLike_t<typename WList::type, typename WT::type, WEs::value...> {};

template<class WList, class WT, class... WEs>
using MakeLike_u = typename MakeLike_w<WList, WT, WEs...>::type;
//--------------------------------------------------------------------------------
// Size
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct SizeImpl {
  static_assert(fast::isList<TList>,
                "The argument of Size MUST be an element list!");
};

template<class T, template<class U, U...> class TList, T... Es>
struct SizeImpl<TList<T, Es...>> : Int_t<sizeof...(Es)> {};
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
                "The argument of isEmpty MUST be an element list!");
};

template<class T, template<class U, U...> class TList, T... Es>
struct isEmptyImpl<TList<T, Es...>> : Bool_t<(sizeof...(Es) == 0)> {};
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
                "The argument of Front MUST be an element list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The argument of Front MUST be non-empty!");
};

template<class T, template<class U, U...> class TList, T E1, T... Es>
struct FrontImpl<TList<T, E1, Es...>> : Value_t<T, E1> {};
} // namespace detail

namespace fast {
template<class TList>
struct Front_t : detail::FrontImpl<TList> {};

template<class TList>
constexpr auto Front = Front_t<TList>::value;

template<class WList>
struct Front_w : Front_t<typename WList::type> {};

template<class WList>
constexpr auto Front_u = Front_w<WList>::value;
} // namespace fast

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
struct PopFront1Impl {
  static_assert(fast::isList<TList>,
                "The argument of PopFront1 MUST be an element list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The argument of PopFront1 MUST be non-empty!");
  using type = void;
};

template<class T, template<class U, U...> class TList, T E1, T... Es>
struct PopFront1Impl<TList<T, E1, Es...>> {
  using type = TList<T, Es...>;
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

// Not specialized on the pack, so that a check does not deduce it again.
template<class TList, auto E, bool isList = fast::isList<TList>>
struct ListAndElementCheckImpl : Bool_t<false> {};

template<class TList, auto E>
struct ListAndElementCheckImpl<TList, E, true>
    : Bool_t<EXT_IS_SAME(fast::TypeOf<TList>, decltype(E))> {};

template<class TList, auto E>
constexpr bool ListAndElementCheck = ListAndElementCheckImpl<TList, E>::value;

template<class TList, auto... Es>
struct ListAndElementsCheckImpl
    : Bool_t<And<ListAndElementCheck<TList, Es>...>> {};

template<class TList, auto... Es>
constexpr bool ListAndElementsCheck =
    ListAndElementsCheckImpl<TList, Es...>::value;

template<auto... Es>
struct TypeOfFirstImpl;

template<class Type, Type T, auto... Es>
struct TypeOfFirstImpl<T, Es...> {
  using type = Type;
};

template<>
struct TypeOfFirstImpl<> {
  using type = void;
};

template<auto... Es>
struct TypeOfFirst_t : TypeOfFirstImpl<Es...> {};

template<auto... Es>
using TypeOfFirst = typename TypeOfFirst_t<Es...>::type;

template<class TList, auto... Es>
struct AppendImpl {
  static_assert(
      fast::isList<TList>,
      "The first argument of Append/PushBack MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, fast::areSameType_t<Es...>>,
      "The appended elements in Append/PushBack MUST be of the same type!");
  static_assert(
      Imply_u<And_w<fast::isList_t<TList>, fast::areSameType_t<Es...>>,
              areSame2_w<fast::TypeOf_t<TList>, TypeOfFirst_t<Es...>>>,
      "The appended elements in Append/PushBack MUST have the same "
      "type as the elements of the element list!");
  using type = void;
};

template<class T, template<class U, U...> class TList, T... Es, T... E1s>
struct AppendImpl<TList<T, Es...>, E1s...> {
  using type = TList<T, Es..., E1s...>;
};
} // namespace detail

namespace fast {
template<class TList, auto... Es>
struct Append_t : detail::AppendImpl<TList, Es...> {};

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
} // namespace fast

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
// Prepend1 = PushFront1
//--------------------------------------------------------------------------------

namespace detail {

template<auto E, class TList>
struct Prepend1Impl {
  static_assert(fast::isList<TList>,
                "The second argument of Prepend1/PushFront1 "
                "MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, fast::TypeOf_t<TList>>>,
      "The type of the first argument of Prepend1/PushFront1 MUST be the same "
      "as the type of the elements of the list!");
  using type = void;
};

template<class T, template<class U, U...> class TList, T E, T... Es>
struct Prepend1Impl<E, TList<T, Es...>> {
  using type = TList<T, E, Es...>;
};
} // namespace detail

namespace fast {
template<auto E, class TList>
struct Prepend1_t : detail::Prepend1Impl<E, TList> {};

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
} // namespace fast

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
  static_assert(
      fast::isList<TList>,
      "The first argument of Prepend/PushFront MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, areSameType_t<Es...>>,
      "The prepended elements in Prepend/PushFront MUST be of the same type!");

  static_assert(
      Imply_u<And_w<fast::isList_t<TList>, fast::areSameType_t<Es...>>,
              areSame2_w<fast::TypeOf_t<TList>, TypeOfFirst_t<Es...>>>,
      "The prepended elements in Prepend/PushFront MUST have the same "
      "type as the elements of the element list!");
  using type = void;
};

template<class T, template<class U, U...> class TList, T... Es, T... E1s>
struct PrependImpl<TList<T, Es...>, E1s...> {
  using type = TList<T, E1s..., Es...>;
};
} // namespace detail

namespace fast {
template<class TList, auto... Es>
struct Prepend_t : detail::PrependImpl<TList, Es...> {};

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
} // namespace fast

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
  static_assert(fast::isList<TList1>,
                "The first argument of Merge2 MUST be an element list!");
  static_assert(fast::isList<TList2>,
                "The second argument of Merge2 MUST be an element list!");
  static_assert(Imply_u<And_w<fast::isList_t<TList1>, fast::isList_t<TList2>>,
                        fast::areSame2Lists_t<TList1, TList2>>,
                "The first and second arguments of Merge2 MUST use "
                "the same list template!");
  static_assert(
      Imply_u<And_w<fast::isList_t<TList1>, fast::isList_t<TList2>>,
              areSame2_w<fast::TypeOf_t<TList1>, fast::TypeOf_t<TList2>>>,
      "The types of the elements in the lists in Merge2 MUST be the same!");
  using type = void;
};

template<class T, template<class U, U...> class TList, T... E1s, T... E2s>
struct Merge2Impl<TList<T, E1s...>, TList<T, E2s...>> {
  using type = TList<T, E1s..., E2s...>;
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

template<auto TF, class T>
struct ReturnTypeFImpl {
  using type = decltype(TF(std::declval<T>()));
};
template<auto TF, class T>
using ReturnTypeF = typename ReturnTypeFImpl<TF, T>::type;

template<auto TF, class TList>
struct MapFImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Map MUST be an element list!");
  using type = void;
};

template<auto TF, class T, template<class U, U...> class TList, T... Es>
struct MapFImpl<TF, TList<T, Es...>> {
  using type = TList<ReturnTypeF<TF, T>, TF(Es)...>;
};

template<template<auto> class TF, class TList>
struct MapTImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Map MUST be an element list!");
  using type = void;
};

template<template<auto> class TF, class T, template<class U, U...> class TList>
struct MapTImpl<TF, TList<T>> {
  // There is no way to pass a dummy to the template parameter, this is the best
  // try among all possible ones
  using type = TList<std::remove_cvref_t<decltype(TF<T{}>::value)>>;
};

template<template<auto> class TF, class T, template<class U, U...> class TList,
         T E0, T... Es>
struct MapTImpl<TF, TList<T, E0, Es...>> {
  using type = TList<std::remove_cvref_t<decltype(TF<E0>::value)>,
                     TF<E0>::value, TF<Es>::value...>;
};

template<class T, class TF>
struct ReturnTypeCImpl {
  using type = decltype(TF()(std::declval<T>()));
};

template<class T, class TF>
using ReturnTypeC = typename ReturnTypeCImpl<T, TF>::type;

template<class TF, class TList>
struct MapCImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Map MUST be an element list!");
  using type = void;
};

template<class TF, class T, template<class U, U...> class TList, T... Es>
struct MapCImpl<TF, TList<T, Es...>> {
  using type = TList<ReturnTypeC<T, TF>, TF()(Es)...>;
};

} // namespace detail

namespace fast {
template<auto TF, class TList>
struct MapF_t : detail::MapFImpl<TF, TList> {};

template<auto TF, class TList>
using MapF = typename MapF_t<TF, TList>::type;

template<class WF, class WList>
struct MapF_w : MapF_t<WF::value, typename WList::type> {};

template<class WF, class WList>
using MapF_u = typename MapF_w<WF, WList>::type;

template<template<auto> class TF, class TList>
struct MapT_t : detail::MapTImpl<TF, TList> {};

template<template<auto> class TF, class TList>
using MapT = typename MapT_t<TF, TList>::type;

template<class WF, class WList>
struct MapT_w : MapT_t<WF::template type, typename WList::type> {};

template<class WF, class WList>
using MapT_u = typename MapT_w<WF, WList>::type;

template<class TF, class TList>
struct MapC_t : detail::MapCImpl<TF, TList> {};

template<class TF, class TList>
using MapC = typename MapC_t<TF, TList>::type;

template<class WF, class WList>
struct MapC_w : MapC_t<typename WF::type, typename WList::type> {};

template<class WF, class WList>
using MapC_u = typename MapC_w<WF, WList>::type;
} // namespace fast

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
// MakeList
//--------------------------------------------------------------------------------

namespace detail {

template<class T, T size>
using MakeIntSeq = fast::Convert<std::make_integer_sequence<T, size>, List>;

template<class T, T begin, T end, T step, class IList>
struct MakeSeqHelper {
  static_assert(false, "Internal error of MakeList!");
  using type = void;
};

template<class T, T begin, T end, T step, template<class U, U...> class IList,
         T... Es>
struct MakeSeqHelper<T, begin, end, step, IList<T, Es...>> {
  using type = List<T, begin + step * Es...>;
};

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
                "The step parameter of MakeList MUST be non-zero!");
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
  using Inds = MakeIntSeq<T, size>;
  using type = typename MakeSeqHelper<T, begin, end, step, Inds>::type;
};
} // namespace detail

namespace fast {
template<class T, T end>
struct MakeList0_t : Type_t<detail::MakeIntSeq<T, end>> {};

template<class T, T end>
using MakeList0 = detail::MakeIntSeq<T, end>;

template<class W, class Wend>
struct MakeList0_w : MakeList0_t<typename W::type, Wend::value> {};

template<class W, class Wend>
using MakeList0_u = typename MakeList0_w<W, Wend>::type;

template<class T, T begin, T end, T step = 1>
struct MakeList_t : detail::MakeSeqImpl<T, begin, end, step, true> {};

template<class T, T begin, T end, T step = 1>
using MakeList = typename MakeList_t<T, begin, end, step>::type;

template<class WT, class WBegin, class WEnd,
         class WStep = Value_t<typename WT::type, 1>>
struct MakeList_w
    : MakeList_t<typename WT::type, WBegin::value, WEnd::value, WStep::value> {
};

template<class WT, class WBegin, class WEnd,
         class WStep = Value_t<typename WT::type, 1>>
using MakeList_u = typename MakeList_w<WT, WBegin, WEnd, WStep>::type;
} // namespace fast

template<class T, T end>
struct MakeList0_t : Type_t<detail::MakeIntSeq<T, end>> {
  static_assert(end >= T{0},
                "The end parameter of MakeList0 MUST be non-negative!");
};

template<class T, T end>
using MakeList0 = typename MakeList0_t<T, end>::type;

template<class W, class Wend>
struct MakeList0_w : MakeList0_t<typename W::type, Wend::value> {
  static_assert(
      areSame2<typename W::type, std::remove_cv_t<decltype(Wend::value)>>,
      "The type argument of MakeList0 MUST be the type of the end "
      "value!");
};

template<class W, class Wend>
using MakeList0_u = typename MakeList0_w<W, Wend>::type;

template<class T, T begin, T end, T step = 1>
struct MakeList_t : detail::MakeSeqImpl<T, begin, end, step> {};

template<class T, T begin, T end, T step = 1>
using MakeList = typename MakeList_t<T, begin, end, step>::type;

template<class WT, class WBegin, class WEnd,
         class WStep = Value_t<typename WT::type, 1>>
struct MakeList_w
    : MakeList_t<typename WT::type, WBegin::value, WEnd::value, WStep::value> {
  static_assert(
      areSame<typename WT::type, std::remove_cv_t<decltype(WBegin::value)>,
              std::remove_cv_t<decltype(WEnd::value)>,
              std::remove_cv_t<decltype(WStep::value)>>,
      "The types of the elements of MakeList MUST be the same!");
};

template<class WT, class WBegin, class WEnd,
         class WStep = Value_t<typename WT::type, 1>>
using MakeList_u = typename MakeList_w<WT, WBegin, WEnd, WStep>::type;
//--------------------------------------------------------------------------------
// ValuesOf, SortedOf, Occurrences
//--------------------------------------------------------------------------------
// Instantiated once per list, so that a query on the list is evaluated by the
// constant evaluator. The elements are compared by ==, and the sortable ones
// are found by a binary search in SortedOf, the others by a loop over the
// values. A query is not a member template of a class specialized on the
// pack, so that it does not compare the pack.

namespace detail {

template<class TList>
struct ValuesOf;

template<class T, template<class U, U...> class TList, T... Es>
struct ValuesOf<TList<T, Es...>> {
  static constexpr std::array<T, sizeof...(Es)> values = {Es...};
};

template<class TList>
constexpr bool isOrderedList =
    Logic::detail::isTotallyOrdered<fast::TypeOf<TList>>;

template<class TList>
constexpr bool isSortableList = Logic::detail::isSortable<fast::TypeOf<TList>>;

template<class TList>
struct SortedOf {
  static constexpr auto entries =
      Logic::detail::sortedEntries(ValuesOf<TList>::values);
  static constexpr auto firstOccurrences =
      Logic::detail::firstOccurrences(entries);
};

template<class TList, auto E, bool isSortable = isSortableList<TList>>
struct Occurrences {
  static constexpr Logic::detail::Occurrence occurrence =
      Logic::detail::occurrenceOf(SortedOf<TList>::entries, E);
  static constexpr int count = occurrence.count;
  static constexpr int first = occurrence.first;
  static constexpr int last = occurrence.last;
};

template<class TList, auto E>
struct Occurrences<TList, E, false> {
  static constexpr int first =
      Logic::detail::indexOfFirstEqual(ValuesOf<TList>::values, E);
  static constexpr int count =
      first < 0 ? 0 : Logic::detail::countEqual(ValuesOf<TList>::values, E);
  static constexpr int last =
      first < 0 ? -1
                : Logic::detail::indexOfLastEqual(ValuesOf<TList>::values, E);
};

// The mask of the elements equal to no element before them. The list is a
// parameter in the queries, not rebuilt from the pack or named by an alias:
// gcc instantiates a template on a big list named by an alias in linear time.
template<class TList, class Indices, auto... Es>
struct FirstOccurrencesMask;

template<class TList, std::size_t... inds, auto... Es>
struct FirstOccurrencesMask<TList, std::index_sequence<inds...>, Es...> {
  static constexpr std::array<bool, sizeof...(Es) + 1> value = {
      !(0 <= Occurrences<TList, Es>::first &&
        Occurrences<TList, Es>::first < int(inds))...,
      false};
};

template<class TList>
struct FirstOccurrencesOf;

template<class T, template<class U, U...> class TList, T... Es>
struct FirstOccurrencesOf<TList<T, Es...>>
    : FirstOccurrencesMask<TList<T, Es...>,
                           std::make_index_sequence<sizeof...(Es)>, Es...> {};

template<class TList, bool isSortable = isSortableList<TList>>
constexpr bool areElementsUnique =
    Logic::detail::areUnique(SortedOf<TList>::entries);

template<class TList>
constexpr bool areElementsUnique<TList, false> =
    int(Logic::detail::countKept(FirstOccurrencesOf<TList>::value)) ==
    fast::Size<TList>;
} // namespace detail
//--------------------------------------------------------------------------------
// Count
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct CountImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Count MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, fast::TypeOf_t<TList>>>,
      "The second argument of Count MUST be of the same type as the elements "
      "of the list!");
};

template<class TList, auto E>
struct CountImpl<TList, E, true> {
  using value_type = int;
  static constexpr int value = Occurrences<TList, E>::count;
};
} // namespace detail

namespace fast {
template<class TList, auto E>
struct Count_t : detail::CountImpl<TList, E> {};

template<class TList, auto E>
constexpr int Count = Count_t<TList, E>::value;

template<class WList, class WE>
struct Count_w : Count_t<typename WList::type, WE::value> {};

template<class WList, class WE>
constexpr int Count_u = Count_w<WList, WE>::value;
} // namespace fast

template<class TList, auto E>
struct Count_t : detail::CountImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
constexpr int Count = Count_t<TList, E>::value;

template<class WList, class WE>
struct Count_w : Count_t<typename WList::type, WE::value> {};

template<class WList, class WE>
constexpr int Count_u = Count_w<WList, WE>::value;
//--------------------------------------------------------------------------------
// CountIf
//--------------------------------------------------------------------------------

namespace detail {
template<auto P, class TList>
struct CountIfFImpl {
  static_assert(fast::isList<TList>,
                "The second argument of CountIf MUST be an element list!");
};

template<auto P, class T, template<class U, U...> class TList, T... Es>
struct CountIfFImpl<P, TList<T, Es...>> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::countOf({false, bool(P(Es))...});
};

template<template<auto> class P, class TList>
struct CountIfTImpl {
  static_assert(fast::isList<TList>,
                "The second argument of CountIf MUST be an element list!");
};

template<template<auto> class P, class T, template<class U, U...> class TList,
         T... Es>
struct CountIfTImpl<P, TList<T, Es...>> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::countOf({false, bool(P<Es>::value)...});
};

template<class P, class TList>
struct CountIfCImpl {
  static_assert(fast::isList<TList>,
                "The second argument of CountIf MUST be an element list!");
};

template<class P, class T, template<class U, U...> class TList, T... Es>
struct CountIfCImpl<P, TList<T, Es...>> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::countOf({false, bool(P()(Es))...});
};
} // namespace detail

namespace fast {
template<auto P, class TList>
struct CountIfF_t : detail::CountIfFImpl<P, TList> {};

template<auto P, class TList>
constexpr int CountIfF = CountIfF_t<P, TList>::value;

template<class WP, class WList>
struct CountIfF_w : CountIfF_t<WP::value, typename WList::type> {};

template<class WP, class WList>
constexpr int CountIfF_u = CountIfF_w<WP, WList>::value;

template<template<auto> class P, class TList>
struct CountIfT_t : detail::CountIfTImpl<P, TList> {};

template<template<auto> class P, class TList>
constexpr int CountIfT = CountIfT_t<P, TList>::value;

template<class WP, class WList>
struct CountIfT_w : CountIfT_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr int CountIfT_u = CountIfT_w<WP, WList>::value;

template<class P, class TList>
struct CountIfC_t : detail::CountIfCImpl<P, TList> {};

template<class P, class TList>
constexpr int CountIfC = CountIfC_t<P, TList>::value;

template<class WP, class WList>
struct CountIfC_w : CountIfC_t<typename WP::type, typename WList::type> {};

template<class WP, class WList>
constexpr int CountIfC_u = CountIfC_w<WP, WList>::value;
} // namespace fast

template<auto P, class TList>
struct CountIfF_t : detail::CountIfFImpl<P, std::remove_cv_t<TList>> {};

template<auto P, class TList>
constexpr int CountIfF = CountIfF_t<P, TList>::value;

template<class WP, class WList>
struct CountIfF_w : CountIfF_t<WP::value, typename WList::type> {};

template<class WP, class WList>
constexpr int CountIfF_u = CountIfF_w<WP, WList>::value;

template<template<auto> class P, class TList>
struct CountIfT_t : detail::CountIfTImpl<P, std::remove_cv_t<TList>> {};

template<template<auto> class P, class TList>
constexpr int CountIfT = CountIfT_t<P, TList>::value;

template<class WP, class WList>
struct CountIfT_w : CountIfT_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr int CountIfT_u = CountIfT_w<WP, WList>::value;

template<class P, class TList>
struct CountIfC_t : detail::CountIfCImpl<P, std::remove_cv_t<TList>> {};

template<class P, class TList>
constexpr int CountIfC = CountIfC_t<P, TList>::value;

template<class WP, class WList>
struct CountIfC_w : CountIfC_t<typename WP::type, typename WList::type> {};

template<class WP, class WList>
constexpr int CountIfC_u = CountIfC_w<WP, WList>::value;
//--------------------------------------------------------------------------------
// Contains
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct ContainsImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Contains MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, fast::TypeOf_t<TList>>>,
      "The second argument of Contains MUST be of the same type as the "
      "elements of the list!");
};

template<class TList, auto E>
struct ContainsImpl<TList, E, true>
    : Bool_t<Occurrences<TList, E>::first >= 0> {};
} // namespace detail

namespace fast {
template<class TList, auto E>
struct Contains_t : detail::ContainsImpl<TList, E> {};

template<class TList, auto E>
constexpr bool Contains = Contains_t<TList, E>::value;

template<class WList, class WE>
struct Contains_w : Contains_t<typename WList::type, WE::value> {};

template<class WList, class WE>
constexpr bool Contains_u = Contains_w<WList, WE>::value;
} // namespace fast

template<class TList, auto E>
struct Contains_t : detail::ContainsImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
constexpr bool Contains = Contains_t<TList, E>::value;

template<class WList, class WE>
struct Contains_w : Contains_t<typename WList::type, WE::value> {};

template<class WList, class WE>
constexpr bool Contains_u = Contains_w<WList, WE>::value;
//--------------------------------------------------------------------------------
// hasNoDuplicates
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct hasNoDuplicatesImpl {
  static_assert(fast::isList<TList>,
                "The argument of hasNoDuplicates MUST be an element list!");
};

template<class T, template<class U, U...> class TList, T... Es>
struct hasNoDuplicatesImpl<TList<T, Es...>>
    : Bool_t<areElementsUnique<TList<T, Es...>>> {};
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
                "The first argument of ZipSame MUST be an element list!");
  static_assert(fast::isList<TList2>,
                "The second argument of ZipSame MUST be an element list!");
  static_assert(Imply_u<And_w<fast::isList_t<TList1>, fast::isList_t<TList2>>,
                        fast::areSame2Lists_t<TList1, TList2>>,
                "The arguments of ZipSame MUST use the same list template!");
  static_assert(
      Imply_u<And_w<fast::isList_t<TList1>, fast::isList_t<TList2>>,
              areEqualValues_w<fast::Size_t<TList1>, fast::Size_t<TList2>>>,
      "The arguments of ZipSame MUST be element lists of the same size!");
  using type = void;
};

template<class T1, class T2, template<class U, U...> class TList1,
         template<class U, U...> class TList2, T1... E1s, T2... E2s>
struct ZipSameImpl<TList1<T1, E1s...>, TList2<T2, E2s...>, true> {
  using type = TL::List<Pair<E1s, E2s>...>;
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
                "The argument of Enum MUST be an element list!");
  using type = void;
};

template<template<class U, U...> class TList, class T, T... Es>
struct EnumImpl<TList<T, Es...>> {
private:
  using List = TList<T, Es...>;
  using Indices = fast::Convert<fast::MakeList0<int, fast::Size<List>>, TList>;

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

template<auto Op, auto E0, class TList>
struct FoldLFImpl;

template<template<auto, auto> class Op, auto E0, class TList>
struct FoldLTImpl;

template<class Op, auto E0, class TList>
struct FoldLCImpl;

template<auto Op, class TList>
struct FoldL0FImpl;

template<template<auto, auto> class Op, class TList>
struct FoldL0TImpl;

template<class Op, class TList>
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

namespace fast {
template<auto Op, auto E0, class TList>
struct FoldLF_t : detail::FoldLFImpl<Op, E0, TList> {};

template<auto Op, auto E0, class TList>
constexpr auto FoldLF = FoldLF_t<Op, E0, TList>::value;

template<class WOp, class WE0, class WList>
struct FoldLF_w : FoldLF_t<WOp::value, WE0::value, typename WList::type> {};

template<class WOp, class WE0, class WList>
constexpr auto FoldLF_u = FoldLF_w<WOp, WE0, WList>::value;

template<template<auto, auto> class Op, auto E0, class TList>
struct FoldLT_t : detail::FoldLTImpl<Op, E0, TList> {};

template<template<auto, auto> class Op, auto E0, class TList>
constexpr auto FoldLT = FoldLT_t<Op, E0, TList>::value;

template<class WOp, class WE0, class WList>
struct FoldLT_w
    : FoldLT_t<WOp::template type, WE0::value, typename WList::type> {};

template<class WOp, class WE0, class WList>
constexpr auto FoldLT_u = FoldLT_w<WOp, WE0, WList>::value;

template<class Op, auto E0, class TList>
struct FoldLC_t : detail::FoldLCImpl<Op, E0, TList> {};

template<class Op, auto E0, class TList>
constexpr auto FoldLC = FoldLC_t<Op, E0, TList>::value;

template<class WOp, class WE0, class WList>
struct FoldLC_w
    : FoldLC_t<typename WOp::type, WE0::value, typename WList::type> {};

template<class WOp, class WE0, class WList>
constexpr auto FoldLC_u = FoldLC_w<WOp, WE0, WList>::value;

template<auto Op, class TList>
struct FoldL0F_t : detail::FoldL0FImpl<Op, TList> {};

template<auto Op, class TList>
constexpr auto FoldL0F = FoldL0F_t<Op, TList>::value;

template<class WOp, class WList>
struct FoldL0F_w : FoldL0F_t<WOp::value, typename WList::type> {};

template<class WOp, class WList>
constexpr auto FoldL0F_u = FoldL0F_w<WOp, WList>::value;

template<template<auto, auto> class Op, class TList>
struct FoldL0T_t : detail::FoldL0TImpl<Op, TList> {};

template<template<auto, auto> class Op, class TList>
constexpr auto FoldL0T = FoldL0T_t<Op, TList>::value;

template<class WOp, class WList>
struct FoldL0T_w : FoldL0T_t<WOp::template type, typename WList::type> {};

template<class WOp, class WList>
constexpr auto FoldL0T_u = FoldL0T_w<WOp, WList>::value;

template<class Op, class TList>
struct FoldL0C_t : detail::FoldL0CImpl<Op, TList> {};

template<class Op, class TList>
constexpr auto FoldL0C = FoldL0C_t<Op, TList>::value;

template<class WOp, class WList>
struct FoldL0C_w : FoldL0C_t<typename WOp::type, typename WList::type> {};

template<class WOp, class WList>
constexpr auto FoldL0C_u = FoldL0C_w<WOp, WList>::value;
} // namespace fast

namespace detail {
// A list longer than foldChunk is folded by halves, after Head and Tail are
// declared: clang rejects a fold expression of more than 2048 operands, and
// gcc spends memory quadratic in the length of a fold of Comb_t. The
// constraints of the short and long cases exclude each other: clang does not
// order partial specializations by constraints when the elements are of a
// dependent type.
constexpr int foldChunk = 128;

// The folds by a function or a class pass the partial results as function
// arguments: a step is then a call and not a class, as Comb_t is. Comb_t
// converts each partial result to T as a template argument does, so this is
// done only when Op returns T.
template<auto Op>
struct CallF {
  constexpr auto operator()(auto x, auto y) const {
    return Op(std::move(x), std::move(y));
  }
};

template<class E>
struct Operand {
  E value;
};

template<class Op, class T>
struct FoldedL {
  T value;
};

template<class Op, class T>
struct FoldedR {
  T value;
};

template<class Op, class T, class E>
constexpr auto operator+(FoldedL<Op, T> folded, Operand<E> operand) {
  auto value = Op()(std::move(folded.value), std::move(operand.value));
  return FoldedL<Op, decltype(value)>{std::move(value)};
}

template<class Op, class E, class T>
constexpr auto operator+(Operand<E> operand, FoldedR<Op, T> folded) {
  auto value = Op()(std::move(operand.value), std::move(folded.value));
  return FoldedR<Op, decltype(value)>{std::move(value)};
}

// The right ends of the folds of FoldR0, which take the last element as it is,
// so that the list need not be cut before its last element.
template<class Op>
struct EmptyFoldedR {};

template<class Op, class E>
constexpr auto operator+(Operand<E> operand, EmptyFoldedR<Op>) {
  return FoldedR<Op, E>{std::move(operand.value)};
}

struct EmptyComb {};

template<class Comb>
constexpr Comb operator+(Comb comb, EmptyComb) noexcept {
  return comb;
}

template<auto Op, auto E0, class TList>
struct FoldLFImpl {
  static_assert(fast::isList<TList>,
                "The third argument of FoldL MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E0>, fast::TypeOf_t<TList>>>,
      "The type of the second argument of FoldL MUST be the same as the "
      "type of the elements of the list!");
};

template<auto Op, class T>
struct BindBinOpF {

  template<T E1>
  struct Comb_t {
    static constexpr T value = E1;
    using value_type = std::remove_cv_t<decltype(value)>;

    template<T E2>
    constexpr auto operator+(const Comb_t<E2>&) const noexcept {
      return Comb_t<Op(E1, E2)>{};
    }
  };
  template<T E>
  static constexpr Comb_t<E> comb_t = {};
};

template<auto Op, class T, T E0, template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) <= foldChunk)
struct FoldLFImpl<Op, E0, TList<T, Es...>> {
  using Bind = BindBinOpF<Op, T>;
  static constexpr T fold() {
    if constexpr (EXT_IS_SAME(decltype(Op(E0, E0)), T))
      return (FoldedL<CallF<Op>, T>{E0} + ... + Operand<T>{Es}).value;
    else
      return decltype((Bind::template comb_t<E0> + ... +
                       Bind::template comb_t<Es>))::value;
  }
  static constexpr auto value = fold();
  using value_type = std::remove_cv_t<decltype(value)>;
};

template<template<auto, auto> class Op, auto E0, class TList>
struct FoldLTImpl {
  static_assert(fast::isList<TList>,
                "The third argument of FoldL MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E0>, fast::TypeOf_t<TList>>>,
      "The type of the second argument of FoldL MUST be the same as "
      "the type of the elements of the list!");
};

template<template<auto, auto> class Op, class T>
struct BindBinOpT {

  template<T E1>
  struct Comb_t {
    static constexpr T value = E1;
    using value_type = std::remove_cv_t<decltype(value)>;

    template<T E2>
    constexpr auto operator+(const Comb_t<E2>&) const noexcept {
      return Comb_t<Op<E1, E2>::value>{};
    }
  };
  template<T E>
  static constexpr Comb_t<E> comb_t = {};
};

template<template<auto, auto> class Op, class T, T E0,
         template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) <= foldChunk)
struct FoldLTImpl<Op, E0, TList<T, Es...>> {
  using Bind = BindBinOpT<Op, T>;
  static constexpr auto value =
      decltype((typename Bind::template Comb_t<E0>() + ... +
                typename Bind::template Comb_t<Es>()))::value;
  using value_type = std::remove_cv_t<decltype(value)>;
};

template<class Op, auto E0, class TList>
struct FoldLCImpl {
  static_assert(fast::isList<TList>,
                "The third argument of FoldL MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E0>, fast::TypeOf_t<TList>>>,
      "The type of the second argument of FoldL MUST be the same as the "
      "type of the elements of the list!");
};

template<class Op, class T>
struct BindBinOpC {

  template<T E1>
  struct Comb_t {
    static constexpr T value = E1;
    using value_type = std::remove_cv_t<decltype(value)>;

    template<T E2>
    constexpr auto operator+(const Comb_t<E2>&) const noexcept {
      return Comb_t<Op()(E1, E2)>{};
    }
  };
  template<T E>
  static constexpr Comb_t<E> comb_t = {};
};

template<class T, class Op, T E0, template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) <= foldChunk)
struct FoldLCImpl<Op, E0, TList<T, Es...>> {
  using Bind = BindBinOpC<Op, T>;
  static constexpr T fold() {
    if constexpr (EXT_IS_SAME(decltype(Op()(E0, E0)), T))
      return (FoldedL<Op, T>{E0} + ... + Operand<T>{Es}).value;
    else
      return decltype((Bind::template comb_t<E0> + ... +
                       Bind::template comb_t<Es>))::value;
  }
  static constexpr auto value = fold();
  using value_type = std::remove_cv_t<decltype(value)>;
};

template<auto Op, class TList>
struct FoldL0FImpl {
  static_assert(fast::isList<TList>,
                "The second argument of FoldL0 MUST be an element list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The second argument of FoldL0 MUST be non-empty!");
};

template<auto Op, class T, template<class U, U...> class TList, T E1, T... Es>
struct FoldL0FImpl<Op, TList<T, E1, Es...>>
    : fast::FoldLF_t<Op, E1, TList<T, Es...>> {};

template<template<auto, auto> class Op, class TList>
struct FoldL0TImpl {
  static_assert(fast::isList<TList>,
                "The second argument of FoldL0 MUST be an element list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The second argument of FoldL0 MUST be non-empty!");
};

template<template<auto, auto> class Op, class T,
         template<class U, U...> class TList, T E1, T... Es>
struct FoldL0TImpl<Op, TList<T, E1, Es...>>
    : fast::FoldLT_t<Op, E1, TList<T, Es...>> {};

template<class Op, class TList>
struct FoldL0CImpl {
  static_assert(fast::isList<TList>,
                "The second argument of FoldL0 MUST be an element list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The second argument of FoldL0 MUST be non-empty!");
};

template<class Op, class T, template<class U, U...> class TList, T E1, T... Es>
struct FoldL0CImpl<Op, TList<T, E1, Es...>>
    : fast::FoldLC_t<Op, E1, TList<T, Es...>> {};
} // namespace detail
//--------------------------------------------------------------------------------
// ifAll
//--------------------------------------------------------------------------------

namespace detail {
template<auto P, class TList>
struct ifAllFImpl {
  static_assert(fast::isList<TList>,
                "The second argument of ifAll MUST be an element list!");
};

template<auto P, class T, template<class U, U...> class TList, T... Es>
struct ifAllFImpl<P, TList<T, Es...>>
    : Bool_t<Logic::detail::allOfCalls(
          {&Logic::detail::returnTrue, &Logic::detail::callF<P, Es>...})> {};

template<template<auto> class P, class TList>
struct ifAllTImpl {
  static_assert(fast::isList<TList>,
                "The second argument of ifAll MUST be an element list!");
};

template<template<auto> class P, class T, template<class U, U...> class TList,
         T... Es>
struct ifAllTImpl<P, TList<T, Es...>>
    : Bool_t<Logic::And<bool(P<Es>::value)...>> {};

template<class P, class TList>
struct ifAllCImpl {
  static_assert(fast::isList<TList>,
                "The second argument of ifAll MUST be an element list!");
};

template<class P, class T, template<class U, U...> class TList, T... Es>
struct ifAllCImpl<P, TList<T, Es...>>
    : Bool_t<Logic::detail::allOfCalls(
          {&Logic::detail::returnTrue, &Logic::detail::callC<P, Es>...})> {};
} // namespace detail

namespace fast {
template<auto P, class TList>
struct ifAllF_t : detail::ifAllFImpl<P, TList> {};

template<auto P, class TList>
constexpr bool ifAllF = ifAllF_t<P, TList>::value;

template<class WP, class WList>
struct ifAllF_w : ifAllF_t<WP::value, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifAllF_u = ifAllF_w<WP, WList>::value;

template<template<auto> class P, class TList>
struct ifAllT_t : detail::ifAllTImpl<P, TList> {};

template<template<auto> class P, class TList>
constexpr bool ifAllT = ifAllT_t<P, TList>::value;

template<class WP, class WList>
struct ifAllT_w : ifAllT_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifAllT_u = ifAllT_w<WP, WList>::value;

template<class P, class TList>
struct ifAllC_t : detail::ifAllCImpl<P, TList> {};

template<class P, class TList>
constexpr bool ifAllC = ifAllC_t<P, TList>::value;

template<class WP, class WList>
struct ifAllC_w : ifAllC_t<typename WP::type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifAllC_u = ifAllC_w<WP, WList>::value;
} // namespace fast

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
template<auto P, class TList>
struct ifExistsFImpl {
  static_assert(fast::isList<TList>,
                "The second argument of ifExists MUST be an element list!");
};

template<auto P, class T, template<class U, U...> class TList, T... Es>
struct ifExistsFImpl<P, TList<T, Es...>>
    : Bool_t<Logic::detail::anyOfCalls(
          {&Logic::detail::returnFalse, &Logic::detail::callF<P, Es>...})> {};

template<template<auto> class P, class TList>
struct ifExistsTImpl {
  static_assert(fast::isList<TList>,
                "The second argument of ifExists MUST be an element list!");
};

template<template<auto> class P, class T, template<class U, U...> class TList,
         T... Es>
struct ifExistsTImpl<P, TList<T, Es...>>
    : Bool_t<Logic::Or<bool(P<Es>::value)...>> {};

template<class P, class TList>
struct ifExistsCImpl {
  static_assert(fast::isList<TList>,
                "The second argument of ifExists MUST be an element list!");
};

template<class P, class T, template<class U, U...> class TList, T... Es>
struct ifExistsCImpl<P, TList<T, Es...>>
    : Bool_t<Logic::detail::anyOfCalls(
          {&Logic::detail::returnFalse, &Logic::detail::callC<P, Es>...})> {};
} // namespace detail

namespace fast {
template<auto P, class TList>
struct ifExistsF_t : detail::ifExistsFImpl<P, TList> {};

template<auto P, class TList>
constexpr bool ifExistsF = ifExistsF_t<P, TList>::value;

template<class WP, class WList>
struct ifExistsF_w : ifExistsF_t<WP::value, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifExistsF_u = ifExistsF_w<WP, WList>::value;

template<template<auto> class P, class TList>
struct ifExistsT_t : detail::ifExistsTImpl<P, TList> {};

template<template<auto> class P, class TList>
constexpr bool ifExistsT = ifExistsT_t<P, TList>::value;

template<class WP, class WList>
struct ifExistsT_w : ifExistsT_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifExistsT_u = ifExistsT_w<WP, WList>::value;

template<class P, class TList>
struct ifExistsC_t : detail::ifExistsCImpl<P, TList> {};

template<class P, class TList>
constexpr bool ifExistsC = ifExistsC_t<P, TList>::value;

template<class WP, class WList>
struct ifExistsC_w : ifExistsC_t<typename WP::type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifExistsC_u = ifExistsC_w<WP, WList>::value;
} // namespace fast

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

template<auto P, class TList>
struct ifNoneFImpl {
  static_assert(fast::isList<TList>,
                "The second argument of ifNone MUST be an element list!");
};

template<auto P, class T, template<class U, U...> class TList, T... Es>
struct ifNoneFImpl<P, TList<T, Es...>>
    : Bool_t<!Logic::detail::anyOfCalls(
          {&Logic::detail::returnFalse, &Logic::detail::callF<P, Es>...})> {};

template<template<auto> class P, class TList>
struct ifNoneTImpl {
  static_assert(fast::isList<TList>,
                "The second argument of ifNone MUST be an element list!");
};

template<template<auto> class P, class T, template<class U, U...> class TList,
         T... Es>
struct ifNoneTImpl<P, TList<T, Es...>>
    : Bool_t<Logic::And<!P<Es>::value...>> {};

template<class P, class TList>
struct ifNoneCImpl {
  static_assert(fast::isList<TList>,
                "The second argument of ifNone MUST be an element list!");
};

template<class P, class T, template<class U, U...> class TList, T... Es>
struct ifNoneCImpl<P, TList<T, Es...>>
    : Bool_t<!Logic::detail::anyOfCalls(
          {&Logic::detail::returnFalse, &Logic::detail::callC<P, Es>...})> {};
} // namespace detail

namespace fast {
template<auto P, class TList>
struct ifNoneF_t : detail::ifNoneFImpl<P, TList> {};

template<auto P, class TList>
constexpr bool ifNoneF = ifNoneF_t<P, TList>::value;

template<class WP, class WList>
struct ifNoneF_w : ifNoneF_t<WP::value, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifNoneF_u = ifNoneF_w<WP, WList>::value;

template<template<auto> class P, class TList>
struct ifNoneT_t : detail::ifNoneTImpl<P, TList> {};

template<template<auto> class P, class TList>
constexpr bool ifNoneT = ifNoneT_t<P, TList>::value;

template<class WP, class WList>
struct ifNoneT_w : ifNoneT_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifNoneT_u = ifNoneT_w<WP, WList>::value;

template<class P, class TList>
struct ifNoneC_t : detail::ifNoneCImpl<P, TList> {};

template<class P, class TList>
constexpr bool ifNoneC = ifNoneC_t<P, TList>::value;

template<class WP, class WList>
struct ifNoneC_w : ifNoneC_t<typename WP::type, typename WList::type> {};

template<class WP, class WList>
constexpr bool ifNoneC_u = ifNoneC_w<WP, WList>::value;
} // namespace fast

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
// At
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, int index>
struct AtCheckImpl {
  using value_type = bool;
  static constexpr bool value = [] {
    if constexpr (!fast::isList<TList>)
      return false;
    else
      return index >= 0 && index < fast::Size<TList>;
  }();
};

template<class TList, int index>
constexpr bool AtCheck = AtCheckImpl<TList, index>::value;

template<class TList, int index, bool isCorrect = AtCheck<TList, index>>
struct AtImpl {
  static_assert(fast::isList<TList>,
                "The first argument of At MUST be an element list!");
  static_assert(index >= 0, "The second argument of At MUST be non-negative!");
  static_assert(Imply_u<fast::isList_t<TList>,
                        isLess_w<Int_t<index>, fast::Size_t<TList>>>,
                "The second argument of At MUST be strictly smaller than the "
                "size of the element list!");
};

template<class TList>
struct DerivedFrom {};

template<template<class...> class TList, class... Ts>
struct DerivedFrom<TList<Ts...>> : Ts... {};

template<class TList, int index>
struct AtImpl<TList, index, true> {
  using value_type = fast::TypeOf<TList>;
  static constexpr fast::TypeOf<TList> value = ValuesOf<TList>::values[index];
};

// The values are a template argument, not a static member read per element:
// gcc reads an element of a static array in time linear in its size, clang
// emits the member again for every read when generating code, and clang
// names an alias in debug info by its arguments as written, which would
// spell the whole list once per element.
template<class TList, auto values>
struct PickerFrom {
  template<int... inds>
  using type = typename fast::MakeLike_t<TList, fast::TypeOf<TList>,
                                         values[inds]...>::type;
};

template<class TList>
struct PickerOf {
  template<int... inds>
  using type = typename PickerFrom<TList, ValuesOf<TList>::values>::template
      type<inds...>;
};

template<class TList>
struct IndexListOf {
  template<int... inds>
  using type = fast::MakeLike<TList, int, inds...>;
};

// The elements of TList at the true elements of the mask.
template<auto& mask, class TList>
using Pick = typename Logic::detail::Kept<mask>::template Apply<
    PickerOf<TList>::template type>;

// The indices of the true elements of the mask in a list like TList.
template<auto& mask, class TList>
using KeptIndices = typename Logic::detail::Kept<mask>::template Apply<
    IndexListOf<TList>::template type>;
} // namespace detail

namespace fast {
template<class TList, int index>
struct At_t : detail::AtImpl<TList, index, true> {};

template<class TList, int index>
constexpr auto At = At_t<TList, index>::value;

template<class WList, class WIndex>
struct At_w : At_t<typename WList::type, WIndex::value> {};

template<class WList, class WIndex>
constexpr auto At_u = At_w<WList, WIndex>::value;

template<class TList>
using First_t = At_t<TList, 0>;

template<class TList>
constexpr auto First = At<TList, 0>;

template<class WList>
using First_w = At_w<WList, Int_t<0>>;

template<class WList>
constexpr auto First_u = At_u<WList, Int_t<0>>;

template<class TList>
using Second_t = At_t<TList, 1>;

template<class TList>
constexpr auto Second = At<TList, 1>;

template<class WList>
using Second_w = At_w<WList, Int_t<1>>;

template<class WList>
constexpr auto Second_u = At_u<WList, Int_t<1>>;
} // namespace fast

template<class TList, int index>
struct At_t : detail::AtImpl<std::remove_cv_t<TList>, index> {};

template<class TList, int index>
constexpr auto At = At_t<TList, index>::value;

template<class WList, class WIndex>
struct At_w : At_t<typename WList::type, WIndex::value> {};

template<class WList, class WIndex>
constexpr auto At_u = At_w<WList, WIndex>::value;

template<class TList>
using First_t = At_t<TList, 0>;

template<class TList>
constexpr auto First = At<TList, 0>;

template<class WList>
using First_w = At_w<WList, Int_t<0>>;

template<class WList>
constexpr auto First_u = At_u<WList, Int_t<0>>;

template<class TList>
using Second_t = At_t<TList, 1>;

template<class TList>
constexpr auto Second = At<TList, 1>;

template<class WList>
using Second_w = At_w<WList, Int_t<1>>;

template<class WList>
constexpr auto Second_u = At_u<WList, Int_t<1>>;
//--------------------------------------------------------------------------------
// Slice
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class IList>
struct SliceCheckImpl : Bool_t<false> {};

template<class T, template<class U, U...> class TList, T... Es,
         template<class U, U...> class IList, int... inds>
struct SliceCheckImpl<TList<T, Es...>, IList<int, inds...>>
    : Bool_t<Logic::And<(0 <= inds && inds < int(sizeof...(Es)))...>> {};

template<class TList, class IList>
struct SliceCheck_t : SliceCheckImpl<TList, IList> {};

template<class TList, class IList>
constexpr bool SliceCheck = SliceCheck_t<TList, IList>::value;

template<class TList, class IList, bool isCorrect = SliceCheck<TList, IList>>
struct SliceImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Slice MUST be an element list!");
  static_assert(
      fast::isList<IList>,
      "The second argument of Slice MUST be an element list of integers!");
  static_assert(Imply_u<fast::isList_t<IList>,
                        areSame2_w<Type_t<int>, fast::TypeOf_t<IList>>>,
                "The type of indices MUST be int!");
  static_assert(
      Imply_u<
          And_w<fast::isList_t<TList>, fast::isList_t<IList>,
                Logic::areSame2_w<Values::Type_t<int>, fast::TypeOf_t<IList>>>,
          SliceCheck_t<TList, IList>>,
      "The indices in the second argument of Slice MUST be in bounds [0, "
      "Size(List)) where List is the first argument!");
  using type = void;
};

template<class TList, template<class U, U...> class EList, int... inds>
struct SliceImpl<TList, EList<int, inds...>, true> {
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
struct MergeCheck_t : And_w<fast::areSameLists_t<TLists...>,
                            areSame_w<fast::TypeOf_t<TLists>...>> {};

template<bool, class... TList>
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

template<bool isCorrect, class... TList>
struct MergeImpl {
  static_assert(And<fast::isList<TList>...>,
                "All arguments of Merge MUST be element lists!");
  static_assert(
      Imply_u<And_t<fast::isList<TList>...>, fast::areSameLists_t<TList...>>,
      "All arguments of Merge MUST use the same list template!");
  static_assert(Imply_u<And_t<fast::isList<TList>...>,
                        areSame_w<fast::TypeOf_t<TList>...>>,
                "Types of all lists in Merge MUST be the same!");
  static_assert(sizeof...(TList) > 0,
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
} // namespace detail
//--------------------------------------------------------------------------------
// Filter
//--------------------------------------------------------------------------------

namespace detail {

template<auto P, class TList>
struct isPredicateFOnList_t : Bool_t<false> {};

template<auto P, class T, template<class U, U...> class TList, T... Es>
struct isPredicateFOnList_t<P, TList<T, Es...>>
    : Bool_t<Logic::And<
          std::is_invocable_r_v<bool, decltype(P), decltype(Es)>...>> {};

template<auto P, class TList>
constexpr bool isPredicateFOnList = isPredicateFOnList_t<P, TList>::value;

template<template<auto> class P, class TList>
struct isPredicateTOnList_t : Bool_t<false> {};

template<template<auto> class P, class T, template<class U, U...> class TList,
         T... Es>
struct isPredicateTOnList_t<P, TList<T, Es...>>
    : Bool_t<Logic::And<Values::hasValueOfType<P<Es>, bool>...>> {};

template<template<auto> class P, class TList>
constexpr bool isPredicateTOnList = isPredicateTOnList_t<P, TList>::value;

template<class P, class TList>
struct isPredicateCOnList_t : Bool_t<false> {};

template<class P, class T, template<class U, U...> class TList, T... Es>
struct isPredicateCOnList_t<P, TList<T, Es...>>
    : Bool_t<Logic::And<std::is_invocable_r_v<bool, P, decltype(Es)>...>> {};

template<class P, class TList>
constexpr bool isPredicateCOnList = isPredicateCOnList_t<P, TList>::value;

template<auto P, class TList, bool isCorrect = isPredicateFOnList<P, TList>>
struct FilterFImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Filter MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateFOnList_t<P, TList>>,
      "The first argument of Filter MUST be a Predicate on elements!");
  using type = void;
};

template<class T, auto P, template<class U, U...> class TList, T... Es>
struct FilterFImpl<P, TList<T, Es...>, true> {
  static constexpr std::array<bool, sizeof...(Es) + 1> mask = {bool(P(Es))...,
                                                               false};
  using type = Pick<mask, TList<T, Es...>>;
};

template<template<auto> class P, class TList,
         bool isCorrect = isPredicateTOnList<P, TList>>
struct FilterTImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Filter MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateTOnList_t<P, TList>>,
      "The first argument of Filter MUST be a Predicate on elements!");
  using type = void;
};

template<template<auto> class P, class T, template<class U, U...> class TList,
         T... Es>
struct FilterTImpl<P, TList<T, Es...>, true> {
  static constexpr std::array<bool, sizeof...(Es) + 1> mask = {
      bool(P<Es>::value)..., false};
  using type = Pick<mask, TList<T, Es...>>;
};

template<class P, class TList, bool isCorrect = isPredicateCOnList<P, TList>>
struct FilterCImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Filter MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateCOnList_t<P, TList>>,
      "The first argument of Filter MUST be a Predicate on elements!");
  using type = void;
};

template<class T, class P, template<class U, U...> class TList, T... Es>
struct FilterCImpl<P, TList<T, Es...>, true> {
  static constexpr std::array<bool, sizeof...(Es) + 1> mask = {bool(P()(Es))...,
                                                               false};
  using type = Pick<mask, TList<T, Es...>>;
};
} // namespace detail

namespace fast {
template<auto P, class TList>
struct FilterF_t : detail::FilterFImpl<P, TList, true> {};

template<auto P, class TList>
using FilterF = typename FilterF_t<P, TList>::type;

template<class WP, class WList>
struct FilterF_w : FilterF_t<WP::value, typename WList::type> {};

template<class WP, class WList>
using FilterF_u = typename FilterF_w<WP, WList>::type;

template<template<auto> class P, class TList>
struct FilterT_t : detail::FilterTImpl<P, TList, true> {};

template<template<auto> class P, class TList>
using FilterT = typename FilterT_t<P, TList>::type;

template<class WP, class WList>
struct FilterT_w : FilterT_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
using FilterT_u = typename FilterT_w<WP, WList>::type;

template<class P, class TList>
struct FilterC_t : detail::FilterCImpl<P, TList, true> {};

template<class P, class TList>
using FilterC = typename FilterC_t<P, TList>::type;

template<class WP, class WList>
struct FilterC_w : FilterC_t<typename WP::type, typename WList::type> {};

template<class WP, class WList>
using FilterC_u = typename FilterC_w<WP, WList>::type;
} // namespace fast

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
// Cut
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class IList>
struct CutImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Cut MUST be an element list!");
  static_assert(
      fast::isList<IList>,
      "The second argument of Cut MUST be an element list of integers!");
  static_assert(Imply_u<fast::isList_t<IList>,
                        areSame2_w<Type_t<int>, fast::TypeOf_t<IList>>>,
                "The type of indices MUST be int!");
  using type = void;
};

// Out of bounds indices are ignored.
template<class T, template<class U, U...> class TList, T... Es,
         template<class U, U...> class EList, int... inds>
struct CutImpl<TList<T, Es...>, EList<int, inds...>> {
  static constexpr auto mask =
      Logic::detail::cutMask<sizeof...(Es), inds...>();
  using type = Pick<mask, TList<T, Es...>>;
};
} // namespace detail

namespace fast {
template<class TList, class IList>
struct Cut_t : detail::CutImpl<TList, IList> {};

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
                "The argument of Reverse MUST be an element list!");
  using type = void;
};

template<class T, template<class U, U...> class TList, T E1, T... Es>
struct ReverseImpl<TList<T, E1, Es...>> {
  using IList = fast::MakeList<int, sizeof...(Es), -1, -1>;
  using type = fast::Slice<TList<T, E1, Es...>, IList>;
};

template<template<class U, U...> class TList, class T>
struct ReverseImpl<TList<T>> {
  using type = TList<T>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Back
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct BackImpl {
  static_assert(fast::isList<TList>,
                "The argument of Back MUST be an element list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The argument of Back MUST be non-empty!");
};

template<class T, template<class U, U...> class TList, T E1, T... Es>
struct BackImpl<TList<T, E1, Es...>>
    : fast::At_t<TList<T, E1, Es...>, sizeof...(Es)> {};
} // namespace detail

namespace fast {
template<class TList>
struct Back_t : detail::BackImpl<TList> {};

template<class TList>
constexpr auto Back = Back_t<TList>::value;

template<class WList>
struct Back_w : Back_t<typename WList::type> {};

template<class WList>
constexpr auto Back_u = Back_w<WList>::value;
} // namespace fast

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

template<class TList>
struct PopBack1Impl {
  static_assert(fast::isList<TList>,
                "The argument of PopBack1 MUST be an element list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The argument of PopBack1 MUST be non-empty!");
  using type = void;
};

template<class T, template<class U, U...> class TList, T E1, T... Es>
struct PopBack1Impl<TList<T, E1, Es...>> {
  using type =
      fast::Reverse<fast::PopFront1<fast::Reverse<TList<T, E1, Es...>>>>;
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
// FoldR/FoldR0
//--------------------------------------------------------------------------------

namespace detail {

template<auto Op, class TList, auto En>
struct FoldRFImpl;

template<template<auto, auto> class Op, class TList, auto En>
struct FoldRTImpl;

template<class Op, class TList, auto En>
struct FoldRCImpl;

template<auto Op, class TList>
struct FoldR0FImpl;

template<template<auto, auto> class Op, class TList>
struct FoldR0TImpl;

template<class Op, class TList>
struct FoldR0CImpl;
} // namespace detail

namespace fast {
template<auto Op, class TList, auto En>
struct FoldRF_t : detail::FoldRFImpl<Op, TList, En> {};

template<auto Op, class TList, auto En>
constexpr auto FoldRF = FoldRF_t<Op, TList, En>::value;

template<class WOp, class WList, class WEn>
struct FoldRF_w : FoldRF_t<WOp::value, typename WList::type, WEn::value> {};

template<class WOp, class WList, class WEn>
constexpr auto FoldRF_u = FoldRF_w<WOp, WList, WEn>::value;

template<template<auto, auto> class Op, class TList, auto En>
struct FoldRT_t : detail::FoldRTImpl<Op, TList, En> {};

template<template<auto, auto> class Op, class TList, auto En>
constexpr auto FoldRT = FoldRT_t<Op, TList, En>::value;

template<class WOp, class WList, class WEn>
struct FoldRT_w
    : FoldRT_t<WOp::template type, typename WList::type, WEn::value> {};

template<class WOp, class WList, class WEn>
constexpr auto FoldRT_u = FoldRT_w<WOp, WList, WEn>::value;

template<class Op, class TList, auto En>
struct FoldRC_t : detail::FoldRCImpl<Op, TList, En> {};

template<class Op, class TList, auto En>
constexpr auto FoldRC = FoldRC_t<Op, TList, En>::value;

template<class WOp, class WList, class WEn>
struct FoldRC_w
    : FoldRC_t<typename WOp::type, typename WList::type, WEn::value> {};

template<class WOp, class WList, class WEn>
constexpr auto FoldRC_u = FoldRC_w<WOp, WList, WEn>::value;

template<auto Op, class TList>
struct FoldR0F_t : detail::FoldR0FImpl<Op, TList> {};

template<auto Op, class TList>
constexpr auto FoldR0F = FoldR0F_t<Op, TList>::value;

template<class WOp, class WList>
struct FoldR0F_w : FoldR0F_t<WOp::value, typename WList::type> {};

template<class WOp, class WList>
constexpr auto FoldR0F_u = FoldR0F_w<WOp, WList>::value;

template<template<auto, auto> class Op, class TList>
struct FoldR0T_t : detail::FoldR0TImpl<Op, TList> {};

template<template<auto, auto> class Op, class TList>
constexpr auto FoldR0T = FoldR0T_t<Op, TList>::value;

template<class WOp, class WList>
struct FoldR0T_w : FoldR0T_t<WOp::template type, typename WList::type> {};

template<class WOp, class WList>
constexpr auto FoldR0T_u = FoldR0T_w<WOp, WList>::value;

template<class Op, class TList>
struct FoldR0C_t : detail::FoldR0CImpl<Op, TList> {};

template<class Op, class TList>
constexpr auto FoldR0C = FoldR0C_t<Op, TList>::value;

template<class WOp, class WList>
struct FoldR0C_w : FoldR0C_t<typename WOp::type, typename WList::type> {};

template<class WOp, class WList>
constexpr auto FoldR0C_u = FoldR0C_w<WOp, WList>::value;
} // namespace fast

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
  static_assert(fast::isList<TList>,
                "The second argument of FoldR MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<En>, fast::TypeOf_t<TList>>>,
      "The type of the third argument of FoldR MUST be the same as the "
      "type of the elements of the list!");
};

template<auto Op, class T, T En, template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) <= foldChunk)
struct FoldRFImpl<Op, TList<T, Es...>, En> {
  using Bind = BindBinOpF<Op, T>;
  static constexpr T fold() {
    if constexpr (EXT_IS_SAME(decltype(Op(En, En)), T))
      return (Operand<T>{Es} + ... + FoldedR<CallF<Op>, T>{En}).value;
    else
      return decltype((Bind::template comb_t<Es> + ... +
                       Bind::template comb_t<En>))::value;
  }
  static constexpr auto value = fold();
  using value_type = std::remove_cv_t<decltype(value)>;
};

template<template<auto, auto> class Op, class TList, auto En>
struct FoldRTImpl {
  static_assert(fast::isList<TList>,
                "The second argument of FoldR MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<En>, fast::TypeOf_t<TList>>>,
      "The type of the third argument of FoldR MUST be the same as the "
      "type of the elements of the list!");
};

template<template<auto, auto> class Op, class T, T En,
         template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) <= foldChunk)
struct FoldRTImpl<Op, TList<T, Es...>, En> {
  using Bind = BindBinOpT<Op, T>;
  static constexpr auto value =
      decltype((typename Bind::template Comb_t<Es>() + ... +
                typename Bind::template Comb_t<En>()))::value;
  using value_type = std::remove_cv_t<decltype(value)>;
};

template<class Op, class TList, auto En>
struct FoldRCImpl {
  static_assert(fast::isList<TList>,
                "The second argument of FoldR MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<En>, fast::TypeOf_t<TList>>>,
      "The type of the third argument of FoldR MUST be the same as the "
      "type of the elements of the list!");
};

template<class Op, class T, T En, template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) <= foldChunk)
struct FoldRCImpl<Op, TList<T, Es...>, En> {
  using Bind = BindBinOpC<Op, T>;
  static constexpr T fold() {
    if constexpr (EXT_IS_SAME(decltype(Op()(En, En)), T))
      return (Operand<T>{Es} + ... + FoldedR<Op, T>{En}).value;
    else
      return decltype((Bind::template comb_t<Es> + ... +
                       Bind::template comb_t<En>))::value;
  }
  static constexpr auto value = fold();
  using value_type = std::remove_cv_t<decltype(value)>;
};

template<auto Op, class TList>
struct FoldR0FImpl {
  static_assert(fast::isList<TList>,
                "The second argument of FoldR0 MUST be an element list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The second argument of FoldR0 MUST be non-empty!");
};

template<auto Op, class T, template<class U, U...> class TList, T E1, T... Es>
  requires(sizeof...(Es) < foldChunk)
struct FoldR0FImpl<Op, TList<T, E1, Es...>> {
  using Bind = BindBinOpF<Op, T>;
  static constexpr T fold() {
    if constexpr (EXT_IS_SAME(decltype(Op(E1, E1)), T))
      return (Operand<T>{E1} +
              (Operand<T>{Es} + ... + EmptyFoldedR<CallF<Op>>{}))
          .value;
    else
      return decltype(Bind::template comb_t<E1> +
                      (Bind::template comb_t<Es> + ... + EmptyComb{}))::value;
  }
  static constexpr auto value = fold();
  using value_type = std::remove_cv_t<decltype(value)>;
};

template<template<auto, auto> class Op, class TList>
struct FoldR0TImpl {
  static_assert(fast::isList<TList>,
                "The second argument of FoldR0 MUST be an element list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The second argument of FoldR0 MUST be non-empty!");
};

template<template<auto, auto> class Op, class T,
         template<class U, U...> class TList, T E1, T... Es>
  requires(sizeof...(Es) < foldChunk)
struct FoldR0TImpl<Op, TList<T, E1, Es...>> {
  using Bind = BindBinOpT<Op, T>;
  static constexpr auto value =
      decltype(Bind::template comb_t<E1> +
               (Bind::template comb_t<Es> + ... + EmptyComb{}))::value;
  using value_type = std::remove_cv_t<decltype(value)>;
};

template<class Op, class TList>
struct FoldR0CImpl {
  static_assert(fast::isList<TList>,
                "The second argument of FoldR0 MUST be an element list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The second argument of FoldR0 MUST be non-empty!");
};

template<class Op, class T, template<class U, U...> class TList, T E1, T... Es>
  requires(sizeof...(Es) < foldChunk)
struct FoldR0CImpl<Op, TList<T, E1, Es...>> {
  using Bind = BindBinOpC<Op, T>;
  static constexpr T fold() {
    if constexpr (EXT_IS_SAME(decltype(Op()(E1, E1)), T))
      return (Operand<T>{E1} + (Operand<T>{Es} + ... + EmptyFoldedR<Op>{}))
          .value;
    else
      return decltype(Bind::template comb_t<E1> +
                      (Bind::template comb_t<Es> + ... + EmptyComb{}))::value;
  }
  static constexpr auto value = fold();
  using value_type = std::remove_cv_t<decltype(value)>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Max, Min, Sum, Prod
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct MaxImpl {
  static_assert(fast::isList<TList>,
                "The argument of Max MUST be an element list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The argument of Max MUST be non-empty!");
};

struct MaxOf {
  constexpr auto operator()(auto x, auto y) const {
    return x > y ? x : y;
  }
};

struct MinOf {
  constexpr auto operator()(auto x, auto y) const {
    return x < y ? x : y;
  }
};

// Arithmetic and enumeration values are folded by a loop of the constant
// evaluator, not by instantiations over the elements.
template<class Op, class TList,
         bool isArithmetic = std::is_arithmetic_v<fast::TypeOf<TList>> ||
                             std::is_enum_v<fast::TypeOf<TList>>>
struct ExtremeOf : fast::FoldL0C_t<Op, TList> {};

template<class Op, class T, template<class U, U...> class TList, T E1,
         T... Es>
struct ExtremeOf<Op, TList<T, E1, Es...>, true>
    : Values::MakeValue<Logic::detail::foldLeft(Op(), {E1, Es...})> {};

template<class T, template<class U, U...> class TList, T E1, T... Es>
struct MaxImpl<TList<T, E1, Es...>> {
  using value_type = T;
  static constexpr T value = ExtremeOf<MaxOf, TList<T, E1, Es...>>::value;
};

template<class TList>
struct MinImpl {
  static_assert(fast::isList<TList>,
                "The argument of Min MUST be an element list!");
  static_assert(Imply_u<fast::isList_t<TList>, fast::isNonEmptyList_t<TList>>,
                "The argument of Min MUST be non-empty!");
};

template<class T, template<class U, U...> class TList, T E1, T... Es>
struct MinImpl<TList<T, E1, Es...>> {
  using value_type = T;
  static constexpr T value = ExtremeOf<MinOf, TList<T, E1, Es...>>::value;
};

template<class TList>
struct SumImpl {
  static_assert(fast::isList<TList>,
                "The argument of Sum MUST be an element list!");
};

template<class T, template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) <= foldChunk)
struct SumImpl<TList<T, Es...>> {
  using value_type = T;
  static constexpr T value = (T{0} + ... + Es);
};

template<class TList>
struct ProdImpl {
  static_assert(fast::isList<TList>,
                "The argument of Prod MUST be an element list!");
};

template<class T, template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) <= foldChunk)
struct ProdImpl<TList<T, Es...>> {
  using value_type = T;
  static constexpr T value = (T{1} * ... * Es);
};
} // namespace detail

namespace fast {
template<class TList>
struct Max_t : detail::MaxImpl<TList> {};

template<class TList>
constexpr auto Max = Max_t<TList>::value;

template<class WList>
struct Max_w : Max_t<typename WList::type> {};

template<class WList>
constexpr auto Max_u = Max_w<WList>::value;

template<class TList>
struct Min_t : detail::MinImpl<TList> {};

template<class TList>
constexpr auto Min = Min_t<TList>::value;

template<class WList>
struct Min_w : Min_t<typename WList::type> {};

template<class WList>
constexpr auto Min_u = Min_w<WList>::value;

template<class TList>
struct Sum_t : detail::SumImpl<TList> {};

template<class TList>
constexpr auto Sum = Sum_t<TList>::value;

template<class WList>
struct Sum_w : Sum_t<typename WList::type> {};

template<class WList>
constexpr auto Sum_u = Sum_w<WList>::value;

template<class TList>
struct Prod_t : detail::ProdImpl<TList> {};

template<class TList>
constexpr auto Prod = Prod_t<TList>::value;

template<class WList>
struct Prod_w : Prod_t<typename WList::type> {};

template<class WList>
constexpr auto Prod_u = Prod_w<WList>::value;
} // namespace fast

template<class TList>
struct Max_t : detail::MaxImpl<std::remove_cv_t<TList>> {};

template<class TList>
constexpr auto Max = Max_t<TList>::value;

template<class WList>
struct Max_w : Max_t<typename WList::type> {};

template<class WList>
constexpr auto Max_u = Max_w<WList>::value;

template<class TList>
struct Min_t : detail::MinImpl<std::remove_cv_t<TList>> {};

template<class TList>
constexpr auto Min = Min_t<TList>::value;

template<class WList>
struct Min_w : Min_t<typename WList::type> {};

template<class WList>
constexpr auto Min_u = Min_w<WList>::value;

template<class TList>
struct Sum_t : detail::SumImpl<std::remove_cv_t<TList>> {};

template<class TList>
constexpr auto Sum = Sum_t<TList>::value;

template<class WList>
struct Sum_w : Sum_t<typename WList::type> {};

template<class WList>
constexpr auto Sum_u = Sum_w<WList>::value;

template<class TList>
struct Prod_t : detail::ProdImpl<std::remove_cv_t<TList>> {};

template<class TList>
constexpr auto Prod = Prod_t<TList>::value;

template<class WList>
struct Prod_w : Prod_t<typename WList::type> {};

template<class WList>
constexpr auto Prod_u = Prod_w<WList>::value;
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
                "The first argument of Head MUST be an element list!");
  static_assert(size >= 0, "The second argument of Head MUST be non-negative!");
  using type = void;
};

template<class TList, int size>
struct HeadImpl<TList, size, true> {
  static constexpr int cut =
      (size <= fast::Size<TList> ? size : fast::Size<TList>);
  using IList = fast::ConvertLike<fast::MakeList0<int, cut>, TList>;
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
                "The first argument of Tail MUST be an element list!");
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
  template<template<class U, U...> class TList, class T, T... Rest>
  static std::type_identity<TList<T, Rest...>> rest(
      VoidPtr<skipped>..., Values::Value_t<T, Rest>*...);
};

template<template<class U, U...> class TList, class T, T... Es, int size>
struct TailImpl<TList<T, Es...>, size, true> {
  static constexpr int count = int(sizeof...(Es));
  using Skipped = std::make_index_sequence<size <= count ? count - size : 0>;
  using type = typename decltype(Skip<Skipped>::template rest<TList, T>(
      static_cast<Values::Value_t<T, Es>*>(nullptr)...))::type;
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
// FoldL, FoldR, FoldR0, Sum and Prod of long lists
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct Halves {
  static constexpr int size = fast::Size<TList>;
  using First = fast::Head<TList, size / 2>;
  using Second = fast::Tail<TList, size - size / 2>;
};

template<auto Op, class T, T E0, template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) > foldChunk)
struct FoldLFImpl<Op, E0, TList<T, Es...>> {
  using Parts = Halves<TList<T, Es...>>;
  static constexpr T first = fast::FoldLF<Op, E0, typename Parts::First>;
  static constexpr T value = fast::FoldLF<Op, first, typename Parts::Second>;
  using value_type = T;
};

template<template<auto, auto> class Op, class T, T E0,
         template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) > foldChunk)
struct FoldLTImpl<Op, E0, TList<T, Es...>> {
  using Parts = Halves<TList<T, Es...>>;
  static constexpr T first = fast::FoldLT<Op, E0, typename Parts::First>;
  static constexpr T value = fast::FoldLT<Op, first, typename Parts::Second>;
  using value_type = T;
};

template<class Op, class T, T E0, template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) > foldChunk)
struct FoldLCImpl<Op, E0, TList<T, Es...>> {
  using Parts = Halves<TList<T, Es...>>;
  static constexpr T first = fast::FoldLC<Op, E0, typename Parts::First>;
  static constexpr T value = fast::FoldLC<Op, first, typename Parts::Second>;
  using value_type = T;
};

template<auto Op, class T, T En, template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) > foldChunk)
struct FoldRFImpl<Op, TList<T, Es...>, En> {
  using Parts = Halves<TList<T, Es...>>;
  static constexpr T last = fast::FoldRF<Op, typename Parts::Second, En>;
  static constexpr T value = fast::FoldRF<Op, typename Parts::First, last>;
  using value_type = T;
};

template<template<auto, auto> class Op, class T, T En,
         template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) > foldChunk)
struct FoldRTImpl<Op, TList<T, Es...>, En> {
  using Parts = Halves<TList<T, Es...>>;
  static constexpr T last = fast::FoldRT<Op, typename Parts::Second, En>;
  static constexpr T value = fast::FoldRT<Op, typename Parts::First, last>;
  using value_type = T;
};

template<class Op, class T, T En, template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) > foldChunk)
struct FoldRCImpl<Op, TList<T, Es...>, En> {
  using Parts = Halves<TList<T, Es...>>;
  static constexpr T last = fast::FoldRC<Op, typename Parts::Second, En>;
  static constexpr T value = fast::FoldRC<Op, typename Parts::First, last>;
  using value_type = T;
};

template<auto Op, class T, template<class U, U...> class TList, T E1, T... Es>
  requires(sizeof...(Es) >= foldChunk)
struct FoldR0FImpl<Op, TList<T, E1, Es...>> {
  using Parts = Halves<TList<T, E1, Es...>>;
  static constexpr T value =
      fast::FoldRF<Op, typename Parts::First,
                   fast::FoldR0F<Op, typename Parts::Second>>;
  using value_type = T;
};

template<template<auto, auto> class Op, class T,
         template<class U, U...> class TList, T E1, T... Es>
  requires(sizeof...(Es) >= foldChunk)
struct FoldR0TImpl<Op, TList<T, E1, Es...>> {
  using Parts = Halves<TList<T, E1, Es...>>;
  static constexpr T value =
      fast::FoldRT<Op, typename Parts::First,
                   fast::FoldR0T<Op, typename Parts::Second>>;
  using value_type = T;
};

template<class Op, class T, template<class U, U...> class TList, T E1, T... Es>
  requires(sizeof...(Es) >= foldChunk)
struct FoldR0CImpl<Op, TList<T, E1, Es...>> {
  using Parts = Halves<TList<T, E1, Es...>>;
  static constexpr T value =
      fast::FoldRC<Op, typename Parts::First,
                   fast::FoldR0C<Op, typename Parts::Second>>;
  using value_type = T;
};

// (sum + ... + Es) and (prod * ... * Es) by halves. The partial results are
// passed as function arguments, not as template ones: they are promoted, as
// T{0} + Es is, e.g. to int for char, and MUST NOT be converted back to T.
template<class TList>
struct HalvedFolds;

template<class T, template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) <= foldChunk)
struct HalvedFolds<TList<T, Es...>> {
  static constexpr auto add(auto sum) {
    return (sum + ... + Es);
  }
  static constexpr auto multiply(auto prod) {
    return (prod * ... * Es);
  }
};

template<class T, template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) > foldChunk)
struct HalvedFolds<TList<T, Es...>> {
  using Parts = Halves<TList<T, Es...>>;
  using First = HalvedFolds<typename Parts::First>;
  using Second = HalvedFolds<typename Parts::Second>;
  static constexpr auto add(auto sum) {
    return Second::add(First::add(sum));
  }
  static constexpr auto multiply(auto prod) {
    return Second::multiply(First::multiply(prod));
  }
};

template<class T, template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) > foldChunk)
struct SumImpl<TList<T, Es...>> {
  using value_type = T;
  static constexpr T value = HalvedFolds<TList<T, Es...>>::add(T{0});
};

template<class T, template<class U, U...> class TList, T... Es>
  requires(sizeof...(Es) > foldChunk)
struct ProdImpl<TList<T, Es...>> {
  using value_type = T;
  static constexpr T value = HalvedFolds<TList<T, Es...>>::multiply(T{1});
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
                "The first argument of PopFront MUST be an element list!");
  static_assert(size >= 0,
                "The second argument of PopFront MUST be non-negative!");
  static_assert(Imply_u<fast::isList_t<TList>,
                        isNotGreater_w<Int_t<size>, fast::Size_t<TList>>>,
                "The second argument of PopFront MUST not be greater "
                "than the size of the element list!");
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
                "The first argument of PopBack MUST be an element list!");
  static_assert(size >= 0,
                "The second argument of PopBack MUST be non-negative!");
  static_assert(Imply_u<fast::isList_t<TList>,
                        isNotGreater_w<Int_t<size>, fast::Size_t<TList>>>,
                "The second argument of PopBack MUST not be greater than the "
                "size of the element list!");
  using type = void;
};

template<class TList, int size>
struct PopBackImpl<TList, size, true> {
  using type = fast::Head<TList, fast::Size<TList> - size>;
};

template<class TList>
struct PopBackImpl<TList, 0, true> {
  using type = TList;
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
                "The first argument of Zip MUST be an element list!");
  static_assert(fast::isList<TList2>,
                "The second argument of Zip MUST be an element list!");
  static_assert(Imply_u<And_w<fast::isList_t<TList1>, fast::isList_t<TList2>>,
                        fast::areSame2Lists_t<TList1, TList2>>,
                "The first and second arguments of Zip MUST be element lists "
                "that use the same list template!");
  using type = void;
};

template<class T1, class T2, template<class U, U...> class TList, T1... E1s,
         T2... E2s>
struct ZipImpl<TList<T1, E1s...>, TList<T2, E2s...>> {
private:
  static constexpr int min =
      (sizeof...(E1s) < sizeof...(E2s) ? int(sizeof...(E1s))
                                       : int(sizeof...(E2s)));
  using List1 = TList<T1, E1s...>;
  using List2 = TList<T2, E2s...>;
  using List1Cut = fast::PopBack<List1, int(sizeof...(E1s)) - min>;
  using List2Cut = fast::PopBack<List2, int(sizeof...(E2s)) - min>;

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
                "The argument of Split MUST be an element list!");
  using type = void;
};

template<template<class U, U...> class TList, class T, T... Es>
struct SplitImpl<TList<T, Es...>> {
  using type = TL::List<TList<T, Es>...>;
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
} // namespace EL
} // namespace ext
