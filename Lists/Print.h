#pragma once

#include "ValuesBasic.h"

template<class>
struct Out;

template<class...>
struct List {};

template<auto...>
struct Seq {};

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

template<template<class...> class L, template<auto...> class List, auto... Es>
struct ReNameIfImpl<List<Es...>, L> : Type_t<::Seq<Es...>> {};

template<template<class...> class L, template<class...> class List, class... Ts>
struct ReNameIfImpl<List<Ts...>, L> : Type_t<List<ReNameIf<Ts, L>...>> {};

template<template<class...> class L, class... Ts>
struct ReNameIfImpl<L<Ts...>, L> : Type_t<::List<ReNameIf<Ts, L>...>> {};

template<class T>
struct ReNameImpl : Type_t<T> {};

template<template<class U, U...> class List, class T, T E1, T... Es>
struct ReNameImpl<List<T, E1, Es...>> : Type_t<::Seq<E1, Es...>> {};

template<template<auto...> class List, auto... Es>
struct ReNameImpl<List<Es...>> : Type_t<::Seq<Es...>> {};

template<template<class...> class List, class... Ts>
struct ReNameImpl<List<Ts...>> : Type_t<::List<ReNameIf<Ts, List>...>> {};

template<class T>
using ReName = typename ReNameImpl<T>::type;

template<class T>
struct PrintImpl : ::Out<ReName<T>> {};

template<class T>
struct PrintTImpl : ::Out<T> {};
} // namespace detail

template<class T>
constexpr detail::PrintImpl<T> Print;

template<class T>
constexpr detail::PrintTImpl<T> PrintT;
} // namespace ext