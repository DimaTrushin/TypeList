#pragma once

#include "AListBasic.h"
#include "EListBasic.h"
#include "TListBasic.h"
#include "Values.h"

#include <cstddef>

namespace ext {
//--------------------------------------------------------------------------------
// EL
//--------------------------------------------------------------------------------
namespace EL {
//--------------------------------------------------------------------------------
// FromTList0
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct ContainsElemsWrappers_t : TL::fast::ifAll_t<Values::isValue_t, TList> {};

template<class TList>
struct HasSameTypeElems_t {
private:
  template<class List>
  struct HasSameTypeElemsNonEmpty_t {
  private:
    using ListOfTypes_t = TL::fast::Map<Values::TypeOf_u, List>;
    template<class T>
    struct isAsFirst : areSame2_t<T, TL::fast::Front<ListOfTypes_t>> {};

  public:
    using value_type = bool;
    static constexpr bool value = TL::fast::ifAll<isAsFirst, ListOfTypes_t>;
  };

public:
  using value_type = bool;
  static constexpr bool value =
      IfElse_v<TL::isEmpty<TList>, Bool_t<true>,
               HasSameTypeElemsNonEmpty_t<TList>>;
};

template<class TList>
struct FromTList0CheckImpl
    : And_w<TL::fast::isNonEmptyList_t<TList>, ContainsElemsWrappers_t<TList>,
            HasSameTypeElems_t<TList>> {};

template<class TList>
constexpr bool FromTList0Check = FromTList0CheckImpl<TList>::value;

template<class TList, template<class U, U...> class TList1,
         bool isCorrect = FromTList0Check<TList>>
struct FromTList0Impl {
  static_assert(
      TL::fast::isNonEmptyList<TList>,
      "The first argument of FromTList0 MUST be a non-empty type list!");
  static_assert(
      Imply_u<TL::fast::isNonEmptyList_t<TList>,
              ContainsElemsWrappers_t<TList>>,
      "The elements of the type list in FromTList0 MUST be value wrappers!");
  static_assert(
      Imply_u<And_w<TL::fast::isNonEmptyList_t<TList>,
                    ContainsElemsWrappers_t<TList>>,
              HasSameTypeElems_t<TList>>,
      "The elements of the type list in FromTList0 MUST be wrappers for "
      "elements of the same "
      "type!");
  using type = void;
};

template<template<class...> class TList, class... Ts,
         template<class U, U...> class TList1>
struct FromTList0Impl<TList<Ts...>, TList1, true> {
  using type = TList1<detail::TypeOfFirst<Ts::value...>, Ts::value...>;
};
} // namespace detail

namespace fast {
template<class TList, template<class U, U...> class TList1>
struct FromTList0_t : detail::FromTList0Impl<TList, TList1, true> {};

template<class TList, template<class U, U...> class TList1>
using FromTList0 = typename FromTList0_t<TList, TList1>::type;

template<class WList, class WList1>
struct FromTList0_w
    : FromTList0_t<typename WList::type, WList1::template type> {};

template<class WList, class WList1>
using FromTList0_u = typename FromTList0_w<WList, WList1>::type;
} // namespace fast

template<class TList, template<class U, U...> class TList1>
struct FromTList0_t : detail::FromTList0Impl<std::remove_cv_t<TList>, TList1> {
};

template<class TList, template<class U, U...> class TList1>
using FromTList0 = typename FromTList0_t<TList, TList1>::type;

template<class WList, class WList1>
struct FromTList0_w
    : FromTList0_t<typename WList::type, WList1::template type> {};

template<class WList, class WList1>
using FromTList0_u = typename FromTList0_w<WList, WList1>::type;
//--------------------------------------------------------------------------------
// FromTList
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T>
struct HasElemTypeAs_t {
  template<class U>
  struct isAsT : areSame2_t<typename U::value_type, T> {};
  using value_type = bool;
  static constexpr bool value = TL::fast::ifAll<isAsT, TList>;
};

template<class TList, class T>
struct FromTListCheckImpl
    : And_w<TL::fast::isList_t<TList>, ContainsElemsWrappers_t<TList>,
            HasElemTypeAs_t<TList, T>> {};

template<class TList, class T>
constexpr bool FromTListCheck = FromTListCheckImpl<TList, T>::value;

template<class TList, template<class U, U...> class TList1, class T,
         bool isCorrect = FromTListCheck<TList, T>>
struct FromTListImpl {
  static_assert(TL::fast::isList<TList>,
                "The first argument of FromTList MUST be a type list!");
  static_assert(
      Imply_u<TL::fast::isList_t<TList>, ContainsElemsWrappers_t<TList>>,
      "The elements of the type list in FromTList MUST be value wrappers!");
  static_assert(
      Imply_u<And_w<TL::fast::isList_t<TList>, ContainsElemsWrappers_t<TList>>,
              HasElemTypeAs_t<TList, T>>,
      "The elements of the type list in FromTList MUST be wrappers for "
      "elements of the type specified in the third argument!");
  using type = void;
};

template<template<class...> class TList, class... Ts,
         template<class U, U...> class TList1, class T>
struct FromTListImpl<TList<Ts...>, TList1, T, true> {
  using type = TList1<T, Ts::value...>;
};
} // namespace detail

namespace fast {
template<class TList, template<class U, U...> class TList1, class T>
struct FromTList_t : detail::FromTListImpl<TList, TList1, T, true> {};

template<class TList, template<class U, U...> class TList1, class T>
using FromTList = typename FromTList_t<TList, TList1, T>::type;

template<class WList, class WList1, class W>
struct FromTList_w : FromTList_t<typename WList::type, WList1::template type,
                                 typename W::type> {};

template<class WList, class WList1, class W>
using FromTList_u = typename FromTList_w<WList, WList1, W>::type;
} // namespace fast

template<class TList, template<class U, U...> class TList1, class T>
struct FromTList_t : detail::FromTListImpl<std::remove_cv_t<TList>, TList1, T> {
};

template<class TList, template<class U, U...> class TList1, class T>
using FromTList = typename FromTList_t<TList, TList1, T>::type;

template<class WList, class WList1, class W>
struct FromTList_w : FromTList_t<typename WList::type, WList1::template type,
                                 typename W::type> {};

template<class WList, class WList1, class W>
using FromTList_u = typename FromTList_w<WList, WList1, W>::type;
//--------------------------------------------------------------------------------
// FromAList0
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct areSameTypeInList_t : Bool_t<false> {};

template<template<auto...> class TList, auto... Es>
struct areSameTypeInList_t<TList<Es...>> : areSameType_t<Es...> {};

template<class TList>
struct FromAList0Check_t
    : And_w<AL::fast::isNonEmptyList_t<TList>, areSameTypeInList_t<TList>> {};

template<class TList>
constexpr bool FromAList0Check = FromAList0Check_t<TList>::value;

template<class TList, template<class U, U...> class TList1,
         bool isCorrect = FromAList0Check<TList>>
struct FromAList0Impl {
  static_assert(
      AL::fast::isNonEmptyList<TList>,
      "The first argument of FromAList0 MUST be a non-empty element list!");
  static_assert(
      Imply_u<AL::fast::isNonEmptyList_t<TList>, areSameTypeInList_t<TList>>,
      "The elements of the list in FromAList0 MUST be of the same type!");
  using type = void;
};

template<template<auto...> class TList, auto... Es,
         template<class U, U...> class TList1>
struct FromAList0Impl<TList<Es...>, TList1, true> {
  using type = TList1<TypeOfFirst<Es...>, Es...>;
};
} // namespace detail

namespace fast {
template<class TList, template<class U, U...> class TList1>
struct FromAList0_t : detail::FromAList0Impl<TList, TList1, true> {};

template<class TList, template<class U, U...> class TList1>
using FromAList0 = typename FromAList0_t<TList, TList1>::type;

template<class WList, class WList1>
struct FromAList0_w
    : FromAList0_t<typename WList::type, WList1::template type> {};

template<class WList, class WList1>
using FromAList0_u = typename FromAList0_w<WList, WList1>::type;
} // namespace fast

template<class TList, template<class U, U...> class TList1>
struct FromAList0_t : detail::FromAList0Impl<std::remove_cv_t<TList>, TList1> {
};

template<class TList, template<class U, U...> class TList1>
using FromAList0 = typename FromAList0_t<TList, TList1>::type;

template<class WList, class WList1>
struct FromAList0_w
    : FromAList0_t<typename WList::type, WList1::template type> {};

template<class WList, class WList1>
using FromAList0_u = typename FromAList0_w<WList, WList1>::type;
//--------------------------------------------------------------------------------
// FromAList
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T>
struct OfTypeAs_t {
  template<auto E>
  struct isAsT : areSame2_t<Values::TypeOf<E>, T> {};
  using value_type = bool;
  static constexpr bool value = AL::fast::ifAllT<isAsT, TList>;
};

template<class TList, class T>
struct FromAList_t : And_w<AL::fast::isList_t<TList>, OfTypeAs_t<TList, T>> {};

template<class TList, class T>
constexpr bool FromAListCheck = FromAList_t<TList, T>::value;

template<class TList, template<class U, U...> class TList1, class T,
         bool isCorrect = FromAListCheck<TList, T>>
struct FromAListImpl {
  static_assert(AL::fast::isList<TList>,
                "The first argument of FromAList MUST be an element list!");
  static_assert(
      Imply_u<AL::fast::isList_t<TList>, OfTypeAs_t<TList, T>>,
      "The elements of the list in FromAList MUST be of the same type!");
  using type = void;
};

template<template<auto...> class TList, auto... Es,
         template<class U, U...> class TList1, class T>
struct FromAListImpl<TList<Es...>, TList1, T, true> {
  using type = TList1<T, Es...>;
};
} // namespace detail

namespace fast {
template<class TList, template<class U, U...> class TList1, class T>
struct FromAList_t : detail::FromAListImpl<TList, TList1, T, true> {};

template<class TList, template<class U, U...> class TList1, class T>
using FromAList = typename FromAList_t<TList, TList1, T>::type;

template<class WList, class WList1, class W>
struct FromAList_w : FromAList_t<typename WList::type, WList1::template type,
                                 typename W::type> {};

template<class WList, class WList1, class W>
using FromAList_u = typename FromAList_w<WList, WList1, W>::type;
} // namespace fast

template<class TList, template<class U, U...> class TList1, class T>
struct FromAList_t : detail::FromAListImpl<std::remove_cv_t<TList>, TList1, T> {
};

template<class TList, template<class U, U...> class TList1, class T>
using FromAList = typename FromAList_t<TList, TList1, T>::type;

template<class WList, class WList1, class W>
struct FromAList_w : FromAList_t<typename WList::type, WList1::template type,
                                 typename W::type> {};

template<class WList, class WList1, class W>
using FromAList_u = typename FromAList_w<WList, WList1, W>::type;
} // namespace EL
//--------------------------------------------------------------------------------
// AL
//--------------------------------------------------------------------------------
namespace AL {
//--------------------------------------------------------------------------------
// FromEList
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, template<auto...> class TList1>
struct FromEListImpl {
  static_assert(EL::fast::isList<TList>, "The first argument of FromEList MUST "
                                         "be an element list of fixed type!");
  using type = void;
};

template<class T, template<class U, U...> class TList, T... Es,
         template<auto...> class TList1>
struct FromEListImpl<TList<T, Es...>, TList1> {
  using type = TList1<Es...>;
};
} // namespace detail

namespace fast {
template<class TList, template<auto...> class TList1 = List>
struct FromEList_t : detail::FromEListImpl<TList, TList1> {};

template<class TList, template<auto...> class TList1 = List>
using FromEList = typename FromEList_t<TList, TList1>::type;

template<class WList, class WList1 = ListTemplate_t<List<>>>
struct FromEList_w : FromEList_t<typename WList::type, WList1::template type> {
};

template<class WList, class WList1 = ListTemplate_t<List<>>>
using FromEList_u = typename FromEList_w<WList, WList1>::type;
} // namespace fast

template<class TList, template<auto...> class TList1 = List>
struct FromEList_t : detail::FromEListImpl<std::remove_cv_t<TList>, TList1> {};

template<class TList, template<auto...> class TList1 = List>
using FromEList = typename FromEList_t<TList, TList1>::type;

template<class WList, class WList1 = ListTemplate_t<List<>>>
struct FromEList_w : FromEList_t<typename WList::type, WList1::template type> {
};

template<class WList, class WList1 = ListTemplate_t<List<>>>
using FromEList_u = typename FromEList_w<WList, WList1>::type;
//--------------------------------------------------------------------------------
// FromTList
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct HasElemWrappers_t : TL::fast::ifAll_t<Values::isValue_t, TList> {};

template<class TList>
struct FromTListCheckImpl
    : And_w<TL::fast::isList_t<TList>, HasElemWrappers_t<TList>> {};

template<class TList>
constexpr bool FromTListCheck = FromTListCheckImpl<TList>::value;

template<class TList, template<auto...> class TList1,
         bool isCorrect = FromTListCheck<TList>>
struct FromTListImpl {
  static_assert(TL::fast::isList<TList>,
                "The first argument of FromTList MUST be a type list!");
  static_assert(Imply_u<TL::fast::isList_t<TList>, FromTListCheckImpl<TList>>,
                "The elements of the type list MUST be value wrappers!");
  using type = void;
};

template<template<class...> class TList, class... Ts,
         template<auto...> class TList1>
struct FromTListImpl<TList<Ts...>, TList1, true> {
  using type = TList1<Ts::value...>;
};
} // namespace detail

namespace fast {
template<class TList, template<auto...> class TList1 = List>
struct FromTList_t : detail::FromTListImpl<TList, TList1, true> {};

template<class TList, template<auto...> class TList1 = List>
using FromTList = typename FromTList_t<TList, TList1>::type;

template<class WList, class WList1 = ListTemplate_t<List<>>>
struct FromTList_w : FromTList_t<typename WList::type, WList1::template type> {
};

template<class WList, class WList1 = ListTemplate_t<List<>>>
using FromTList_u = typename FromTList_w<WList, WList1>::type;
} // namespace fast

template<class TList, template<auto...> class TList1 = List>
struct FromTList_t : detail::FromTListImpl<std::remove_cv_t<TList>, TList1> {};

template<class TList, template<auto...> class TList1 = List>
using FromTList = typename FromTList_t<TList, TList1>::type;

template<class WList, class WList1 = ListTemplate_t<List<>>>
struct FromTList_w : FromTList_t<typename WList::type, WList1::template type> {
};

template<class WList, class WList1 = ListTemplate_t<List<>>>
using FromTList_u = typename FromTList_w<WList, WList1>::type;
} // namespace AL
//--------------------------------------------------------------------------------
// TL
//--------------------------------------------------------------------------------
namespace TL {
//--------------------------------------------------------------------------------
// FromEList
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, template<class...> class TList1>
struct FromEListImpl {
  static_assert(EL::fast::isList<TList>,
                "The first argument of FromEList MUST be an element list!");
  using type = void;
};

template<template<class U, U...> class TList, class T, T... Es,
         template<class...> class TList1>
struct FromEListImpl<TList<T, Es...>, TList1> {
  using type = TList1<Value_t<T, Es>...>;
};
} // namespace detail

namespace fast {
template<class TList, template<class...> class TList1 = List>
struct FromEList_t : detail::FromEListImpl<TList, TList1> {};

template<class TList, template<class...> class TList1 = List>
using FromEList = typename FromEList_t<TList, TList1>::type;

template<class WList, class WList1 = ListTemplate_t<List<>>>
struct FromEList_w : FromEList_t<typename WList::type, WList1::template type> {
};

template<class WList, class WList1 = ListTemplate_t<List<>>>
using FromEList_u = typename FromEList_w<WList, WList1>::type;
} // namespace fast

template<class TList, template<class...> class TList1 = List>
struct FromEList_t : detail::FromEListImpl<std::remove_cv_t<TList>, TList1> {};

template<class TList, template<class...> class TList1 = List>
using FromEList = typename FromEList_t<TList, TList1>::type;

template<class WList, class WList1 = ListTemplate_t<List<>>>
struct FromEList_w : FromEList_t<typename WList::type, WList1::template type> {
};

template<class WList, class WList1 = ListTemplate_t<List<>>>
using FromEList_u = typename FromEList_w<WList, WList1>::type;
//--------------------------------------------------------------------------------
// FromAList
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, template<class...> class TList1>
struct FromAListImpl {
  static_assert(AL::fast::isList<TList>,
                "The first argument of FromEList MUST be an element list!");
  using type = void;
};

template<template<auto...> class TList, auto... Es,
         template<class...> class TList1>
struct FromAListImpl<TList<Es...>, TList1> {
  using type = TList1<Values::MakeValue<Es>...>;
};
} // namespace detail

namespace fast {
template<class TList, template<class...> class TList1 = List>
struct FromAList_t : detail::FromAListImpl<TList, TList1> {};

template<class TList, template<class...> class TList1 = List>
using FromAList = typename FromAList_t<TList, TList1>::type;

template<class WList, class WList1 = ListTemplate_t<List<>>>
struct FromAList_w : FromAList_t<typename WList::type, WList1::template type> {
};

template<class WList, class WList1 = ListTemplate_t<List<>>>
using FromAList_u = typename FromAList_w<WList, WList1>::type;
} // namespace fast

template<class TList, template<class...> class TList1 = List>
struct FromAList_t : detail::FromAListImpl<std::remove_cv_t<TList>, TList1> {};

template<class TList, template<class...> class TList1 = List>
using FromAList = typename FromAList_t<TList, TList1>::type;

template<class WList, class WList1 = ListTemplate_t<List<>>>
struct FromAList_w : FromAList_t<typename WList::type, WList1::template type> {
};

template<class WList, class WList1 = ListTemplate_t<List<>>>
using FromAList_u = typename FromAList_w<WList, WList1>::type;
//--------------------------------------------------------------------------------
// MapFromEL
//--------------------------------------------------------------------------------

namespace detail {
template<template<auto> class F, class AList, template<class...> class TList>
struct MapFromELImpl {
  static_assert(EL::fast::isList<AList>,
                "The second argument of MapFromEL MUST be an element list!");
  using type = void;
};

template<template<auto> class F, template<class U, U...> class EList, class T,
         T... Es, template<class...> class TList>
struct MapFromELImpl<F, EList<T, Es...>, TList> {
  using type = TList<F<Es>...>;
};
} // namespace detail

namespace fast {
template<template<auto> class F, class AList,
         template<class...> class TList = TL::List>
struct MapFromEL_t : detail::MapFromELImpl<F, AList, TList> {};

template<template<auto> class F, class AList,
         template<class...> class TList = TL::List>
using MapFromEL = typename MapFromEL_t<F, AList, TList>::type;

template<class WF, class WAList, class WTList = ListTemplate_t<List<>>>
struct MapFromEL_w : MapFromEL_t<WF::template type, typename WAList::type,
                                 WTList::template type> {};

template<class WF, class WAList, class WTList = ListTemplate_t<List<>>>
using MapFromEL_u = typename MapFromEL_w<WF, WAList, WTList>::type;
} // namespace fast

template<template<auto> class F, class AList,
         template<class...> class TList = TL::List>
struct MapFromEL_t : detail::MapFromELImpl<F, std::remove_cv_t<AList>, TList> {
};

template<template<auto> class F, class AList,
         template<class...> class TList = TL::List>
using MapFromEL = typename MapFromEL_t<F, AList, TList>::type;

template<class WF, class WAList, class WTList = ListTemplate_t<List<>>>
struct MapFromEL_w : MapFromEL_t<WF::template type, typename WAList::type,
                                 WTList::template type> {};

template<class WF, class WAList, class WTList = ListTemplate_t<List<>>>
using MapFromEL_u = typename MapFromEL_w<WF, WAList, WTList>::type;
//--------------------------------------------------------------------------------
// MapFromAL
//--------------------------------------------------------------------------------

namespace detail {
template<template<auto> class F, class AList, template<class...> class TList>
struct MapFromALImpl {
  static_assert(AL::fast::isList<AList>,
                "The second argument of MapFromAL MUST be an element list!");
  using type = void;
};

template<template<auto> class F, template<auto...> class AList, auto... Es,
         template<class...> class TList>
struct MapFromALImpl<F, AList<Es...>, TList> {
  using type = TList<F<Es>...>;
};
} // namespace detail

namespace fast {
template<template<auto> class F, class AList,
         template<class...> class TList = TL::List>
struct MapFromAL_t : detail::MapFromALImpl<F, AList, TList> {};

template<template<auto> class F, class AList,
         template<class...> class TList = TL::List>
using MapFromAL = typename MapFromAL_t<F, AList, TList>::type;

template<class WF, class WAList, class WTList = ListTemplate_t<List<>>>
struct MapFromAL_w : MapFromAL_t<WF::template type, typename WAList::type,
                                 WTList::template type> {};

template<class WF, class WAList, class WTList = ListTemplate_t<List<>>>
using MapFromAL_u = typename MapFromAL_w<WF, WAList, WTList>::type;
} // namespace fast

template<template<auto> class F, class AList,
         template<class...> class TList = TL::List>
struct MapFromAL_t : detail::MapFromALImpl<F, std::remove_cv_t<AList>, TList> {
};

template<template<auto> class F, class AList,
         template<class...> class TList = TL::List>
using MapFromAL = typename MapFromAL_t<F, AList, TList>::type;

template<class WF, class WAList, class WTList = ListTemplate_t<List<>>>
struct MapFromAL_w : MapFromAL_t<WF::template type, typename WAList::type,
                                 WTList::template type> {};

template<class WF, class WAList, class WTList = ListTemplate_t<List<>>>
using MapFromAL_u = typename MapFromAL_w<WF, WAList, WTList>::type;
} // namespace TL

//--------------------------------------------------------------------------------
// TL
//--------------------------------------------------------------------------------
namespace TL {
//--------------------------------------------------------------------------------
// IndicesOfIf
//--------------------------------------------------------------------------------

namespace detail {

template<template<class> class P, class TList,
         bool isCorrect = isPredicateOnList<P, TList>>
struct IndicesOfIfImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndicesOfIf MUST be a type list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateOnList_t<P, TList>>,
      "The first argument of IndicesOfIf MUST be a Predicate on types!");
  using type = void;
};

template<template<class> class P, template<class...> class L, class... Ts>
struct IndicesOfIfImpl<P, L<Ts...>, true> {
  static constexpr std::array<bool, sizeof...(Ts) + 1> mask = {
      bool(P<Ts>::value)..., false};
  using type = KeptIndices<mask>;
};
} // namespace detail

namespace fast {
template<template<class> class P, class TList>
struct IndicesOfIf_t : detail::IndicesOfIfImpl<P, TList, true> {};

template<template<class> class P, class TList>
using IndicesOfIf = typename IndicesOfIf_t<P, TList>::type;

template<class WP, class WList>
struct IndicesOfIf_w : IndicesOfIf_t<WP::template type, typename WList::type> {
};

template<class WP, class WList>
using IndicesOfIf_u = typename IndicesOfIf_w<WP, WList>::type;
} // namespace fast

template<template<class> class P, class TList>
struct IndicesOfIf_t : detail::IndicesOfIfImpl<P, std::remove_cv_t<TList>> {};

template<template<class> class P, class TList>
using IndicesOfIf = typename IndicesOfIf_t<P, TList>::type;

template<class WP, class WList>
struct IndicesOfIf_w : IndicesOfIf_t<WP::template type, typename WList::type> {
};

template<class WP, class WList>
using IndicesOfIf_u = typename IndicesOfIf_w<WP, WList>::type;
//--------------------------------------------------------------------------------
// IndexOfFirstIf
//--------------------------------------------------------------------------------

namespace detail {

template<template<class> class P, class TList,
         bool isCorrect = isPredicateOnList<P, TList>>
struct IndexOfFirstIfImpl;
}

namespace fast {
template<template<class> class P, class TList>
struct IndexOfFirstIf_t : detail::IndexOfFirstIfImpl<P, TList, true> {};

template<template<class> class P, class TList>
constexpr int IndexOfFirstIf = IndexOfFirstIf_t<P, TList>::value;

template<class WP, class WList>
struct IndexOfFirstIf_w
    : IndexOfFirstIf_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr int IndexOfFirstIf_u = IndexOfFirstIf_w<WP, WList>::value;
} // namespace fast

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

