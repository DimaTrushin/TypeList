#pragma once

namespace ext {
namespace TFun {
//--------------------------------------------------------------------------------
// Compose
//--------------------------------------------------------------------------------

namespace detail {
template<template<class> class... Fs>
struct ComposeImpl {};

template<template<class> class F1, template<class> class... Fs>
struct ComposeImpl<F1, Fs...> {
  template<class T>
  using Apply = F1<typename ComposeImpl<Fs...>::template Apply<T>>;
};

template<>
struct ComposeImpl<> {
  template<class T>
  using Apply = T;
};
} // namespace detail

template<template<class> class... Fs>
struct Compose : detail::ComposeImpl<Fs...> {};
} // namespace TFun
} // namespace ext
