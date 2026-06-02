#pragma once

#include "AListBasic.h"
#include "EListBasic.h"
#include "TListBasic.h"
#include "Values.h"

namespace ext {
//--------------------------------------------------------------------------------
// EL
//--------------------------------------------------------------------------------
namespace EL {
//--------------------------------------------------------------------------------
// Split
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, bool isCorrect = isList<TList>>
struct SplitImpl {
  static_assert(isList<TList>,
                "The argument of Split MUST be an element list!");
};

template<template<class U, U...> class TList, class T, T... Es>
struct SplitImpl<TList<T, Es...>, true> {
  using type = TL::List<TList<T, Es>...>;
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
// FromTList0
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct ContainsElemsWrappers_t {
private:
  using CheckList = TL::Map<Values::isValue_t, TList>;
  using Check = TL::FoldL<And_w, Bool_t<true>, CheckList>;

public:
  using value_type = bool;
  static constexpr value_type value = Check::value;
};

template<class TList>
struct HasSameTypeElems_t {
private:
  template<class List>
  struct HasSameTypeElemsNonEmpty_t {
  private:
    using ListOfTypes_t = TL::Map<Values::TypeOf_u, List>;
    template<class T>
    struct isAsFirst : areSame2_t<T, TL::Front<ListOfTypes_t>> {};
    using CheckList_t = TL::Map<isAsFirst, ListOfTypes_t>;
    using Check = TL::FoldL<And_w, Bool_t<true>, CheckList_t>;

  public:
    using value_type = bool;
    static constexpr value_type value = Check::value;
  };

public:
  using value_type = bool;
  static constexpr value_type value =
      IfElse_v<TL::isEmpty<TList>, Bool_t<true>,
               HasSameTypeElemsNonEmpty_t<TList>>;
};

template<class TList>
struct FromTList0CheckImpl
    : And_w<TL::isNonEmptyList_t<TList>, ContainsElemsWrappers_t<TList>,
            HasSameTypeElems_t<TList>> {};

template<class TList>
constexpr bool FromTList0Check = FromTList0CheckImpl<TList>::value;

template<class TList, template<class U, U...> class TList1,
         bool isCorrect = FromTList0Check<TList>>
struct FromTList0Impl {
  static_assert(
      TL::isNonEmptyList<TList>,
      "The first argument of FromTList0 MUST be a non-empty type list!");
  static_assert(
      Imply_u<TL::isNonEmptyList_t<TList>, ContainsElemsWrappers_t<TList>>,
      "The elements of the type list in FromTList0 MUST be value wrappers!");
  static_assert(
      Imply_u<
          And_w<TL::isNonEmptyList_t<TList>, ContainsElemsWrappers_t<TList>>,
          HasSameTypeElems_t<TList>>,
      "The elements of the type list in FromTList0 MUST be wrappers for "
      "elements of the same "
      "type!");
};

template<template<class...> class TList, class... Ts,
         template<class U, U...> class TList1>
struct FromTList0Impl<TList<Ts...>, TList1, true> {
  using type = TList1<detail::TypeOfFirst<Ts::value...>, Ts::value...>;
};

} // namespace detail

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
  using CheckList = TL::Map<isAsT, TList>;
  using Check = TL::FoldL<And_w, Bool_t<true>, CheckList>;
  using value_type = bool;
  static constexpr value_type value = Check::value;
};

template<class TList, class T>
struct FromTListCheckImpl
    : And_w<TL::isList_t<TList>, ContainsElemsWrappers_t<TList>,
            HasElemTypeAs_t<TList, T>> {};

template<class TList, class T>
constexpr bool FromTListCheck = FromTListCheckImpl<TList, T>::value;

template<class TList, template<class U, U...> class TList1, class T,
         bool isCorrect = FromTListCheck<TList, T>>
struct FromTListImpl {
  static_assert(TL::isList<TList>,
                "The first argument of FromTList MUST be a type list!");
  static_assert(
      Imply_u<TL::isList_t<TList>, ContainsElemsWrappers_t<TList>>,
      "The elements of the type list in FromTList MUST be value wrappers!");
  static_assert(
      Imply_u<And_w<TL::isList_t<TList>, ContainsElemsWrappers_t<TList>>,
              HasElemTypeAs_t<TList, T>>,
      "The elements of the type list in FromTList MUST be wrappers for "
      "elements of the type specified in the third argument!");
};

template<template<class...> class TList, class... Ts,
         template<class U, U...> class TList1, class T>
struct FromTListImpl<TList<Ts...>, TList1, T, true> {
  using type = TList1<T, Ts::value...>;
};

} // namespace detail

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
    : And_w<AL::isNonEmptyList_t<TList>, areSameTypeInList_t<TList>> {};