template<template<class> class P, class TList, bool isCorrect>
struct IndexOfFirstIfImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndexOfFirstIf MUST be a type list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateOnList_t<P, TList>>,
      "The first argument of IndexOfFirstIf MUST be a Predicate on types!");
  using value_type = int;
  static constexpr int value = -1;
};

template<template<class> class P, template<class...> class L, class... Ts>
struct IndexOfFirstIfImpl<P, L<Ts...>, true> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfFirst({bool(P<Ts>::value)..., false});
};
} // namespace detail
//--------------------------------------------------------------------------------
// IndexOfLastIf
//--------------------------------------------------------------------------------

namespace detail {

template<template<class> class P, class TList,
         bool isCorrect = isPredicateOnList<P, TList>>
struct IndexOfLastIfImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndexOfLastIf MUST be a type list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateOnList_t<P, TList>>,
      "The first argument of IndexOfLastIf MUST be a Predicate on types!");
  using value_type = int;
  static constexpr int value = -1;
};

template<template<class> class P, template<class...> class L, class... Ts>
struct IndexOfLastIfImpl<P, L<Ts...>, true> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfLast({bool(P<Ts>::value)..., false});
};
} // namespace detail

namespace fast {
template<template<class> class P, class TList>
struct IndexOfLastIf_t : detail::IndexOfLastIfImpl<P, TList, true> {};

template<template<class> class P, class TList>
constexpr int IndexOfLastIf = IndexOfLastIf_t<P, TList>::value;

template<class WP, class WList>
struct IndexOfLastIf_w
    : IndexOfLastIf_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
constexpr int IndexOfLastIf_u = IndexOfLastIf_w<WP, WList>::value;
} // namespace fast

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
// IndicesOf
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T>
struct IndicesOfImpl {
  static_assert(fast::isList<TList>,
                "The first argument of IndicesOf MUST be a type list!");
  using type = void;
};

template<class T, template<class...> class L, class... Ts>
struct IndicesOfImpl<L<Ts...>, T> {
  static constexpr std::array<bool, sizeof...(Ts) + 1> mask = {
      EXT_IS_SAME(T, Ts)..., false};
  using type = KeptIndices<mask>;
};
} // namespace detail

namespace fast {
template<class TList, class T>
struct IndicesOf_t : detail::IndicesOfImpl<TList, T> {};

template<class TList, class T>
using IndicesOf = typename IndicesOf_t<TList, T>::type;

template<class WList, class WT>
struct IndicesOf_w : IndicesOf_t<typename WList::type, typename WT::type> {};

template<class WList, class WT>
using IndicesOf_u = typename IndicesOf_w<WList, WT>::type;
} // namespace fast

template<class TList, class T>
struct IndicesOf_t : detail::IndicesOfImpl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
using IndicesOf = typename IndicesOf_t<TList, T>::type;

template<class WList, class WT>
struct IndicesOf_w : IndicesOf_t<typename WList::type, typename WT::type> {};

template<class WList, class WT>
using IndicesOf_u = typename IndicesOf_w<WList, WT>::type;
//--------------------------------------------------------------------------------
// IndexOfFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T>
struct IndexOfFirstImpl;
}

namespace fast {
template<class TList, class T>
struct IndexOfFirst_t : detail::IndexOfFirstImpl<TList, T> {};

template<class TList, class T>
constexpr int IndexOfFirst = IndexOfFirst_t<TList, T>::value;

template<class WList, class WT>
struct IndexOfFirst_w
    : IndexOfFirst_t<typename WList::type, typename WT::type> {};

template<class WList, class WT>
constexpr int IndexOfFirst_u = IndexOfFirst_w<WList, WT>::value;
} // namespace fast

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

template<class TList, class T>
struct IndexOfFirstImpl {
  static_assert(fast::isList<TList>,
                "The first argument of IndexOfFirst MUST be a type list!");
};

template<class T, template<class...> class L, class... Ts>
struct IndexOfFirstImpl<L<Ts...>, T> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfFirst({EXT_IS_SAME(T, Ts)..., false});
};
} // namespace detail
//--------------------------------------------------------------------------------
// IndexOfLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T>
struct IndexOfLastImpl {
  static_assert(fast::isList<TList>,
                "The first argument of IndexOfLast MUST be a type list!");
};

template<class T, template<class...> class L, class... Ts>
struct IndexOfLastImpl<L<Ts...>, T> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfLast({EXT_IS_SAME(T, Ts)..., false});
};
} // namespace detail

namespace fast {
template<class TList, class T>
struct IndexOfLast_t : detail::IndexOfLastImpl<TList, T> {};

template<class TList, class T>
constexpr int IndexOfLast = IndexOfLast_t<TList, T>::value;

template<class WList, class WT>
struct IndexOfLast_w : IndexOfLast_t<typename WList::type, typename WT::type> {
};

template<class WList, class WT>
constexpr int IndexOfLast_u = IndexOfLast_w<WList, WT>::value;
} // namespace fast

template<class TList, class T>
struct IndexOfLast_t : detail::IndexOfLastImpl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
constexpr int IndexOfLast = IndexOfLast_t<TList, T>::value;

template<class WList, class WT>
struct IndexOfLast_w : IndexOfLast_t<typename WList::type, typename WT::type> {
};

template<class WList, class WT>
constexpr int IndexOfLast_u = IndexOfLast_w<WList, WT>::value;
//--------------------------------------------------------------------------------
// NoDuplicates
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct NoDuplicatesImpl;
}

namespace fast {
template<class TList>
struct NoDuplicates_t : detail::NoDuplicatesImpl<TList> {};

template<class TList>
using NoDuplicates = typename NoDuplicates_t<TList>::type;

template<class WList>
struct NoDuplicates_w : NoDuplicates_t<typename WList::type> {};

template<class WList>
using NoDuplicates_u = typename NoDuplicates_w<WList>::type;
} // namespace fast

template<class TList>
struct NoDuplicates_t : detail::NoDuplicatesImpl<std::remove_cv_t<TList>> {};

template<class TList>
using NoDuplicates = typename NoDuplicates_t<TList>::type;

template<class WList>
struct NoDuplicates_w : NoDuplicates_t<typename WList::type> {};

template<class WList>
using NoDuplicates_u = typename NoDuplicates_w<WList>::type;

namespace detail {

template<class TList>
struct NoDuplicatesImpl {
  static_assert(fast::isList<TList>,
                "The argument of NoDuplicates MUST be a type list!");
  using type = void;
};

template<class TList, class Indices, Search search>
struct NoDuplicatesMask;

template<class TList, std::size_t index, class T>
struct IsFirstIn;

template<template<class...> class L, class... Ts, std::size_t index, class T>
struct IsFirstIn<L<Ts...>, index, T>
    : Bool_t<Logic::detail::indexOfFirst({EXT_IS_SAME(T, Ts)..., false}) ==
             int(index)> {};

// The set and the list are parameters, not members of a class specialized on
// the pack: an element of the expansion looks them up again.
template<class Set, class TList, class Indices, class... Ts>
struct NoDuplicatesMaskOf;

template<class Set, class TList, std::size_t... inds, class... Ts>
struct NoDuplicatesMaskOf<Set, TList, std::index_sequence<inds...>, Ts...> {
  static constexpr std::array<bool, sizeof...(Ts) + 1> value = {
      Logic::detail::Selected<EXT_IS_CONVERTIBLE(Set*, Box<Ts>*), Bool_t<true>,
                              IsFirstIn<TList, inds, Ts>>::value...,
      false};
};

// The first occurrence of every element is kept. The first occurrence is
// searched only for elements that are not unique.
template<template<class...> class L, class... Ts, std::size_t... inds>
struct NoDuplicatesMask<L<Ts...>, std::index_sequence<inds...>,
                        Search::boxSet>
    : NoDuplicatesMaskOf<typename BoxSetOf<L<Ts...>>::type, L<Ts...>,
                         std::index_sequence<inds...>, Ts...> {};

template<template<class...> class L, class... Ts, class Indices>
struct NoDuplicatesMask<L<Ts...>, Indices, Search::typeGroups> {
  static constexpr std::array<bool, sizeof...(Ts) + 1> value =
      firstsMask(TypeGroupsOf<L<Ts...>>::groups.firsts);
};

template<class TList, class Indices, Search search>
struct NoDuplicatesBy {
  using type = Pick<NoDuplicatesMask<TList, Indices, search>::value, TList>;
};

template<class TList, class Indices>
struct NoDuplicatesBy<TList, Indices, Search::distinct> {
  using type = TList;
};

template<class TList, class Indices>
struct NoDuplicatesPicked {
  using type =
      Pick<NoDuplicatesMask<TList, Indices, Search::typeGroups>::value, TList>;
};

// Pick costs the size of the list also when it keeps every element.
template<class TList, class Indices>
struct NoDuplicatesBy<TList, Indices, Search::typeGroups>
    : std::conditional_t<AreTypesUnique<Search::typeGroups, TList>::value,
                         NoDuplicatesBy<TList, Indices, Search::distinct>,
                         NoDuplicatesPicked<TList, Indices>> {};

template<template<class...> class L, class... Ts>
struct NoDuplicatesImpl<L<Ts...>>
    : NoDuplicatesBy<
          L<Ts...>, std::index_sequence_for<Ts...>,
          SearchOf<L<Ts...>, sizeof...(Ts), firstsGroupsSize>::value> {};
} // namespace detail
//--------------------------------------------------------------------------------
// EraseFirst1
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T>
struct EraseFirst1Impl;
}

namespace fast {
template<class TList, class T>
struct EraseFirst1_t : detail::EraseFirst1Impl<TList, T> {};

template<class TList, class T>
using EraseFirst1 = typename EraseFirst1_t<TList, T>::type;

template<class WList, class WT>
struct EraseFirst1_w : EraseFirst1_t<typename WList::type, typename WT::type> {
};

template<class WList, class WT>
using EraseFirst1_u = typename EraseFirst1_w<WList, WT>::type;
} // namespace fast

template<class TList, class T>
struct EraseFirst1_t : detail::EraseFirst1Impl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
using EraseFirst1 = typename EraseFirst1_t<TList, T>::type;

template<class WList, class WT>
struct EraseFirst1_w : EraseFirst1_t<typename WList::type, typename WT::type> {
};

template<class WList, class WT>
using EraseFirst1_u = typename EraseFirst1_w<WList, WT>::type;

namespace detail {

template<class TList, class T>
struct EraseFirst1Impl {
  static_assert(fast::isList<TList>,
                "First argument of EraseFirst1 MUST be a type list!");
  using type = void;
};

template<class T, template<class...> class L, class... Ts>
struct EraseFirst1Impl<L<Ts...>, T> {
  using TList = L<Ts...>;
  static constexpr int ind = fast::IndexOfFirst<TList, T>;
  using Ind = EL::List<int, ind>;
  using type = fast::Cut<TList, Ind>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// EraseLast1
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T>
struct EraseLast1Impl {
  static_assert(fast::isList<TList>,
                "First argument of EraseLast1 MUST be a type list!");
  using type = void;
};

template<class T, template<class...> class L, class... Ts>
struct EraseLast1Impl<L<Ts...>, T> {
  using TList = L<Ts...>;
  static constexpr int ind = fast::IndexOfLast<TList, T>;
  using Ind = EL::List<int, ind>;
  using type = fast::Cut<TList, Ind>;
};
} // namespace detail

namespace fast {
template<class TList, class T>
struct EraseLast1_t : detail::EraseLast1Impl<TList, T> {};

template<class TList, class T>
using EraseLast1 = typename EraseLast1_t<TList, T>::type;

template<class WList, class WT>
struct EraseLast1_w : EraseLast1_t<typename WList::type, typename WT::type> {};

template<class WList, class WT>
using EraseLast1_u = typename EraseLast1_w<WList, WT>::type;
} // namespace fast

template<class TList, class T>
struct EraseLast1_t : detail::EraseLast1Impl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
using EraseLast1 = typename EraseLast1_t<TList, T>::type;

template<class WList, class WT>
struct EraseLast1_w : EraseLast1_t<typename WList::type, typename WT::type> {};

template<class WList, class WT>
using EraseLast1_u = typename EraseLast1_w<WList, WT>::type;
//--------------------------------------------------------------------------------
// EraseFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, int size>
struct EraseFirstImpl;
}

namespace fast {
template<class TList, class T, int size>
struct EraseFirst_t : detail::EraseFirstImpl<TList, T, size> {};

template<class TList, class T, int size>
using EraseFirst = typename EraseFirst_t<TList, T, size>::type;

template<class WList, class WT, class Wsize>
struct EraseFirst_w
    : EraseFirst_t<typename WList::type, typename WT::type, Wsize::value> {};

template<class WList, class WT, class Wsize>
using EraseFirst_u = typename EraseFirst_w<WList, WT, Wsize>::type;
} // namespace fast

template<class TList, class T, int size>
struct EraseFirst_t : detail::EraseFirstImpl<std::remove_cv_t<TList>, T, size> {
};

template<class TList, class T, int size>
using EraseFirst = typename EraseFirst_t<TList, T, size>::type;

template<class WList, class WT, class Wsize>
struct EraseFirst_w
    : EraseFirst_t<typename WList::type, typename WT::type, Wsize::value> {};

template<class WList, class WT, class Wsize>
using EraseFirst_u = typename EraseFirst_w<WList, WT, Wsize>::type;

namespace detail {

template<class TList, class T, int size>
struct EraseFirstImpl {
  static_assert(fast::isList<TList>,
                "First argument of EraseFirst MUST be a type list!");
  using type = void;
};

template<class T, int size, template<class...> class L, class... Ts>
struct EraseFirstImpl<L<Ts...>, T, size> {
  using TList = L<Ts...>;
  using AllInds = fast::IndicesOf<TList, T>;
  using Ind = EL::fast::Head<AllInds, size>;
  using type = fast::Cut<TList, Ind>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// EraseLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, int size>
struct EraseLastImpl;
}

namespace fast {
template<class TList, class T, int size>
struct EraseLast_t : detail::EraseLastImpl<TList, T, size> {};

template<class TList, class T, int size>
using EraseLast = typename EraseLast_t<TList, T, size>::type;

template<class WList, class WT, class Wsize>
struct EraseLast_w
    : EraseLast_t<typename WList::type, typename WT::type, Wsize::value> {};

template<class WList, class WT, class Wsize>
using EraseLast_u = typename EraseLast_w<WList, WT, Wsize>::type;
} // namespace fast

template<class TList, class T, int size>
struct EraseLast_t : detail::EraseLastImpl<std::remove_cv_t<TList>, T, size> {};

template<class TList, class T, int size>
using EraseLast = typename EraseLast_t<TList, T, size>::type;

template<class WList, class WT, class Wsize>
struct EraseLast_w
    : EraseLast_t<typename WList::type, typename WT::type, Wsize::value> {};

template<class WList, class WT, class Wsize>
using EraseLast_u = typename EraseLast_w<WList, WT, Wsize>::type;

namespace detail {

template<class TList, class T, int size>
struct EraseLastImpl {
  static_assert(fast::isList<TList>,
                "First argument of EraseLast MUST be a type list!");
  using type = void;
};

template<class T, int size, template<class...> class L, class... Ts>
struct EraseLastImpl<L<Ts...>, T, size> {
  using TList = L<Ts...>;
  using AllInds = fast::IndicesOf<TList, T>;
  using Ind = EL::fast::Tail<AllInds, size>;
  using type = fast::Cut<TList, Ind>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// EraseAll
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T>
struct EraseAllImpl {
  static_assert(fast::isList<TList>,
                "First argument of EraseAll MUST be a type list!");
  using type = void;
};

template<class T, template<class...> class L, class... Ts>
struct EraseAllImpl<L<Ts...>, T> {
  using TList = L<Ts...>;
  static constexpr std::array<bool, sizeof...(Ts) + 1> mask = {
      !EXT_IS_SAME(Ts, T)..., false};
  using type = Pick<mask, TList>;
};
} // namespace detail

namespace fast {
template<class TList, class T>
struct EraseAll_t : detail::EraseAllImpl<TList, T> {};

template<class TList, class T>
using EraseAll = typename EraseAll_t<TList, T>::type;

template<class WList, class WT>
struct EraseAll_w : EraseAll_t<typename WList::type, typename WT::type> {};

template<class WList, class WT>
using EraseAll_u = typename EraseAll_w<WList, WT>::type;
} // namespace fast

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

template<template<class> class P, class TList,
         bool isCorrect = isPredicateOnList<P, TList>>
struct EraseAllIfImpl {
  static_assert(fast::isList<TList>,
                "The second argument of EraseAllIf MUST be a type list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateOnList_t<P, TList>>,
      "The first argument of EraseAllIf MUST be a Predicate on types!");
  using type = void;
};

template<template<class> class P, class TList>
struct EraseAllIfImpl<P, TList, true> {
private:
  template<class U>
  using NotP_t = Not_w<P<U>>;

public:
  using type = fast::Filter<NotP_t, TList>;
};
} // namespace detail

namespace fast {
template<template<class> class P, class TList>
struct EraseAllIf_t : detail::EraseAllIfImpl<P, TList, true> {};

template<template<class> class P, class TList>
using EraseAllIf = typename EraseAllIf_t<P, TList>::type;

template<class WP, class WList>
struct EraseAllIf_w : EraseAllIf_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
using EraseAllIf_u = typename EraseAllIf_w<WP, WList>::type;
} // namespace fast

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
template<class TList, int ind,
         bool isCorrect = (fast::isList<TList> && ind >= 0)>
struct Erase1AtImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Erase1At MUST be a type list!");
  static_assert(ind >= 0,
                "The second argument of Erase1At MUST be non-negative!");
  using type = void;
};

template<class TList, int ind>
struct Erase1AtImpl<TList, ind, true> {
  using type = fast::Cut<TList, EL::List<int, ind>>;
};
} // namespace detail

namespace fast {
template<class TList, int ind>
struct Erase1At_t : detail::Erase1AtImpl<TList, ind, true> {};

template<class TList, int ind>
using Erase1At = typename Erase1At_t<TList, ind>::type;

template<class WList, class WInd>
struct Erase1At_w : Erase1At_t<typename WList::type, WInd::value> {};

template<class WList, class WInd>
using Erase1At_u = typename Erase1At_w<WList, WInd>::type;
} // namespace fast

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

namespace fast {
template<class TList, class RList>
struct Diff_t : detail::DiffImpl<TList, RList, true> {};

template<class TList, class RList>
using Diff = typename Diff_t<TList, RList>::type;

template<class WList, class WRList>
struct Diff_w : Diff_t<typename WList::type, typename WRList::type> {};

template<class WList, class WRList>
using Diff_u = typename Diff_w<WList, WRList>::type;
} // namespace fast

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
  static_assert(fast::isList<TList>,
                "The first argument of Diff MUST be a type list!");
  static_assert(fast::isList<RList>,
                "The second argument of Diff MUST be a type list!");
  static_assert(Imply_u<And_w<fast::isList_t<TList>, fast::isList_t<RList>>,
                        fast::areSame2Lists_t<TList, RList>>,
                "The arguments of Diff MUST be the same type lists!");
  using type = void;
};

template<class TList, class RList, class Indices>
struct DiffMask;

// The number of the true conditions before the index.
template<std::size_t n>
constexpr int countBefore(const bool (&cs)[n], std::size_t index) noexcept {
  int count = 0;
  for (std::size_t i = 0; i < index; ++i) {
    count += cs[i];
  }
  return count;
}

template<class TList, class RList, std::size_t index, class T>
struct IsKeptIn;

template<template<class...> class L, class... Ts,
         template<class...> class R, class... Rs, std::size_t index, class T>
struct IsKeptIn<L<Ts...>, R<Rs...>, index, T>
    : Bool_t<(countBefore({EXT_IS_SAME(T, Ts)..., false}, index) >=
              Logic::detail::countOf({false, EXT_IS_SAME(T, Rs)...}))> {};

// As NoDuplicatesMaskOf.
template<class Set, class TList, class RList, class Indices, class... Ts>
struct DiffMaskOf;

template<class Set, class TList, class RList, std::size_t... inds,
         class... Ts>
struct DiffMaskOf<Set, TList, RList, std::index_sequence<inds...>, Ts...> {
  using RSet = typename BoxSetOf<RList>::type;
  // Not fast::Contains: gcc emits a symbol for every instantiation of a
  // variable template, and its name spells RList out.
  static constexpr std::array<bool, sizeof...(Ts) + 1> value = {
      Logic::detail::Selected<
          !EXT_IS_BASE_OF(Box<Ts>, RSet), Bool_t<true>,
          Logic::detail::Selected<
              EXT_IS_CONVERTIBLE(Set*, Box<Ts>*), Bool_t<false>,
              IsKeptIn<TList, RList, inds, Ts>>>::value...,
      false};
};

// An element is removed if it is among the first k occurrences of its type,
// where k is the number of occurrences of the type in RList. The occurrences
// are counted only for elements that are in RList and not unique in TList.
template<Search search, class TList, class RList, class Indices>
struct DiffMaskBy;

template<template<class...> class L, class... Ts,
         template<class...> class R, class... Rs, std::size_t... inds>
struct DiffMaskBy<Search::boxSet, L<Ts...>, R<Rs...>,
                  std::index_sequence<inds...>>
    : DiffMaskOf<typename BoxSetOf<L<Ts...>>::type, L<Ts...>, R<Rs...>,
                 std::index_sequence<inds...>, Ts...> {};

// Both lists are grouped together.
template<template<class...> class L, class... Ts,
         template<class...> class R, class... Rs, class Indices>
struct DiffMaskBy<Search::typeGroups, L<Ts...>, R<Rs...>, Indices> {
  static constexpr std::array<bool, sizeof...(Ts) + 1> value =
      typesRemainderMask<sizeof...(Ts)>(
          TypeGroupsOf<L<Ts...>, R<Rs...>>::groups.firsts);
};

template<template<class...> class L, class... Ts,
         template<class...> class R, class... Rs, class Indices>
struct DiffMask<L<Ts...>, R<Rs...>, Indices>
    : DiffMaskBy<DiffSearchOf<L<Ts...>, R<Rs...>, sizeof...(Ts),
                              sizeof...(Rs)>::value,
                 L<Ts...>, R<Rs...>, Indices> {};

template<template<class...> class L, class... Ts, class RList>
struct DiffImpl<L<Ts...>, RList, true> {
  using type = Pick<
      DiffMask<L<Ts...>, RList, std::index_sequence_for<Ts...>>::value,
      L<Ts...>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// ReplaceAt
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class IList, class U,
         bool isEList = EL::fast::isList<IList>,
         bool isCorrect = CutCheck<TList, IList>>
struct ReplaceAtImpl;
}

namespace fast {
template<class TList, class IList, class U>
struct ReplaceAt_t
    : detail::ReplaceAtImpl<TList, IList, U, EL::fast::isList<IList>, true> {};

template<class TList, class IList, class U>
using ReplaceAt = typename ReplaceAt_t<TList, IList, U>::type;

template<class WList, class WIList, class WU>
struct ReplaceAt_w : ReplaceAt_t<typename WList::type, typename WIList::type,
                                 typename WU::type> {};

template<class WList, class WIList, class WU>
using ReplaceAt_u = typename ReplaceAt_w<WList, WIList, WU>::type;
} // namespace fast

template<class TList, class IList, class U>
struct ReplaceAt_t : detail::ReplaceAtImpl<std::remove_cv_t<TList>, IList, U> {
};

template<class TList, class IList, class U>
using ReplaceAt = typename ReplaceAt_t<TList, IList, U>::type;

template<class WList, class WIList, class WU>
struct ReplaceAt_w : ReplaceAt_t<typename WList::type, typename WIList::type,
                                 typename WU::type> {};

template<class WList, class WIList, class WU>
using ReplaceAt_u = typename ReplaceAt_w<WList, WIList, WU>::type;

