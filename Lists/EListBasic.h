#pragma once

#include "Logic.h"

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

template<auto x, auto y>
struct Pair {
  static constexpr auto first = x;
  static constexpr auto second = y;
};

template<class T, T... Es>
struct List {
  using value_type = T;
};
//--------------------------------------------------------------------------------
// isList
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct isListImpl : Bool_t<false> {};

template<class T, template<class U, U...> class TList, T... Es>
struct isListImpl<TList<T, Es...>> : Bool_t<true> {};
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

template<class TList, class T>
struct EmptyLikeImpl {
  static_assert(isList<TList>,
                "The first argument of EmptyLike MUST be an element list!");
};

template<template<class U, U...> class TList, class R, R... Es, class T>
struct EmptyLikeImpl<TList<R, Es...>, T> {
  using type = TList<T>;
};
} // namespace detail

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

template<class... TLists>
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

template<class T, template<class U, U...> class TList, T... Es>
struct areSameListsImpl<TList<T, Es...>> : Bool_t<true> {};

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
// areSameType
//--------------------------------------------------------------------------------

namespace detail {

template<auto... Es>
struct areSameTypeImpl : Bool_t<false> {};

template<auto E, auto... Es>
struct areSameTypeImpl<E, Es...> {
private:
  template<auto E1>
  using isAsFirstType = areSame2_t<Values::TypeOf<E>, Values::TypeOf<E1>>;
  using areAllSame = And_w<isAsFirstType<Es>...>;

public:
  using value_type = bool;
  static constexpr value_type value = areAllSame::value;
};

template<auto E>
struct areSameTypeImpl<E> : Bool_t<true> {};

template<>
struct areSameTypeImpl<> : Bool_t<true> {};

} // namespace detail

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
  static_assert(isList<TList>,
                "The argument of TypeOf MUST be an element list!");
};

template<class T, template<class U, U...> class TList, T... Es>
struct TypeOfImpl<TList<T, Es...>> {
  using type = T;
};
} // namespace detail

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
  static_assert(isList<TList>,
                "The argument of ListTemplate MUST be an element list!");
};

template<template<class U, U...> class TList, class T, T... Es>
struct ListTemplateImpl<TList<T, Es...>> {
  template<class U, U... Ns>
  using type = TList<U, Ns...>;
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

template<class TList, template<class U, U...> class TNewList>
struct ConvertImpl {
  static_assert(isList<TList>,
                "First argument of Convert MUST be an element list!");
};

template<class T, template<class U, U...> class TList, T... Es,
         template<class S, S...> class TList1>
struct ConvertImpl<TList<T, Es...>, TList1> {
  using type = TList1<T, Es...>;
};
} // namespace detail

template<class TList, template<class U, U...> class TList1>
struct Convert_t : detail::ConvertImpl<std::remove_cv_t<TList>, TList1> {};

template<class TList, template<class U, U...> class TList1>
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
  template<class T, T... Es>
  using type = List<T, Es...>;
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
struct ConvertLike_t : detail::ConvertLikeImpl<std::remove_cv_t<TList>, NList> {
};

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

template<class T, template<class U, U...> class TList, T... Es>
struct SizeImpl<TList<T, Es...>> : Int_t<sizeof...(Es)> {};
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

template<class T, template<class U, U...> class TList, T E1, T... Es>
struct FrontImpl<TList<T, E1, Es...>, true> : Value_t<T, E1> {};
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

template<class TList, bool isCorrect = isNonEmptyList<TList>>
struct PopFront1Impl {
  static_assert(isList<TList>,
                "The argument of PopFront1 MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The argument of PopFront1 MUST be non-empty!");
};

template<class T, template<class U, U...> class TList, T E1, T... Es>
struct PopFront1Impl<TList<T, E1, Es...>, true> {
  using type = TList<T, Es...>;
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

template<class TList, auto E>
struct ListAndElementCheckImpl : Bool_t<false> {};

template<class T, template<class U, U...> class TList, T E, T... Es>
struct ListAndElementCheckImpl<TList<T, Es...>, E> : Bool_t<true> {};

template<class TList, auto E>
constexpr bool ListAndElementCheck = ListAndElementCheckImpl<TList, E>::value;

template<class TList, auto... Es>
struct ListAndElementsCheckImpl : And_w<ListAndElementCheckImpl<TList, Es>...> {
};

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
      isList<TList>,
      "The first argument of Append/PushBack MUST be an element list!");
  static_assert(
      Imply_u<isList_t<TList>, areSameType_t<Es...>>,
      "The appended elements in Append/PushBack MUST be of the same type!");
  static_assert(Imply_u<And_w<isList_t<TList>, areSameType_t<Es...>>,
                        areSame2_w<TypeOf_t<TList>, TypeOfFirst_t<Es...>>>,
                "The appended elements in Append/PushBack MUST have the same "
                "type as the elements of the element list!");
};

template<class T, template<class U, U...> class TList, T... Es, T... E1s>
struct AppendImpl<TList<T, Es...>, E1s...> {
  using type = TList<T, Es..., E1s...>;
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

template<auto E, class TList>
struct Prepend1Check_t : Bool_t<false> {};

template<class T, template<class U, U...> class TList, T E, T... Es>
struct Prepend1Check_t<E, TList<T, Es...>> : Bool_t<true> {};

template<auto E, class TList>
constexpr bool Prepend1Check = Prepend1Check_t<E, TList>::value;

template<auto E, class TList, bool isCorrect = Prepend1Check<E, TList>>
struct Prepend1Impl {
  static_assert(isList<TList>, "The second argument of Prepend1/PushFront1 "
                               "MUST be an element list!");
  static_assert(
      Imply_u<isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, TypeOf_t<TList>>>,
      "Type of the first argument of Prepend1/PushBack1 MUST be the same as "
      "the type of the elements in the list!");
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
struct PrependCheck_t : Bool_t<false> {};

template<class T, template<class U, U...> class TList, T... E1s, T... E2s>
struct PrependCheck_t<TList<T, E1s...>, E2s...> : Bool_t<true> {};

template<class TList, auto... Es>
constexpr bool PrependCheck = PrependCheck_t<TList, Es...>::value;

template<bool isCorrect, class TList, auto... Es>
struct PrependImpl {
  static_assert(
      isList<TList>,
      "The first argument of Prepend/PushFront MUST be an element list!");
  static_assert(
      Imply_u<isList_t<TList>, areSameType_t<Es...>>,
      "The appended elements in Prepend/PushFront MUST be of the same type!");

