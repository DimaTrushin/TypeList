#pragma once

#include "AListBasic.h"
#include "EListBasic.h"
#include "TListBasic.h"

namespace ext {
namespace TL {
//--------------------------------------------------------------------------------
// IndicesOf
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class T, int start = 0>
struct IndicesOfImpl {
  static_assert(isList<TList>,
                "The first argument of IndicesOf MUST be a type list!");
};

template<template<class...> class TList, class T1, class... Ts, class T,
         int start>
struct IndicesOfImpl<TList<T1, Ts...>, T, start> {
private:
  using TailList = typename IndicesOfImpl<TList<Ts...>, T, start + 1>::type;

public:
  using type = IfElse<std::is_same_v<T1, T>, ext::EL::Prepend1<start, TailList>,
                      TailList>;
};
template<template<class...> class TList, class T, int start>
struct IndicesOfImpl<TList<>, T, start> {
  using type = ext::EL::List<int>;
};
} // namespace detail

template<class TList, class T>
using IndicesOf = typename detail::IndicesOfImpl<TList, T>::type;
//--------------------------------------------------------------------------------
// Zip
//--------------------------------------------------------------------------------

// TO DO
// What?

//--------------------------------------------------------------------------------
// Enum
//--------------------------------------------------------------------------------

// TO DO
// What?

} // namespace TL

namespace EL {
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
  using type = ext::TL::List<Pair<E1s, E2s>...>;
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
using Zip = typename detail::ZipImpl<TList1, TList2>::type;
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
using Enum = typename detail::EnumImpl<TList>::type;
//--------------------------------------------------------------------------------
// PowerSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct PowerSetImpl;
} // namespace detail

template<class TList>
using PowerSet = typename detail::PowerSetImpl<TList>::type;

namespace detail {
template<class TList>
struct PowerSetImpl {
  static_assert(isList<TList>,
                "The argument of PowerSet MUST be an element list!");
};

template<class T, template<class U, U...> class TList, T E, T... Es>
struct PowerSetImpl<TList<T, E, Es...>> {
private:
  using TailPowerSet = PowerSet<TList<T, Es...>>;

  template<class U>
  using AddHeader = Prepend1<E, U>;

  using HeadWithOthers = ext::TL::Map<AddHeader, TailPowerSet>;

public:
  using type = ext::TL::Merge2<HeadWithOthers, TailPowerSet>;
};

template<class T, template<class U, U...> class TList>
struct PowerSetImpl<TList<T>> {
  using type = ext::TL::List<TList<T>>;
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
using PairSet = typename detail::PairSetImpl<TList>::type;

namespace detail {

template<class TList>
struct PairSetImpl {
  static_assert(isList<TList>,
                "The argument of PairSet MUST be an element list!");
};

template<class T, template<class U, U...> class TList, T E, T... Es>
struct PairSetImpl<TList<T, E, Es...>> {
private:
  using TailPairs = PairSet<TList<T, Es...>>;

  template<class U>
  using AddHeadFront = Prepend1<E, U>;

  using HeadListPairs =
      ext::TL::Map<AddHeadFront, ext::TL::List<TList<T, E>, TList<T, Es>...>>;

  template<class U>
  using AddHeadBack = Append<U, E>;

  using TailHeadPairs =
      ext::TL::Map<AddHeadBack, ext::TL::List<TList<T, Es>...>>;

public:
  using type =
      ext::TL::Merge2<ext::TL::Merge2<HeadListPairs, TailHeadPairs>, TailPairs>;
};

template<class T, template<class U, U...> class TList>
struct PairSetImpl<TList<T>> {
  using type = ext::TL::List<>;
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
using SymPairSet = typename detail::SymPairSetImpl<TList>::type;

namespace detail {

template<class TList>
struct SymPairSetImpl {
  static_assert(isList<TList>,
                "The argument of SymPairSet MUST be an element list!");
};

template<class T, template<class U, U...> class TList, T E, T... Es>
struct SymPairSetImpl<TList<T, E, Es...>> {
private:
  using SymTailPairs = SymPairSet<TList<T, Es...>>;