namespace detail {

template<class TList, class IList, class U, bool isEList, bool isCorrect>
struct ReplaceAtImpl {
  static_assert(fast::isList<TList>,
                "The first argument of ReplaceAt MUST be a type list!");
  static_assert(
      EL::fast::isList<IList> || AL::fast::isList<IList>,
      "The second argument of ReplaceAt MUST be an element list of integers!");
  static_assert(Imply_u<EL::fast::isList_t<IList>,
                        areSame2_w<Type_t<int>, EL::fast::TypeOf_t<IList>>>,
                "The type of indices MUST be int!");
  static_assert(
      Imply_u<AL::fast::isList_t<IList>, AL::fast::ifAllT_t<IsInt, IList>>,
      "The type of indices MUST be int!");
  using type = void;
};

template<class TList, auto& mask, class U, class Indices>
struct ReplacedAt;

template<template<class...> class L, class... Ts, auto& mask, class U,
         std::size_t... ks>
struct ReplacedAt<L<Ts...>, mask, U, std::index_sequence<ks...>> {
  using type = L<IfElse<mask[ks], Ts, U>...>;
};

template<class TList, template<class T, T...> class IL, int... inds, class U>
struct ReplaceAtImpl<TList, IL<int, inds...>, U, true, true> {
  using type = typename ReplacedAt<
      TList, Logic::detail::CutMaskOf<fast::Size<TList>, inds...>::value, U,
      std::make_index_sequence<fast::Size<TList>>>::type;
};

template<class TList, template<auto...> class IL, int... inds, class U>
struct ReplaceAtImpl<TList, IL<inds...>, U, false, true> {
  using type = typename ReplacedAt<
      TList, Logic::detail::CutMaskOf<fast::Size<TList>, inds...>::value, U,
      std::make_index_sequence<fast::Size<TList>>>::type;
};
} // namespace detail
//--------------------------------------------------------------------------------
// ReplaceFirst
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class T, class U>
struct ReplaceFirstImpl;
}

namespace fast {
template<class TList, class T, class U>
struct ReplaceFirst_t : detail::ReplaceFirstImpl<TList, T, U> {};

template<class TList, class T, class U>
using ReplaceFirst = typename ReplaceFirst_t<TList, T, U>::type;

template<class WList, class WT, class WU>
struct ReplaceFirst_w : ReplaceFirst_t<typename WList::type, typename WT::type,
                                       typename WU::type> {};

template<class WList, class WT, class WU>
using ReplaceFirst_u = typename ReplaceFirst_w<WList, WT, WU>::type;
} // namespace fast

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

template<class TList, class T, class U>
struct ReplaceFirstImpl {
  static_assert(fast::isList<TList>,
                "The first argument of ReplaceFirst MUST be a type list!");
  using type = void;
};

template<class T, class U, template<class...> class L, class... Ts>
struct ReplaceFirstImpl<L<Ts...>, T, U> {
  using TList = L<Ts...>;
  using IList = EL::List<int, fast::IndexOfFirst_t<TList, T>::value>;
  using type = fast::ReplaceAt<TList, IList, U>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// ReplaceLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, class U>
struct ReplaceLastImpl {
  static_assert(fast::isList<TList>,
                "The first argument of ReplaceLast MUST be a type list!");
  using type = void;
};

template<class T, class U, template<class...> class L, class... Ts>
struct ReplaceLastImpl<L<Ts...>, T, U> {
  using TList = L<Ts...>;
  using IList = EL::List<int, fast::IndexOfLast_t<TList, T>::value>;
  using type = fast::ReplaceAt<TList, IList, U>;
};
} // namespace detail

namespace fast {
template<class TList, class T, class U>
struct ReplaceLast_t : detail::ReplaceLastImpl<TList, T, U> {};

template<class TList, class T, class U>
using ReplaceLast = typename ReplaceLast_t<TList, T, U>::type;

template<class WList, class WT, class WU>
struct ReplaceLast_w : ReplaceLast_t<typename WList::type, typename WT::type,
                                     typename WU::type> {};

template<class WList, class WT, class WU>
using ReplaceLast_u = typename ReplaceLast_w<WList, WT, WU>::type;
} // namespace fast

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
// ReplaceFirst1
//--------------------------------------------------------------------------------

namespace fast {
template<class TList, class T, class U>
using ReplaceFirst1_t = ReplaceFirst_t<TList, T, U>;

template<class TList, class T, class U>
using ReplaceFirst1 = ReplaceFirst<TList, T, U>;

template<class WList, class WT, class WU>
using ReplaceFirst1_w = ReplaceFirst_w<WList, WT, WU>;

template<class WList, class WT, class WU>
using ReplaceFirst1_u = ReplaceFirst_u<WList, WT, WU>;
} // namespace fast

template<class TList, class T, class U>
using ReplaceFirst1_t = ReplaceFirst_t<TList, T, U>;

template<class TList, class T, class U>
using ReplaceFirst1 = ReplaceFirst<TList, T, U>;

template<class WList, class WT, class WU>
using ReplaceFirst1_w = ReplaceFirst_w<WList, WT, WU>;

template<class WList, class WT, class WU>
using ReplaceFirst1_u = ReplaceFirst_u<WList, WT, WU>;
//--------------------------------------------------------------------------------
// ReplaceLast1
//--------------------------------------------------------------------------------

namespace fast {
template<class TList, class T, class U>
using ReplaceLast1_t = ReplaceLast_t<TList, T, U>;

template<class TList, class T, class U>
using ReplaceLast1 = ReplaceLast<TList, T, U>;

template<class WList, class WT, class WU>
using ReplaceLast1_w = ReplaceLast_w<WList, WT, WU>;

template<class WList, class WT, class WU>
using ReplaceLast1_u = ReplaceLast_u<WList, WT, WU>;
} // namespace fast

template<class TList, class T, class U>
using ReplaceLast1_t = ReplaceLast_t<TList, T, U>;

template<class TList, class T, class U>
using ReplaceLast1 = ReplaceLast<TList, T, U>;

template<class WList, class WT, class WU>
using ReplaceLast1_w = ReplaceLast_w<WList, WT, WU>;

template<class WList, class WT, class WU>
using ReplaceLast1_u = ReplaceLast_u<WList, WT, WU>;
//--------------------------------------------------------------------------------
// ReplaceAll
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, class U>
struct ReplaceAllImpl {
  static_assert(fast::isList<TList>,
                "The first argument of ReplaceAll MUST be a type list!");
  using type = void;
};

template<class T, class U, template<class...> class L, class... Ts>
struct ReplaceAllImpl<L<Ts...>, T, U> {
  using TList = L<Ts...>;
  using type = L<IfElse<EXT_IS_SAME(Ts, T), U, Ts>...>;
};
} // namespace detail

namespace fast {
template<class TList, class T, class U>
struct ReplaceAll_t : detail::ReplaceAllImpl<TList, T, U> {};

template<class TList, class T, class U>
using ReplaceAll = typename ReplaceAll_t<TList, T, U>::type;

template<class WList, class WT, class WU>
struct ReplaceAll_w
    : ReplaceAll_t<typename WList::type, typename WT::type, typename WU::type> {
};

template<class WList, class WT, class WU>
using ReplaceAll_u = typename ReplaceAll_w<WList, WT, WU>::type;
} // namespace fast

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
// Sort
//--------------------------------------------------------------------------------

namespace detail {

template<template<class, class> class P, class TList>
struct SortImpl;
} // namespace detail

namespace fast {
template<template<class, class> class P, class TList>
struct Sort_t : detail::SortImpl<P, TList> {};

template<template<class, class> class P, class TList>
using Sort = typename Sort_t<P, TList>::type;

template<class WP, class WList>
struct Sort_w : Sort_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
using Sort_u = typename Sort_w<WP, WList>::type;
} // namespace fast

template<template<class, class> class P, class TList>
struct Sort_t : detail::SortImpl<P, std::remove_cv_t<TList>> {};

template<template<class, class> class P, class TList>
using Sort = typename Sort_t<P, TList>::type;

template<class WP, class WList>
struct Sort_w : Sort_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
using Sort_u = typename Sort_w<WP, WList>::type;

namespace detail {

template<template<class, class> class P, class TList>
struct SortImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Sort MUST be a type list!");
  using type = void;
};

// Before<i, j> compares the elements i and j, Picked<inds...> picks the
// elements at inds. An element is compared through a class instantiated once
// per index: clang substitutes the whole pack in every use of PackAt or of an
// indexed pack, except in an expansion.
template<template<class, class> class P, class TList>
struct TypesBefore {
  template<int i, int j>
  using Before = P<typename AtImpl<TList, i, true>::type,
                   typename AtImpl<TList, j, true>::type>;

  template<int... inds>
  using Picked = typename PickerOf<TList>::template type<inds...>;
};

#ifdef EXT_HAS_PACK_INDEXING
template<template<class, class> class P, template<class...> class L,
         class... Ts>
struct TypesBefore<P, L<Ts...>> {
  EXT_PACK_INDEXING_BEGIN
  template<int i>
  struct At {
    using type = Ts...[i];
  };

  template<int i, int j>
  using Before = P<typename At<i>::type, typename At<j>::type>;

  template<int... inds>
  using Picked = fast::MakeLike<L<Ts...>, Ts...[inds]...>;
  EXT_PACK_INDEXING_END
};
#endif

template<template<class, class> class P, template<class...> class L,
         class... Ts>
struct SortImpl<P, L<Ts...>> {
  static_assert(Logic::And<!P<Ts, Ts>::value...>,
                "The predicate of Sort MUST be a strict order: P<T, T> MUST "
                "be false!");
  using type = Logic::detail::SortedBy<
      TypesBefore<P, L<Ts...>>::template Before, int(sizeof...(Ts)),
      TypesBefore<P, L<Ts...>>::template Picked>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// PowerSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct PowerSetImpl;
}

namespace fast {
template<class TList>
struct PowerSet_t : detail::PowerSetImpl<TList> {};

template<class TList>
using PowerSet = typename PowerSet_t<TList>::type;

template<class WList>
struct PowerSet_w : PowerSet_t<typename WList::type> {};

template<class WList>
using PowerSet_u = typename PowerSet_w<WList>::type;
} // namespace fast

template<class TList>
struct PowerSet_t : detail::PowerSetImpl<std::remove_cv_t<TList>> {};

template<class TList>
using PowerSet = typename PowerSet_t<TList>::type;

template<class WList>
struct PowerSet_w : PowerSet_t<typename WList::type> {};

template<class WList>
using PowerSet_u = typename PowerSet_w<WList>::type;

namespace detail {

template<class TList>
struct PowerSetImpl {
  static_assert(fast::isList<TList>,
                "The argument of PowerSet MUST be a type list!");
  using type = void;
};

template<class TList, size_t mask, unsigned char bit>
using ExtractElement = IfElse<((mask >> bit) & 1) != 0,
                              fast::MakeLike<TList, fast::At<TList, int(bit)>>,
                              fast::EmptyLike<TList>>;

template<template<class...> class L, class... Ts>
struct PowerSetImpl<L<Ts...>> {
  using TList = L<Ts...>;
  static constexpr size_t Total = 1ull << Size<TList>;
  using MaskList = EL::fast::MakeList0<size_t, Total>;
  using BitList = EL::fast::MakeList0<unsigned char, fast::Size<TList>>;
  template<size_t mask>
  struct Bind {
    template<unsigned char bit>
    using GetElem = ExtractElement<TList, mask, bit>;
    using SubSet = fast::Join<fast::MapFromEL<GetElem, BitList, L>>;
  };
  template<size_t mask>
  using SubSet = typename Bind<mask>::SubSet;
  using type = fast::MapFromEL<SubSet, MaskList, L>;
};

template<template<class...> class TList>
struct PowerSetImpl<TList<>> {
  using type = TList<TList<>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// PairSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct PairSetImpl;
}

namespace fast {
template<class TList>
struct PairSet_t : detail::PairSetImpl<TList> {};

template<class TList>
using PairSet = typename PairSet_t<TList>::type;

template<class WList>
struct PairSet_w : PairSet_t<typename WList::type> {};

template<class WList>
using PairSet_u = typename PairSet_w<WList>::type;
} // namespace fast

template<class TList>
struct PairSet_t : detail::PairSetImpl<std::remove_cv_t<TList>> {};

template<class TList>
using PairSet = typename PairSet_t<TList>::type;

template<class WList>
struct PairSet_w : PairSet_t<typename WList::type> {};

template<class WList>
using PairSet_u = typename PairSet_w<WList>::type;

namespace detail {

template<class TList>
struct PairSetImpl {
  static_assert(fast::isList<TList>,
                "The argument of PairSet MUST be a type list!");
  using type = void;
};

template<template<class...> class L, class... Ts>
struct PairSetImpl<L<Ts...>> {
  using TList = L<Ts...>;
private:
  template<class T>
  struct Bind {
    template<class U>
    using PairWithT = fast::MakeLike<TList, T, U>;
    using type = fast::Map<PairWithT, TList>;
  };
  template<class T>
  using AllPairsWith = typename Bind<T>::type;

public:
  using type = fast::Join<fast::Map<AllPairsWith, TList>>;
};

template<template<class...> class TList>
struct PairSetImpl<TList<>> {
  using type = TList<>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// SymPairSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct SymPairSetImpl;
}

namespace fast {
template<class TList>
struct SymPairSet_t : detail::SymPairSetImpl<TList> {};

template<class TList>
using SymPairSet = typename SymPairSet_t<TList>::type;

template<class WList>
struct SymPairSet_w : SymPairSet_t<typename WList::type> {};

template<class WList>
using SymPairSet_u = typename SymPairSet_w<WList>::type;
} // namespace fast

template<class TList>
struct SymPairSet_t : detail::SymPairSetImpl<std::remove_cv_t<TList>> {};

template<class TList>
using SymPairSet = typename SymPairSet_t<TList>::type;

template<class WList>
struct SymPairSet_w : SymPairSet_t<typename WList::type> {};

template<class WList>
using SymPairSet_u = typename SymPairSet_w<WList>::type;

namespace detail {

template<class TList>
struct SymPairSetImpl {
  static_assert(fast::isList<TList>,
                "The argument of SymPairSet MUST be a type list!");
  using type = void;
};

template<template<class...> class L, class... Ts>
struct SymPairSetImpl<L<Ts...>> {
  using TList = L<Ts...>;
  template<int x>
  struct Bind {
    using Ends = EL::fast::MakeList<int, x, fast::Size<TList>>;
    template<int y>
    using GetPair = EL::Pair<x, y>;
    using type = fast::MapFromEL<GetPair, Ends, L>;
  };
  template<int x>
  using AllPairsOf = typename Bind<x>::type;
  using AllPairs = fast::Join<fast::MapFromEL<
      AllPairsOf, EL::fast::MakeList0<int, fast::Size<TList>>, L>>;
  template<class P>
  using GetPair = fast::MakeLike<TList, fast::At<TList, P::first>,
                                 fast::At<TList, P::second>>;
  using type = fast::Map<GetPair, AllPairs>;
};

template<template<class...> class TList>
struct SymPairSetImpl<TList<>> {
  using type = TList<>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// CProd2
//--------------------------------------------------------------------------------

namespace detail {

template<class List1, class List2>
struct CProd2CheckImpl
    : Imply_w<And_w<fast::isList_t<List1>, fast::isList_t<List2>>,
              fast::areSame2Lists_t<List1, List2>> {};

template<class List1, class List2>
constexpr bool CProd2Check = CProd2CheckImpl<List1, List2>::value;

template<class List1, class List2, bool isCorrect = CProd2Check<List1, List2>>
struct CProd2Impl {
  static_assert(fast::isList<List1>,
                "The first argument of CProd2 MUST be a type list!");
  static_assert(fast::isList<List2>,
                "The second argument of CProd2 MUST be a type list!");
  static_assert(Imply_u<And_w<fast::isList_t<List1>, fast::isList_t<List2>>,
                        fast::areSame2Lists_t<List1, List2>>,
                "The arguments of CProd2 MUST be type lists of the same kind!");
  using type = void;
};

template<class List1, class List2>
struct CProd2Impl<List1, List2, true> {
  static constexpr int size1 = fast::Size<List1>;
  static constexpr int size2 = fast::Size<List2>;
  static constexpr int total = size1 * size2;
  using IndList = EL::fast::MakeList0<int, total>;
  template<int index>
  using MakePair = MakeLike<List1, fast::At<List1, index / size2>,
                            fast::At<List2, index % size2>>;
  using type = fast::MapFromEL<MakePair, IndList,
                               fast::ListTemplate_t<List1>::template type>;
};
} // namespace detail

namespace fast {
template<class List1, class List2>
struct CProd2_t : detail::CProd2Impl<List1, List2, true> {};

template<class List1, class List2>
using CProd2 = typename CProd2_t<List1, List2>::type;

template<class WList1, class WList2>
struct CProd2_w : CProd2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using CProd2_u = typename CProd2_w<WList1, WList2>::type;
} // namespace fast

template<class List1, class List2>
struct CProd2_t
    : detail::CProd2Impl<std::remove_cv_t<List1>, std::remove_cv_t<List2>> {};

template<class List1, class List2>
using CProd2 = typename CProd2_t<List1, List2>::type;

template<class WList1, class WList2>
struct CProd2_w : CProd2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using CProd2_u = typename CProd2_w<WList1, WList2>::type;
//--------------------------------------------------------------------------------
// CProd
//--------------------------------------------------------------------------------

namespace detail {
template<class... TLists>
struct CProdImplCheck {
  using AreLists = Values::Bool_t<Logic::And<fast::isList<TLists>...>>;
  using value_type = bool;
  static constexpr bool value =
      Logic::And_u<Values::Bool_t<(sizeof...(TLists) > 0)>, AreLists,
                   fast::areSameLists_t<TLists...>>;
};

template<class... TLists>
constexpr bool CProdCheck = CProdImplCheck<std::remove_cv_t<TLists>...>::value;

template<bool isCorrect, class... TLists>
struct CProdImpl {
  static_assert(sizeof...(TLists) > 0,
                "CProd MUST be given at least one type list!");
  static_assert(Logic::And<fast::isList<TLists>...>,
                "The arguments of CProd MUST be type lists!");
  static_assert(
      Logic::Imply_u<Values::Bool_t<Logic::And<fast::isList<TLists>...>>,
                     fast::areSameLists_t<TLists...>>,
      "The arguments of CProd MUST be type lists of the same kind!");
  using type = void;
};

template<class TList, class... TLists>
struct CProdImpl<true, TList, TLists...> {
  template<class... Ts>
  using CList = fast::ListTemplate_t<TList>::template type<Ts...>;
  template<class List1, class List2>
  using Op =
      fast::Map<fast::Join, fast::CProd2<List1, fast::Map<CList, List2>>>;
  using Bind = BindBinOp<Op>;
  template<class T>
  static constexpr auto comb_t = Bind::template comb_t<T>;
  static constexpr auto res =
      (comb_t<fast::Map<CList, TList>> + ... + comb_t<TLists>);
  using WR = std::remove_cv_t<decltype(res)>;
  using R = typename WR::type;
  using type = R;
};
} // namespace detail

namespace fast {
template<class... TLists>
struct CProd_t : detail::CProdImpl<true, TLists...> {};

template<class... TLists>
using CProd = typename CProd_t<TLists...>::type;

template<class... WLists>
struct CProd_w : CProd_t<typename WLists::type...> {};

template<class... WLists>
using CProd_u = typename CProd_w<WLists...>::type;
} // namespace fast

template<class... TLists>
struct CProd_t : detail::CProdImpl<detail::CProdCheck<TLists...>,
                                   std::remove_cv_t<TLists>...> {};

template<class... TLists>
using CProd = typename CProd_t<TLists...>::type;

template<class... WLists>
struct CProd_w : CProd_t<typename WLists::type...> {};

template<class... WLists>
using CProd_u = typename CProd_w<WLists...>::type;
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

namespace fast {
template<class TList1, class TList2>
struct Intersect2_t;

template<class TList1, class TList2>
using Intersect2 = typename Intersect2_t<TList1, TList2>::type;
} // namespace fast

template<class TList1, class TList2>
struct Intersect2_t;

template<class TList1, class TList2>
using Intersect2 = typename Intersect2_t<TList1, TList2>::type;
} // namespace TL

//--------------------------------------------------------------------------------
// EL
//--------------------------------------------------------------------------------
namespace EL {
//--------------------------------------------------------------------------------
// IndicesOfIf
//--------------------------------------------------------------------------------

namespace detail {

template<auto f, class TList, bool isCorrect = isPredicateFOnList<f, TList>>
struct IndicesOfIfFImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndicesOfIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateFOnList_t<f, TList>>,
      "The first argument of IndicesOfIf MUST be a Predicate on elements!");
  using type = void;
};

template<auto f, class T, template<class U, U...> class L, T... Es>
struct IndicesOfIfFImpl<f, L<T, Es...>, true> {
  static constexpr std::array<bool, sizeof...(Es) + 1> mask = {bool(f(Es))...,
                                                               false};
  using type = KeptIndices<mask, L<T, Es...>>;
};

template<template<auto> class F, class TList,
         bool isCorrect = isPredicateTOnList<F, TList>>
struct IndicesOfIfTImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndicesOfIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateTOnList_t<F, TList>>,
      "The first argument of IndicesOfIf MUST be a Predicate on elements!");
  using type = void;
};

template<template<auto> class F, class T, template<class U, U...> class L,
         T... Es>
struct IndicesOfIfTImpl<F, L<T, Es...>, true> {
  static constexpr std::array<bool, sizeof...(Es) + 1> mask = {
      bool(F<Es>::value)..., false};
  using type = KeptIndices<mask, L<T, Es...>>;
};

template<class F, class TList, bool isCorrect = isPredicateCOnList<F, TList>>
struct IndicesOfIfCImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndicesOfIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateCOnList_t<F, TList>>,
      "The first argument of IndicesOfIf MUST be a Predicate on elements!");
  using type = void;
};

template<class F, class T, template<class U, U...> class L, T... Es>
struct IndicesOfIfCImpl<F, L<T, Es...>, true> {
  static constexpr std::array<bool, sizeof...(Es) + 1> mask = {bool(F()(Es))...,
                                                               false};
  using type = KeptIndices<mask, L<T, Es...>>;
};
} // namespace detail

namespace fast {
template<auto f, class TList>
struct IndicesOfIfF_t : detail::IndicesOfIfFImpl<f, TList, true> {};

template<auto f, class TList>
using IndicesOfIfF = typename IndicesOfIfF_t<f, TList>::type;

template<class WF, class WList>
struct IndicesOfIfF_w : IndicesOfIfF_t<WF::value, typename WList::type> {};

template<class WF, class WList>
using IndicesOfIfF_u = typename IndicesOfIfF_w<WF, WList>::type;

template<template<auto> class F, class TList>
struct IndicesOfIfT_t : detail::IndicesOfIfTImpl<F, TList, true> {};

template<template<auto> class F, class TList>
using IndicesOfIfT = typename IndicesOfIfT_t<F, TList>::type;

template<class WF, class WList>
struct IndicesOfIfT_w
    : IndicesOfIfT_t<WF::template type, typename WList::type> {};

template<class WF, class WList>
using IndicesOfIfT_u = typename IndicesOfIfT_w<WF, WList>::type;

template<class F, class TList>
struct IndicesOfIfC_t : detail::IndicesOfIfCImpl<F, TList, true> {};

template<class F, class TList>
using IndicesOfIfC = typename IndicesOfIfC_t<F, TList>::type;

template<class WF, class WList>
struct IndicesOfIfC_w
    : IndicesOfIfC_t<typename WF::type, typename WList::type> {};

template<class WF, class WList>
using IndicesOfIfC_u = typename IndicesOfIfC_w<WF, WList>::type;
} // namespace fast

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
// IndexOfFirstIf
//--------------------------------------------------------------------------------

namespace detail {

template<auto f, class TList, bool isCorrect = isPredicateFOnList<f, TList>>
struct IndexOfFirstIfFImpl;

template<template<auto> class F, class TList,
         bool isCorrect = isPredicateTOnList<F, TList>>
struct IndexOfFirstIfTImpl;

template<class F, class TList, bool isCorrect = isPredicateCOnList<F, TList>>
struct IndexOfFirstIfCImpl;
} // namespace detail