  static_assert(Imply_u<And_w<isList_t<TList>, areSameType_t<Es...>>,
                        areSame2_w<TypeOf_t<TList>, TypeOfFirst_t<Es...>>>,
                "The appended elements in Prepend/PushFront MUST have the same "
                "type as the elements of the element list!");
};

template<class T, template<class U, U...> class TList, T... Es, T... E1s>
struct PrependImpl<true, TList<T, Es...>, E1s...> {
  using type = TList<T, E1s..., Es...>;
};
} // namespace detail

template<class TList, auto... Es>
struct Prepend_t
    : detail::PrependImpl<detail::PrependCheck<std::remove_cv_t<TList>, Es...>,
                          std::remove_cv_t<TList>, Es...> {};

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
                "The first and fecond arguments of Merge MUST be "
                "the same element lists!");
  static_assert(
      Imply_u<And_w<isList_t<TList1>, isList_t<TList2>>,
              areSame2_w<TypeOf_t<TList1>, TypeOf_t<TList2>>>,
      "The types of the elements in the lists in Merge MUST be the same!");
};

template<class T, template<class U, U...> class TList, T... E1s, T... E2s>
struct Merge2Impl<TList<T, E1s...>, TList<T, E2s...>> {
  using type = TList<T, E1s..., E2s...>;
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
struct MergeCheck_t
    : And_w<areSameLists_t<TLists...>, areSame_w<TypeOf_t<TLists>...>> {};

template<class... TLists>
constexpr bool MergeCheck = MergeCheck_t<TLists...>::value;

template<bool, class... TList>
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

template<bool isCorrect, class... TList>
struct MergeImpl {
  static_assert(And_u<isList_t<TList>...>,
                "All arguments of Merge MUST be element lists!");
  static_assert(Imply_u<And_w<isList_t<TList>...>, areSameLists_t<TList...>>,
                "All arguments of Merge MUST be the same element lists!");
  static_assert(
      Imply_u<And_w<isList_t<TList>...>, areSame_w<TypeOf_t<TList>...>>,
      "Types of all lists in Merge MUST be the same!");
  static_assert(sizeof...(TList) > 0,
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
struct BackImpl<TList, true> : Front_t<Reverse<TList>> {};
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

template<class TList, bool isCorrect = isNonEmptyList<TList>>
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
template<bool isCorrect, class TList, class T, T... Es>
struct MakeLikeImpl {
  static_assert(isList<TList>,
                "The first argument of MakeList MUST be an element list!");
};

template<class TList, class T, T... Es>
struct MakeLikeImpl<true, TList, T, Es...> {
  using type = ConvertLike<List<T, Es...>, TList>;
};
} // namespace detail

template<class TList, class T, T... Es>
struct MakeLike_t : detail::MakeLikeImpl<isList<TList>, TList, T, Es...> {};

template<class TList, class T, T... Es>
using MakeLike = typename MakeLike_t<TList, T, Es...>::type;

template<class WList, class WT, class... WEs>
struct MakeLike_w
    : MakeLike_t<typename WList::type, typename WT::type, WEs::value...> {};

template<class WList, class WT, class... WEs>
using MakeLike_u = typename MakeLike_w<WList, WT, WEs...>::type;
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
struct AtImpl<TList, index, true> : Front_t<PopFront<TList, index>> {};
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
// Map
//--------------------------------------------------------------------------------

namespace detail {

template<auto TF, class T>
struct ReturnTypeFImpl {
  using type = Values::TypeOf<TF(T{})>;
};
template<auto TF, class T>
using ReturnTypeF = typename ReturnTypeFImpl<TF, T>::type;

template<auto TF, class TList>
struct MapFImpl {
  static_assert(isList<TList>,
                "The second argument of Map MUST be an element list!");
};

// TO DO
// NO Unpacking
template<auto TF, class T, template<class U, U...> class TList, T... Es>
struct MapFImpl<TF, TList<T, Es...>> {
  using type = TList<ReturnTypeF<TF, T>, TF(Es)...>;
};

template<class T, template<T value> class TF>
struct ReturnTypeTImpl {
  using type = Values::TypeOf<TF<T{}>::value>;
};

template<class T, template<T value> class TF>
using ReturnTypeT = typename ReturnTypeTImpl<T, TF>::type;

template<template<auto> class TF, class TList>
struct MapTImpl {
  static_assert(isList<TList>,
                "The second argument of Map MUST be an element list!");
};

// TO DO
// NO Unpacking
template<template<auto> class TF, class T, template<class U, U...> class TList,
         T... Es>
struct MapTImpl<TF, TList<T, Es...>> {
  using type = TList<ReturnTypeT<T, TF>, TF<Es>::value...>;
};

template<class T, class TF>
struct ReturnTypeCImpl {
  using type = Values::TypeOf<TF()(T{})>;
};

template<class T, class TF>
using ReturnTypeC = typename ReturnTypeCImpl<T, TF>::type;

template<class TF, class TList>
struct MapCImpl {
  static_assert(isList<TList>,
                "The second argument of Map MUST be an element list!");
};

// TO DO
// NO Unpacking
template<class TF, class T, template<class U, U...> class TList, T... Es>
struct MapCImpl<TF, TList<T, Es...>> {
  using type = TList<ReturnTypeC<T, TF>, TF()(Es)...>;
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

template<auto Op, auto E0, class TList,
         bool isCorrect = ListAndElementCheck<TList, E0>>
struct FoldLFImpl;

template<template<auto, auto> class Op, auto E0, class TList,
         bool isCorrect = ListAndElementCheck<TList, E0>>
struct FoldLTImpl;

template<class Op, auto E0, class TList,
         bool isCorrect = ListAndElementCheck<TList, E0>>
struct FoldLCImpl;

template<auto Op, class TList, bool = isNonEmptyList<TList>>
struct FoldL0FImpl;

template<template<auto, auto> class Op, class TList,
         bool = isNonEmptyList<TList>>
struct FoldL0TImpl;

template<class Op, class TList, bool = isNonEmptyList<TList>>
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

template<auto Op, auto E0, class TList, bool isCorrect>
struct FoldLFImpl {
  static_assert(isList<TList>,
                "The third argument of FoldL MUST be an element list!");
  static_assert(
      Imply_u<isList_t<TList>, areSame2_t<Values::TypeOf<E0>, TypeOf<TList>>>,
      "The type of the second element of FoldL MUST the same as the "
      "type of elements of the element list!");
};

template<auto Op, class TList, class T, T E0>
struct FoldLFImpl<Op, E0, TList, true> {
private:
  template<class Wx, class Wy>
  struct Op_w {
    static constexpr auto value = Op(Wx::value, Wy::value);
    using value_type = Values::TypeOf<value>;
  };
  struct WOp {
    static constexpr auto value = Op;
    using value_type = Values::TypeOf<value>;
  };

public:
  static constexpr auto value = IfElse_v<
      isEmptyList<TList>, Value_t<T, E0>,
      FoldLF_w<WOp, Op_w<Value_t<T, E0>, Front_t<TList>>, PopFront_t<TList>>>;
  using value_type = Values::TypeOf<value>;
};

template<template<auto, auto> class Op, auto E0, class TList, bool isCorrect>
struct FoldLTImpl {
  static_assert(isList<TList>,
                "The third argument of FoldL MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>,
                        areSame_w<Values::TypeOf_t<E0>, TypeOf_t<TList>>>,
                "The type of the second element of FoldL MUST the same as the "
                "type of elements of the element list!");
};

template<template<auto, auto> class Op, class T, T E0, class TList>
struct FoldLTImpl<Op, E0, TList, true> {
private:
  struct WOp {
    template<auto x, auto y>
    using type = Op<x, y>;
  };
  template<class WE0, class WE1>
  struct Op_w {
    static constexpr auto value = Op<WE0::value, WE1::value>::value;
    using value_type = Values::TypeOf<value>;
  };

public:
  static constexpr auto value = IfElse_v<
      isEmptyList<TList>, Value_t<T, E0>,
      FoldLT_w<WOp, Op_w<Value_t<T, E0>, Front_t<TList>>, PopFront_t<TList>>>;
  using value_type = Values::TypeOf<value>;
};

template<class Op, auto E0, class TList, bool isCorrect>
struct FoldLCImpl {
  static_assert(isList<TList>,
                "The third argument of FoldL MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>,
                        areSame2_w<Values::TypeOf_t<E0>, TypeOf_t<TList>>>,
                "The type of the second element of FoldL MUST the same as the "
                "type of elements of the element list!");
};

template<class T, class Op, T E0, class TList>
struct FoldLCImpl<Op, E0, TList, true> {
private:
  struct WOp {
    using type = Op;
  };
  template<class WE1, class WE2>
  struct Op_w {
    static constexpr auto value = Op()(WE1::value, WE2::value);
    using value_type = Values::TypeOf<value>;
  };

public:
  static constexpr auto value = IfElse_v<
      isEmptyList<TList>, Value_t<T, E0>,
      FoldLC_w<WOp, Op_w<Value_t<T, E0>, Front_t<TList>>, PopFront_t<TList>>>;
  using value_type = Values::TypeOf<value>;
};

template<auto Op, class TList, bool isCorrect>
struct FoldL0FImpl {
  static_assert(isList<TList>,
                "The second argument of FoldL0 MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of FoldL0 MUST be non-empty!");
};

template<auto Op, class TList>
struct FoldL0FImpl<Op, TList, true>
    : FoldLF_t<Op, Front<TList>, PopFront<TList>> {};

template<template<auto, auto> class Op, class TList, bool isCorrect>
struct FoldL0TImpl {
  static_assert(isList<TList>,
                "The second argument of FoldL0 MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of FoldL0 MUST be non-empty!");
};

template<template<auto, auto> class Op, class TList>
struct FoldL0TImpl<Op, TList, true>
    : FoldLT_t<Op, Front<TList>, PopFront<TList>> {};

template<class Op, class TList, bool isCorrect>
struct FoldL0CImpl {
  static_assert(isList<TList>,
                "The second argument of FoldL0 MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of FoldL0 MUST be non-empty!");
};

template<class Op, class TList>
struct FoldL0CImpl<Op, TList, true>
    : FoldLC_t<Op, Front<TList>, PopFront<TList>> {};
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

template<auto Op, class TList, auto En,
         bool isCorrect = ListAndElementCheck<TList, En>>
struct FoldRFImpl;

template<template<auto, auto> class Op, class TList, auto En,
         bool isCorrect = ListAndElementCheck<TList, En>>
struct FoldRTImpl;

template<class Op, class TList, auto En,
         bool isCorrect = ListAndElementCheck<TList, En>>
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

template<auto Op, class TList, auto En, bool isCorrect>
struct FoldRFImpl {
  static_assert(isList<TList>,
                "The second argument of FoldR MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>,
                        areSame2_w<Values::TypeOf_t<En>, TypeOf_t<TList>>>,
                "The type of the third element of FoldR MUST the same as the "
                "type of elements of the element list!");
};

template<auto Op, class T, T En, class TList>
struct FoldRFImpl<Op, TList, En, true> {
private:
  template<class Wx, class Wy>
  struct Op_w {
    static constexpr auto value = Op(Wx::value, Wy::value);
    using value_type = Values::TypeOf<value>;
  };
  struct WOp {
    static constexpr auto value = Op;
    using value_type = Values::TypeOf<value>;
  };

public:
  static constexpr auto value = IfElse_v<
      isEmptyList<TList>, Value_t<T, En>,
      FoldRF_w<WOp, PopBack_t<TList>, Op_w<Back_t<TList>, Value_t<T, En>>>>;
  using value_type = Values::TypeOf<value>;
};

template<template<auto, auto> class Op, class TList, auto En, bool isCorrect>
struct FoldRTImpl {
  static_assert(isList<TList>,
                "The third argument of FoldR MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>,
                        areSame2_w<Values::TypeOf_t<En>, TypeOf_t<TList>>>,
                "The type of the second element of FoldR MUST the same as the "
                "type of elements of the element list!");
};

template<template<auto, auto> class Op, class T, T En, class TList>
struct FoldRTImpl<Op, TList, En, true> {
private:
  struct WOp {
    template<auto x, auto y>
    using type = Op<x, y>;
  };
  template<class WE0, class WE1>
  struct Op_w {
    static constexpr auto value = Op<WE0::value, WE1::value>::value;
    using value_type = Values::TypeOf<value>;
  };

public:
  static constexpr auto value = IfElse_v<
      isEmptyList<TList>, Value_t<T, En>,
      FoldRT_w<WOp, PopBack_t<TList>, Op_w<Back_t<TList>, Value_t<T, En>>>>;
  using value_type = Values::TypeOf<value>;
};

template<class Op, class TList, auto En, bool isCorrect>
struct FoldRCImpl {
  static_assert(isList<TList>,
                "The third argument of FoldR MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>,
                        areSame2_w<Values::TypeOf_t<En>, TypeOf_t<TList>>>,
                "The type of the second element of FoldR MUST the same as the "
                "type of elements of the element list!");
};

template<class Op, class TList, class T, T En>
struct FoldRCImpl<Op, TList, En, true> {
private:
  struct WOp {
    using type = Op;
  };
  template<class WE0, class WE1>
  struct Op_w {
    static constexpr auto value = Op()(WE0::value, WE1::value);
    using value_type = Values::TypeOf<value>;
  };

public:
  static constexpr auto value = IfElse_v<
      isEmptyList<TList>, Value_t<T, En>,
      FoldRC_w<WOp, PopBack_t<TList>, Op_w<Back_t<TList>, Value_t<T, En>>>>;
  using value_type = Values::TypeOf<value>;
};

template<auto Op, class TList, bool isCorrect>
struct FoldR0FImpl {
  static_assert(isList<TList>,
                "The second argument of FoldR0 MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of FoldR0 MUST be non-empty!");
};

template<auto Op, class TList>
struct FoldR0FImpl<Op, TList, true>
    : FoldRF_t<Op, PopBack<TList>, Back<TList>> {};

template<template<auto, auto> class Op, class TList, bool isCorrect>
struct FoldR0TImpl {
  static_assert(isList<TList>,
                "The second argument of FoldR0 MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of FoldR0 MUST be non-empty!");
};

template<template<auto, auto> class Op, class TList>
struct FoldR0TImpl<Op, TList, true>
    : FoldRT_t<Op, PopBack<TList>, Back<TList>> {};

template<class Op, class TList, bool isCorrect>
struct FoldR0CImpl {
  static_assert(isList<TList>,
                "The second argument of FoldR0 MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of FoldR0 MUST be non-empty!");
};

template<class Op, class TList>
struct FoldR0CImpl<Op, TList, true>
    : FoldRC_t<Op, PopBack<TList>, Back<TList>> {};
} // namespace detail
//--------------------------------------------------------------------------------
// Slice
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class IList>
struct SliceCheckImpl {
  template<class TList1, class IList1>
  struct areIndsBounded_t {
    template<int ind>
    struct isBoundedBy_t : Bool_t<(0 <= ind && ind < Size<TList1>)> {};
    using CheckList = MapT<isBoundedBy_t, IList>;
    using value_type = bool;
    static constexpr value_type value = FoldLT<Logic::And2_t, true, CheckList>;
  };
  using value_type = bool;
  static constexpr value_type value =
      Logic::And_u<isList_t<TList>, isList_t<IList>,
                   Logic::areSame2_w<Values::Type_t<int>, TypeOf_t<IList>>,
                   areIndsBounded_t<TList, IList>>;
};

template<class TList, class IList>
struct SliceCheck_t : SliceCheckImpl<TList, IList> {};

template<class TList, class IList>
constexpr bool SliceCheck = SliceCheck_t<TList, IList>::value;

template<class TList, class IList, bool isCorrect = SliceCheck<TList, IList>>
struct SliceImpl {
  static_assert(isList<TList>,
                "The first artument of Slice MUST be an element list!");
  static_assert(
      isList<IList>,
      "The second artument of Slice MUST be an element list of integers!");
  static_assert(Logic::areSame2_u<Type_t<int>, TypeOf_t<IList>>,
                "The type of indices MUST be int!");
  static_assert(
      Logic::Imply_u<
          Logic::And_w<isList_t<TList>, isList_t<IList>,
                       Logic::areSame2_w<Values::Type_t<int>, TypeOf_t<IList>>>,
          SliceCheck_t<TList, IList>>,
      "The indices in the second argument of Slice MUST be in bounds [0, "
      "Size(List)) where List is the first argument!");
  using type = void;
};

template<class TList, template<class U, U...> class EList, int... inds>
struct SliceImpl<TList, EList<int, inds...>, true> {
  using type = MakeLike<TList, TypeOf<TList>, At<TList, inds>...>;
};
} // namespace detail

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
// Count
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct CountImpl {
  static_assert(isList<TList>,
                "The first argument of Count MUST be an element list!");
  static_assert(
      Imply_u<isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, TypeOf_t<TList>>>,
      "The second argument of Count MUST be of the same type as the elements "
      "of the list!");
};

template<class TList, auto E>
struct CountImpl<TList, E, true> {
private:
  static constexpr int char_E(TypeOf<TList> x) {
    return x == E;
  }