template<class TList>
constexpr bool FromAList0Check = FromAList0Check_t<TList>::value;

template<class TList, template<class U, U...> class TList1,
         bool isCorrect = FromAList0Check<TList>>
struct FromAList0Impl {
  static_assert(
      AL::isNonEmptyList<TList>,
      "The first argument of FromAList0 MUST be a non-empty element list!");
  static_assert(
      Imply_u<AL::isNonEmptyList_t<TList>, areSameTypeInList_t<TList>>,
      "The elements of the list in FromAList0 MUST be of the same type!");
};

template<template<auto...> class TList, auto... Es,
         template<class U, U...> class TList1>
struct FromAList0Impl<TList<Es...>, TList1, true> {
  using type = TList1<TypeOfFirst<Es...>, Es...>;
};
} // namespace detail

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
  using CheckList = AL::MapT<isAsT, TList>;
  template<auto x, auto y>
  struct And2_t : And_t<x, y> {};
  using value_type = bool;
  static constexpr value_type value = AL::FoldLT<And2_t, true, CheckList>;
};

template<class TList, class T>
struct FromAList_t : And_w<AL::isList_t<TList>, OfTypeAs_t<TList, T>> {};

template<class TList, class T>
constexpr bool FromAListCheck = FromAList_t<TList, T>::value;

template<class TList, template<class U, U...> class TList1, class T,
         bool isCorrect = FromAListCheck<TList, T>>
struct FromAListImpl {
  static_assert(AL::isList<TList>,
                "The first argument of FromAList MUST be an element list!");
  static_assert(
      Imply_u<AL::isList_t<TList>, OfTypeAs_t<TList, T>>,
      "The elements of the list in FromAList MUST be of the same type!");
};

template<template<auto...> class TList, auto... Es,
         template<class U, U...> class TList1, class T>
struct FromAListImpl<TList<Es...>, TList1, T, true> {
  using type = TList1<T, Es...>;
};
} // namespace detail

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
//--------------------------------------------------------------------------------
// Zip
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct ZipCheck_t : And_w<isList_t<TList1>, isList_t<TList2>,
                          areSame2Lists_t<TList1, TList2>> {};

template<class TList1, class TList2>
constexpr bool ZipCheck = ZipCheck_t<TList1, TList2>::value;

template<class TList1, class TList2>
struct ZipSameImpl {
  static_assert(isList<TList1>, "Internal error of Zip!");
  static_assert(isList<TList2>, "Internal error of Zip!");
  static_assert(areSame2Lists<TList1, TList2>, "Internal error of Zip!");
  static_assert(Imply_u<And_w<isList_t<TList1>, isList_t<TList2>>,
                        isEqual_w<Size_t<TList1>, Size_t<TList2>>>,
                "Internal error of Zip!");
};

template<class T1, class T2, template<class U, U...> class TList1,
         template<class U, U...> class TList2, T1... E1s, T2... E2s>
struct ZipSameImpl<TList1<T1, E1s...>, TList2<T2, E2s...>> {
  using type = TL::List<Pair<E1s, E2s>...>;
};

template<class TList1, class TList2>
using ZipSame = typename ZipSameImpl<TList1, TList2>::type;