namespace fast {
template<auto f, class TList>
struct IndexOfFirstIfF_t : detail::IndexOfFirstIfFImpl<f, TList, true> {};

template<auto f, class TList>
constexpr int IndexOfFirstIfF = IndexOfFirstIfF_t<f, TList>::value;

template<class WF, class WList>
struct IndexOfFirstIfF_w : IndexOfFirstIfF_t<WF::value, typename WList::type> {
};

template<class WF, class WList>
constexpr int IndexOfFirstIfF_u = IndexOfFirstIfF_w<WF, WList>::value;

template<template<auto> class F, class TList>
struct IndexOfFirstIfT_t : detail::IndexOfFirstIfTImpl<F, TList, true> {};

template<template<auto> class F, class TList>
constexpr int IndexOfFirstIfT = IndexOfFirstIfT_t<F, TList>::value;

template<class WF, class WList>
struct IndexOfFirstIfT_w
    : IndexOfFirstIfT_t<WF::template type, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfFirstIfT_u = IndexOfFirstIfT_w<WF, WList>::value;

template<class F, class TList>
struct IndexOfFirstIfC_t : detail::IndexOfFirstIfCImpl<F, TList, true> {};

template<class F, class TList>
constexpr int IndexOfFirstIfC = IndexOfFirstIfC_t<F, TList>::value;

template<class WF, class WList>
struct IndexOfFirstIfC_w
    : IndexOfFirstIfC_t<typename WF::type, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfFirstIfC_u = IndexOfFirstIfC_w<WF, WList>::value;
} // namespace fast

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
  static_assert(
      fast::isList<TList>,
      "The second argument of IndexOfFirstIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateFOnList_t<f, TList>>,
      "The first argument of IndexOfFirstIf MUST be a Predicate on elements!");
  using value_type = int;
  static constexpr int value = -1;
};

template<auto f, template<class U, U...> class L, class T, T... Es>
struct IndexOfFirstIfFImpl<f, L<T, Es...>, true> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfFirst({bool(f(Es))..., false});
};

template<template<auto> class F, class TList, bool isCorrect>
struct IndexOfFirstIfTImpl {
  static_assert(
      fast::isList<TList>,
      "The second argument of IndexOfFirstIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateTOnList_t<F, TList>>,
      "The first argument of IndexOfFirstIf MUST be a Predicate on elements!");
  using value_type = int;
  static constexpr int value = -1;
};

template<template<auto> class F, template<class U, U...> class L, class T,
         T... Es>
struct IndexOfFirstIfTImpl<F, L<T, Es...>, true> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfFirst({bool(F<Es>::value)..., false});
};

template<class F, class TList, bool isCorrect>
struct IndexOfFirstIfCImpl {
  static_assert(
      fast::isList<TList>,
      "The second argument of IndexOfFirstIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateCOnList_t<F, TList>>,
      "The first argument of IndexOfFirstIf MUST be a Predicate on elements!");
  using value_type = int;
  static constexpr int value = -1;
};

template<class F, template<class U, U...> class L, class T, T... Es>
struct IndexOfFirstIfCImpl<F, L<T, Es...>, true> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfFirst({bool(F()(Es))..., false});
};
} // namespace detail
//--------------------------------------------------------------------------------
// IndexOfLastIf
//--------------------------------------------------------------------------------

namespace detail {

template<auto f, class TList, bool isCorrect = isPredicateFOnList<f, TList>>
struct IndexOfLastIfFImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndexOfLastIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateFOnList_t<f, TList>>,
      "The first argument of IndexOfLastIf MUST be a Predicate on elements!");
  using value_type = int;
  static constexpr int value = -1;
};

template<auto f, template<class U, U...> class L, class T, T... Es>
struct IndexOfLastIfFImpl<f, L<T, Es...>, true> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfLast({bool(f(Es))..., false});
};

template<template<auto> class F, class TList,
         bool isCorrect = isPredicateTOnList<F, TList>>
struct IndexOfLastIfTImpl {
  static_assert(
      fast::isList<TList>,
      "The second argument of IndexOfLastIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateTOnList_t<F, TList>>,
      "The first argument of IndexOfLastIf MUST be a Predicate on elements!");
  using value_type = int;
  static constexpr int value = -1;
};

template<template<auto> class F, template<class U, U...> class L, class T,
         T... Es>
struct IndexOfLastIfTImpl<F, L<T, Es...>, true> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfLast({bool(F<Es>::value)..., false});
};

template<class F, class TList, bool isCorrect = isPredicateCOnList<F, TList>>
struct IndexOfLastIfCImpl {
  static_assert(
      fast::isList<TList>,
      "The second argument of IndexOfLastIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateCOnList_t<F, TList>>,
      "The first argument of IndexOfLastIf MUST be a Predicate on elements!");
  using value_type = int;
  static constexpr int value = -1;
};

template<class F, template<class U, U...> class L, class T, T... Es>
struct IndexOfLastIfCImpl<F, L<T, Es...>, true> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfLast({bool(F()(Es))..., false});
};
} // namespace detail

namespace fast {
template<auto f, class TList>
struct IndexOfLastIfF_t : detail::IndexOfLastIfFImpl<f, TList, true> {};

template<auto f, class TList>
constexpr int IndexOfLastIfF = IndexOfLastIfF_t<f, TList>::value;

template<class WF, class WList>
struct IndexOfLastIfF_w : IndexOfLastIfF_t<WF::value, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfLastIfF_u = IndexOfLastIfF_w<WF, WList>::value;

template<template<auto> class F, class TList>
struct IndexOfLastIfT_t : detail::IndexOfLastIfTImpl<F, TList, true> {};

template<template<auto> class F, class TList>
constexpr int IndexOfLastIfT = IndexOfLastIfT_t<F, TList>::value;

template<class WF, class WList>
struct IndexOfLastIfT_w
    : IndexOfLastIfT_t<WF::template type, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfLastIfT_u = IndexOfLastIfT_w<WF, WList>::value;

template<class F, class TList>
struct IndexOfLastIfC_t : detail::IndexOfLastIfCImpl<F, TList, true> {};

template<class F, class TList>
constexpr int IndexOfLastIfC = IndexOfLastIfC_t<F, TList>::value;

template<class WF, class WList>
struct IndexOfLastIfC_w
    : IndexOfLastIfC_t<typename WF::type, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfLastIfC_u = IndexOfLastIfC_w<WF, WList>::value;
} // namespace fast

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
// IndicesOf
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct IndicesOfImpl {
  static_assert(fast::isList<TList>,
                "The first argument of IndicesOf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, fast::TypeOf_t<TList>>>,
      "The type of the second argument of IndicesOf MUST be the same as the "
      "type of the elements in the list in the first argument!");
  using type = void;
};

template<class T, template<class U, U...> class L, T... Es, auto E>
struct IndicesOfImpl<L<T, Es...>, E, true> {
  static constexpr std::array<bool, sizeof...(Es) + 1> mask = {(Es == E)...,
                                                               false};
  using type = KeptIndices<mask, L<T, Es...>>;
};
} // namespace detail

namespace fast {
template<class TList, auto E>
struct IndicesOf_t : detail::IndicesOfImpl<TList, E, true> {};

template<class TList, auto E>
using IndicesOf = typename IndicesOf_t<TList, E>::type;

template<class WList, class WE>
struct IndicesOf_w : IndicesOf_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using IndicesOf_u = typename IndicesOf_w<WList, WE>::type;
} // namespace fast

template<class TList, auto E>
struct IndicesOf_t : detail::IndicesOfImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
using IndicesOf = typename IndicesOf_t<TList, E>::type;

template<class WList, class WE>
struct IndicesOf_w : IndicesOf_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using IndicesOf_u = typename IndicesOf_w<WList, WE>::type;
//--------------------------------------------------------------------------------
// IndexOfFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct IndexOfFirstImpl;
} // namespace detail

namespace fast {
template<class TList, auto E>
struct IndexOfFirst_t : detail::IndexOfFirstImpl<TList, E, true> {};

template<class TList, auto E>
constexpr int IndexOfFirst = IndexOfFirst_t<TList, E>::value;

template<class WList, class WE>
struct IndexOfFirst_w : IndexOfFirst_t<typename WList::type, WE::value> {};

template<class WList, class WE>
constexpr int IndexOfFirst_u = IndexOfFirst_w<WList, WE>::value;
} // namespace fast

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
  static_assert(fast::isList<TList>,
                "First argument of IndexOfFirst MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, fast::TypeOf_t<TList>>>,
      "The type of the second argument of IndexOfFirst MUST be the same as the "
      "type of the elements in the list in the first argument!");
};

template<class TList, auto E>
struct IndexOfFirstImpl<TList, E, true> {
  using value_type = int;
  static constexpr int value = Occurrences<TList, E>::first;
};
} // namespace detail
//--------------------------------------------------------------------------------
// IndexOfLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct IndexOfLastImpl {
  static_assert(fast::isList<TList>,
                "First argument of IndexOfLast MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, fast::TypeOf_t<TList>>>,
      "The type of the second argument of IndexOfLast MUST be the same as the "
      "type of the elements in the list in the first argument!");
};

template<class TList, auto E>
struct IndexOfLastImpl<TList, E, true> {
  using value_type = int;
  static constexpr int value = Occurrences<TList, E>::last;
};
} // namespace detail

namespace fast {
template<class TList, auto E>
struct IndexOfLast_t : detail::IndexOfLastImpl<TList, E, true> {};

template<class TList, auto E>
constexpr int IndexOfLast = IndexOfLast_t<TList, E>::value;

template<class WList, class WE>
struct IndexOfLast_w : IndexOfLast_t<typename WList::type, WE::value> {};

template<class WList, class WE>
constexpr int IndexOfLast_u = IndexOfLast_w<WList, WE>::value;
} // namespace fast

template<class TList, auto E>
struct IndexOfLast_t : detail::IndexOfLastImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
constexpr int IndexOfLast = IndexOfLast_t<TList, E>::value;

template<class WList, class WE>
struct IndexOfLast_w : IndexOfLast_t<typename WList::type, WE::value> {};

template<class WList, class WE>
constexpr int IndexOfLast_u = IndexOfLast_w<WList, WE>::value;
//--------------------------------------------------------------------------------
// EraseFirst1
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct EraseFirst1Impl;
} // namespace detail

namespace fast {
template<class TList, auto E>
struct EraseFirst1_t : detail::EraseFirst1Impl<TList, E, true> {};

template<class TList, auto E>
using EraseFirst1 = typename EraseFirst1_t<TList, E>::type;

template<class WList, class WE>
struct EraseFirst1_w : EraseFirst1_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseFirst1_u = typename EraseFirst1_w<WList, WE>::type;
} // namespace fast

template<class TList, auto E>
struct EraseFirst1_t : detail::EraseFirst1Impl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
using EraseFirst1 = typename EraseFirst1_t<TList, E>::type;

template<class WList, class WE>
struct EraseFirst1_w : EraseFirst1_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseFirst1_u = typename EraseFirst1_w<WList, WE>::type;

namespace detail {

template<class TList, auto E, bool isCorrect>
struct EraseFirst1Impl {
  static_assert(fast::isList<TList>,
                "First argument of EraseFirst1 MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, fast::TypeOf_t<TList>>>,
      "The type of the second argument of EraseFirst1 MUST be the same as the "
      "type of the elements in the list in the first argument!");
  using type = void;
};

template<class TList, auto E>
struct EraseFirst1Impl<TList, E, true> {
  static constexpr int ind = fast::IndexOfFirst<TList, E>;
  using Ind = fast::MakeLike<TList, int, ind>;
  using type = fast::Cut<TList, Ind>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// EraseLast1
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct EraseLast1Impl {
  static_assert(fast::isList<TList>,
                "First argument of EraseLast1 MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, fast::TypeOf_t<TList>>>,
      "The type of the second argument of EraseLast1 MUST be the same as the "
      "type of the elements in the list in the first argument!");
  using type = void;
};

template<class TList, auto E>
struct EraseLast1Impl<TList, E, true> {
  static constexpr int ind = fast::IndexOfLast<TList, E>;
  using Ind = fast::MakeLike<TList, int, ind>;
  using type = fast::Cut<TList, Ind>;
};
} // namespace detail

namespace fast {
template<class TList, auto E>
struct EraseLast1_t : detail::EraseLast1Impl<TList, E, true> {};

template<class TList, auto E>
using EraseLast1 = typename EraseLast1_t<TList, E>::type;

template<class WList, class WE>
struct EraseLast1_w : EraseLast1_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseLast1_u = typename EraseLast1_w<WList, WE>::type;
} // namespace fast

template<class TList, auto E>
struct EraseLast1_t : detail::EraseLast1Impl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
using EraseLast1 = typename EraseLast1_t<TList, E>::type;

template<class WList, class WE>
struct EraseLast1_w : EraseLast1_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseLast1_u = typename EraseLast1_w<WList, WE>::type;
//--------------------------------------------------------------------------------
// EraseAll
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = ListAndElementCheck<TList, E>>
struct EraseAllImpl {
  static_assert(fast::isList<TList>,
                "First argument of EraseAll MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, fast::TypeOf_t<TList>>>,
      "The type of the second argument of EraseAll MUST be the same as the "
      "type of the elements in the list in the first argument!");
  using type = void;
};

template<class TList, auto E>
struct EraseAllImpl<TList, E, true> {
private:
  using T = fast::TypeOf<TList>;
  static constexpr bool is_not_E(T x) {
    return x != E;
  }

public:
  using type = fast::FilterF<is_not_E, TList>;
};
} // namespace detail

namespace fast {
template<class TList, auto E>
struct EraseAll_t : detail::EraseAllImpl<TList, E, true> {};

template<class TList, auto E>
using EraseAll = typename EraseAll_t<TList, E>::type;

template<class WList, class WE>
struct EraseAll_w : EraseAll_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseAll_u = typename EraseAll_w<WList, WE>::type;
} // namespace fast

template<class TList, auto E>
struct EraseAll_t : detail::EraseAllImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
using EraseAll = typename EraseAll_t<TList, E>::type;

template<class WList, class WE>
struct EraseAll_w : EraseAll_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseAll_u = typename EraseAll_w<WList, WE>::type;
//--------------------------------------------------------------------------------
// EraseFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, int amount,
         bool isCorrect = (ListAndElementCheck<TList, E> && amount >= 0)>
struct EraseFirstImpl;
} // namespace detail

namespace fast {
template<class TList, auto E, int amount>
struct EraseFirst_t : detail::EraseFirstImpl<TList, E, amount, true> {};

template<class TList, auto E, int amount>
using EraseFirst = typename EraseFirst_t<TList, E, amount>::type;

template<class WList, class WE, class Wamount>
struct EraseFirst_w
    : EraseFirst_t<typename WList::type, WE::value, Wamount::value> {};

template<class WList, class WE, class Wamount>
using EraseFirst_u = typename EraseFirst_w<WList, WE, Wamount>::type;
} // namespace fast

template<class TList, auto E, int amount>
struct EraseFirst_t
    : detail::EraseFirstImpl<std::remove_cv_t<TList>, E, amount> {};

template<class TList, auto E, int amount>
using EraseFirst = typename EraseFirst_t<TList, E, amount>::type;

template<class WList, class WE, class Wamount>
struct EraseFirst_w
    : EraseFirst_t<typename WList::type, WE::value, Wamount::value> {};

template<class WList, class WE, class Wamount>
using EraseFirst_u = typename EraseFirst_w<WList, WE, Wamount>::type;

namespace detail {

template<class TList, auto E, int amount, bool isCorrect>
struct EraseFirstImpl {
  static_assert(fast::isList<TList>,
                "First argument of EraseFirst MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, fast::TypeOf_t<TList>>>,
      "The type of the second argument of EraseFirst MUST be the same as the "
      "type of the elements in the list in the first argument!");
  static_assert(
      amount >= 0,
      "The amount of deleted elements in EraseFirst MUST be non-negative!");
  using type = void;
};

template<class TList, auto E, int amount>
struct EraseFirstImpl<TList, E, amount, true> {
  using IList = fast::IndicesOf<TList, E>;
  using HIList = fast::Head<IList, amount>;
  using type = fast::Cut<TList, HIList>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// EraseLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, int amount,
         bool isCorrect = (ListAndElementCheck<TList, E> && amount >= 0)>
struct EraseLastImpl;
} // namespace detail

namespace fast {
template<class TList, auto E, int amount>
struct EraseLast_t : detail::EraseLastImpl<TList, E, amount, true> {};

template<class TList, auto E, int amount>
using EraseLast = typename EraseLast_t<TList, E, amount>::type;

template<class WList, class WE, class Wamount>
struct EraseLast_w
    : EraseLast_t<typename WList::type, WE::value, Wamount::value> {};

template<class WList, class WE, class Wamount>
using EraseLast_u = typename EraseLast_w<WList, WE, Wamount>::type;
} // namespace fast

template<class TList, auto E, int amount>
struct EraseLast_t : detail::EraseLastImpl<std::remove_cv_t<TList>, E, amount> {
};

template<class TList, auto E, int amount>
using EraseLast = typename EraseLast_t<TList, E, amount>::type;

template<class WList, class WE, class Wamount>
struct EraseLast_w
    : EraseLast_t<typename WList::type, WE::value, Wamount::value> {};

template<class WList, class WE, class Wamount>
using EraseLast_u = typename EraseLast_w<WList, WE, Wamount>::type;

namespace detail {

template<class TList, auto E, int amount, bool isCorrect>
struct EraseLastImpl {
  static_assert(fast::isList<TList>,
                "First argument of EraseLast MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, fast::TypeOf_t<TList>>>,
      "The type of the second argument of EraseLast MUST be the same as the "
      "type of the elements in the list in the first argument!");
  static_assert(
      amount >= 0,
      "The amount of deleted elements in EraseLast MUST be non-negative!");
  using type = void;
};

template<class TList, auto E, int amount>
struct EraseLastImpl<TList, E, amount, true> {
  using IList = fast::IndicesOf<TList, E>;
  using HIList = fast::Tail<IList, amount>;
  using type = fast::Cut<TList, HIList>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Erase1At
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, int ind,
         bool isCorrect = (fast::isList<TList> && ind >= 0)>
struct Erase1AtImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Erase1At MUST be an element list!");
  static_assert(ind >= 0,
                "The second argument of Erase1At MUST be non-negative!");
  using type = void;
};

template<class TList, int ind>
struct Erase1AtImpl<TList, ind, true> {
  using type = fast::Cut<TList, fast::MakeLike<TList, int, ind>>;
};
} // namespace detail

namespace fast {
template<class TList, int ind>
struct Erase1At_t : detail::Erase1AtImpl<TList, ind, true> {};

template<class TList, int ind>
using Erase1At = typename Erase1At_t<TList, ind>::type;

template<class WList, class WInd>
struct Erase1At_w : Erase1At_t<typename WList::type, WInd::value> {};

template<class WList, class WInd>
using Erase1At_u = typename Erase1At_w<WList, WInd>::type;
} // namespace fast

template<class TList, int ind>
struct Erase1At_t : detail::Erase1AtImpl<std::remove_cv_t<TList>, ind> {};

template<class TList, int ind>
using Erase1At = typename Erase1At_t<TList, ind>::type;

template<class WList, class WInd>
struct Erase1At_w : Erase1At_t<typename WList::type, WInd::value> {};

template<class WList, class WInd>
using Erase1At_u = typename Erase1At_w<WList, WInd>::type;
//--------------------------------------------------------------------------------
// NoDuplicates
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct NoDuplicatesImpl;
} // namespace detail

namespace fast {
template<class TList>
struct NoDuplicates_t : detail::NoDuplicatesImpl<TList> {};

template<class TList>
using NoDuplicates = typename NoDuplicates_t<TList>::type;

template<class WList>
struct NoDuplicates_w : NoDuplicates_t<typename WList::type> {};

template<class WList>
using NoDuplicates_u = typename NoDuplicates_w<WList>::type;
} // namespace fast

template<class TList>
struct NoDuplicates_t : detail::NoDuplicatesImpl<std::remove_cv_t<TList>> {};

template<class TList>
using NoDuplicates = typename NoDuplicates_t<TList>::type;

template<class WList>
struct NoDuplicates_w : NoDuplicates_t<typename WList::type> {};

template<class WList>
using NoDuplicates_u = typename NoDuplicates_w<WList>::type;

namespace detail {

template<class TList>
struct NoDuplicatesImpl {
  static_assert(fast::isList<TList>,
                "The argument of NoDuplicates MUST be an element list!");
  using type = void;
};

template<class TList, bool isSortable = isSortableList<TList>>
struct NoDuplicatesOf {
  using type = Pick<SortedOf<TList>::firstOccurrences, TList>;
};

// An element is kept if no element before it is equal to it.
template<class TList>
struct NoDuplicatesOf<TList, false> {
  using type = Pick<FirstOccurrencesOf<TList>::value, TList>;
};

template<template<class U, U...> class L, class T, T... Es>
struct NoDuplicatesImpl<L<T, Es...>> : NoDuplicatesOf<L<T, Es...>> {};
} // namespace detail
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

namespace fast {
template<class TList, class RList>
struct Diff_t : detail::DiffImpl<TList, RList, true> {};

template<class TList, class RList>
using Diff = typename Diff_t<TList, RList>::type;

template<class WList, class WRList>
struct Diff_w : Diff_t<typename WList::type, typename WRList::type> {};

template<class WList, class WRList>
using Diff_u = typename Diff_w<WList, WRList>::type;
} // namespace fast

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
  static_assert(fast::isList<TList>,
                "The first argument of Diff MUST be an element list!");
  static_assert(fast::isList<RList>,
                "The second argument of Diff MUST be an element list!");
  static_assert(Imply_u<And_w<fast::isList_t<TList>, fast::isList_t<RList>>,
                        fast::areSame2Lists_t<TList, RList>>,
                "The arguments in Diff MUST be the same element lists!");
  static_assert(
      Imply_u<And_w<fast::isList_t<TList>, fast::isList_t<RList>>,
              areSame2_w<fast::TypeOf_t<TList>, fast::TypeOf_t<RList>>>,
      "The types of elements in both arguments in Diff MUST be the same!");
  using type = void;
};

template<class TList, class RList, bool isOrdered = isOrderedList<TList>>
struct DiffOf {
  static constexpr auto mask = Logic::detail::remainderMask(
      SortedOf<TList>::entries, SortedOf<RList>::entries);
  using type = Pick<mask, TList>;
};

template<class TList, class RList>
struct DiffOf<TList, RList, false> {
  using ListT = TL::fast::FromEList<TList, TL::List>;
  using ListR = TL::fast::FromEList<RList, TL::List>;
  using ListD = TL::fast::Diff<ListT, ListR>;
  using type =
      fast::ConvertLike<fast::FromTList<ListD, List, fast::TypeOf<TList>>,
                        TList>;
};

template<class TList, class RList>
struct DiffImpl<TList, RList, true> : DiffOf<TList, RList> {};
} // namespace detail
//--------------------------------------------------------------------------------
// Intersect2
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct Intersect2CheckImpl : Bool_t<false> {};

template<class T, template<class U, U...> class L, T... E1s, T... E2s>
struct Intersect2CheckImpl<L<T, E1s...>, L<T, E2s...>> : Bool_t<true> {};

template<class TList1, class TList2>
constexpr bool Intersect2Check = Intersect2CheckImpl<TList1, TList2>::value;

template<class TList1, class TList2,
         bool isCorrect = Intersect2Check<TList1, TList2>>
struct Intersect2Impl {
  static_assert(fast::isList<TList1>,
                "The first argument of Intersect2 MUST be an element list!");
  static_assert(fast::isList<TList2>,
                "The second argument of Intersect2 MUST be an element list!");
  static_assert(Imply_u<And_w<fast::isList_t<TList1>, fast::isList_t<TList2>>,
                        fast::areSame2Lists_t<TList1, TList2>>,
                "The arguments of Intersect2 MUST be the same element lists!");
  static_assert(
      Imply_u<And_w<fast::isList_t<TList1>, fast::isList_t<TList2>>,
              areSame2_w<fast::TypeOf_t<TList1>, fast::TypeOf_t<TList2>>>,
      "The types of elements in both arguments of Intersect2 MUST be the same!");
  using type = void;
};

// The elements removed by Diff<TList1, TList2>, grouped by value in the order
// of the first occurrences of the values.
template<class TList1, class TList2, bool isOrdered = isOrderedList<TList1>>
struct Intersect2Of {
  static constexpr auto remainder = Logic::detail::remainderMask(
      SortedOf<TList1>::entries, SortedOf<TList2>::entries);
  static constexpr std::size_t count =
      remainder.size() - 1 - Logic::detail::countKept(remainder);
  static constexpr std::array<int, count> order =
      Logic::detail::groupedRemoved<count>(
          Logic::detail::firstIndices(SortedOf<TList1>::entries), remainder);
  using type = typename Logic::detail::Ordered<Logic::detail::Order<order>>::
      template Apply<PickerOf<TList1>::template type>;
};