  using CountList = MapF<char_E, TList>;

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

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct ContainsImpl {
  static_assert(isList<TList>,
                "The first argument of Contains MUST be an element list!");
  static_assert(
      Imply_u<isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, TypeOf_t<TList>>>,
      "The second argument of Contains MUST be of the same type as the "
      "elements of the list!");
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

template<auto, class TList, bool isCorrect = isList<TList>>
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

template<class TList, class F>
constexpr int IndexOfFirstIfC = IndexOfFirstIfC_t<TList, F>::value;

template<class WF, class WList>
struct IndexOfFirstIfC_w
    : IndexOfFirstIfC_t<typename WF::type, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfFirstIfC_u = IndexOfFirstIfC_w<WF, WList>::value;

namespace detail {

template<auto f, class TList, bool isCorrect>
struct IndexOfFirstIfFImpl {
  static_assert(
      isList<TList>,
      "The second argument of IndexOfFirstIf MUST be an element list!");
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
  static_assert(
      isList<TList>,
      "The second argument of IndexOfFirstIf MUST be an element list!");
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
  static_assert(
      isList<TList>,
      "The second argument of IndexOfFirstIf MUST be an element list!");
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
                "First argument of IndexOfLastIf MUST be an element list!");
};

template<auto f, class TList>
struct IndexOfLastIfFImpl<f, TList, true> {
private:
  static constexpr int reverse = IndexOfFirstIfF<f, Reverse<TList>>;

public:
  using value_type = int;
  static constexpr value_type value =
      (reverse == -1 ? -1 : Size<TList> - 1 - reverse);
};

template<template<auto> class F, class TList, bool isCorrect = isList<TList>>
struct IndexOfLastIfTImpl {
  static_assert(
      isList<TList>,
      "The second argument of IndexOfLastIf MUST be an element list!");
};

template<template<auto> class F, class TList>
struct IndexOfLastIfTImpl<F, TList, true> {
private:
  static constexpr int reverse = IndexOfFirstIfT<F, Reverse<TList>>;

public:
  using value_type = int;
  static constexpr value_type value =
      (reverse == -1 ? -1 : Size<TList> - 1 - reverse);
};

template<class F, class TList, bool isCorrect = isList<TList>>
struct IndexOfLastIfCImpl {
  static_assert(
      isList<TList>,
      "The second argument of IndexOfLastIf MUST be an element list!");
};

template<class F, class TList>
struct IndexOfLastIfCImpl<F, TList, true> {
private:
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
// IndicesOfIf
//--------------------------------------------------------------------------------

namespace detail {

template<auto f, class TList, int start = 0, bool isCorrect = isList<TList>>
struct IndicesOfIfFImpl {
  static_assert(isList<TList>,
                "The second argument of IndicesOfIf MUST be an element list!");
};

template<auto f, class TList, int start>
struct IndicesOfIfFImpl<f, TList, start, true> {
private:
  template<auto g, class List, int s>
  struct IndicesOfIfFNonEmpty_t {
    using TailList = typename IndicesOfIfFImpl<g, PopFront<List>, s + 1>::type;
    using type = IfElse<g(Front<List>), Prepend1<s, TailList>, TailList>;
  };

public:
  using type = IfElse_u<isEmpty<TList>, Type_t<TList>,
                        IndicesOfIfFNonEmpty_t<f, TList, start>>;
};

template<template<auto> class F, class TList, int start = 0,
         bool isCorrect = isList<TList>>
struct IndicesOfIfTImpl {
  static_assert(isList<TList>,
                "The first argument of IndicesOfIf MUST be an element list!");
};

template<template<auto> class F, class TList, int start>
struct IndicesOfIfTImpl<F, TList, start, true> {
private:
  template<template<auto> class G, class List, int s>
  struct IndicesOfIfTNonEmpty_t {
    using TailList = typename IndicesOfIfTImpl<G, PopFront<List>, s + 1>::type;
    using type = IfElse<G<Front<List>>::value, Prepend1<s, TailList>, TailList>;
  };

public:
  using type = IfElse_u<isEmpty<TList>, Type_t<TList>,
                        IndicesOfIfTNonEmpty_t<F, TList, start>>;
};

template<class F, class TList, int start = 0, bool isCorrect = isList<TList>>
struct IndicesOfIfCImpl {
  static_assert(isList<TList>,
                "The first argument of IndicesOfIf MUST be an element list!");
};

template<class F, class TList, int start>
struct IndicesOfIfCImpl<F, TList, start, true> {
private:
  template<class G, class List, int s>
  struct IndicesOfIfCNonEmpty_t {
    using TailList = typename IndicesOfIfCImpl<G, PopFront<List>, s + 1>::type;
    using type = IfElse<G()(Front<List>), Prepend1<s, TailList>, TailList>;
  };

public:
  using type = IfElse_u<isEmpty<TList>, Type_t<TList>,
                        IndicesOfIfCNonEmpty_t<F, TList, start>>;
};
} // namespace detail

template<auto f, class TList>
struct IndicesOfIfF_t : detail::IndicesOfIfFImpl<f, std::remove_cv_t<TList>> {};

template<auto f, class TList>
using IndicesOfIfF = typename IndicesOfIfF_t<f, TList>::type;

template<class WF, class WList>
struct IndicesOfIfF_w : IndicesOfIfF_t<WF::value, typename WList::type> {};

template<class WF, class WList>
using IndicesOfIfF_u = typename IndicesOfIfF_w<WF, WList>::type;

template<template<auto> class F, class TList>
struct IndicesOfIfT_t : detail::IndicesOfIfTImpl<F, std::remove_cv_t<TList>> {};

template<template<auto> class F, class TList>
using IndicesOfIfT = typename IndicesOfIfT_t<F, TList>::type;

template<class WF, class WList>
struct IndicesOfIfT_w
    : IndicesOfIfT_t<WF::template type, typename WList::type> {};

template<class WF, class WList>
using IndicesOfIfT_u = typename IndicesOfIfT_w<WF, WList>::type;

template<class F, class TList>
struct IndicesOfIfC_t : detail::IndicesOfIfCImpl<F, std::remove_cv_t<TList>> {};

template<class F, class TList>
using IndicesOfIfC = typename IndicesOfIfC_t<F, TList>::type;

template<class WF, class WList>
struct IndicesOfIfC_w
    : IndicesOfIfC_t<typename WF::type, typename WList::type> {};

template<class WF, class WList>
using IndicesOfIfC_u = typename IndicesOfIfC_w<WF, WList>::type;
//--------------------------------------------------------------------------------
// IndexOfFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct IndexOfFirstImpl;
} // namespace detail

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
  static_assert(
      Imply_u<isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, TypeOf_t<TList>>>,
      "The type of the second argument of IndexOfFirst MUST be the same as the "
      "type of the elements in the list in the first argument!");
};

template<class TList, auto E>
struct IndexOfFirstImpl<TList, E, true> {
private:
  template<class List, auto R>
  struct IndexOfFirstNonEmpty_t {
    static constexpr int temp = IndexOfFirst<PopFront<List>, R>;
    using value_type = int;
    static constexpr value_type value =
        (Front<List> == R ? 0 : (temp == -1 ? -1 : 1 + temp));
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

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct IndexOfLastImpl {
  static_assert(isList<TList>,
                "First argument of IndexOfLast MUST be an element list!");
  static_assert(
      Imply_u<isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, TypeOf_t<TList>>>,
      "The type of the second argument of IndexOfLast MUST be the same as the "
      "type of the elements in the list in the first argument!");
};

template<class TList, auto E>
struct IndexOfLastImpl<TList, E, true> {
private:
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
// IndicesOf
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, int start = 0,
         bool isCorrect = ListAndElementCheck<TList, E>>
struct IndicesOfImpl {
  static_assert(isList<TList>,
                "The first argument of IndicesOf MUST be an element list!");
  static_assert(
      Imply_u<isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, TypeOf_t<TList>>>,
      "The type of the second argument of IndecesOf MUST be the same as the "
      "type of the elements in the list in the first argument!");
};

template<class TList, auto E, int start>
struct IndicesOfImpl<TList, E, start, true> {
private:
  template<class List, auto R, int s>
  struct IndicesOfNonEmpty_t {
    using TailList = typename IndicesOfImpl<PopFront<List>, R, s + 1>::type;
    using type = IfElse<(Front<List> == R), Prepend1<s, TailList>, TailList>;
  };

public:
  using type = IfElse_u<isEmpty<TList>, Type_t<TList>,
                        IndicesOfNonEmpty_t<TList, E, start>>;
};
} // namespace detail

template<class TList, auto E>
struct IndicesOf_t : detail::IndicesOfImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
using IndicesOf = typename IndicesOf_t<TList, E>::type;

template<class WList, class WE>
struct IndicesOf_w : IndicesOf_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using IndicesOf_u = typename IndicesOf_w<WList, WE>::type;
//--------------------------------------------------------------------------------
// Filter
//--------------------------------------------------------------------------------

namespace detail {

template<auto P, class TList>
struct FilterFImpl {
  static_assert(isList<TList>,
                "The second argument of Filter MUST be an element list!");
};

// TO DO
// NO Unpacking
template<class T, auto P, template<class U, U...> class TList, T... Es>
struct FilterFImpl<P, TList<T, Es...>> {
  using type = Merge<IfElse<P(Es), TList<T, Es>, TList<T>>...>;
};

template<class T, auto P, template<class U, U...> class TList>
struct FilterFImpl<P, TList<T>> {
  using type = TList<T>;
};

template<template<auto> class P, class TList>
struct FilterTImpl {
  static_assert(isList<TList>,
                "The second argument of Filter MUST be an element list!");
};

// TO DO
// NO Unpacking
template<class T, template<T> class P, template<class U, U...> class TList,
         T... Es>
struct FilterTImpl<P, TList<T, Es...>> {
  using type = Merge<IfElse<P<Es>::value, TList<T, Es>, TList<T>>...>;
};

template<class T, template<T> class P, template<class U, U...> class TList>
struct FilterTImpl<P, TList<T>> {
  using type = TList<T>;
};

template<class P, class TList>
struct FilterCImpl {
  static_assert(isList<TList>,
                "The second argument of Filter MUST be an element list!");
};

// TO DO
// NO Unpacking
template<class T, class P, template<class U, U...> class TList, T... Es>
struct FilterCImpl<P, TList<T, Es...>> {
  using type = Merge<IfElse<P()(Es), TList<T, Es>, TList<T>>...>;
};

template<class T, class P, template<class U, U...> class TList>
struct FilterCImpl<P, TList<T>> {
  using type = TList<T>;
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
struct ifNoneFImpl<P, TList, true> : ifAllT_t<NotF<P>::template type, TList> {};

template<template<auto> class P, class TList, bool isCorrect = isList<TList>>
struct ifNoneTImpl {
  static_assert(isList<TList>,
                "The second argument of ifNone MUST be an element list!");
};

template<template<auto> class P, class TList>
struct ifNoneTImpl<P, TList, true> : ifAllT_t<NotT<P>::template type, TList> {};

template<class P, class TList, bool isCorrect = isList<TList>>
struct ifNoneCImpl {
  static_assert(isList<TList>,
                "The second argument of ifNone MUST be an element list!");
};

template<class P, class TList>
struct ifNoneCImpl<P, TList, true> : ifAllT_t<NotC<P>::template type, TList> {};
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

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct EraseFirstImpl;
} // namespace detail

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
  static_assert(
      Imply_u<isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, TypeOf_t<TList>>>,
      "The type of the second argument of EraseFirst MUST be the same as the "
      "type of the elements in the list in the first argument!");
};

template<class TList, auto E>
struct EraseFirstImpl<TList, E, true> {
private:
  template<class List, auto R>
  struct EraseFirstFromNonEmpty_t {
    using type = IfElse<(Front<List> == R), PopFront<List>,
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

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct EraseLastImpl {
  static_assert(isList<TList>,
                "First argument of EraseLast MUST be an element list!");
  static_assert(
      Imply_u<isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, TypeOf_t<TList>>>,
      "The type of the second argument of EraseLast MUST be the same as the "
      "type of the elements in the list in the first argument!");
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

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct EraseAllImpl {
  static_assert(isList<TList>,
                "First argument of EraseAll MUST be an element list!");
  static_assert(
      Imply_u<isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, TypeOf_t<TList>>>,
      "The type of the second argument of EraseAll MUST be the same as the "
      "type of the elements in the list in the first argument!");
};

template<class TList, auto E>
struct EraseAllImpl<TList, E, true> {
private:
  static constexpr bool is_not_E(TypeOf<TList> x) {
    return x != E;
  }

public:
  using type = FilterF<is_not_E, TList>;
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

template<class T, template<class U, U...> class TList, T... E1s, T... E2s>
struct DiffCheckImpl<TList<T, E1s...>, TList<T, E2s...>> : Bool_t<true> {};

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
  static_assert(
      Imply_u<And_w<isList_t<TList>, isList_t<RList>>,
              areSame2_w<TypeOf_t<TList>, TypeOf_t<RList>>>,
      "The types of elements in both arguments in Diff MUST be the same!");
};

template<class TList, class RList>
struct DiffImpl<TList, RList, true> {
private:
  template<class List1, class List2>
  struct DiffNonEmpty_t {
    using type = Diff<EraseLast<List1, Front<List2>>, PopFront<List2>>;
  };

public:
  using type =
      IfElse_u<isEmpty<RList>, Type_t<TList>, DiffNonEmpty_t<TList, RList>>;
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
} // namespace detail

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

template<class TList, auto E, auto N,
         bool isCorrect = ListAndElementsCheck<TList, E, N>>
struct ReplaceFirstImpl;
} // namespace detail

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
  static_assert(
      Imply_u<isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, TypeOf_t<TList>>>,
      "The type of the second argument of ReplaceFirst MUST be of the "
      "same type as the elements of the list!");
  static_assert(Imply_u<isList_t<TList>,
                        areSame2_w<Values::TypeOf_t<N>, TypeOf_t<TList>>>,
                "The type of the third argument of ReplaceFirst MUST be of the "
                "same type as the elements of the list!");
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

template<class TList, auto E, auto N,
         bool isCorrect = ListAndElementsCheck<TList, E, N>>
struct ReplaceLastImpl {
  static_assert(isList<TList>,
                "The first argument of ReplaceLast MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>,
                        areSame2_w<Values::TypeOf_t<E>, TypeOf_t<TList>>>,
                "The type of the second argument of ReplaceLast MUST be of the "
                "same type as the elements of the list!");
  static_assert(Imply_u<isList_t<TList>,
                        areSame2_w<Values::TypeOf_t<N>, TypeOf_t<TList>>>,
                "The type of the third argument of ReplaceLast MUST be of the "
                "same type as the elements of the list!");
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

template<class TList, auto E, auto N,
         bool isCorrect = ListAndElementsCheck<TList, E, N>>
struct ReplaceAllImpl {
  static_assert(isList<TList>,
                "The first argument of ReplaceAll MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>,
                        areSame2_w<Values::TypeOf_t<E>, TypeOf_t<TList>>>,
                "The type of the second argument of ReplaceAll MUST be of the "
                "same type as the elements of the list!");
  static_assert(Imply_u<isList_t<TList>,
                        areSame2_w<Values::TypeOf_t<N>, TypeOf_t<TList>>>,
                "The type of the third argument of ReplaceAll MUST be of the "
                "same type as the elements of the list!");
};

template<class TList, auto E, auto N>
struct ReplaceAllImpl<TList, E, N, true> {
private:
  using T = TypeOf<TList>;
  template<T x>
  struct ReplaceEToN : Value_t<T, (x == E ? N : x)> {};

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
// Find
//--------------------------------------------------------------------------------

// namespace detail {

// template<auto P, class TList, bool isCorrect = isNonEmptyList<TList>>
// struct FindFImpl {
//   static_assert(isList<TList>,
//                 "The second argument of Find MUST be an element list!");
//   static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
//                 "The second argument of Find MUST be non-empty!");
// };

// template<auto P, class TList>
// struct FindFImpl<P, TList, true> : Value_t<TypeOf<TList>, FoldL0F<P, TList>>
// {};

// template<template<auto, auto> class P, class TList,
//          bool isCorrect = isNonEmptyList<TList>>
// struct FindTImpl {
//   static_assert(isList<TList>,
//                 "The second argument of Find MUST be an element list!");
//   static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
//                 "The second argument of Find MUST be non-empty!");
// };

// template<template<auto, auto> class P, class TList>
// struct FindTImpl<P, TList, true> : Value_t<TypeOf<TList>, FoldL0T<P, TList>>
// {};

// template<class P, class TList, bool isCorrect = isNonEmptyList<TList>>
// struct FindCImpl {
//   static_assert(isList<TList>,
//                 "The second argument of Find MUST be an element list!");
//   static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
//                 "The second argument of Find MUST be non-empty!");
// };

// template<class P, class TList>
// struct FindCImpl<P, TList, true> : Value_t<TypeOf<TList>, FoldL0C<P, TList>>
// {}; } // namespace detail

// template<auto P, class TList>
// struct FindF_t : detail::FindFImpl<P, TList> {};

// template<auto P, class TList>
// constexpr auto FindF = FindF_t<P, TList>::value;

// template<class WP, class WList>
// struct FindF_w : FindF_t<WP::value, typename WList::type> {};

// template<class WP, class WList>
// constexpr auto FindF_u = FindF_w<WP, WList>::value;

// template<template<auto, auto> class P, class TList>
// struct FindT_t : detail::FindTImpl<P, TList> {};

// template<template<auto, auto> class P, class TList>
// constexpr auto FindT = FindT_t<P, TList>::value;

// template<class WP, class WList>
// struct FindT_w : FindT_t<WP::template type, typename WList::type> {};

// template<class WP, class WList>
// constexpr auto FindT_u = FindT_w<WP, WList>::value;

// template<class P, class TList>
// struct FindC_t : detail::FindCImpl<P, TList> {};

// template<class P, class TList>
// constexpr auto FindC = FindC_t<P, TList>::value;

// template<class WP, class WList>
// struct FindC_w : FindC_t<typename WP::type, typename WList::type> {};

// template<class WP, class WList>
// constexpr auto FindC_u = FindC_w<WP, WList>::value;
//--------------------------------------------------------------------------------
// Max, Min, Sum, Prod
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isNonEmptyList<TList>>
struct MaxImpl {
  static_assert(isList<TList>,
                "The second argument of Max MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of Max MUST be non-empty!");
};

template<class TList>
struct MaxImpl<TList, true> {
  using T = TypeOf<TList>;
  template<T x, T y>
  struct max : Value_t<T, (x > y ? x : y)> {};

public:
  using value_type = T;
  static constexpr value_type value = FoldL0T<max, TList>;
};

template<class TList, bool isCorrect = isNonEmptyList<TList>>
struct MinImpl {
  static_assert(isList<TList>,
                "The second argument of Min MUST be an element list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The second argument of Min MUST be non-empty!");
};

template<class TList>
struct MinImpl<TList, true> {
private:
  using T = TypeOf<TList>;
  template<T x, T y>
  struct min : Value_t<T, (x < y ? x : y)> {};

public:
  using value_type = T;
  static constexpr value_type value = FoldL0T<min, TList>;
};

template<class TList, bool isCorrect = isList<TList>>
struct SumImpl {
  static_assert(isList<TList>,
                "The second argument of Sum MUST be an element list!");
};

template<class TList>
struct SumImpl<TList, true> {
private:
  using T = TypeOf<TList>;

