#pragma once

#include "ArgDispatcher.h"

namespace ext {
namespace Fun {
//--------------------------------------------------------------------------------
// cascade_call
//--------------------------------------------------------------------------------
// Suppose we have a set of arguments of different types:
// A a; B b; C c; D d;
// And we have a set of functions returning bool and accepting some of these
// variables as arguments:
// bool f0(A, B, C&, D); bool f1(A, B, C, D); bool f2(A&, B, const C&, D&);
// We want to call each function from left to right until the true is returned
// at this point we stop and tell the number of the function called
// or -1 if none returned true.
// We would like to write the code like this:
// if (f0(a, b, c, d))
//   return 0;
// if (f1(a, b, c, d))
//   return 1;
// if (f2(a, b, c, d))
//   return 2;
// return -1;
// In order to achieve this behaviour, we need a list of functions:
// using FList = AL::List<f0, f1, f2>;
// Then the desired behaviour is achieved by calling
// int res = cascade_call<FList>(a, b, c, d);
//--------------------------------------------------------------------------------

namespace detail {
template<auto f, int ind>
struct FWrap {
  static_assert(std::is_same_v<ReturnOfF<f>, bool>,
                "The functions of cascade_call MUST return bool!");

  template<class... Args>
  constexpr static bool exec(int& counter, Args&&... args) {
    static_assert(std::is_invocable_v<decltype(f), Args&...>,
                  "The functions of cascade_call MUST be callable with the "
                  "supplied values!");
    if (f(args...)) {
      counter = ind;
      return true;
    }
    return false;
  }
};

template<class FList, template<auto, int> class WF>
struct CascadeUnpack {
  static_assert(Logic::False<FList>, "Internal error of cascade_call!");
};

template<template<class...> class TList, auto... fs, int... inds,
         template<auto, int> class WF>
struct CascadeUnpack<TList<EL::Pair<inds, fs>...>, WF> {
  template<class... Args>
  constexpr static int exec(Args&&... args) {
    int counter = -1;
    (void)(... || WF<fs, inds>::exec(counter, args...));
    return counter;
  }
};

template<class FList, template<auto, int> class WF,
         bool isCorrect = AL::fast::isList<FList>>
struct CascadeImpl {
  static_assert(
      AL::fast::isList<FList>,
      "The template argument of cascade_call MUST be an element list of "
      "functions returning bool!");
};

template<class FList, template<auto, int> class WF>
struct CascadeImpl<FList, WF, true> {
  template<class... Args>
  constexpr static int call(Args&&... args) {
    return CascadeUnpack<AL::fast::Enum<FList>, WF>::exec(
        std::forward<Args>(args)...);
  }
};
} // namespace detail

template<class FList, class... Args>
constexpr int cascade_call(Args&&... args) {
  return detail::CascadeImpl<std::remove_cvref_t<FList>, detail::FWrap>::call(
      std::forward<Args>(args)...);
}
//--------------------------------------------------------------------------------
// cascade_auto_call
//--------------------------------------------------------------------------------
// Suppose we have a set of arguments of different types:
// A a; B b; C c; D d;
// And we have a set of functions returning bool and accepting some of these
// variables as arguments (in different order and not all are used):
// bool f0(A, const C&); bool f1(C, B); bool f2(A&, D, const C&);
// We want to call each function from left to right until the true is returned
// at this point we stop and tell the number of the function called
// or -1 if none returned true.
// We would like to write the code like this:
// if (f0(a, c))
//   return 0;
// if (f1(c, b))
//   return 1;
// if (f2(a, d, c))
//   return 2;
// return -1;
// In order to achieve this behaviour, we need a list of functions:
// using FList = AL::List<f0, f1, f2>;
// Then the desired behaviour is achieved by calling
// int res = cascade_auto_call<FList>(a, b, c, d);
//--------------------------------------------------------------------------------

namespace detail {
template<auto f, int ind>
struct FWrapAuto {
  static_assert(std::is_same_v<ReturnOfF<f>, bool>,
                "The functions of cascade_auto_call MUST return bool!");

  template<class... Args>
  constexpr static bool exec(int& counter, Args&&... args) {
    if (auto_call<f>(args...)) {
      counter = ind;
      return true;
    }
    return false;
  }
};
} // namespace detail

template<class FList, class... Args>
constexpr int cascade_auto_call(Args&&... args) {
  return detail::CascadeImpl<std::remove_cvref_t<FList>, detail::FWrapAuto>::
      call(std::forward<Args>(args)...);
}
} // namespace Fun
} // namespace ext