template<class TList1, class TList2>
struct Intersect2Of<TList1, TList2, false> {
  using ListT = TL::fast::FromEList<TList1, TL::List>;
  using ListR = TL::fast::FromEList<TList2, TL::List>;
  using ListI = TL::fast::Intersect2<ListT, ListR>;
  using type =
      fast::ConvertLike<fast::FromTList<ListI, List, fast::TypeOf<TList1>>,
                        TList1>;
};

template<class TList1, class TList2>
struct Intersect2Impl<TList1, TList2, true>
    : Intersect2Of<TList1, TList2> {};
} // namespace detail

namespace fast {
template<class TList1, class TList2>
struct Intersect2_t : detail::Intersect2Impl<TList1, TList2, true> {};

template<class TList1, class TList2>
using Intersect2 = typename Intersect2_t<TList1, TList2>::type;

template<class WList1, class WList2>
struct Intersect2_w
    : Intersect2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using Intersect2_u = typename Intersect2_w<WList1, WList2>::type;
} // namespace fast

template<class TList1, class TList2>
struct Intersect2_t : detail::Intersect2Impl<std::remove_cv_t<TList1>,
                                             std::remove_cv_t<TList2>> {};

template<class TList1, class TList2>
using Intersect2 = typename Intersect2_t<TList1, TList2>::type;

template<class WList1, class WList2>
struct Intersect2_w
    : Intersect2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using Intersect2_u = typename Intersect2_w<WList1, WList2>::type;
//--------------------------------------------------------------------------------
// Intersect
//--------------------------------------------------------------------------------

namespace detail {

template<class... TLists>
struct IntersectCheckImpl {
  using AreLists = Values::Bool_t<Logic::And<fast::isList<TLists>...>>;
  using value_type = bool;
  static constexpr bool value =
      Logic::And_u<Values::Bool_t<(sizeof...(TLists) > 0)>, AreLists,
                   fast::areSameLists_t<TLists...>,
                   areSame_w<fast::TypeOf_t<TLists>...>>;
};

template<class... TLists>
constexpr bool IntersectCheck =
    IntersectCheckImpl<std::remove_cv_t<TLists>...>::value;

template<bool isCorrect, class... TLists>
struct IntersectImpl {
  static_assert(sizeof...(TLists) > 0,
                "Intersect MUST be given at least one element list!");
  static_assert(Logic::And<fast::isList<TLists>...>,
                "The arguments of Intersect MUST be element lists!");
  static_assert(
      Logic::Imply_u<Values::Bool_t<Logic::And<fast::isList<TLists>...>>,
                     fast::areSameLists_t<TLists...>>,
      "The arguments of Intersect MUST be element lists of the same kind!");
  static_assert(
      Logic::Imply_u<Values::Bool_t<Logic::And<fast::isList<TLists>...>>,
                     areSame_w<fast::TypeOf_t<TLists>...>>,
      "The arguments of Intersect MUST be element lists with elements of the "
      "same type!");
  using type = void;
};

template<class TList, class... TLists>
struct IntersectImpl<true, TList, TLists...> {
  using Pack = TL::List<TList, TLists...>;
  using type = TL::fast::FoldL0<fast::Intersect2, Pack>;
};
} // namespace detail

namespace fast {
template<class... TLists>
struct Intersect_t : detail::IntersectImpl<true, TLists...> {};

template<class... TLists>
using Intersect = typename Intersect_t<TLists...>::type;

template<class... WLists>
struct Intersect_w : Intersect_t<typename WLists::type...> {};

template<class... WLists>
using Intersect_u = typename Intersect_w<WLists...>::type;
} // namespace fast

template<class... TLists>
struct Intersect_t : detail::IntersectImpl<detail::IntersectCheck<TLists...>,
                                           std::remove_cv_t<TLists>...> {};

template<class... TLists>
using Intersect = typename Intersect_t<TLists...>::type;

template<class... WLists>
struct Intersect_w : Intersect_t<typename WLists::type...> {};

template<class... WLists>
using Intersect_u = typename Intersect_w<WLists...>::type;
//--------------------------------------------------------------------------------
// ReplaceAt
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class IList, auto E> struct ReplaceAtImpl;
}

namespace fast {
template<class TList, class IList, auto E>
struct ReplaceAt_t : detail::ReplaceAtImpl<TList, IList, E> {};

template<class TList, class IList, auto E>
using ReplaceAt = typename ReplaceAt_t<TList, IList, E>::type;

template<class WList, class WIList, class WE>
struct ReplaceAt_w
    : ReplaceAt_t<typename WList::type, typename WIList::type, WE::value> {};

template<class WList, class WIList, class WE>
using ReplaceAt_u = typename ReplaceAt_w<WList, WIList, WE>::type;
} // namespace fast

template<class TList, class IList, auto E>
struct ReplaceAt_t : detail::ReplaceAtImpl<std::remove_cv_t<TList>, IList, E> {
};

template<class TList, class IList, auto E>
using ReplaceAt = typename ReplaceAt_t<TList, IList, E>::type;

template<class WList, class WIList, class WE>
struct ReplaceAt_w
    : ReplaceAt_t<typename WList::type, typename WIList::type, WE::value> {};

template<class WList, class WIList, class WE>
using ReplaceAt_u = typename ReplaceAt_w<WList, WIList, WE>::type;

namespace detail {

template<class TList, class IList, auto E>
struct ReplaceAtImpl {
  static_assert(fast::isList<TList>,
                "The first argument of ReplaceAt MUST be an element list!");
  static_assert(
      fast::isList<IList>,
      "The second argument of ReplaceAt MUST be an element list of integers!");
  static_assert(Imply_u<fast::isList_t<IList>,
                        areSame2_w<Type_t<int>, fast::TypeOf_t<IList>>>,
                "The type of indices MUST be int!");
  using type = void;
};

template<class TList, auto& mask, auto E, class Indices>
struct ReplacedAt;

template<class T, template<class U, U...> class L, T... Es, auto& mask, T E,
         std::size_t... ks>
struct ReplacedAt<L<T, Es...>, mask, E, std::index_sequence<ks...>> {
  using type = L<T, (mask[ks] ? Es : E)...>;
};

template<class T, template<class U, U...> class L, T... Es,
         template<class U, U...> class IL, int... inds, T E>
struct ReplaceAtImpl<L<T, Es...>, IL<int, inds...>, E> {
  using type = typename ReplacedAt<
      L<T, Es...>,
      Logic::detail::CutMaskOf<sizeof...(Es), inds...>::value, E,
      std::make_index_sequence<sizeof...(Es)>>::type;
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

namespace fast {
template<class TList, auto E, auto N>
struct ReplaceFirst_t : detail::ReplaceFirstImpl<TList, E, N, true> {};

template<class TList, auto E, auto N>
using ReplaceFirst = typename ReplaceFirst_t<TList, E, N>::type;

template<class WList, class WE, class WN>
struct ReplaceFirst_w
    : ReplaceFirst_t<typename WList::type, WE::value, WN::value> {};

template<class WList, class WE, class WN>
using ReplaceFirst_u = typename ReplaceFirst_w<WList, WE, WN>::type;
} // namespace fast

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
  static_assert(fast::isList<TList>,
                "The first argument of ReplaceFirst MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>,
              areSame2_w<Values::TypeOf_t<E>, fast::TypeOf_t<TList>>>,
      "The type of the second argument of ReplaceFirst MUST be of the "
      "same type as the elements of the list!");
  static_assert(Imply_u<fast::isList_t<TList>,
                        areSame2_w<Values::TypeOf_t<N>, fast::TypeOf_t<TList>>>,
                "The type of the third argument of ReplaceFirst MUST be of the "
                "same type as the elements of the list!");
  using type = void;
};

template<class TList, auto E, auto N>
struct ReplaceFirstImpl<TList, E, N, true> {
  using IList =
      fast::MakeLike<TList, int, fast::IndexOfFirst_t<TList, E>::value>;
  using type = fast::ReplaceAt<TList, IList, N>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// ReplaceLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, auto N,
         bool isCorrect = ListAndElementsCheck<TList, E, N>>
struct ReplaceLastImpl {
  static_assert(fast::isList<TList>,
                "The first argument of ReplaceLast MUST be an element list!");
  static_assert(Imply_u<fast::isList_t<TList>,
                        areSame2_w<Values::TypeOf_t<E>, fast::TypeOf_t<TList>>>,
                "The type of the second argument of ReplaceLast MUST be of the "
                "same type as the elements of the list!");
  static_assert(Imply_u<fast::isList_t<TList>,
                        areSame2_w<Values::TypeOf_t<N>, fast::TypeOf_t<TList>>>,
                "The type of the third argument of ReplaceLast MUST be of the "
                "same type as the elements of the list!");
  using type = void;
};

template<class TList, auto E, auto N>
struct ReplaceLastImpl<TList, E, N, true> {
  using IList =
      fast::MakeLike<TList, int, fast::IndexOfLast_t<TList, E>::value>;
  using type = fast::ReplaceAt<TList, IList, N>;
};
} // namespace detail

namespace fast {
template<class TList, auto E, auto N>
struct ReplaceLast_t : detail::ReplaceLastImpl<TList, E, N, true> {};

template<class TList, auto E, auto N>
using ReplaceLast = typename ReplaceLast_t<TList, E, N>::type;

template<class WList, class WE, class WN>
struct ReplaceLast_w
    : ReplaceLast_t<typename WList::type, WE::value, WN::value> {};

template<class WList, class WE, class WN>
using ReplaceLast_u = typename ReplaceLast_w<WList, WE, WN>::type;
} // namespace fast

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
// ReplaceFirst1
//--------------------------------------------------------------------------------

namespace fast {
template<class TList, auto E, auto N>
using ReplaceFirst1_t = ReplaceFirst_t<TList, E, N>;

template<class TList, auto E, auto N>
using ReplaceFirst1 = ReplaceFirst<TList, E, N>;

template<class WList, class WE, class WN>
using ReplaceFirst1_w = ReplaceFirst_w<WList, WE, WN>;

template<class WList, class WE, class WN>
using ReplaceFirst1_u = ReplaceFirst_u<WList, WE, WN>;
} // namespace fast

template<class TList, auto E, auto N>
using ReplaceFirst1_t = ReplaceFirst_t<TList, E, N>;

template<class TList, auto E, auto N>
using ReplaceFirst1 = ReplaceFirst<TList, E, N>;

template<class WList, class WE, class WN>
using ReplaceFirst1_w = ReplaceFirst_w<WList, WE, WN>;

template<class WList, class WE, class WN>
using ReplaceFirst1_u = ReplaceFirst_u<WList, WE, WN>;
//--------------------------------------------------------------------------------
// ReplaceLast1
//--------------------------------------------------------------------------------

namespace fast {
template<class TList, auto E, auto N>
using ReplaceLast1_t = ReplaceLast_t<TList, E, N>;

template<class TList, auto E, auto N>
using ReplaceLast1 = ReplaceLast<TList, E, N>;

template<class WList, class WE, class WN>
using ReplaceLast1_w = ReplaceLast_w<WList, WE, WN>;

template<class WList, class WE, class WN>
using ReplaceLast1_u = ReplaceLast_u<WList, WE, WN>;
} // namespace fast

template<class TList, auto E, auto N>
using ReplaceLast1_t = ReplaceLast_t<TList, E, N>;

template<class TList, auto E, auto N>
using ReplaceLast1 = ReplaceLast<TList, E, N>;

template<class WList, class WE, class WN>
using ReplaceLast1_w = ReplaceLast_w<WList, WE, WN>;

template<class WList, class WE, class WN>
using ReplaceLast1_u = ReplaceLast_u<WList, WE, WN>;
//--------------------------------------------------------------------------------
// ReplaceAll
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, auto N,
         bool isCorrect = ListAndElementsCheck<TList, E, N>>
struct ReplaceAllImpl {
  static_assert(fast::isList<TList>,
                "The first argument of ReplaceAll MUST be an element list!");
  static_assert(Imply_u<fast::isList_t<TList>,
                        areSame2_w<Values::TypeOf_t<E>, fast::TypeOf_t<TList>>>,
                "The type of the second argument of ReplaceAll MUST be of the "
                "same type as the elements of the list!");
  static_assert(Imply_u<fast::isList_t<TList>,
                        areSame2_w<Values::TypeOf_t<N>, fast::TypeOf_t<TList>>>,
                "The type of the third argument of ReplaceAll MUST be of the "
                "same type as the elements of the list!");
  using type = void;
};

template<class T, template<class U, U...> class L, T... Es, auto E, auto N>
struct ReplaceAllImpl<L<T, Es...>, E, N, true> {
  using type = L<T, (Es == E ? N : Es)...>;
};
} // namespace detail

namespace fast {
template<class TList, auto E, auto N>
struct ReplaceAll_t : detail::ReplaceAllImpl<TList, E, N, true> {};

template<class TList, auto E, auto N>
using ReplaceAll = typename ReplaceAll_t<TList, E, N>::type;

template<class WList, class WE, class WN>
struct ReplaceAll_w : ReplaceAll_t<typename WList::type, WE::value, WN::value> {
};

template<class WList, class WE, class WN>
using ReplaceAll_u = typename ReplaceAll_w<WList, WE, WN>::type;
} // namespace fast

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
// Sort
//--------------------------------------------------------------------------------

namespace detail {

template<auto P, class TList>
struct SortFImpl;

template<template<auto, auto> class P, class TList>
struct SortTImpl;

template<class P, class TList>
struct SortCImpl;
} // namespace detail

namespace fast {
template<auto P, class TList>
struct SortF_t : detail::SortFImpl<P, TList> {};

template<auto P, class TList>
using SortF = typename SortF_t<P, TList>::type;

template<class WP, class WList>
struct SortF_w : SortF_t<WP::value, typename WList::type> {};

template<class WP, class WList>
using SortF_u = typename SortF_w<WP, WList>::type;

template<template<auto, auto> class P, class TList>
struct SortT_t : detail::SortTImpl<P, TList> {};

template<template<auto, auto> class P, class TList>
using SortT = typename SortT_t<P, TList>::type;

template<class WP, class WList>
struct SortT_w : SortT_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
using SortT_u = typename SortT_w<WP, WList>::type;

template<class P, class TList>
struct SortC_t : detail::SortCImpl<P, TList> {};

template<class P, class TList>
using SortC = typename SortC_t<P, TList>::type;

template<class WP, class WList>
struct SortC_w : SortC_t<typename WP::type, typename WList::type> {};

template<class WP, class WList>
using SortC_u = typename SortC_w<WP, WList>::type;
} // namespace fast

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

template<class TList>
struct LikeOf {
  template<auto... vs>
  struct Make : fast::MakeLike_t<TList, fast::TypeOf<TList>, vs...> {};
};

template<class Less, class TList>
using SortedByValues =
    Logic::detail::SortedByValues<ValuesOf<TList>::values, Less,
                                  LikeOf<TList>::template Make>;

template<template<auto, auto> class P, class TList>
struct ValuesBefore {
  template<int i, int j>
  using type = P<ValuesOf<TList>::values[i], ValuesOf<TList>::values[j]>;
};

template<auto P, class TList>
struct SortFImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Sort MUST be an element list!");
  using type = void;
};

template<auto P, template<class U, U...> class L, class T, T... Es>
struct SortFImpl<P, L<T, Es...>> {
  static_assert(Logic::And<!P(Es, Es)...>,
                "The predicate of Sort MUST be a strict order: P(e, e) MUST "
                "be false!");
  using type = SortedByValues<Logic::detail::LessF<P>, L<T, Es...>>;
};

template<template<auto, auto> class P, class TList>
struct SortTImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Sort MUST be an element list!");
  using type = void;
};

template<template<auto, auto> class P, template<class U, U...> class L, class T,
         T... Es>
struct SortTImpl<P, L<T, Es...>> {
  static_assert(Logic::And<!P<Es, Es>::value...>,
                "The predicate of Sort MUST be a strict order: P<e, e> MUST "
                "be false!");
  using type = Logic::detail::SortedBy<
      ValuesBefore<P, L<T, Es...>>::template type, int(sizeof...(Es)),
      PickerOf<L<T, Es...>>::template type>;
};

template<class P, class TList>
struct SortCImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Sort MUST be an element list!");
  using type = void;
};

template<class P, template<class U, U...> class L, class T, T... Es>
struct SortCImpl<P, L<T, Es...>> {
  static_assert(Logic::And<!P()(Es, Es)...>,
                "The predicate of Sort MUST be a strict order: P()(e, e) MUST "
                "be false!");
  using type = SortedByValues<Logic::detail::LessC<P>, L<T, Es...>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Join
//--------------------------------------------------------------------------------

namespace detail {

template<template<class U, U...> class L, class T>
struct JoinKind;

struct NoJoinKind;

template<class TList>
struct JoinKindOf {
  using type = NoJoinKind;
};

template<template<class U, U...> class L, class T, T... Es>
struct JoinKindOf<L<T, Es...>> {
  using type = JoinKind<L, T>;
};

template<class Kind, class... Kinds>
struct areSameJoinKinds
    : Bool_t<!EXT_IS_SAME(Kind, NoJoinKind) &&
             Logic::And<EXT_IS_SAME(Kind, Kinds)...>> {};

template<class Kind>
struct areSameJoinKinds<Kind> : Bool_t<true> {};

template<class TList>
struct JoinSameKind_t : Bool_t<false> {};

template<template<class...> class L, class First, class... Rest>
struct JoinSameKind_t<L<First, Rest...>>
    : areSameJoinKinds<typename JoinKindOf<First>::type,
                       typename JoinKindOf<Rest>::type...> {};

template<class TList>
struct JoinCheck_t {
  using IsList = TL::fast::isNonEmptyList_t<TList>;
  using AreElementsLists = TL::fast::ifAll_t<fast::isList_t, TList>;
  using AreAllSameKind = JoinSameKind_t<TList>;
  using IsCorrect = And_w<IsList, AreElementsLists, AreAllSameKind>;
  using value_type = bool;
  static constexpr bool value = IsCorrect::value;
};

template<class TList>
constexpr bool JoinCheck = JoinCheck_t<TList>::value;

template<class TList, bool isCorrect = JoinCheck<TList>>
struct JoinImpl {
  static_assert(TL::fast::isNonEmptyList<TList>,
                "The argument of Join MUST be a non empty type list!");
  static_assert(Imply_u<TL::fast::isList_t<TList>,
                        TL::fast::ifAll_t<fast::isList_t, TList>>,
                "The argument of Join MUST be element lists!");
  static_assert(
      Imply_u<And_w<TL::fast::isNonEmptyList_t<TList>,
                    TL::fast::ifAll_t<fast::isList_t, TList>>,
              typename JoinCheck_t<TList>::AreAllSameKind>,
      "The elements of Join MUST be element lists of the same kind and the "
      "same element type!");
  using type = void;
};

template<class TList>
struct JoinImpl<TList, true> {
  using type = typename JoinOf<TList>::type;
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
// PowerSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct PowerSetImpl;
} // namespace detail

namespace fast {
template<class TList>
struct PowerSet_t : detail::PowerSetImpl<TList> {};

template<class TList>
using PowerSet = typename PowerSet_t<TList>::type;

template<class WList>
struct PowerSet_w : PowerSet_t<typename WList::type> {};

template<class WList>
using PowerSet_u = typename PowerSet_w<WList>::type;
} // namespace fast

template<class TList>
struct PowerSet_t : detail::PowerSetImpl<std::remove_cv_t<TList>> {};

template<class TList>
using PowerSet = typename PowerSet_t<TList>::type;

template<class WList>
struct PowerSet_w : PowerSet_t<typename WList::type> {};

template<class WList>
using PowerSet_u = typename PowerSet_w<WList>::type;

namespace detail {

template<class TList>
struct PowerSetImpl {
  static_assert(fast::isList<TList>,
                "The argument of PowerSet MUST be an element list!");
  using type = void;
};

template<class TList, size_t mask, unsigned char bit>
using ExtractElement = IfElse<
    ((mask >> bit) & 1) != 0,
    fast::MakeLike<TList, fast::TypeOf<TList>, fast::At<TList, int(bit)>>,
    fast::EmptyLike<TList, fast::TypeOf<TList>>>;

template<template<class U, U...> class L, class T, T... Es>
struct PowerSetImpl<L<T, Es...>> {
  using TList = L<T, Es...>;
  static constexpr size_t Total = 1ull << fast::Size<TList>;
  using MaskList = fast::MakeList0<size_t, Total>;
  using BitList = fast::MakeList0<unsigned char, fast::Size<TList>>;
  template<size_t mask>
  struct Bind {
    template<unsigned char bit>
    using GetElem = ExtractElement<TList, mask, bit>;
    using SubSet = fast::Join<TL::fast::MapFromEL<GetElem, BitList>>;
  };
  template<size_t mask>
  using SubSet = typename Bind<mask>::SubSet;
  using type = TL::fast::MapFromEL<SubSet, MaskList>;
};

template<template<class U, U...> class TList, class T>
struct PowerSetImpl<TList<T>> {
  using type = TL::List<TList<T>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// PairSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct PairSetImpl;
} // namespace detail

namespace fast {
template<class TList>
struct PairSet_t : detail::PairSetImpl<TList> {};

template<class TList>
using PairSet = typename PairSet_t<TList>::type;

template<class WList>
struct PairSet_w : PairSet_t<typename WList::type> {};

template<class WList>
using PairSet_u = typename PairSet_w<WList>::type;
} // namespace fast

template<class TList>
struct PairSet_t : detail::PairSetImpl<std::remove_cv_t<TList>> {};

template<class TList>
using PairSet = typename PairSet_t<TList>::type;

template<class WList>
struct PairSet_w : PairSet_t<typename WList::type> {};

template<class WList>
using PairSet_u = typename PairSet_w<WList>::type;

namespace detail {

template<class TList>
struct PairSetImpl {
  static_assert(fast::isList<TList>,
                "The argument of PairSet MUST be an element list!");
  using type = void;
};

// GCC 13 ICEs if this body sits in the L<T, Es...> specialization.
template<class TList>
struct PairSetImplHelper {
private:
  using T = fast::TypeOf<TList>;
  template<T x>
  struct Bind {
    template<T y>
    using PairWithT = EL::fast::MakeLike<TList, T, x, y>;
    using type = TL::fast::MapFromEL<PairWithT, TList>;
  };
  template<T x>
  using AllPairsWith = typename Bind<x>::type;

public:
  using type = TL::fast::Join<TL::fast::MapFromEL<AllPairsWith, TList>>;
};

template<template<class U, U...> class L, class T, T... Es>
struct PairSetImpl<L<T, Es...>> : PairSetImplHelper<L<T, Es...>> {};

template<template<class U, U...> class TList, class T>
struct PairSetImpl<TList<T>> {
  using type = TL::List<>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// SymPairSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct SymPairSetImpl;
}

namespace fast {
template<class TList>
struct SymPairSet_t : detail::SymPairSetImpl<TList> {};

template<class TList>
using SymPairSet = typename SymPairSet_t<TList>::type;

template<class WList>
struct SymPairSet_w : SymPairSet_t<typename WList::type> {};

template<class WList>
using SymPairSet_u = typename SymPairSet_w<WList>::type;
} // namespace fast

template<class TList>
struct SymPairSet_t : detail::SymPairSetImpl<std::remove_cv_t<TList>> {};

template<class TList>
using SymPairSet = typename SymPairSet_t<TList>::type;

template<class WList>
struct SymPairSet_w : SymPairSet_t<typename WList::type> {};

template<class WList>
using SymPairSet_u = typename SymPairSet_w<WList>::type;

namespace detail {

template<class TList>
struct SymPairSetImpl {
  static_assert(fast::isList<TList>,
                "The argument of SymPairSet MUST be an element list!");
  using type = void;
};

template<template<class U, U...> class L, class T, T... Es>
struct SymPairSetImpl<L<T, Es...>> {
  using TList = L<T, Es...>;
  template<int x>
  struct Bind {
    using Ends = fast::MakeList<int, x, fast::Size<TList>>;
    template<int y>
    using GetPair = fast::MakeLike<TList, fast::TypeOf<TList>, x, y>;
    using type = TL::fast::MapFromEL<GetPair, Ends>;
  };
  template<int x>
  using AllPairsOf = typename Bind<x>::type;
  using AllPairs = TL::fast::Join<
      TL::fast::MapFromEL<AllPairsOf, fast::MakeList0<int, fast::Size<TList>>>>;
  template<class P>
  using GetPair = fast::MakeLike<TList, fast::TypeOf<TList>,
                                 fast::At<TList, fast::At<P, 0>>,
                                 fast::At<TList, fast::At<P, 1>>>;
  using type = TL::fast::Map<GetPair, AllPairs>;
};

template<template<class U, U...> class TList, class T>
struct SymPairSetImpl<TList<T>> {
  using type = TL::List<>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// CProd2
//--------------------------------------------------------------------------------

namespace detail {

template<class List1, class List2>
struct CProd2CheckImpl
    : Imply_w<
          And_w<fast::isList_t<List1>, fast::isList_t<List2>>,
          And_w<fast::areSame2Lists_t<List1, List2>,
                areSame2_w<fast::TypeOf_t<List1>, fast::TypeOf_t<List2>>>> {};

template<class List1, class List2>
constexpr bool CProd2Check = CProd2CheckImpl<List1, List2>::value;

template<class List1, class List2, bool isCorrect = CProd2Check<List1, List2>>
struct CProd2Impl {
  static_assert(fast::isList<List1>,
                "The first argument of CProd2 MUST be an element list!");
  static_assert(fast::isList<List2>,
                "The second argument of CProd2 MUST be an element list!");
  static_assert(
      Imply_u<And_w<fast::isList_t<List1>, fast::isList_t<List2>>,
              areSame2_w<fast::TypeOf_t<List1>, fast::TypeOf_t<List2>>>,
      "The arguments of CProd2 MUST contain elements of the same type!");
  static_assert(
      Imply_u<And_w<fast::isList_t<List1>, fast::isList_t<List2>>,
              fast::areSame2Lists_t<List1, List2>>,
      "The arguments of CProd2 MUST be element lists of the same kind!");
  using type = void;
};

template<class List1, class List2>
struct CProd2Impl<List1, List2, true> {
  static constexpr int size1 = fast::Size<List1>;
  static constexpr int size2 = fast::Size<List2>;
  static constexpr int total = size1 * size2;
  using IndList = fast::MakeList0<int, total>;
  using T = TypeOf<List1>;
  template<int index>
  using MakePair = MakeLike<List1, T, fast::At<List1, index / size2>,
                            fast::At<List2, index % size2>>;
  using type = TL::fast::MapFromEL<MakePair, IndList>;
};
} // namespace detail

namespace fast {
template<class List1, class List2>
struct CProd2_t : detail::CProd2Impl<List1, List2, true> {};

template<class List1, class List2>
using CProd2 = typename CProd2_t<List1, List2>::type;

template<class WList1, class WList2>
struct CProd2_w : CProd2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using CProd2_u = typename CProd2_w<WList1, WList2>::type;
} // namespace fast

template<class List1, class List2>
struct CProd2_t
    : detail::CProd2Impl<std::remove_cv_t<List1>, std::remove_cv_t<List2>> {};

template<class List1, class List2>
using CProd2 = typename CProd2_t<List1, List2>::type;

template<class WList1, class WList2>
struct CProd2_w : CProd2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using CProd2_u = typename CProd2_w<WList1, WList2>::type;
//--------------------------------------------------------------------------------
// CProd
//--------------------------------------------------------------------------------

namespace detail {
template<class... TLists>
struct CProdImplCheck {
  using AreLists = Values::Bool_t<Logic::And<fast::isList<TLists>...>>;
  using value_type = bool;
  static constexpr bool value =
      Logic::And_u<Values::Bool_t<(sizeof...(TLists) > 0)>, AreLists,
                   fast::areSameLists_t<TLists...>,
                   areSame_w<fast::TypeOf_t<TLists>...>>;
};

template<class... TLists>
constexpr bool CProdCheck = CProdImplCheck<std::remove_cv_t<TLists>...>::value;

template<bool isCorrect, class... TLists>
struct CProdImpl {
  static_assert(sizeof...(TLists) > 0,
                "CProd MUST be given at least one element list!");
  static_assert(Logic::And<fast::isList<TLists>...>,
                "The arguments of CProd MUST be element lists!");
  static_assert(
      Logic::Imply_u<Values::Bool_t<Logic::And<fast::isList<TLists>...>>,
                     fast::areSameLists_t<TLists...>>,
      "The arguments of CProd MUST be element lists of the same kind!");
  static_assert(
      Logic::Imply_u<Values::Bool_t<Logic::And<fast::isList<TLists>...>>,
                     areSame_w<fast::TypeOf_t<TLists>...>>,
      "The arguments of CProd MUST be element lists with elements of the same "
      "type!");
  using type = void;
};

template<class TList, class... TLists>
struct CProdImpl<true, TList, TLists...> {
  using Tp = fast::TypeOf<TList>;
  template<class U, U... Es>
  using CList = fast::ListTemplate_t<TList>::template type<U, Es...>;
  template<auto E>
  using AppList = CList<Tp, E>;
  template<class List>
  using Split = TL::fast::MapFromEL<AppList, List>;
  template<class List1, class List2>
  using Op = TL::fast::Map<fast::Join, TL::fast::CProd2<List1, Split<List2>>>;
  using type = TL::fast::FoldL<Op, Split<TList>, TL::List<TLists...>>;
};
} // namespace detail

namespace fast {
template<class... TLists>
struct CProd_t : detail::CProdImpl<true, TLists...> {};

template<class... TLists>
using CProd = typename CProd_t<TLists...>::type;

template<class... WLists>
struct CProd_w : CProd_t<typename WLists::type...> {};

template<class... WLists>
using CProd_u = typename CProd_w<WLists...>::type;
} // namespace fast

template<class... TLists>
struct CProd_t : detail::CProdImpl<detail::CProdCheck<TLists...>,
                                   std::remove_cv_t<TLists>...> {};

template<class... TLists>
using CProd = typename CProd_t<TLists...>::type;

template<class... WLists>
struct CProd_w : CProd_t<typename WLists::type...> {};

template<class... WLists>
using CProd_u = typename CProd_w<WLists...>::type;
} // namespace EL

//--------------------------------------------------------------------------------
// AL
//--------------------------------------------------------------------------------
namespace AL {
//--------------------------------------------------------------------------------
// IndicesOfIf
//--------------------------------------------------------------------------------

namespace detail {

template<auto f, class TList, bool isCorrect = isPredicateFOnList<f, TList>>
struct IndicesOfIfFImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndicesOfIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateFOnList_t<f, TList>>,
      "The first argument of IndicesOfIf MUST be a Predicate on elements!");
  using type = void;
};

template<auto f, template<auto...> class L, auto... Es>
struct IndicesOfIfFImpl<f, L<Es...>, true> {
  static constexpr std::array<bool, sizeof...(Es) + 1> mask = {bool(f(Es))...,
                                                               false};
  using type = KeptIndices<mask, L<Es...>>;
};

template<template<auto> class F, class TList,
         bool isCorrect = isPredicateTOnList<F, TList>>
struct IndicesOfIfTImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndicesOfIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateTOnList_t<F, TList>>,
      "The first argument of IndicesOfIf MUST be a Predicate on elements!");
  using type = void;
};

template<template<auto> class F, template<auto...> class L, auto... Es>
struct IndicesOfIfTImpl<F, L<Es...>, true> {
  static constexpr std::array<bool, sizeof...(Es) + 1> mask = {
      bool(F<Es>::value)..., false};
  using type = KeptIndices<mask, L<Es...>>;
};

template<class F, class TList, bool isCorrect = isPredicateCOnList<F, TList>>
struct IndicesOfIfCImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndicesOfIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateCOnList_t<F, TList>>,
      "The first argument of IndicesOfIf MUST be a Predicate on elements!");
  using type = void;
};

template<class F, template<auto...> class L, auto... Es>
struct IndicesOfIfCImpl<F, L<Es...>, true> {
  static constexpr std::array<bool, sizeof...(Es) + 1> mask = {bool(F()(Es))...,
                                                               false};
  using type = KeptIndices<mask, L<Es...>>;
};
} // namespace detail