  template<T x, T y>
  struct sum : Value_t<T, x + y> {};

public:
  using value_type = T;
  static constexpr value_type value = FoldL0T<sum, Prepend1<T{0}, TList>>;
};

template<class TList, bool isCorrect = isList<TList>>
struct ProdImpl {
  static_assert(isList<TList>,
                "The second argument of Prod MUST be an element list!");
};

template<class TList>
struct ProdImpl<TList, true> {
private:
  using T = TypeOf<TList>;
  template<T x, T y>
  struct prod : Value_t<T, x * y> {};

public:
  using value_type = T;
  static constexpr value_type value = FoldL0T<prod, Prepend1<T{1}, TList>>;
};
} // namespace detail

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
// Sort
//--------------------------------------------------------------------------------

namespace detail {

template<auto P, class TList, bool isCorrect = isList<TList>>
struct SortFImpl;

template<template<auto, auto> class P, class TList,
         bool isCorrect = isList<TList>>
struct SortTImpl;

template<class P, class TList, bool isCorrect = isList<TList>>
struct SortCImpl;
} // namespace detail

template<auto P, class TList>
struct SortF_t : detail::SortFImpl<P, std::remove_cv_t<TList>> {};

template<auto P, class TList>
using SortF = typename SortF_t<P, TList>::type;

template<class WP, class WList>
struct SortF_w : SortF_t<WP::value, typename WList::type> {};

template<class WP, class WList>
using SortF_u = typename SortF_w<WP, WList>::type;

template<template<auto, auto> class P, class TList>
struct SortT_t : detail::SortTImpl<P, std::remove_cv_t<TList>> {};

template<template<auto, auto> class P, class TList>
using SortT = typename SortT_t<P, TList>::type;

template<class WP, class WList>
struct SortT_w : SortT_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
using SortT_u = typename SortT_w<WP, WList>::type;

template<class P, class TList>
struct SortC_t : detail::SortCImpl<P, std::remove_cv_t<TList>> {};

template<class P, class TList>
using SortC = typename SortC_t<P, TList>::type;

template<class WP, class WList>
struct SortC_w : SortC_t<typename WP::type, typename WList::type> {};

template<class WP, class WList>
using SortC_u = typename SortC_w<WP, WList>::type;

namespace detail {

template<auto P, class TList, bool isCorrect>
struct SortFImpl {
  static_assert(isList<TList>,
                "The second argument of Sort MUST be an element list!");
};

template<auto P, class TList>
struct SortFImpl<P, TList, true> {
private:
  template<auto Pr, class List>
  struct SortNonEmpty_t {
    using T = TypeOf<List>;
    static constexpr T min_T(T x, T y) {
      return (Pr(x, y) ? x : y);
    }
    static constexpr T min = FoldL0F<min_T, List>;
    using Tail = EraseFirst<List, min>;
    using SortedTail = SortF<Pr, Tail>;