template<class TList1, class TList2, bool isCorrect = ZipCheck<TList1, TList2>>
struct ZipImpl {
  static_assert(isList<TList1>,
                "The first argument of Zip MUST be an element list!");
  static_assert(isList<TList2>,
                "The second argument of Zip MUST be an element list!");
  static_assert(Imply_u<And_w<isList_t<TList1>, isList_t<TList2>>,
                        areSame2Lists_t<TList1, TList2>>,
                "The first and second artuments of Zip MUST be element lists "
                "of the same type!");
};

template<class TList1, class TList2>
struct ZipImpl<TList1, TList2, true> {
private:
  static constexpr int min =
      (Size<TList1> < Size<TList2> ? Size<TList1> : Size<TList2>);
  using List1Cut = PopBack<TList1, Size<TList1> - min>;
  using List2Cut = PopBack<TList2, Size<TList2> - min>;

public:
  using type = ZipSame<List1Cut, List2Cut>;
};

} // namespace detail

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
// Enum
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isList<TList>>
struct EnumImpl {
  static_assert(isList<TList>, "The argument of Enum MUST be an element list!");
};

template<template<class U, U...> class TList, class T, T... Es>
struct EnumImpl<TList<T, Es...>, true> {
private:
  using List = TList<T, Es...>;
  using Indices = Convert<MakeList<int, 0, Size<List>>, TList>;

public:
  using type = Zip<Indices, List>;
};
} // namespace detail

template<class TList>
struct Enum_t : detail::EnumImpl<std::remove_cv_t<TList>> {};

template<class TList>
using Enum = typename Enum_t<TList>::type;

template<class WList>
struct Enum_w : Enum_t<typename WList::type> {};

template<class WList>
using Enum_u = typename Enum_w<WList>::type;
//--------------------------------------------------------------------------------
// PowerSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isList<TList>>
struct PowerSetImpl;
} // namespace detail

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
  static_assert(isList<TList>,
                "The argument of PowerSet MUST be an element list!");
};

template<class TList>
struct PowerSetImpl<TList, true> {
private:
  template<class List>
  struct PowerSetOfNonEmpty_t {
  private:
    using TailPowerSet = PowerSet<PopFront<List>>;

    template<class U>
    using AddHeader = Prepend1<Front<List>, U>;

    using HeadWithOthers = TL::Map<AddHeader, TailPowerSet>;

  public:
    using type = TL::Merge2<HeadWithOthers, TailPowerSet>;
  };

public:
  using type = IfElse_u<isEmpty<TList>, Type_t<TL::List<TList>>,
                        PowerSetOfNonEmpty_t<TList>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// PairSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isList<TList>>
struct PairSetImpl;
} // namespace detail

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
  static_assert(isList<TList>,
                "The argument of PairSet MUST be an element list!");
};

template<class TList>
struct PairSetImpl<TList, true> {
private:
  template<class List>
  struct PairSetNonEmpty_t {
  private:
    using TailPairs = PairSet<PopFront<List>>;

    template<class U>
    using AddHeadFront = Prepend1<Front<List>, U>;

    using HeadListPairs = TL::Map<AddHeadFront, Split<List>>;

    template<class U>
    using AddHeadBack = Append<U, Front<List>>;

    using TailHeadPairs = TL::Map<AddHeadBack, Split<PopFront<List>>>;

  public:
    using type =
        TL::Merge2<TL::Merge2<HeadListPairs, TailHeadPairs>, TailPairs>;
  };

public:
  using type =
      IfElse_u<isEmpty<TList>, Type_t<TL::List<>>, PairSetNonEmpty_t<TList>>;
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
                "The argument of SymPairSet MUST be an element list!");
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

    using HeadWithTail = TL::Map<AddHeadFront, Split<List>>;

  public:
    using type = TL::Merge2<HeadWithTail, SymTailPairs>;
  };

public:
  using type =
      IfElse_u<isEmpty<TList>, Type_t<TL::List<>>, SymPairSetNonEmpty_t<TList>>;
};
} // namespace detail
} // namespace EL