namespace fast {
template<auto f, class TList>
struct IndicesOfIfF_t : detail::IndicesOfIfFImpl<f, TList, true> {};

template<auto f, class TList>
using IndicesOfIfF = typename IndicesOfIfF_t<f, TList>::type;

template<class WF, class WList>
struct IndicesOfIfF_w : IndicesOfIfF_t<WF::value, typename WList::type> {};

template<class WF, class WList>
using IndicesOfIfF_u = typename IndicesOfIfF_w<WF, WList>::type;

template<template<auto> class F, class TList>
struct IndicesOfIfT_t : detail::IndicesOfIfTImpl<F, TList, true> {};

template<template<auto> class F, class TList>
using IndicesOfIfT = typename IndicesOfIfT_t<F, TList>::type;

template<class WF, class WList>
struct IndicesOfIfT_w
    : IndicesOfIfT_t<WF::template type, typename WList::type> {};

template<class WF, class WList>
using IndicesOfIfT_u = typename IndicesOfIfT_w<WF, WList>::type;

template<class F, class TList>
struct IndicesOfIfC_t : detail::IndicesOfIfCImpl<F, TList, true> {};

template<class F, class TList>
using IndicesOfIfC = typename IndicesOfIfC_t<F, TList>::type;

template<class WF, class WList>
struct IndicesOfIfC_w
    : IndicesOfIfC_t<typename WF::type, typename WList::type> {};

template<class WF, class WList>
using IndicesOfIfC_u = typename IndicesOfIfC_w<WF, WList>::type;
} // namespace fast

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
// IndexOfFirstIf
//--------------------------------------------------------------------------------

namespace detail {

template<auto f, class TList, bool isCorrect = isPredicateFOnList<f, TList>>
struct IndexOfFirstIfFImpl;

template<template<auto> class F, class TList,
         bool isCorrect = isPredicateTOnList<F, TList>>
struct IndexOfFirstIfTImpl;

template<class F, class TList, bool isCorrect = isPredicateCOnList<F, TList>>
struct IndexOfFirstIfCImpl;
} // namespace detail

namespace fast {
template<auto f, class TList>
struct IndexOfFirstIfF_t : detail::IndexOfFirstIfFImpl<f, TList, true> {};

template<auto f, class TList>
constexpr int IndexOfFirstIfF = IndexOfFirstIfF_t<f, TList>::value;

template<class WF, class WList>
struct IndexOfFirstIfF_w : IndexOfFirstIfF_t<WF::value, typename WList::type> {
};

template<class WF, class WList>
constexpr int IndexOfFirstIfF_u = IndexOfFirstIfF_w<WF, WList>::value;

template<template<auto> class F, class TList>
struct IndexOfFirstIfT_t : detail::IndexOfFirstIfTImpl<F, TList, true> {};

template<template<auto> class F, class TList>
constexpr int IndexOfFirstIfT = IndexOfFirstIfT_t<F, TList>::value;

template<class WF, class WList>
struct IndexOfFirstIfT_w
    : IndexOfFirstIfT_t<WF::template type, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfFirstIfT_u = IndexOfFirstIfT_w<WF, WList>::value;

template<class F, class TList>
struct IndexOfFirstIfC_t : detail::IndexOfFirstIfCImpl<F, TList, true> {};

template<class F, class TList>
constexpr int IndexOfFirstIfC = IndexOfFirstIfC_t<F, TList>::value;

template<class WF, class WList>
struct IndexOfFirstIfC_w
    : IndexOfFirstIfC_t<typename WF::type, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfFirstIfC_u = IndexOfFirstIfC_w<WF, WList>::value;
} // namespace fast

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
  static_assert(fast::isList<TList>,
                "The second argument of IndexOfFirstIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateFOnList_t<f, TList>>,
      "The first argument of IndexOfFirstIf MUST be a Predicate on elements!");
  using value_type = int;
  static constexpr int value = -1;
};

template<auto f, template<auto...> class L, auto... Es>
struct IndexOfFirstIfFImpl<f, L<Es...>, true> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfFirst({bool(f(Es))..., false});
};

template<template<auto> class F, class TList, bool isCorrect>
struct IndexOfFirstIfTImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndexOfFirstIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateTOnList_t<F, TList>>,
      "The first argument of IndexOfFirstIf MUST be a Predicate on elements!");
  using value_type = int;
  static constexpr int value = -1;
};

template<template<auto> class F, template<auto...> class L, auto... Es>
struct IndexOfFirstIfTImpl<F, L<Es...>, true> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfFirst({bool(F<Es>::value)..., false});
};

template<class F, class TList, bool isCorrect>
struct IndexOfFirstIfCImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndexOfFirstIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateCOnList_t<F, TList>>,
      "The first argument of IndexOfFirstIf MUST be a Predicate on elements!");
  using value_type = int;
  static constexpr int value = -1;
};

template<class F, template<auto...> class L, auto... Es>
struct IndexOfFirstIfCImpl<F, L<Es...>, true> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfFirst({bool(F()(Es))..., false});
};
} // namespace detail
//--------------------------------------------------------------------------------
// IndexOfLastIf
//--------------------------------------------------------------------------------

namespace detail {

template<auto f, class TList, bool isCorrect = isPredicateFOnList<f, TList>>
struct IndexOfLastIfFImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndexOfLastIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateFOnList_t<f, TList>>,
      "The first argument of IndexOfLastIf MUST be a Predicate on elements!");
  using value_type = int;
  static constexpr int value = -1;
};

template<auto f, template<auto...> class L, auto... Es>
struct IndexOfLastIfFImpl<f, L<Es...>, true> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfLast({bool(f(Es))..., false});
};

template<template<auto> class F, class TList,
         bool isCorrect = isPredicateTOnList<F, TList>>
struct IndexOfLastIfTImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndexOfLastIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateTOnList_t<F, TList>>,
      "The first argument of IndexOfLastIf MUST be a Predicate on elements!");
  using value_type = int;
  static constexpr int value = -1;
};

template<template<auto> class F, template<auto...> class L, auto... Es>
struct IndexOfLastIfTImpl<F, L<Es...>, true> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfLast({bool(F<Es>::value)..., false});
};

template<class F, class TList, bool isCorrect = isPredicateCOnList<F, TList>>
struct IndexOfLastIfCImpl {
  static_assert(fast::isList<TList>,
                "The second argument of IndexOfLastIf MUST be an element list!");
  static_assert(
      Imply_u<fast::isList_t<TList>, isPredicateCOnList_t<F, TList>>,
      "The first argument of IndexOfLastIf MUST be a Predicate on elements!");
  using value_type = int;
  static constexpr int value = -1;
};

template<class F, template<auto...> class L, auto... Es>
struct IndexOfLastIfCImpl<F, L<Es...>, true> {
  using value_type = int;
  static constexpr int value =
      Logic::detail::indexOfLast({bool(F()(Es))..., false});
};
} // namespace detail

namespace fast {
template<auto f, class TList>
struct IndexOfLastIfF_t : detail::IndexOfLastIfFImpl<f, TList, true> {};

template<auto f, class TList>
constexpr int IndexOfLastIfF = IndexOfLastIfF_t<f, TList>::value;

template<class WF, class WList>
struct IndexOfLastIfF_w : IndexOfLastIfF_t<WF::value, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfLastIfF_u = IndexOfLastIfF_w<WF, WList>::value;

template<template<auto> class F, class TList>
struct IndexOfLastIfT_t : detail::IndexOfLastIfTImpl<F, TList, true> {};

template<template<auto> class F, class TList>
constexpr int IndexOfLastIfT = IndexOfLastIfT_t<F, TList>::value;

template<class WF, class WList>
struct IndexOfLastIfT_w
    : IndexOfLastIfT_t<WF::template type, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfLastIfT_u = IndexOfLastIfT_w<WF, WList>::value;

template<class F, class TList>
struct IndexOfLastIfC_t : detail::IndexOfLastIfCImpl<F, TList, true> {};

template<class F, class TList>
constexpr int IndexOfLastIfC = IndexOfLastIfC_t<F, TList>::value;

template<class WF, class WList>
struct IndexOfLastIfC_w
    : IndexOfLastIfC_t<typename WF::type, typename WList::type> {};

template<class WF, class WList>
constexpr int IndexOfLastIfC_u = IndexOfLastIfC_w<WF, WList>::value;
} // namespace fast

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
// IndicesOf
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E>
struct IndicesOfImpl {
  static_assert(fast::isList<TList>,
                "The first argument of IndicesOf MUST be an element list!");
  using type = void;
};

template<auto E, template<auto...> class L, auto... Es>
struct IndicesOfImpl<L<Es...>, E> {
  static constexpr std::array<bool, sizeof...(Es) + 1> mask = {
      areEqual(Es, E)..., false};
  using type = KeptIndices<mask, L<Es...>>;
};
} // namespace detail

namespace fast {
template<class TList, auto E>
struct IndicesOf_t : detail::IndicesOfImpl<TList, E> {};

template<class TList, auto E>
using IndicesOf = typename IndicesOf_t<TList, E>::type;

template<class WList, class WE>
struct IndicesOf_w : IndicesOf_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using IndicesOf_u = typename IndicesOf_w<WList, WE>::type;
} // namespace fast

template<class TList, auto E>
struct IndicesOf_t : detail::IndicesOfImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
using IndicesOf = typename IndicesOf_t<TList, E>::type;

template<class WList, class WE>
struct IndicesOf_w : IndicesOf_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using IndicesOf_u = typename IndicesOf_w<WList, WE>::type;
//--------------------------------------------------------------------------------
// IndexOfFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = fast::isList<TList>>
struct IndexOfFirstImpl;
}

namespace fast {
template<class TList, auto E>
struct IndexOfFirst_t : detail::IndexOfFirstImpl<TList, E> {};

template<class TList, auto E>
constexpr int IndexOfFirst = IndexOfFirst_t<TList, E>::value;

template<class WList, class WE>
struct IndexOfFirst_w : IndexOfFirst_t<typename WList::type, WE::value> {};

template<class WList, class WE>
constexpr int IndexOfFirst_u = IndexOfFirst_w<WList, WE>::value;
} // namespace fast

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
  static_assert(fast::isList<TList>,
                "First argument of IndexOfFirst MUST be an element list!");
};

template<class TList, auto E>
struct IndexOfFirstImpl<TList, E, true> {
  using value_type = int;
  static constexpr int value = Occurrences<TList, E>::first;
};
} // namespace detail
//--------------------------------------------------------------------------------
// IndexOfLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, bool isCorrect = fast::isList<TList>>
struct IndexOfLastImpl {
  static_assert(fast::isList<TList>,
                "First argument of IndexOfLast MUST be an element list!");
};

template<class TList, auto E>
struct IndexOfLastImpl<TList, E, true> {
  using value_type = int;
  static constexpr int value = Occurrences<TList, E>::last;
};
} // namespace detail

namespace fast {
template<class TList, auto E>
struct IndexOfLast_t : detail::IndexOfLastImpl<TList, E> {};

template<class TList, auto E>
constexpr int IndexOfLast = IndexOfLast_t<TList, E>::value;

template<class WList, class WE>
struct IndexOfLast_w : IndexOfLast_t<typename WList::type, WE::value> {};

template<class WList, class WE>
constexpr int IndexOfLast_u = IndexOfLast_w<WList, WE>::value;
} // namespace fast

template<class TList, auto E>
struct IndexOfLast_t : detail::IndexOfLastImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
constexpr int IndexOfLast = IndexOfLast_t<TList, E>::value;

template<class WList, class WE>
struct IndexOfLast_w : IndexOfLast_t<typename WList::type, WE::value> {};

template<class WList, class WE>
constexpr int IndexOfLast_u = IndexOfLast_w<WList, WE>::value;
//--------------------------------------------------------------------------------
// EraseFirst1
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E>
struct EraseFirst1Impl;
}

namespace fast {
template<class TList, auto E>
struct EraseFirst1_t : detail::EraseFirst1Impl<TList, E> {};

template<class TList, auto E>
using EraseFirst1 = typename EraseFirst1_t<TList, E>::type;

template<class WList, class WE>
struct EraseFirst1_w : EraseFirst1_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseFirst1_u = typename EraseFirst1_w<WList, WE>::type;
} // namespace fast

template<class TList, auto E>
struct EraseFirst1_t : detail::EraseFirst1Impl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
using EraseFirst1 = typename EraseFirst1_t<TList, E>::type;

template<class WList, class WE>
struct EraseFirst1_w : EraseFirst1_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseFirst1_u = typename EraseFirst1_w<WList, WE>::type;

namespace detail {

template<class TList, auto E>
struct EraseFirst1Impl {
  static_assert(fast::isList<TList>,
                "First argument of EraseFirst1 MUST be an element list!");
  using type = void;
};

template<auto E, template<auto...> class L, auto... Es>
struct EraseFirst1Impl<L<Es...>, E> {
  using TList = L<Es...>;
  static constexpr int ind = fast::IndexOfFirst<TList, E>;
  using Ind = fast::MakeLike<TList, ind>;
  using type = fast::Cut<TList, Ind>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// EraseLast1
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E>
struct EraseLast1Impl {
  static_assert(fast::isList<TList>,
                "First argument of EraseLast1 MUST be an element list!");
  using type = void;
};

template<auto E, template<auto...> class L, auto... Es>
struct EraseLast1Impl<L<Es...>, E> {
  using TList = L<Es...>;
  static constexpr int ind = fast::IndexOfLast<TList, E>;
  using Ind = fast::MakeLike<TList, ind>;
  using type = fast::Cut<TList, Ind>;
};
} // namespace detail

namespace fast {
template<class TList, auto E>
struct EraseLast1_t : detail::EraseLast1Impl<TList, E> {};

template<class TList, auto E>
using EraseLast1 = typename EraseLast1_t<TList, E>::type;

template<class WList, class WE>
struct EraseLast1_w : EraseLast1_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseLast1_u = typename EraseLast1_w<WList, WE>::type;
} // namespace fast

template<class TList, auto E>
struct EraseLast1_t : detail::EraseLast1Impl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
using EraseLast1 = typename EraseLast1_t<TList, E>::type;

template<class WList, class WE>
struct EraseLast1_w : EraseLast1_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseLast1_u = typename EraseLast1_w<WList, WE>::type;
//--------------------------------------------------------------------------------
// EraseAll
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E>
struct EraseAllImpl {
  static_assert(fast::isList<TList>,
                "First argument of EraseAll MUST be an element list!");
  using type = void;
};

template<auto E, template<auto...> class L, auto... Es>
struct EraseAllImpl<L<Es...>, E> {
  using TList = L<Es...>;
private:
  struct IsNotE {
    template<class T>
    constexpr bool operator()(T x) const {
      return !equal<E>(x);
    }
  };

public:
  using type = fast::FilterC<IsNotE, TList>;
};
} // namespace detail

namespace fast {
template<class TList, auto E>
struct EraseAll_t : detail::EraseAllImpl<TList, E> {};

template<class TList, auto E>
using EraseAll = typename EraseAll_t<TList, E>::type;

template<class WList, class WE>
struct EraseAll_w : EraseAll_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseAll_u = typename EraseAll_w<WList, WE>::type;
} // namespace fast

template<class TList, auto E>
struct EraseAll_t : detail::EraseAllImpl<std::remove_cv_t<TList>, E> {};

template<class TList, auto E>
using EraseAll = typename EraseAll_t<TList, E>::type;

template<class WList, class WE>
struct EraseAll_w : EraseAll_t<typename WList::type, WE::value> {};

template<class WList, class WE>
using EraseAll_u = typename EraseAll_w<WList, WE>::type;
//--------------------------------------------------------------------------------
// EraseFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, int amount,
         bool isCorrect = (fast::isList<TList> && amount >= 0)>
struct EraseFirstImpl;
} // namespace detail

namespace fast {
template<class TList, auto E, int amount>
struct EraseFirst_t : detail::EraseFirstImpl<TList, E, amount, true> {};

template<class TList, auto E, int amount>
using EraseFirst = typename EraseFirst_t<TList, E, amount>::type;

template<class WList, class WE, class Wamount>
struct EraseFirst_w
    : EraseFirst_t<typename WList::type, WE::value, Wamount::value> {};

template<class WList, class WE, class Wamount>
using EraseFirst_u = typename EraseFirst_w<WList, WE, Wamount>::type;
} // namespace fast