  public:
    using type = Prepend1<min, SortedTail>;
  };

public:
  using type =
      IfElse_u<isEmpty<TList>, Type_t<TList>, SortNonEmpty_t<P, TList>>;
};

template<template<auto, auto> class P, class TList, bool isCorrect>
struct SortTImpl {
  static_assert(isList<TList>,
                "The second argument of Sort MUST be an element list!");
};

template<template<auto, auto> class P, class TList>
struct SortTImpl<P, TList, true> {
private:
  template<template<auto, auto> class Pr, class List>
  struct SortNonEmpty_t {
    using T = TypeOf<List>;
    template<T x, T y>
    struct MinT : Value_t<T, (Pr<x, y>::value ? x : y)> {};
    static constexpr T min = FoldL0T<MinT, List>;
    using Tail = EraseFirst<List, min>;
    using SortedTail = SortT<Pr, Tail>;

  public:
    using type = Prepend1<min, SortedTail>;
  };

public:
  using type =
      IfElse_u<isEmpty<TList>, Type_t<TList>, SortNonEmpty_t<P, TList>>;
};

template<class P, class TList, bool isCorrect>
struct SortCImpl {
  static_assert(isList<TList>,
                "The second argument of Sort MUST be an element list!");
};

template<class P, class TList>
struct SortCImpl<P, TList, true> {
private:
  template<class Pr, class List>
  struct SortNonEmpty_t {
    using T = TypeOf<List>;
    struct MinT {
      constexpr T operator()(T x, T y) const {
        return (Pr()(x, y) ? x : y);
      }
    };
    static constexpr T min = FoldL0C<MinT, List>;
    using Tail = EraseFirst<List, min>;
    using SortedTail = SortC<Pr, Tail>;