//--------------------------------------------------------------------------------
// AL
//--------------------------------------------------------------------------------
namespace AL {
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
    using CheckList = EL::MapT<isBoundedBy_t, IList>;
    using value_type = bool;
    static constexpr value_type value =
        EL::FoldLT<Logic::And2_t, true, CheckList>;
  };
  using value_type = bool;
  static constexpr value_type value =
      Logic::And_u<isList_t<TList>, EL::isList_t<IList>,
                   Logic::areSame2_w<Values::Type_t<int>, EL::TypeOf_t<IList>>,
                   areIndsBounded_t<TList, IList>>;
};

template<class TList, class IList>
struct EraseCheck_t : EraseCheckImpl<TList, IList> {};

template<class TList, class IList>
constexpr bool EraseCheck = EraseCheck_t<TList, IList>::value;

template<class TList, class IList, bool isCorrect = EraseCheck<TList, IList>>
struct EraseAtImpl {
  static_assert(isList<TList>,
                "The first artument of EraseAt MUST be an element list!");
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
  using SIList = EL::SortT<Logic::isGreater_t, EL::NoDuplicates<IList>>;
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
// Slice
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class IList>
struct SliceCheckImpl {
  template<class TList1, class IList1>
  struct areIndsBounded_t {
    template<int ind>
    struct isBoundedBy_t : Bool_t<(0 <= ind && ind < Size<TList1>)> {};
    using CheckList = EL::MapT<isBoundedBy_t, IList>;
    using value_type = bool;
    static constexpr value_type value =
        EL::FoldLT<Logic::And2_t, true, CheckList>;
  };
  using value_type = bool;
  static constexpr value_type value =
      Logic::And_u<isList_t<TList>, EL::isList_t<IList>,
                   Logic::areSame2_w<Values::Type_t<int>, EL::TypeOf_t<IList>>,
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
      EL::isList<IList>,
      "The second artument of Slice MUST be an element list of integers!");
  static_assert(Logic::areSame2_u<Type_t<int>, EL::TypeOf_t<IList>>,
                "The type of indices MUST be int!");
  static_assert(
      Logic::Imply_u<Logic::And_w<isList_t<TList>, EL::isList_t<IList>,
                                  Logic::areSame2_w<Values::Type_t<int>,
                                                    EL::TypeOf_t<IList>>>,
                     SliceCheck_t<TList, IList>>,
      "The indices in the second argument of Slice MUST be in bounds [0, "
      "Size(List)) where List is the first argument!");
  using type = void;
};

template<class TList, template<class U, U...> class EList, int... inds>
struct SliceImpl<TList, EList<int, inds...>, true> {
  using type = MakeLike<TList, At<TList, inds>...>;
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
// Split
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, bool isCorrect = isList<TList>>
struct SplitImpl {
  static_assert(isList<TList>,
                "The argument of Split MUST be an element list!");
};

template<template<auto...> class TList, auto... Es>
struct SplitImpl<TList<Es...>, true> {
  using type = TL::List<TList<Es>...>;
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
// FromEList
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, template<auto...> class TList1>
struct FromEListImpl {
  static_assert(EL::isList<TList>, "The first argument of FromEList MUST "
                                   "be an element list of fixed type!");
};

template<class T, template<class U, U...> class TList, T... Es,
         template<auto...> class TList1>
struct FromEListImpl<TList<T, Es...>, TList1> {
  using type = TList1<Es...>;
};
} // namespace detail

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
struct HasElemWrappers_t {
private:
  using CheckList = TL::Map<Values::isValue_t, TList>;
  using Check = TL::FoldL<And_w, Bool_t<true>, CheckList>;

public:
  using value_type = bool;
  static constexpr value_type value = Check::value;
};

template<class TList>
struct FromTListCheckImpl
    : And_w<TL::isList_t<TList>, HasElemWrappers_t<TList>> {};

template<class TList>
constexpr bool FromTListCheck = FromTListCheckImpl<TList>::value;

template<class TList, template<auto...> class TList1,
         bool isCorrect = FromTListCheck<TList>>
struct FromTListImpl {
  static_assert(TL::isList<TList>,
                "The first argument of FromTList MUST be a type list!");
  static_assert(Imply_u<TL::isList_t<TList>, FromTListCheckImpl<TList>>,
                "The elements of the type list MUST be value wrappers!");
};

template<template<class...> class TList, class... Ts,
         template<auto...> class TList1>
struct FromTListImpl<TList<Ts...>, TList1, true> {
  using type = TList1<Ts::value...>;
};

} // namespace detail