template<class TList, auto E, int amount>
struct EraseFirst_t
    : detail::EraseFirstImpl<std::remove_cv_t<TList>, E, amount> {};

template<class TList, auto E, int amount>
using EraseFirst = typename EraseFirst_t<TList, E, amount>::type;

template<class WList, class WE, class Wamount>
struct EraseFirst_w
    : EraseFirst_t<typename WList::type, WE::value, Wamount::value> {};

template<class WList, class WE, class Wamount>
using EraseFirst_u = typename EraseFirst_w<WList, WE, Wamount>::type;

namespace detail {

template<class TList, auto E, int amount, bool isCorrect>
struct EraseFirstImpl {
  static_assert(fast::isList<TList>,
                "First argument of EraseFirst MUST be an element list!");
  static_assert(
      amount >= 0,
      "The amount of deleted elements in EraseFirst MUST be non-negative!");
  using type = void;
};

template<class TList, auto E, int amount>
struct EraseFirstImpl<TList, E, amount, true> {
  using IList = fast::IndicesOf<TList, E>;
  using HIList = fast::Head<IList, amount>;
  using type = fast::Cut<TList, HIList>;
};
} // namespace detail

//--------------------------------------------------------------------------------
// EraseLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, int amount,
         bool isCorrect = (fast::isList<TList> && amount >= 0)>
struct EraseLastImpl;
} // namespace detail

namespace fast {
template<class TList, auto E, int amount>
struct EraseLast_t : detail::EraseLastImpl<TList, E, amount, true> {};

template<class TList, auto E, int amount>
using EraseLast = typename EraseLast_t<TList, E, amount>::type;

template<class WList, class WE, class Wamount>
struct EraseLast_w
    : EraseLast_t<typename WList::type, WE::value, Wamount::value> {};

template<class WList, class WE, class Wamount>
using EraseLast_u = typename EraseLast_w<WList, WE, Wamount>::type;
} // namespace fast

template<class TList, auto E, int amount>
struct EraseLast_t : detail::EraseLastImpl<std::remove_cv_t<TList>, E, amount> {
};

template<class TList, auto E, int amount>
using EraseLast = typename EraseLast_t<TList, E, amount>::type;

template<class WList, class WE, class Wamount>
struct EraseLast_w
    : EraseLast_t<typename WList::type, WE::value, Wamount::value> {};

template<class WList, class WE, class Wamount>
using EraseLast_u = typename EraseLast_w<WList, WE, Wamount>::type;

namespace detail {

template<class TList, auto E, int amount, bool isCorrect>
struct EraseLastImpl {
  static_assert(fast::isList<TList>,
                "First argument of EraseLast MUST be an element list!");
  static_assert(
      amount >= 0,
      "The amount of deleted elements in EraseLast MUST be non-negative!");
  using type = void;
};

template<class TList, auto E, int amount>
struct EraseLastImpl<TList, E, amount, true> {
  using IList = fast::IndicesOf<TList, E>;
  using HIList = fast::Tail<IList, amount>;
  using type = fast::Cut<TList, HIList>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Erase1At
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, int ind,
         bool isCorrect = (fast::isList<TList> && ind >= 0)>
struct Erase1AtImpl {
  static_assert(fast::isList<TList>,
                "The first argument of Erase1At MUST be an element list!");
  static_assert(ind >= 0,
                "The second argument of Erase1At MUST be non-negative!");
  using type = void;
};

template<class TList, int ind>
struct Erase1AtImpl<TList, ind, true> {
  using type = fast::Cut<TList, fast::MakeLike<TList, ind>>;
};
} // namespace detail

namespace fast {
template<class TList, int ind>
struct Erase1At_t : detail::Erase1AtImpl<TList, ind, true> {};

template<class TList, int ind>
using Erase1At = typename Erase1At_t<TList, ind>::type;

template<class WList, class WInd>
struct Erase1At_w : Erase1At_t<typename WList::type, WInd::value> {};

template<class WList, class WInd>
using Erase1At_u = typename Erase1At_w<WList, WInd>::type;
} // namespace fast

template<class TList, int ind>
struct Erase1At_t : detail::Erase1AtImpl<std::remove_cv_t<TList>, ind> {};

template<class TList, int ind>
using Erase1At = typename Erase1At_t<TList, ind>::type;

template<class WList, class WInd>
struct Erase1At_w : Erase1At_t<typename WList::type, WInd::value> {};

template<class WList, class WInd>
using Erase1At_u = typename Erase1At_w<WList, WInd>::type;
//--------------------------------------------------------------------------------
// NoDuplicates
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct NoDuplicatesImpl;
}

namespace fast {
template<class TList>
struct NoDuplicates_t : detail::NoDuplicatesImpl<TList> {};

template<class TList>
using NoDuplicates = typename NoDuplicates_t<TList>::type;

template<class WList>
struct NoDuplicates_w : NoDuplicates_t<typename WList::type> {};

template<class WList>
using NoDuplicates_u = typename NoDuplicates_w<WList>::type;
} // namespace fast

template<class TList>
struct NoDuplicates_t : detail::NoDuplicatesImpl<std::remove_cv_t<TList>> {};

template<class TList>
using NoDuplicates = typename NoDuplicates_t<TList>::type;

template<class WList>
struct NoDuplicates_w : NoDuplicates_t<typename WList::type> {};

template<class WList>
using NoDuplicates_u = typename NoDuplicates_w<WList>::type;

namespace detail {

template<class TList>
struct NoDuplicatesImpl {
  static_assert(fast::isList<TList>,
                "The argument of NoDuplicates MUST be an element list!");
  using type = void;
};

template<class TList, Keying keying = keyingOf<TList>>
struct NoDuplicatesOf {
  using type = Pick<SortedOf<TList>::firstOccurrences, TList>;
};

template<class TList>
struct NoDuplicatesOf<TList, Keying::erased> {
  static constexpr auto mask =
      Logic::detail::firstOccurrences(ErasedSortedOf<TList>::first);
  using type = Pick<mask, TList>;
};

// An element is kept if no element before it is equal to it.
template<class TList>
struct NoDuplicatesOf<TList, Keying::none> {
  using type = Pick<FirstOccurrencesOf<TList>::value, TList>;
};

template<template<auto...> class L, auto... Es>
struct NoDuplicatesImpl<L<Es...>> : NoDuplicatesOf<L<Es...>> {};
} // namespace detail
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

namespace fast {
template<class TList, class RList>
struct Diff_t : detail::DiffImpl<TList, RList, true> {};

template<class TList, class RList>
using Diff = typename Diff_t<TList, RList>::type;

template<class WList, class WRList>
struct Diff_w : Diff_t<typename WList::type, typename WRList::type> {};

template<class WList, class WRList>
using Diff_u = typename Diff_w<WList, WRList>::type;
} // namespace fast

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
  static_assert(fast::isList<TList>,
                "The first argument of Diff MUST be an element list!");
  static_assert(fast::isList<RList>,
                "The second argument of Diff MUST be an element list!");
  static_assert(Imply_u<And_w<fast::isList_t<TList>, fast::isList_t<RList>>,
                        fast::areSame2Lists_t<TList, RList>>,
                "The arguments in Diff MUST be the same element lists!");
  using type = void;
};

template<class TList, class RList,
         bool areOrdered = isOrderedList<TList> && isOrderedList<RList>>
constexpr bool areOrderedAlike = false;

template<class TList, class RList>
constexpr bool areOrderedAlike<TList, RList, true> =
    EXT_IS_SAME(typename ValuesOf<TList>::value_type,
                typename ValuesOf<RList>::value_type);

// The elements of both lists are erased together, so that their types are
// numbered alike.
template<class TList, class RList,
         bool areAlike = areOrderedAlike<TList, RList>>
constexpr Keying keyingOf2 = Keying::ofOneType;

template<class TList, class RList>
constexpr Keying keyingOf2<TList, RList, false> =
    isErasedList<fast::Merge2<TList, RList>> ? Keying::erased
                                              : Keying::none;

template<class TList, class RList,
         Keying keying = keyingOf2<TList, RList>>
struct DiffOf {
  static constexpr auto mask = Logic::detail::remainderMask(
      SortedOf<TList>::entries, SortedOf<RList>::entries);
  using type = Pick<mask, TList>;
};

template<class TList, class RList>
struct DiffOf<TList, RList, Keying::erased> {
  using Sorted = ErasedSortedOf<fast::Merge2<TList, RList>,
                                std::size_t(fast::Size<TList>)>;
  static constexpr auto mask =
      Logic::detail::remainderMask(Sorted::first, Sorted::second);
  using type = Pick<mask, TList>;
};

template<class TList, class RList>
struct DiffOf<TList, RList, Keying::none> {
  using ListT = TL::fast::FromAList<TList, TL::List>;
  using ListR = TL::fast::FromAList<RList, TL::List>;
  using ListD = TL::fast::Diff<ListT, ListR>;
  using type = fast::ConvertLike<fast::FromTList<ListD, List>, TList>;
};

template<class TList, class RList>
struct DiffImpl<TList, RList, true> : DiffOf<TList, RList> {};
} // namespace detail
//--------------------------------------------------------------------------------
// Intersect2
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct Intersect2CheckImpl : Bool_t<false> {};

template<template<auto...> class L, auto... E1s, auto... E2s>
struct Intersect2CheckImpl<L<E1s...>, L<E2s...>> : Bool_t<true> {};

template<class TList1, class TList2>
constexpr bool Intersect2Check = Intersect2CheckImpl<TList1, TList2>::value;

template<class TList1, class TList2,
         bool isCorrect = Intersect2Check<TList1, TList2>>
struct Intersect2Impl {
  static_assert(fast::isList<TList1>,
                "The first argument of Intersect2 MUST be an element list!");
  static_assert(fast::isList<TList2>,
                "The second argument of Intersect2 MUST be an element list!");
  static_assert(Imply_u<And_w<fast::isList_t<TList1>, fast::isList_t<TList2>>,
                        fast::areSame2Lists_t<TList1, TList2>>,
                "The arguments of Intersect2 MUST be the same element lists!");
  using type = void;
};

// As for an element list.
template<class TList1, class TList2,
         Keying keying = keyingOf2<TList1, TList2>>
struct Intersect2Of {
  static constexpr auto remainder = Logic::detail::remainderMask(
      SortedOf<TList1>::entries, SortedOf<TList2>::entries);
  static constexpr std::size_t count =
      remainder.size() - 1 - Logic::detail::countKept(remainder);
  static constexpr std::array<int, count> order =
      Logic::detail::groupedRemoved<count>(
          Logic::detail::firstIndices(SortedOf<TList1>::entries), remainder);
  using type = typename Logic::detail::Ordered<Logic::detail::Order<order>>::
      template Apply<PickerOf<TList1>::template type>;
};

template<class TList1, class TList2>
struct Intersect2Of<TList1, TList2, Keying::erased> {
  using Sorted = ErasedSortedOf<fast::Merge2<TList1, TList2>,
                                std::size_t(fast::Size<TList1>)>;
  static constexpr auto remainder =
      Logic::detail::remainderMask(Sorted::first, Sorted::second);
  static constexpr std::size_t count =
      remainder.size() - 1 - Logic::detail::countKept(remainder);
  static constexpr std::array<int, count> order =
      Logic::detail::groupedRemoved<count>(
          Logic::detail::firstIndices(Sorted::first), remainder);
  using type = typename Logic::detail::Ordered<Logic::detail::Order<order>>::
      template Apply<PickerOf<TList1>::template type>;
};

template<class TList1, class TList2>
struct Intersect2Of<TList1, TList2, Keying::none> {
  using ListT = TL::fast::FromAList<TList1, TL::List>;
  using ListR = TL::fast::FromAList<TList2, TL::List>;
  using ListI = TL::fast::Intersect2<ListT, ListR>;
  using type = fast::ConvertLike<fast::FromTList<ListI, List>, TList1>;
};

template<class TList1, class TList2>
struct Intersect2Impl<TList1, TList2, true>
    : Intersect2Of<TList1, TList2> {};
} // namespace detail

namespace fast {
template<class TList1, class TList2>
struct Intersect2_t : detail::Intersect2Impl<TList1, TList2, true> {};

template<class TList1, class TList2>
using Intersect2 = typename Intersect2_t<TList1, TList2>::type;

template<class WList1, class WList2>
struct Intersect2_w
    : Intersect2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using Intersect2_u = typename Intersect2_w<WList1, WList2>::type;
} // namespace fast

template<class TList1, class TList2>
struct Intersect2_t : detail::Intersect2Impl<std::remove_cv_t<TList1>,
                                             std::remove_cv_t<TList2>> {};

template<class TList1, class TList2>
using Intersect2 = typename Intersect2_t<TList1, TList2>::type;

template<class WList1, class WList2>
struct Intersect2_w
    : Intersect2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using Intersect2_u = typename Intersect2_w<WList1, WList2>::type;
//--------------------------------------------------------------------------------
// Intersect
//--------------------------------------------------------------------------------

namespace detail {

template<class... TLists>
struct IntersectCheckImpl {
  using AreLists = Values::Bool_t<Logic::And<fast::isList<TLists>...>>;
  using value_type = bool;
  static constexpr bool value =
      Logic::And_u<Values::Bool_t<(sizeof...(TLists) > 0)>, AreLists,
                   fast::areSameLists_t<TLists...>>;
};

template<class... TLists>
constexpr bool IntersectCheck =
    IntersectCheckImpl<std::remove_cv_t<TLists>...>::value;

template<bool isCorrect, class... TLists>
struct IntersectImpl {
  static_assert(sizeof...(TLists) > 0,
                "Intersect MUST be given at least one element list!");
  static_assert(Logic::And<fast::isList<TLists>...>,
                "The arguments of Intersect MUST be element lists!");
  static_assert(
      Logic::Imply_u<Values::Bool_t<Logic::And<fast::isList<TLists>...>>,
                     fast::areSameLists_t<TLists...>>,
      "The arguments of Intersect MUST be element lists of the same kind!");
  using type = void;
};

template<class TList, class... TLists>
struct IntersectImpl<true, TList, TLists...> {
  using Pack = TL::List<TList, TLists...>;
  using type = TL::fast::FoldL0<fast::Intersect2, Pack>;
};
} // namespace detail

namespace fast {
template<class... TLists>
struct Intersect_t : detail::IntersectImpl<true, TLists...> {};

template<class... TLists>
using Intersect = typename Intersect_t<TLists...>::type;

template<class... WLists>
struct Intersect_w : Intersect_t<typename WLists::type...> {};

template<class... WLists>
using Intersect_u = typename Intersect_w<WLists...>::type;
} // namespace fast

template<class... TLists>
struct Intersect_t : detail::IntersectImpl<detail::IntersectCheck<TLists...>,
                                           std::remove_cv_t<TLists>...> {};

template<class... TLists>
using Intersect = typename Intersect_t<TLists...>::type;

template<class... WLists>
struct Intersect_w : Intersect_t<typename WLists::type...> {};

template<class... WLists>
using Intersect_u = typename Intersect_w<WLists...>::type;
//--------------------------------------------------------------------------------
// ReplaceAt
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class IList, auto E> struct ReplaceAtImpl;
}

namespace fast {
template<class TList, class IList, auto E>
struct ReplaceAt_t : detail::ReplaceAtImpl<TList, IList, E> {};

template<class TList, class IList, auto E>
using ReplaceAt = typename ReplaceAt_t<TList, IList, E>::type;

template<class WList, class WIList, class WE>
struct ReplaceAt_w
    : ReplaceAt_t<typename WList::type, typename WIList::type, WE::value> {};

template<class WList, class WIList, class WE>
using ReplaceAt_u = typename ReplaceAt_w<WList, WIList, WE>::type;
} // namespace fast

template<class TList, class IList, auto E>
struct ReplaceAt_t : detail::ReplaceAtImpl<std::remove_cv_t<TList>,
                                           std::remove_cv_t<IList>, E> {};

template<class TList, class IList, auto E>
using ReplaceAt = typename ReplaceAt_t<TList, IList, E>::type;

template<class WList, class WIList, class WE>
struct ReplaceAt_w
    : ReplaceAt_t<typename WList::type, typename WIList::type, WE::value> {};

template<class WList, class WIList, class WE>
using ReplaceAt_u = typename ReplaceAt_w<WList, WIList, WE>::type;

namespace detail {

template<class TList, class IList, auto E>
struct ReplaceAtImpl {
  static_assert(fast::isList<TList>,
                "The first argument of ReplaceAt MUST be an element list!");
  static_assert(
      fast::isList<IList>,
      "The second argument of ReplaceAt MUST be an element list of integers!");
  static_assert(Imply_u<fast::isList_t<IList>, fast::ifAllT_t<IsInt, IList>>,
                "The type of indices MUST be int!");
  using type = void;
};

template<class TList, auto& mask, auto E, class Indices>
struct ReplacedAt;

template<template<auto...> class L, auto... Es, auto& mask, auto E,
         std::size_t... ks>
struct ReplacedAt<L<Es...>, mask, E, std::index_sequence<ks...>> {
  using type = L<(mask[ks] ? Es : E)...>;
};

template<template<auto...> class L, auto... Es, template<auto...> class IL,
         int... inds, auto E>
struct ReplaceAtImpl<L<Es...>, IL<inds...>, E> {
  using type = typename ReplacedAt<
      L<Es...>, Logic::detail::CutMaskOf<sizeof...(Es), inds...>::value, E,
      std::make_index_sequence<sizeof...(Es)>>::type;
};
} // namespace detail
//--------------------------------------------------------------------------------
// ReplaceFirst
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, auto N>
struct ReplaceFirstImpl;
}

namespace fast {
template<class TList, auto E, auto N>
struct ReplaceFirst_t : detail::ReplaceFirstImpl<TList, E, N> {};

template<class TList, auto E, auto N>
using ReplaceFirst = typename ReplaceFirst_t<TList, E, N>::type;

template<class WList, class WE, class WN>
struct ReplaceFirst_w
    : ReplaceFirst_t<typename WList::type, WE::value, WN::value> {};

template<class WList, class WE, class WN>
using ReplaceFirst_u = typename ReplaceFirst_w<WList, WE, WN>::type;
} // namespace fast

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

template<class TList, auto E, auto N>
struct ReplaceFirstImpl {
  static_assert(fast::isList<TList>,
                "The first argument of ReplaceFirst MUST be an element list!");
  using type = void;
};

template<auto E, auto N, template<auto...> class L, auto... Es>
struct ReplaceFirstImpl<L<Es...>, E, N> {
  using TList = L<Es...>;
  using IList = fast::MakeLike<TList, fast::IndexOfFirst_t<TList, E>::value>;
  using type = fast::ReplaceAt<TList, IList, N>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// ReplaceLast
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, auto N>
struct ReplaceLastImpl {
  static_assert(fast::isList<TList>,
                "The first argument of ReplaceLast MUST be an element list!");
  using type = void;
};

template<auto E, auto N, template<auto...> class L, auto... Es>
struct ReplaceLastImpl<L<Es...>, E, N> {
  using TList = L<Es...>;
  using IList = fast::MakeLike<TList, fast::IndexOfLast_t<TList, E>::value>;
  using type = fast::ReplaceAt<TList, IList, N>;
};

} // namespace detail

namespace fast {
template<class TList, auto E, auto N>
struct ReplaceLast_t : detail::ReplaceLastImpl<TList, E, N> {};

template<class TList, auto E, auto N>
using ReplaceLast = typename ReplaceLast_t<TList, E, N>::type;

template<class WList, class WE, class WN>
struct ReplaceLast_w
    : ReplaceLast_t<typename WList::type, WE::value, WN::value> {};

template<class WList, class WE, class WN>
using ReplaceLast_u = typename ReplaceLast_w<WList, WE, WN>::type;
} // namespace fast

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
// ReplaceFirst1
//--------------------------------------------------------------------------------

namespace fast {
template<class TList, auto E, auto N>
using ReplaceFirst1_t = ReplaceFirst_t<TList, E, N>;

template<class TList, auto E, auto N>
using ReplaceFirst1 = ReplaceFirst<TList, E, N>;

template<class WList, class WE, class WN>
using ReplaceFirst1_w = ReplaceFirst_w<WList, WE, WN>;

template<class WList, class WE, class WN>
using ReplaceFirst1_u = ReplaceFirst_u<WList, WE, WN>;
} // namespace fast

template<class TList, auto E, auto N>
using ReplaceFirst1_t = ReplaceFirst_t<TList, E, N>;

template<class TList, auto E, auto N>
using ReplaceFirst1 = ReplaceFirst<TList, E, N>;

template<class WList, class WE, class WN>
using ReplaceFirst1_w = ReplaceFirst_w<WList, WE, WN>;

template<class WList, class WE, class WN>
using ReplaceFirst1_u = ReplaceFirst_u<WList, WE, WN>;
//--------------------------------------------------------------------------------
// ReplaceLast1
//--------------------------------------------------------------------------------

namespace fast {
template<class TList, auto E, auto N>
using ReplaceLast1_t = ReplaceLast_t<TList, E, N>;

template<class TList, auto E, auto N>
using ReplaceLast1 = ReplaceLast<TList, E, N>;

template<class WList, class WE, class WN>
using ReplaceLast1_w = ReplaceLast_w<WList, WE, WN>;

template<class WList, class WE, class WN>
using ReplaceLast1_u = ReplaceLast_u<WList, WE, WN>;
} // namespace fast

template<class TList, auto E, auto N>
using ReplaceLast1_t = ReplaceLast_t<TList, E, N>;

template<class TList, auto E, auto N>
using ReplaceLast1 = ReplaceLast<TList, E, N>;

template<class WList, class WE, class WN>
using ReplaceLast1_w = ReplaceLast_w<WList, WE, WN>;

template<class WList, class WE, class WN>
using ReplaceLast1_u = ReplaceLast_u<WList, WE, WN>;
//--------------------------------------------------------------------------------
// ReplaceAll
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, auto N>
struct ReplaceAllImpl {
  static_assert(fast::isList<TList>,
                "The first argument of ReplaceAll MUST be an element list!");
  using type = void;
};

template<auto E, auto N, template<auto...> class L, auto... Es>
struct ReplaceAllImpl<L<Es...>, E, N> {
  using TList = L<Es...>;
  using type = L<(detail::areEqual(Es, E) ? N : Es)...>;
};
} // namespace detail

namespace fast {
template<class TList, auto E, auto N>
struct ReplaceAll_t : detail::ReplaceAllImpl<TList, E, N> {};

template<class TList, auto E, auto N>
using ReplaceAll = typename ReplaceAll_t<TList, E, N>::type;

template<class WList, class WE, class WN>
struct ReplaceAll_w : ReplaceAll_t<typename WList::type, WE::value, WN::value> {
};

template<class WList, class WE, class WN>
using ReplaceAll_u = typename ReplaceAll_w<WList, WE, WN>::type;
} // namespace fast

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
// Sort
//--------------------------------------------------------------------------------

namespace detail {

template<auto P, class TList>
struct SortFImpl;

template<template<auto, auto> class P, class TList>
struct SortTImpl;

template<class P, class TList>
struct SortCImpl;
} // namespace detail

namespace fast {
template<auto P, class TList>
struct SortF_t : detail::SortFImpl<P, TList> {};

template<auto P, class TList>
using SortF = typename SortF_t<P, TList>::type;

template<class WP, class WList>
struct SortF_w : SortF_t<WP::value, typename WList::type> {};

template<class WP, class WList>
using SortF_u = typename SortF_w<WP, WList>::type;

template<template<auto, auto> class P, class TList>
struct SortT_t : detail::SortTImpl<P, TList> {};

template<template<auto, auto> class P, class TList>
using SortT = typename SortT_t<P, TList>::type;

template<class WP, class WList>
struct SortT_w : SortT_t<WP::template type, typename WList::type> {};

template<class WP, class WList>
using SortT_u = typename SortT_w<WP, WList>::type;

template<class P, class TList>
struct SortC_t : detail::SortCImpl<P, TList> {};

template<class P, class TList>
using SortC = typename SortC_t<P, TList>::type;

template<class WP, class WList>
struct SortC_w : SortC_t<typename WP::type, typename WList::type> {};

template<class WP, class WList>
using SortC_u = typename SortC_w<WP, WList>::type;
} // namespace fast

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

// The call of a function given as a value, so that a sort by a function and
// a sort by a function object share the code.
template<auto f>
struct CallOf {
  template<class T, class U>
  constexpr bool operator()(const T& x, const U& y) const {
    return bool(f(x, y));
  }
};