  public:
    using type = Prepend1<min, SortedTail>;
  };

public:
  using type =
      IfElse_u<isEmpty<TList>, Type_t<TList>, SortNonEmpty_t<P, TList>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// EraseAt
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class IList>
struct EraseCheckImpl {
  template<class TList1, class IList1>
  struct areIndsBounded_t {
    template<int ind>
    struct isBoundedBy_t : Bool_t<(0 <= ind)> {};
    using CheckList = MapT<isBoundedBy_t, IList>;
    using value_type = bool;
    static constexpr value_type value = FoldLT<Logic::And2_t, true, CheckList>;
  };
  using value_type = bool;
  static constexpr value_type value =
      Logic::And_u<isList_t<TList>, isList_t<IList>,
                   Logic::areSame2_w<Values::Type_t<int>, TypeOf_t<IList>>,
                   areIndsBounded_t<TList, IList>>;
};

template<class TList, class IList>
struct EraseCheck_t : EraseCheckImpl<TList, IList> {};

template<class TList, class IList>
constexpr bool EraseCheck = EraseCheck_t<TList, IList>::value;

template<class TList, class IList, bool isCorrect = EraseCheck<TList, IList>>
struct EraseAtImpl {
  static_assert(isList<TList>,
                "The first artument of EraseAt MUST be an type list!");
  static_assert(
      EL::isList<IList>,
      "The second artument of EraseAt MUST be an element list of integers!");
  static_assert(Logic::areSame2_u<Type_t<int>, EL::TypeOf_t<IList>>,
                "The type of indices MUST be int!");
  static_assert(
      Logic::Imply_u<Logic::And_w<isList_t<TList>, EL::isList_t<IList>,
                                  Logic::areSame2_w<Values::Type_t<int>,
                                                    EL::TypeOf_t<IList>>>,
                     EraseCheck_t<TList, IList>>,
      "The indices in the second argument of EraseAt MUST be non-negative!");
  using type = void;
};

template<class TList, class IList>
struct EraseAtImpl<TList, IList, true> {
  using SIList = SortT<Logic::isGreater_t, NoDuplicates<IList>>;
  template<class TList1, class IList1>
  struct EraseINonEmpty_t {
    using TList2 = Erase1At<TList1, EL::Front<IList1>>;
    using type = typename EraseAtImpl<TList2, EL::PopFront<IList1>, true>::type;
  };
  using type = IfElse_u<EL::isEmpty<SIList>, Type_t<TList>,
                        EraseINonEmpty_t<TList, SIList>>;
};
} // namespace detail
template<class TList, class IList>
struct EraseAt_t
    : detail::EraseAtImpl<std::remove_cv_t<TList>, std::remove_cv_t<IList>> {};

template<class TList, class IList>
using EraseAt = typename EraseAt_t<TList, IList>::type;

template<class WList, class WIList>
struct EraseAt_w : EraseAt_t<typename WList::type, typename WIList::type> {};

template<class WList, class WIList>
using EraseAt_u = typename EraseAt_w<WList, WIList>::type;
//--------------------------------------------------------------------------------
// MakeList
//--------------------------------------------------------------------------------

namespace detail {

enum class MakeListStatus { Positive, Zero, Negative };

template<class T, T begin, T end, T step>
struct MakeListCheckImpl {
  using value_type = MakeListStatus;
  static constexpr value_type value = (step > 0     ? MakeListStatus::Positive
                                       : (step < 0) ? MakeListStatus::Negative
                                                    : MakeListStatus::Zero);
};

template<class T, T begin, T end, T step>
constexpr MakeListStatus MakeListCheck =
    MakeListCheckImpl<T, begin, end, step>::value;

template<class T, T begin, T end, T step, bool isNotEmpty = (begin < end)>
struct MakeListPositiveImpl;

template<class T, T begin, T end, T step>
using MakeIntListPositive =
    typename MakeListPositiveImpl<T, begin, end, step>::type;

template<class T, T begin, T end, T step, bool isNotEmpty>
struct MakeListPositiveImpl {
  static_assert(step > 0, "Internal Error of MakeIntList!");
  using type = List<T>;
};

template<class T, T begin, T end, T step>
struct MakeListPositiveImpl<T, begin, end, step, true> {
  static_assert(step > 0, "Internal Error of MakeIntList!");
  using type = Prepend1<begin, MakeIntListPositive<T, begin + step, end, step>>;
};

template<class T, T begin, T end, T step, bool isNotEmpty = (begin > end)>
struct MakeListNegativeImpl;

template<class T, T begin, T end, T step>
using MakeIntListNegative =
    typename MakeListNegativeImpl<T, begin, end, step>::type;

template<class T, T begin, T end, T step, bool isNotEmpty>
struct MakeListNegativeImpl {
  static_assert(step < 0, "Internal Error of MakeIntList!");
  using type = List<T>;
};
template<class T, T begin, T end, T step>
struct MakeListNegativeImpl<T, begin, end, step, true> {
  static_assert(step < 0, "Internal Error of MakeIntList!");
  using type = Prepend1<begin, MakeIntListNegative<T, begin + step, end, step>>;
};

template<class T, T begin, T end, T step,
         MakeListStatus status = MakeListCheck<T, begin, end, step>>
struct MakeListImpl {
  static_assert(step == 0,
                "The step paremeter MUST be non-zero in MakeIntList!");
};

template<class T, T begin, T end, T step>
struct MakeListImpl<T, begin, end, step, MakeListStatus::Positive> {
  using type = MakeIntListPositive<T, begin, end, step>;
};

template<class T, T begin, T end, T step>
struct MakeListImpl<T, begin, end, step, MakeListStatus::Negative> {
  using type = MakeIntListNegative<T, begin, end, step>;
};
} // namespace detail

template<class T, T begin, T end, T step = 1>
struct MakeList_t : detail::MakeListImpl<T, begin, end, step> {};

template<class T, T begin, T end, T step = 1>
using MakeList = typename MakeList_t<T, begin, end, step>::type;

template<class WBegin, class WEnd,
         class WStep = Value_t<typename WBegin::value_type, 1>>
struct MakeList_w : MakeList_t<typename WBegin::value_type, WBegin::value,
                               WEnd::value, WStep::value> {
  static_assert(areSame<typename WBegin::value_type, typename WEnd::value_type,
                        typename WStep::value_type>,
                "The types of the elements of MakeList MUST be the same!");
};

template<class WBegin, class WEnd,
         class WStep = Value_t<typename WBegin::value_type, 1>>
using MakeList_u = typename MakeList_w<WBegin, WEnd, WStep>::type;
} // namespace EL
} // namespace ext