template<class TList, template<auto...> class TList1 = List>
struct FromTList_t : detail::FromTListImpl<std::remove_cv_t<TList>, TList1> {};

template<class TList, template<auto...> class TList1 = List>
using FromTList = typename FromTList_t<TList, TList1>::type;

template<class WList, class WList1 = ListTemplate_t<List<>>>
struct FromTList_w : FromTList_t<typename WList::type, WList1::template type> {
};

template<class WList, class WList1 = ListTemplate_t<List<>>>
using FromTList_u = typename FromTList_w<WList, WList1>::type;
//--------------------------------------------------------------------------------
// IndicesOfIf
//--------------------------------------------------------------------------------

namespace detail {

template<auto f, class TList, int start = 0, bool isCorrect = isList<TList>>
struct IndicesOfIfFImpl {
  static_assert(isList<TList>,
                "The second argument of IndicesOf MUST be an element lists!");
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
                "The second argument of IndicesOf MUST be an element lists!");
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
                "The second argument of IndicesOf MUST be an element lists!");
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
// IndicesOf
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, int start = 0, bool isCorrect = isList<TList>>
struct IndicesOfImpl {
  static_assert(isList<TList>,
                "The first argument of IndicesOf MUST be an element lists!");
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
// Zip
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct ZipCheck_t : Imply_w<And_w<isList_t<TList1>, isList_t<TList2>>,
                            areSame2Lists_t<TList1, TList2>> {};

template<class TList1, class TList2>
constexpr bool ZipCheck = ZipCheck_t<TList1, TList2>::value;

template<class TList1, class TList2>
struct ZipSameImpl {
  static_assert(isList<TList1>, "Internal error of Zip!");
  static_assert(isList<TList2>, "Internal error of Zip!");
  static_assert(Imply_u<And_w<isList_t<TList1>, isList_t<TList2>>,
                        isEqual_w<Size_t<TList1>, Size_t<TList2>>>,
                "Internal error of Zip!");
};

template<template<auto...> class TList1, template<auto...> class TList2,
         auto... E1s, auto... E2s>
struct ZipSameImpl<TList1<E1s...>, TList2<E2s...>> {
  using type = TL::List<EL::Pair<E1s, E2s>...>;
};

template<class TList1, class TList2>
using ZipSame = typename ZipSameImpl<TList1, TList2>::type;

template<class TList1, class TList2, bool isCorrect = ZipCheck<TList1, TList2>>
struct ZipImpl {
  static_assert(isList<TList1>,
                "The first argument of Zip MUST be an element list!");
  static_assert(isList<TList2>,
                "The second argument of Zip MUST be an element list!");
  static_assert(Imply_u<And_w<isList_t<TList1>, isList_t<TList2>>,
                        areSame2Lists_t<TList1, TList2>>,
                "The first and second artuments of Zip MUST be element lists "
                "of the same type!");
};

template<class TList1, class TList2>
struct ZipImpl<TList1, TList2, true> {
private:
  static constexpr int min =
      (Size<TList1> < Size<TList2> ? Size<TList1> : Size<TList2>);
  using List1Cut = PopBack<TList1, Size<TList1> - min>;
  using List2Cut = PopBack<TList2, Size<TList2> - min>;

public:
  using type = ZipSame<List1Cut, List2Cut>;
};

} // namespace detail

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
// Enum
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct EnumImpl {
  static_assert(isList<TList>, "The argument of Enum MUST be an element list!");
};

