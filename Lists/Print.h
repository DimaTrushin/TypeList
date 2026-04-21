#pragma once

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

template<class T>
struct ReNameImpl;

template<class T>
using ReName = typename ReNameImpl<T>::type;

template<class T>
struct ReNameImpl {
  using type = T;
};

template<template<class...> class TList, class... Ts>
struct ReNameImpl<TList<Ts...>> {
  using type = ::List<ReName<Ts>...>;
};

template<class T, template<class U, U...> class TList, T... Es>
struct ReNameImpl<TList<T, Es...>> {
  using type = ::Seq<Es...>;
};

template<template<auto...> class TList, auto... Es>
struct ReNameImpl<TList<Es...>> {
  using type = ::Seq<Es...>;
};

template<class T>
struct PrintImpl : ::Out<detail::ReName<T>> {};

template<class T>
struct PrintTImpl : ::Out<T> {};
} // namespace detail

template<class T>
constexpr detail::PrintImpl<T> Print;

template<class T>
constexpr detail::PrintTImpl<T> PrintT;
} // namespace ext