  template<class U>
  using AddHeadFront = Prepend1<E, U>;

  using HeadWithTail =
      ext::TL::Map<AddHeadFront, ext::TL::List<TList<T, E>, TList<T, Es>...>>;

public:
  using type = ext::TL::Merge2<HeadWithTail, SymTailPairs>;
};

template<class T, template<class U, U...> class TList>
struct SymPairSetImpl<TList<T>> {
  using type = ext::TL::List<>;
};
} // namespace detail
} // namespace EL

namespace AL {
//--------------------------------------------------------------------------------
// FromEList
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, template<auto...> class TList1>
struct FromEListImpl {
  static_assert(ext::EL::isList<TList>, "The first argument of FromEList MUST "
                                        "be an element list of fixed type!");
};

template<class T, template<class U, U...> class TList, T... Es,
         template<auto...> class TList1>
struct FromEListImpl<TList<T, Es...>, TList1> {
  using type = TList1<Es...>;
};
} // namespace detail

template<class TList, template<auto...> class TList1>
using FromEList = typename detail::FromEListImpl<TList, TList1>::type;
//--------------------------------------------------------------------------------
// IndicesOf
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, auto E, int start = 0>
struct IndicesOfImpl {
  static_assert(isList<TList>,
                "The first argument of IndicesOf MUST be an element lists!");
};

template<template<auto...> class TList, auto E1, auto... Es, auto E, int start>
struct IndicesOfImpl<TList<E1, Es...>, E, start> {
private:
  using TailList = typename IndicesOfImpl<TList<Es...>, E, start + 1>::type;

public:
  using type =
      IfElse<Equal<E1, E>, ext::EL::Prepend1<start, TailList>, TailList>;
};

template<template<auto...> class TList, auto E, int start>
struct IndicesOfImpl<TList<>, E, start> {
  using type = ext::EL::List<int>;
};
} // namespace detail

template<class TList, auto E>
using IndicesOf = typename detail::IndicesOfImpl<TList, E>::type;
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
  using type = ext::TL::List<ext::EL::Pair<E1s, E2s>...>;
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
using Zip = typename detail::ZipImpl<TList1, TList2>::type;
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
  using Indices = FromEList<ext::EL::MakeList<int, 0, Size<List>>, TList>;

public:
  using type = Zip<Indices, List>;
};
} // namespace detail

template<class TList>
using Enum = typename detail::EnumImpl<TList>::type;
//--------------------------------------------------------------------------------
// PowerSet
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct PowerSetImpl;
} // namespace detail

template<class TList>
using PowerSet = typename detail::PowerSetImpl<TList>::type;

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

  using HeadWithOthers = ext::TL::Map<AddHeader, TailPowerSet>;

public:
  using type = ext::TL::Merge2<HeadWithOthers, TailPowerSet>;
};

template<template<auto...> class TList>
struct PowerSetImpl<TList<>> {
  using type = ext::TL::List<TList<>>;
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
using PairSet = typename detail::PairSetImpl<TList>::type;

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

  using HeadListPairs =
      ext::TL::Map<AddHeadFront, ext::TL::List<TList<E>, TList<Es>...>>;

  template<class U>
  using AddHeadBack = Append<U, E>;

  using TailHeadPairs = ext::TL::Map<AddHeadBack, ext::TL::List<TList<Es>...>>;

public:
  using type =
      ext::TL::Merge2<ext::TL::Merge2<HeadListPairs, TailHeadPairs>, TailPairs>;
};

template<template<auto...> class TList>
struct PairSetImpl<TList<>> {
  using type = ext::TL::List<>;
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
using SymPairSet = typename detail::SymPairSetImpl<TList>::type;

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

  using HeadWithTail =
      ext::TL::Map<AddHeadFront, ext::TL::List<TList<E>, TList<Es>...>>;

public:
  using type = ext::TL::Merge2<HeadWithTail, SymTailPairs>;
};

template<template<auto...> class TList>
struct SymPairSetImpl<TList<>> {
  using type = ext::TL::List<>;
};
} // namespace detail
} // namespace AL
} // namespace ext