template<template<auto...> class TList, auto... Es>
struct EnumImpl<TList<Es...>> {
private:
  using List = TList<Es...>;
  using Indices = FromEList<EL::MakeList<int, 0, Size<List>>, TList>;

public:
  using type = Zip<Indices, List>;
};
} // namespace detail

template<class TList>
struct Enum_t : detail::EnumImpl<std::remove_cv_t<TList>> {};

template<class TList>
using Enum = typename Enum_t<TList>::type;

template<class WList>
struct Enum_w : Enum_t<typename WList::type> {};

template<class WList>
using Enum_u = typename Enum_w<WList>::type;
//--------------------------------------------------------------------------------
// PowerSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct PowerSetImpl;
} // namespace detail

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
  static_assert(isList<TList>,
                "The argument of PowerSet MUST be an element list!");
};

template<template<auto...> class TList, auto E, auto... Es>
struct PowerSetImpl<TList<E, Es...>> {
private:
  using TailPowerSet = PowerSet<TList<Es...>>;

  template<class U>
  using AddHeader = Prepend1<E, U>;

  using HeadWithOthers = TL::Map<AddHeader, TailPowerSet>;

public:
  using type = TL::Merge2<HeadWithOthers, TailPowerSet>;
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
  static_assert(isList<TList>,
                "The argument of PairSet MUST be an element list!");
};

template<template<auto...> class TList, auto E, auto... Es>
struct PairSetImpl<TList<E, Es...>> {
private:
  using TailPairs = PairSet<TList<Es...>>;

  template<class U>
  using AddHeadFront = Prepend1<E, U>;

  using HeadListPairs = TL::Map<AddHeadFront, TL::List<TList<E>, TList<Es>...>>;

  template<class U>
  using AddHeadBack = Append<U, E>;

  using TailHeadPairs = TL::Map<AddHeadBack, TL::List<TList<Es>...>>;

public:
  using type = TL::Merge2<TL::Merge2<HeadListPairs, TailHeadPairs>, TailPairs>;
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
  static_assert(isList<TList>,
                "The argument of SymPairSet MUST be an element list!");
};

template<template<auto...> class TList, auto E, auto... Es>
struct SymPairSetImpl<TList<E, Es...>> {
private:
  using SymTailPairs = SymPairSet<TList<Es...>>;

  template<class U>
  using AddHeadFront = Prepend1<E, U>;

  using HeadWithTail = TL::Map<AddHeadFront, TL::List<TList<E>, TList<Es>...>>;

public:
  using type = TL::Merge2<HeadWithTail, SymTailPairs>;
};

template<template<auto...> class TList>
struct SymPairSetImpl<TList<>> {
  using type = TL::List<>;
};
} // namespace detail
} // namespace AL

//--------------------------------------------------------------------------------
// TL
//--------------------------------------------------------------------------------
namespace TL {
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
    using CheckList = EL::MapT<isBoundedBy_t, IList>;
    using value_type = bool;
    static constexpr value_type value =
        EL::FoldLT<Logic::And2_t, true, CheckList>;
  };
  using value_type = bool;
  static constexpr value_type value =
      Logic::And_u<isList_t<TList>, EL::isList_t<IList>,
                   Logic::areSame2_w<Values::Type_t<int>, EL::TypeOf_t<IList>>,
                   areIndsBounded_t<TList, IList>>;
};

template<class TList, class IList>
struct SliceCheck_t : SliceCheckImpl<TList, IList> {};

template<class TList, class IList>
constexpr bool SliceCheck = SliceCheck_t<TList, IList>::value;

