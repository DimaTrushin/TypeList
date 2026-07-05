#pragma once

#include "Lists.h"
#include "Signature.h"

template<class>
struct Out;

template<auto>
struct Val;

template<class...>
struct List {};

template<auto...>
struct Seq {};

template<class T, auto...>
struct ESeq {};

template<class R, class... Args>
R fun(Args...) {
  return R{};
}

template<class R, class... Args>
R funn(Args...) noexcept {
  return R{};
}

template<class>
struct TD;

template<auto>
struct VD;

namespace ext {
namespace detail {
using Values::Type_t;

template<class T, template<class...> class L>
struct ReNameIfImpl;

template<class T, template<class...> class L>
using ReNameIf = typename ReNameIfImpl<T, L>::type;

template<class T, template<class...> class L>
struct ReNameIfImpl : Type_t<T> {};

template<template<class...> class L, template<class U, U...> class List,
         class T, T E1, T... Es>
struct ReNameIfImpl<List<T, E1, Es...>, L> : Type_t<::Seq<E1, Es...>> {};

template<template<class...> class L, template<class U, U...> class List,
         class T, T E1, T... Es>
struct ReNameIfImpl<const List<T, E1, Es...>, L> : Type_t<::Seq<E1, Es...>> {};

template<template<class...> class L, template<auto...> class List, auto... Es>
struct ReNameIfImpl<List<Es...>, L> : Type_t<::Seq<Es...>> {};

template<template<class...> class L, template<auto...> class List, auto... Es>
struct ReNameIfImpl<const List<Es...>, L> : Type_t<::Seq<Es...>> {};

template<template<class...> class L, template<class...> class List, class... Ts>
struct ReNameIfImpl<List<Ts...>, L> : Type_t<List<ReNameIf<Ts, L>...>> {};

template<template<class...> class L, template<class...> class List, class... Ts>
struct ReNameIfImpl<const List<Ts...>, L> : Type_t<List<ReNameIf<Ts, L>...>> {};

template<template<class...> class L, class... Ts>
struct ReNameIfImpl<L<Ts...>, L> : Type_t<::List<ReNameIf<Ts, L>...>> {};

template<template<class...> class L, class... Ts>
struct ReNameIfImpl<const L<Ts...>, L> : Type_t<::List<ReNameIf<Ts, L>...>> {};

template<class T>
struct ReNameImpl : Type_t<T> {};

template<template<class U, U...> class List, class T, T E1, T... Es>
struct ReNameImpl<List<T, E1, Es...>> : Type_t<::Seq<E1, Es...>> {};

template<template<class U, U...> class List, class T, T E1, T... Es>
struct ReNameImpl<const List<T, E1, Es...>> : Type_t<::Seq<E1, Es...>> {};

template<template<auto...> class List, auto... Es>
struct ReNameImpl<List<Es...>> : Type_t<::Seq<Es...>> {};

template<template<auto...> class List, auto... Es>
struct ReNameImpl<const List<Es...>> : Type_t<::Seq<Es...>> {};

template<template<class...> class List, class... Ts>
struct ReNameImpl<List<Ts...>> : Type_t<::List<ReNameIf<Ts, List>...>> {};

template<template<class...> class List, class... Ts>
struct ReNameImpl<const List<Ts...>> : Type_t<::List<ReNameIf<Ts, List>...>> {};

template<class T>
using ReName = typename ReNameImpl<T>::type;

template<class T, class RList>
struct ReNameInd_t {
  template<class U>
  struct IsFirstT
      : Logic::areSame2_t<std::remove_cv_t<T>, std::remove_cv_t<TL::Front<U>>> {
  };
  using value_type = int;
  static constexpr value_type value = TL::IndexOfFirstIf<IsFirstT, RList>;
};

template<class T, class RList>
constexpr int ReNameInd = ReNameInd_t<T, RList>::value;

template<class T, class RList, int ind = ReNameInd<T, RList>,
         bool isCorrect = (ind != -1)>
struct ReNameAllRImpl;

template<class T, class RList = TL::List<>>
using ReNameAllR = typename ReNameAllRImpl<T, RList>::type;

template<class T, class RList>
struct ReNameAllImpl;

template<class T, class RList = TL::List<>>
using ReNameAll = typename ReNameAllImpl<T, RList>::type;

template<class T, class RList>
struct ReNameAllImpl : Type_t<T> {};

template<class T, class RList>
struct ReNameAllImpl<T&, RList> : Type_t<ReNameAllR<T, RList>&> {};

template<class T, class RList>
struct ReNameAllImpl<const T&, RList> : Type_t<const ReNameAllR<T, RList>&> {};

template<class T, class RList>
struct ReNameAllImpl<T*, RList> : Type_t<ReNameAllR<T, RList>*> {};

template<class T, class RList>
struct ReNameAllImpl<const T*, RList> : Type_t<const ReNameAllR<T, RList>*> {};

template<template<class U, U...> class List, class R, class... Args,
         R (*f)(Args...), class RList>
struct ReNameAllImpl<List<R (*)(Args...), f>, RList>
    : Type_t<::ESeq<ReNameAllR<R, RList> (*)(ReNameAllR<Args, RList>...),
                    fun<ReNameAllR<R, RList>, ReNameAllR<Args, RList>...>>> {};

template<template<class U, U...> class List, class R, class... Args,
         R (*f)(Args...), class RList>
struct ReNameAllImpl<const List<R (*)(Args...), f>, RList>
    : Type_t<::ESeq<ReNameAllR<R, RList> (*)(ReNameAllR<Args, RList>...),
                    fun<ReNameAllR<R, RList>, ReNameAllR<Args, RList>...>>> {};

template<template<class U, U...> class List, class R, class... Args,
         R (*f)(Args...) noexcept, class RList>
struct ReNameAllImpl<List<R (*)(Args...) noexcept, f>, RList>
    : Type_t<
          ::ESeq<ReNameAllR<R, RList> (*)(ReNameAllR<Args, RList>...) noexcept,
                 funn<ReNameAllR<R, RList>, ReNameAllR<Args, RList>...>>> {};

template<template<class U, U...> class List, class R, class... Args,
         R (*f)(Args...) noexcept, class RList>
struct ReNameAllImpl<const List<R (*)(Args...) noexcept, f>, RList>
    : Type_t<
          ::ESeq<ReNameAllR<R, RList> (*)(ReNameAllR<Args, RList>...) noexcept,
                 funn<ReNameAllR<R, RList>, ReNameAllR<Args, RList>...>>> {};

template<template<class U, U...> class List, class T, T E1, T... Es,
         class RList>
struct ReNameAllImpl<List<T, E1, Es...>, RList>
    : Type_t<::ESeq<ReNameAllR<T, RList>, E1, Es...>> {};

template<template<class U, U...> class List, class T, T E1, T... Es,
         class RList>
struct ReNameAllImpl<const List<T, E1, Es...>, RList>
    : Type_t<const ::ESeq<ReNameAllR<T, RList>, E1, Es...>> {};

template<template<auto...> class List, auto... Es, class RList>
struct ReNameAllImpl<List<Es...>, RList> : Type_t<::Seq<Es...>> {};

template<template<auto...> class List, auto... Es, class RList>
struct ReNameAllImpl<const List<Es...>, RList> : Type_t<const ::Seq<Es...>> {};

template<template<class...> class List, class... Ts, class RList>
struct ReNameAllImpl<List<Ts...>, RList>
    : Type_t<::List<ReNameAllR<Ts, RList>...>> {};

template<template<class...> class List, class... Ts, class RList>
struct ReNameAllImpl<const List<Ts...>, RList>
    : Type_t<const ::List<ReNameAllR<Ts, RList>...>> {};

template<class T, class RList, int ind, bool isCorrect>
struct ReNameAllRImpl : ReNameAllImpl<T, RList> {};

template<class T, class RList, int ind>
struct ReNameAllRImpl<T, RList, ind, true> {
  using U = TL::Second<TL::At<RList, ind>>;
  using type = Logic::IfElse<std::is_const_v<T>, const U, U>;
};

template<class T>
struct PrintImpl : ::Out<ReName<T>> {};

template<class T>
struct PrintAImpl : ::Out<ReNameAll<T>> {};

template<class T>
struct PrintIImpl : ::Out<T> {};

template<class T, class RList>
struct PrintRImpl : ::Out<ReNameAllR<T, RList>> {};

template<class T>
[[nodiscard]] constexpr int printw() {
  return 0;
}
} // namespace detail

template<class T>
constexpr detail::PrintImpl<T> Print;

template<class T>
constexpr detail::PrintAImpl<T> PrintA;

template<class T>
constexpr detail::PrintIImpl<T> PrintI;

template<class T, class RList = TL::List<>>
constexpr detail::PrintRImpl<T, RList> PrintR;

template<class T, class RList = TL::List<>>
constexpr void print() {
  detail::printw<detail::ReNameAllR<T, RList>>();
}
} // namespace ext