// At<i>::type::value is the element i of values of several types and
// Picked<inds...> picks the elements at inds. An element is taken from a class
// instantiated once per index: gcc emits a static member of a class named
// after the list, such as AtImpl::value, with that name.
template<class TList, bool isOfOneType = isSingleTypedList<TList>>
struct ElementsOf {
  template<int... inds>
  using Picked = typename PickerOf<TList>::template type<inds...>;
};

template<class TList>
struct ElementsOf<TList, false> {
  template<int i>
  struct At {
    using type = typename PackOf<TList>::template at<i>;
  };

  template<int... inds>
  using Picked = typename PickerOf<TList>::template type<inds...>;
};

#ifdef EXT_HAS_PACK_INDEXING
template<template<auto...> class L, auto... Es>
struct ElementsOf<L<Es...>, false> {
  EXT_PACK_INDEXING_BEGIN
  template<int i>
  struct At {
    using type = Values::MakeValue<Es...[i]>;
  };

  template<int... inds>
  using Picked = fast::MakeLike<L<Es...>, Es...[inds]...>;
  EXT_PACK_INDEXING_END
};
#endif

template<class Less, class TList>
struct CallsBefore {
  template<int i, int j>
  using type =
      Bool_t<bool(Less()(ElementsOf<TList>::template At<i>::type::value,
                         ElementsOf<TList>::template At<j>::type::value))>;
};

// Less on the erased keys of elements of the types Ts..., which restores the
// elements for its call.
template<class Less>
struct ErasedCalls {
  template<class... Ts>
  struct type {
    using Call = bool (*)(unsigned long long, unsigned long long);

    // The elements are passed as const lvalues, as by the other sorts.
    template<class T, class U>
    static constexpr bool call(unsigned long long x, unsigned long long y) {
      return bool(Less()(static_cast<const T&>(valueOfKey<T>(x)),
                         static_cast<const U&>(valueOfKey<U>(y))));
    }

    template<class T>
    struct Row {
      static constexpr Call calls[sizeof...(Ts)] = {&call<T, Ts>...};
    };

    static constexpr const Call* rows[sizeof...(Ts)] = {Row<Ts>::calls...};

    constexpr bool operator()(const ErasedKey& x, const ErasedKey& y) const {
      return rows[x.type][y.type](x.value, y.value);
    }
  };
};

template<class Less, class TList, bool isErased = isErasedList<TList>>
struct MixedSorted {
  using type = Logic::detail::SortedBy<CallsBefore<Less, TList>::template type,
                                       fast::Size<TList>,
                                       ElementsOf<TList>::template Picked>;
};

template<class Less, class TList>
struct MixedSorted<Less, TList, true> {
  using Calls =
      typename ErasedTypesIn<TList, ErasedCalls<Less>::template type>::type;
  using Runs = typename Logic::detail::StableOrder<
      ErasedKeysOf<TList>::value, Logic::detail::LessC<Calls>>::type;
  using type = typename Logic::detail::Ordered<
      Runs, std::make_index_sequence<std::size_t(fast::Size<TList>)>>::
      template Apply<PickerOf<TList>::template type>;
};

template<template<auto, auto> class P, class TList,
         bool isOfOneType = isSingleTypedList<TList>>
struct ValuesBefore {
  template<int i, int j>
  using type = P<ValuesOf<TList>::values[i], ValuesOf<TList>::values[j]>;
};

template<template<auto, auto> class P, class TList>
struct ValuesBefore<P, TList, false> {
  template<int i, int j>
  using type = P<ElementsOf<TList>::template At<i>::type::value,
                 ElementsOf<TList>::template At<j>::type::value>;
};

template<class TList>
struct LikeOf {
  template<auto... vs>
  struct Make : fast::MakeLike_t<TList, vs...> {};
};

// Less()(x, y) compares values of several types, LessOf::get() of one type.
template<class Less, class LessOf, class TList,
         bool isOfOneType = isSingleTypedList<TList>>
struct SortedByCalls {
  using type = Logic::detail::SortedByValues<ValuesOf<TList>::values, LessOf,
                                             LikeOf<TList>::template Make>;
};

template<class Less, class LessOf, class TList>
struct SortedByCalls<Less, LessOf, TList, false> {
  using type = typename MixedSorted<Less, TList>::type;
};

template<auto P, class TList>
struct SortFImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Sort MUST be an element list!");
  using type = void;
};

template<auto P, template<auto...> class L, auto... Es>
struct SortFImpl<P, L<Es...>>
    : SortedByCalls<CallOf<P>, Logic::detail::LessF<P>, L<Es...>> {
  static_assert(Logic::And<!P(Es, Es)...>,
                "The predicate of Sort MUST be a strict order: P(e, e) MUST "
                "be false!");
};

template<template<auto, auto> class P, class TList>
struct SortTImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Sort MUST be an element list!");
  using type = void;
};

template<template<auto, auto> class P, template<auto...> class L, auto... Es>
struct SortTImpl<P, L<Es...>> {
  static_assert(Logic::And<!P<Es, Es>::value...>,
                "The predicate of Sort MUST be a strict order: P<e, e> MUST "
                "be false!");
  using type = Logic::detail::SortedBy<
      ValuesBefore<P, L<Es...>>::template type, int(sizeof...(Es)),
      ElementsOf<L<Es...>>::template Picked>;
};

template<class P, class TList>
struct SortCImpl {
  static_assert(fast::isList<TList>,
                "The second argument of Sort MUST be an element list!");
  using type = void;
};

template<class P, template<auto...> class L, auto... Es>
struct SortCImpl<P, L<Es...>>
    : SortedByCalls<P, Logic::detail::LessC<P>, L<Es...>> {
  static_assert(Logic::And<!P()(Es, Es)...>,
                "The predicate of Sort MUST be a strict order: P()(e, e) MUST "
                "be false!");
};
} // namespace detail
//--------------------------------------------------------------------------------
// Join
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct JoinSameKind_t : Bool_t<false> {};

template<template<class...> class L, class First, class... Rest>
struct JoinSameKind_t<L<First, Rest...>>
    : fast::areSameLists_t<First, Rest...> {};

template<class TList>
struct JoinCheck_t {
  using IsList = TL::fast::isNonEmptyList_t<TList>;
  using AreElementsLists = TL::fast::ifAll_t<fast::isList_t, TList>;
  using AreAllSameKind = JoinSameKind_t<TList>;
  using IsCorrect = And_w<IsList, AreElementsLists, AreAllSameKind>;
  using value_type = bool;
  static constexpr bool value = IsCorrect::value;
};

template<class TList>
constexpr bool JoinCheck = JoinCheck_t<TList>::value;

template<class TList, bool isCorrect = JoinCheck<TList>>
struct JoinImpl {
  static_assert(TL::fast::isNonEmptyList<TList>,
                "The argument of Join MUST be a non empty type list!");
  static_assert(Imply_u<TL::fast::isList_t<TList>,
                        TL::fast::ifAll_t<fast::isList_t, TList>>,
                "The argument of Join MUST be element lists!");
  static_assert(
      Imply_u<And_w<TL::fast::isNonEmptyList_t<TList>,
                    TL::fast::ifAll_t<fast::isList_t, TList>>,
              typename JoinCheck_t<TList>::AreAllSameKind>,
      "The elements of Join MUST be element lists of the same kind!");
  using type = void;
};

template<class TList>
struct JoinImpl<TList, true> {
  using type = typename JoinOf<TList>::type;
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
// PowerSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct PowerSetImpl;
} // namespace detail

namespace fast {
template<class TList>
struct PowerSet_t : detail::PowerSetImpl<TList> {};

template<class TList>
using PowerSet = typename PowerSet_t<TList>::type;

template<class WList>
struct PowerSet_w : PowerSet_t<typename WList::type> {};

template<class WList>
using PowerSet_u = typename PowerSet_w<WList>::type;
} // namespace fast

template<class TList>
struct PowerSet_t : detail::PowerSetImpl<std::remove_cv_t<TList>> {};

template<class TList>
using PowerSet = typename PowerSet_t<TList>::type;

template<class WList>
struct PowerSet_w : PowerSet_t<typename WList::type> {};

template<class WList>
using PowerSet_u = typename PowerSet_w<WList>::type;

namespace detail {
template<class TList>
struct PowerSetImpl {
  static_assert(fast::isList<TList>,
                "The argument of PowerSet MUST be an element list!");
  using type = void;
};

template<class TList, size_t mask, unsigned char bit>
using ExtractElement = IfElse<((mask >> bit) & 1) != 0,
                              fast::MakeLike<TList, fast::At<TList, int(bit)>>,
                              fast::EmptyLike<TList>>;

template<template<auto...> class L, auto... Es>
struct PowerSetImpl<L<Es...>> {
  using TList = L<Es...>;
  static constexpr size_t Total = 1ull << fast::Size<TList>;
  using MaskList = fast::MakeList0<size_t, Total>;
  using BitList = fast::MakeList0<unsigned char, fast::Size<TList>>;
  template<size_t mask>
  struct Bind {
    template<unsigned char bit>
    using GetElem = ExtractElement<TList, mask, bit>;
    using SubSet = fast::Join<TL::fast::MapFromAL<GetElem, BitList>>;
  };
  template<size_t mask>
  using SubSet = typename Bind<mask>::SubSet;
  using type = TL::fast::MapFromAL<SubSet, MaskList>;
};

template<template<auto...> class TList>
struct PowerSetImpl<TList<>> {
  using type = TL::List<TList<>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// PairSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct PairSetImpl;
}

namespace fast {
template<class TList>
struct PairSet_t : detail::PairSetImpl<TList> {};

template<class TList>
using PairSet = typename PairSet_t<TList>::type;

template<class WList>
struct PairSet_w : PairSet_t<typename WList::type> {};

template<class WList>
using PairSet_u = typename PairSet_w<WList>::type;

} // namespace fast

template<class TList>
struct PairSet_t : detail::PairSetImpl<std::remove_cv_t<TList>> {};

template<class TList>
using PairSet = typename PairSet_t<TList>::type;

template<class WList>
struct PairSet_w : PairSet_t<typename WList::type> {};

template<class WList>
using PairSet_u = typename PairSet_w<WList>::type;

namespace detail {

template<class TList>
struct PairSetImpl {
  static_assert(fast::isList<TList>,
                "The argument of PairSet MUST be an element list!");
  using type = void;
};

template<template<auto...> class L, auto... Es>
struct PairSetImpl<L<Es...>> {
  using TList = L<Es...>;
private:
  template<auto x>
  struct Bind {
    template<auto y>
    using PairWithT = fast::MakeLike<TList, x, y>;
    using type = TL::fast::MapFromAL<PairWithT, TList>;
  };
  template<auto x>
  using AllPairsWith = typename Bind<x>::type;

public:
  using type = TL::fast::Join<TL::fast::MapFromAL<AllPairsWith, TList>>;
};

template<template<auto...> class TList>
struct PairSetImpl<TList<>> {
  using type = TL::List<>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// SymPairSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct SymPairSetImpl;
}

namespace fast {
template<class TList>
struct SymPairSet_t : detail::SymPairSetImpl<TList> {};

template<class TList>
using SymPairSet = typename SymPairSet_t<TList>::type;

template<class WList>
struct SymPairSet_w : SymPairSet_t<typename WList::type> {};

template<class WList>
using SymPairSet_u = typename SymPairSet_w<WList>::type;
} // namespace fast

template<class TList>
struct SymPairSet_t : detail::SymPairSetImpl<std::remove_cv_t<TList>> {};

template<class TList>
using SymPairSet = typename SymPairSet_t<TList>::type;

template<class WList>
struct SymPairSet_w : SymPairSet_t<typename WList::type> {};

template<class WList>
using SymPairSet_u = typename SymPairSet_w<WList>::type;

namespace detail {

template<class TList>
struct SymPairSetImpl {
  static_assert(fast::isList<TList>,
                "The argument of SymPairSet MUST be an element list!");
  using type = void;
};

template<template<auto...> class L, auto... Es>
struct SymPairSetImpl<L<Es...>> {
  using TList = L<Es...>;
  template<int x>
  struct Bind {
    using Ends = fast::MakeList<int, x, fast::Size<TList>>;
    template<int y>
    using GetPair = fast::MakeLike<TList, x, y>;
    using type = TL::fast::MapFromAL<GetPair, Ends>;
  };
  template<int x>
  using AllPairsOf = typename Bind<x>::type;
  using AllPairs = TL::fast::Join<
      TL::fast::MapFromAL<AllPairsOf, fast::MakeList0<int, fast::Size<TList>>>>;
  template<class P>
  using GetPair = fast::MakeLike<TList, fast::At<TList, fast::At<P, 0>>,
                                 fast::At<TList, fast::At<P, 1>>>;
  using type = TL::fast::Map<GetPair, AllPairs>;
};

template<template<auto...> class TList>
struct SymPairSetImpl<TList<>> {
  using type = TL::List<>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// CProd2
//--------------------------------------------------------------------------------

namespace detail {

template<class List1, class List2>
struct CProd2CheckImpl
    : Imply_w<And_w<fast::isList_t<List1>, fast::isList_t<List2>>,
              fast::areSame2Lists_t<List1, List2>> {};

template<class List1, class List2>
constexpr bool CProd2Check = CProd2CheckImpl<List1, List2>::value;

template<class List1, class List2, bool isCorrect = CProd2Check<List1, List2>>
struct CProd2Impl {
  static_assert(fast::isList<List1>,
                "The first argument of CProd2 MUST be an element list!");
  static_assert(fast::isList<List2>,
                "The second argument of CProd2 MUST be an element list!");
  static_assert(
      Imply_u<And_w<fast::isList_t<List1>, fast::isList_t<List2>>,
              fast::areSame2Lists_t<List1, List2>>,
      "The arguments of CProd2 MUST be element lists of the same kind!");
  using type = void;
};

template<class List1, class List2>
struct CProd2Impl<List1, List2, true> {
  static constexpr int size1 = fast::Size<List1>;
  static constexpr int size2 = fast::Size<List2>;
  static constexpr int total = size1 * size2;
  using IndList = fast::MakeList0<int, total>;
  template<int index>
  using MakePair = MakeLike<List1, fast::At<List1, index / size2>,
                            fast::At<List2, index % size2>>;
  using type = TL::fast::MapFromAL<MakePair, IndList>;
};
} // namespace detail

namespace fast {
template<class List1, class List2>
struct CProd2_t : detail::CProd2Impl<List1, List2, true> {};

template<class List1, class List2>
using CProd2 = typename CProd2_t<List1, List2>::type;

template<class WList1, class WList2>
struct CProd2_w : CProd2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using CProd2_u = typename CProd2_w<WList1, WList2>::type;
} // namespace fast

template<class List1, class List2>
struct CProd2_t
    : detail::CProd2Impl<std::remove_cv_t<List1>, std::remove_cv_t<List2>> {};

template<class List1, class List2>
using CProd2 = typename CProd2_t<List1, List2>::type;

template<class WList1, class WList2>
struct CProd2_w : CProd2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using CProd2_u = typename CProd2_w<WList1, WList2>::type;
//--------------------------------------------------------------------------------
// CProd
//--------------------------------------------------------------------------------

namespace detail {
template<class... TLists>
struct CProdImplCheck {
  using AreLists = Values::Bool_t<Logic::And<fast::isList<TLists>...>>;
  using value_type = bool;
  static constexpr bool value =
      Logic::And_u<Values::Bool_t<(sizeof...(TLists) > 0)>, AreLists,
                   fast::areSameLists_t<TLists...>>;
};

template<class... TLists>
constexpr bool CProdCheck = CProdImplCheck<std::remove_cv_t<TLists>...>::value;

template<bool isCorrect, class... TLists>
struct CProdImpl {
  static_assert(sizeof...(TLists) > 0,
                "CProd MUST be given at least one element list!");
  static_assert(Logic::And<fast::isList<TLists>...>,
                "The arguments of CProd MUST be element lists!");
  static_assert(
      Logic::Imply_u<Values::Bool_t<Logic::And<fast::isList<TLists>...>>,
                     fast::areSameLists_t<TLists...>>,
      "The arguments of CProd MUST be element lists of the same kind!");
  using type = void;
};

template<class TList, class... TLists>
struct CProdImpl<true, TList, TLists...> {
  template<auto... Es>
  using CList = fast::ListTemplate_t<TList>::template type<Es...>;
  template<auto E>
  using AppList = CList<E>;
  template<class List>
  using Split = TL::fast::MapFromAL<AppList, List>;
  template<class List1, class List2>
  using Op = TL::fast::Map<fast::Join, TL::fast::CProd2<List1, Split<List2>>>;
  using type = TL::fast::FoldL<Op, Split<TList>, TL::List<TLists...>>;
};
} // namespace detail

namespace fast {
template<class... TLists>
struct CProd_t : detail::CProdImpl<true, TLists...> {};

template<class... TLists>
using CProd = typename CProd_t<TLists...>::type;

template<class... WLists>
struct CProd_w : CProd_t<typename WLists::type...> {};

template<class... WLists>
using CProd_u = typename CProd_w<WLists...>::type;
} // namespace fast

template<class... TLists>
struct CProd_t : detail::CProdImpl<detail::CProdCheck<TLists...>,
                                   std::remove_cv_t<TLists>...> {};

template<class... TLists>
using CProd = typename CProd_t<TLists...>::type;

template<class... WLists>
struct CProd_w : CProd_t<typename WLists::type...> {};

template<class... WLists>
using CProd_u = typename CProd_w<WLists...>::type;
} // namespace AL

namespace TL {
//--------------------------------------------------------------------------------
// Intersect2
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct Intersect2Check_t {
  using value_type = bool;
  static constexpr bool value =
      And_u<fast::isList_t<TList1>, fast::isList_t<TList2>,
            fast::areSame2Lists_t<TList1, TList2>>;
};

template<class TList1, class TList2>
constexpr bool Intersect2Check = Intersect2Check_t<TList1, TList2>::value;

template<class TList1, class TList2,
         bool isCorrect = Intersect2Check<TList1, TList2>>
struct Intersect2Impl {
  static_assert(fast::isList<TList1>,
                "The first argument of Intersect2 MUST be a type list!");
  static_assert(fast::isList<TList2>,
                "The second argument of Intersect2 MUST be a type list!");
  static_assert(
      Imply_u<And_w<fast::isList_t<TList1>, fast::isList_t<TList2>>,
              fast::areSame2Lists_t<TList1, TList2>>,
      "The arguments of Intersect2 MUST be type lists of the same kind!");
  using type = void;
};

// The index of the first occurrence of the type of every element, found by a
// search only for a type that is not unique in the list.
template<class Set, class TList, class Indices, class... Ts>
struct FirstIndicesOf;

template<class Set, class TList, std::size_t... inds, class... Ts>
struct FirstIndicesOf<Set, TList, std::index_sequence<inds...>, Ts...> {
  static constexpr std::array<int, sizeof...(Ts)> value = {
      Logic::detail::Selected<EXT_IS_CONVERTIBLE(Set*, Box<Ts>*),
                              Int_t<int(inds)>,
                              fast::IndexOfFirst_t<TList, Ts>>::value...};
};

// The elements removed by Diff<TList1, TList2>, grouped by type in the order
// of the first occurrences of the types.
template<template<class...> class L, class... Ts, class TList2>
struct Intersect2Impl<L<Ts...>, TList2, true> {
  using Indices = std::index_sequence_for<Ts...>;
  static constexpr auto& remainder =
      DiffMask<L<Ts...>, TList2, Indices>::value;
  static constexpr std::array<int, sizeof...(Ts)> firsts =
      FirstIndicesOf<typename BoxSetOf<L<Ts...>>::type, L<Ts...>, Indices,
                     Ts...>::value;
  static constexpr std::array<
      int, sizeof...(Ts) - Logic::detail::countKept(remainder)>
      order = Logic::detail::groupedRemoved<
          sizeof...(Ts) - Logic::detail::countKept(remainder)>(firsts,
                                                                remainder);
  using type = typename Logic::detail::Ordered<Logic::detail::Order<order>>::
      template Apply<PickerOf<L<Ts...>>::template type>;
};
} // namespace detail

namespace detail {
template<class Indices>
struct FirstIndicesOfDistinct;

template<std::size_t... inds>
struct FirstIndicesOfDistinct<std::index_sequence<inds...>> {
  static constexpr std::array<int, sizeof...(inds)> value = {int(inds)...};
};

template<Search search, class TList>
struct FirstIndicesBy;

template<template<class...> class L, class... Ts>
struct FirstIndicesBy<Search::distinct, L<Ts...>>
    : FirstIndicesOfDistinct<std::index_sequence_for<Ts...>> {};

template<template<class...> class L, class... Ts>
struct FirstIndicesBy<Search::typeGroups, L<Ts...>> {
  static constexpr std::array<int, sizeof...(Ts)> value =
      TypeGroupsOf<L<Ts...>>::groups.firsts;
};

// The first indices of a list searched without its BoxSet.
template<class Set, template<class...> class L, class... Ts,
         std::size_t... inds>
  requires(SearchOf<L<Ts...>, sizeof...(Ts), firstsGroupsSize>::value !=
           Search::boxSet)
struct FirstIndicesOf<Set, L<Ts...>, std::index_sequence<inds...>, Ts...>
    : FirstIndicesBy<
          SearchOf<L<Ts...>, sizeof...(Ts), firstsGroupsSize>::value,
          L<Ts...>> {};
} // namespace detail

namespace fast {
template<class TList1, class TList2>
struct Intersect2_t : detail::Intersect2Impl<TList1, TList2, true> {};

template<class WList1, class WList2>
struct Intersect2_w
    : Intersect2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using Intersect2_u = typename Intersect2_w<WList1, WList2>::type;
} // namespace fast

template<class TList1, class TList2>
struct Intersect2_t : detail::Intersect2Impl<std::remove_cv_t<TList1>,
                                             std::remove_cv_t<TList2>> {};

template<class WList1, class WList2>
struct Intersect2_w
    : Intersect2_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
using Intersect2_u = typename Intersect2_w<WList1, WList2>::type;
//--------------------------------------------------------------------------------
// Intersect
//--------------------------------------------------------------------------------

namespace detail {

template<class... TLists>
struct IntersectCheckImpl {
  using AreLists = Values::Bool_t<Logic::And<fast::isList<TLists>...>>;
  using value_type = bool;
  static constexpr bool value =
      Logic::And_u<Values::Bool_t<(sizeof...(TLists) > 0)>, AreLists,
                   fast::areSameLists_t<TLists...>>;
};

template<class... TLists>
constexpr bool IntersectCheck =
    IntersectCheckImpl<std::remove_cv_t<TLists>...>::value;

template<bool isCorrect, class... TLists>
struct IntersectImpl {
  static_assert(sizeof...(TLists) > 0,
                "Intersect MUST be given at least one type list!");
  static_assert(Logic::And<fast::isList<TLists>...>,
                "The arguments of Intersect MUST be type lists!");
  static_assert(
      Logic::Imply_u<Values::Bool_t<Logic::And<fast::isList<TLists>...>>,
                     fast::areSameLists_t<TLists...>>,
      "The arguments of Intersect MUST be type lists of the same kind!");
  using type = void;
};

template<class TList, class... TLists>
struct IntersectImpl<true, TList, TLists...> {
  using Pack = fast::MakeLike<TList, TList, TLists...>;
  using type = fast::FoldL0<fast::Intersect2, Pack>;
};
} // namespace detail

namespace fast {
template<class... TLists>
struct Intersect_t : detail::IntersectImpl<true, TLists...> {};

template<class... TLists>
using Intersect = typename Intersect_t<TLists...>::type;

template<class... WLists>
struct Intersect_w : Intersect_t<typename WLists::type...> {};

template<class... WLists>
using Intersect_u = typename Intersect_w<WLists...>::type;
} // namespace fast

template<class... TLists>
struct Intersect_t : detail::IntersectImpl<detail::IntersectCheck<TLists...>,
                                           std::remove_cv_t<TLists>...> {};

template<class... TLists>
using Intersect = typename Intersect_t<TLists...>::type;

template<class... WLists>
struct Intersect_w : Intersect_t<typename WLists::type...> {};

template<class... WLists>
using Intersect_u = typename Intersect_w<WLists...>::type;
} // namespace TL
} // namespace ext