template<class TList, class IList, bool isCorrect = SliceCheck<TList, IList>>
struct SliceImpl {
  static_assert(isList<TList>,
                "The first artument of Slice MUST be an type list!");
  static_assert(
      EL::isList<IList>,
      "The second artument of Slice MUST be an element list of integers!");
  static_assert(Logic::areSame2_u<Type_t<int>, EL::TypeOf_t<IList>>,
                "The type of indices MUST be int!");
  static_assert(
      Logic::Imply_u<Logic::And_w<isList_t<TList>, EL::isList_t<IList>,
                                  Logic::areSame2_w<Values::Type_t<int>,
                                                    EL::TypeOf_t<IList>>>,
                     SliceCheck_t<TList, IList>>,
      "The indices in the second argument of Slice MUST be in bounds [0, "
      "Size(List)) where List is the first argument!");
  using type = void;
};

template<class TList, template<class U, U...> class EList, int... inds>
struct SliceImpl<TList, EList<int, inds...>, true> {
  using type = MakeLike<At<TList, inds>..., TList>;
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
// EraseAt
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class IList>
struct EraseCheckImpl {
  template<class TList1, class IList1>
  struct areIndsBounded_t {
    template<int ind>
    struct isBoundedBy_t : Bool_t<(0 <= ind)> {};
    using CheckList = EL::MapT<isBoundedBy_t, IList>;
    using value_type = bool;
    static constexpr value_type value =
        EL::FoldLT<Logic::And2_t, true, CheckList>;
  };
  using value_type = bool;
  static constexpr value_type value =
      Logic::And_u<isList_t<TList>, EL::isList_t<IList>,
                   Logic::areSame2_w<Values::Type_t<int>, EL::TypeOf_t<IList>>,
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
  using SIList = EL::SortT<Logic::isGreater_t, EL::NoDuplicates<IList>>;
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
// FromEList
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, template<class...> class TList1>
struct FromEListImpl {
  static_assert(EL::isList<TList>,
                "The first argument of FromEList MUST be an element list!");
};

template<template<class U, U...> class TList, class T, T... Es,
         template<class...> class TList1>
struct FromEListImpl<TList<T, Es...>, TList1> {
  using type = TList1<Value_t<T, Es>...>;
};

} // namespace detail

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
  static_assert(AL::isList<TList>,
                "The first argument of FromEList MUST be an element list!");
};

template<template<auto...> class TList, auto... Es,
         template<class...> class TList1>
struct FromAListImpl<TList<Es...>, TList1> {
  using type = TList1<Value_t<Values::TypeOf<Es>, Es>...>;
};

} // namespace detail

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
// MapFromAL
//--------------------------------------------------------------------------------

namespace detail {
template<template<auto> class F, class AList, template<class...> class TList,
         bool isCorrect = AL::isList<AList>>
struct MapFromALImpl {
  static_assert(AL::isList<AList>,
                "The second argument of MapFromAL MUST be an element list!");
};

template<template<auto> class F, template<auto...> class AList, auto... Es,
         template<class...> class TList>
struct MapFromALImpl<F, AList<Es...>, TList, true> {
  using type = TList<F<Es>...>;
};
} // namespace detail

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
//--------------------------------------------------------------------------------
// IndicesOfIf
//--------------------------------------------------------------------------------

namespace detail {

template<template<class> class P, class TList, int start = 0,
         bool isCorrect = isList<TList>>
struct IndicesOfIfImpl {
  static_assert(isList<TList>,
                "The second argument of IndicesOf MUST be a type list!");
};

template<template<class> class P, class TList, int start>
struct IndicesOfIfImpl<P, TList, start, true> {
private:
  template<class List, template<class> class R, int s>
  struct IndicesOfIfNonEmpty_t {
    using TailList = typename IndicesOfIfImpl<R, PopFront<List>, s + 1>::type;
    using type =
        IfElse<R<Front<List>>::value, EL::Prepend1<s, TailList>, TailList>;
  };

public:
  using type = IfElse_u<isEmpty<TList>, Type_t<EL::List<int>>,
                        IndicesOfIfNonEmpty_t<TList, P, start>>;
};
} // namespace detail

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
// IndicesOf
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, int start = 0, bool isCorrect = isList<TList>>
struct IndicesOfImpl {
  static_assert(isList<TList>,
                "The first argument of IndicesOf MUST be a type list!");
};

template<class TList, class T, int start>
struct IndicesOfImpl<TList, T, start, true> {
private:
  template<class List, class R, int s>
  struct IndicesOfNonEmpty_t {
    using TailList = typename IndicesOfImpl<PopFront<List>, R, s + 1>::type;
    using type =
        IfElse<areSame2<Front<List>, R>, EL::Prepend1<s, TailList>, TailList>;
  };

public:
  using type = IfElse_u<isEmpty<TList>, Type_t<EL::List<int>>,
                        IndicesOfNonEmpty_t<TList, T, start>>;
};
} // namespace detail

template<class TList, class T>
struct IndicesOf_t : detail::IndicesOfImpl<std::remove_cv_t<TList>, T> {};

template<class TList, class T>
using IndicesOf = typename IndicesOf_t<TList, T>::type;

template<class WList, class WT>
struct IndicesOf_w : IndicesOf_t<typename WList::type, typename WT::type> {};

template<class WList, class WT>
using IndicesOf_u = typename IndicesOf_w<WList, WT>::type;
//--------------------------------------------------------------------------------
// Zip
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct ZipCheck_t : And_w<isList_t<TList1>, isList_t<TList2>,
                          areSame2Lists_t<TList1, TList2>> {};

template<class TList1, class TList2>
constexpr bool ZipCheck = ZipCheck_t<TList1, TList2>::value;

template<class TList1, class TList2>
struct ZipSameImpl {
  static_assert(isList<TList1>, "Internal error of Zip!");
  static_assert(isList<TList2>, "Internal error of Zip!");
  static_assert(areSame2Lists<TList1, TList2>, "Internal error of Zip!");
  static_assert(Imply_u<And_w<isList_t<TList1>, isList_t<TList2>>,
                        isEqual_w<Size_t<TList1>, Size_t<TList2>>>,
                "Internal error of Zip!");
};

template<template<class...> class TList, class... T1s, class... T2s>
struct ZipSameImpl<TList<T1s...>, TList<T2s...>> {
  using type = TList<TList<T1s, T2s>...>;
};

template<class TList1, class TList2>
using ZipSame = typename ZipSameImpl<TList1, TList2>::type;

template<class TList1, class TList2, bool isCorrect = ZipCheck<TList1, TList2>>
struct ZipImpl {
  static_assert(isList<TList1>,
                "The first argument of Zip MUST be an type list!");
  static_assert(isList<TList2>,
                "The second argument of Zip MUST be an type list!");
  static_assert(Imply_u<And_w<isList_t<TList1>, isList_t<TList2>>,
                        areSame2Lists_t<TList1, TList2>>,
                "The first and second artuments of Zip MUST be type lists "
                "of the same type!");
};

template<class TList1, class TList2>
struct ZipImpl<TList1, TList2, true> {
private:
  static constexpr int min =
      (Size<TList1> < Size<TList2> ? Size<TList1> : Size<TList2>);
  using List1Cut = PopBack<TList1, Size<TList1> - min>;
  using List2Cut = PopBack<TList2, Size<TList2> - min>;

public:
  using type = ZipSame<List1Cut, List2Cut>;
};

} // namespace detail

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
// Enum
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isList<TList>>
struct EnumImpl {
  static_assert(isList<TList>, "The argument of Enum MUST be a type list!");
};

template<template<class...> class TList, class... Es>
struct EnumImpl<TList<Es...>, true> {
private:
  using List = TList<Es...>;
  using Indices = FromEList<EL::MakeList<int, 0, Size<List>>, TList>;

public:
  using type = Zip<Indices, List>;
};
} // namespace detail

template<class TList>
struct Enum_t : detail::EnumImpl<std::remove_cv_t<TList>> {};

template<class TList>
using Enum = typename Enum_t<TList>::type;

template<class WList>
struct Enum_w : Enum_t<typename WList::type> {};

template<class WList>
using Enum_u = typename Enum_w<WList>::type;
} // namespace TL
} // namespace ext