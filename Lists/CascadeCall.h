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
enum class CascadeKind { Call, AutoCall };

template<CascadeKind kind, class FList>
struct CascadeUnpack {
  static_assert(kind != CascadeKind::Call || Logic::False<FList>,
                "Internal error of cascade_call!");
  static_assert(kind != CascadeKind::AutoCall || Logic::False<FList>,
                "Internal error of cascade_auto_call!");
};

// Instantiated only when some function does not return bool, so that the
// assertion names the function.
template<CascadeKind kind, auto f>
struct ReturnsBool : Bool_t<true> {
  static_assert(kind != CascadeKind::Call || std::is_same_v<ReturnOfF<f>, bool>,
                "The functions of cascade_call MUST return bool!");
  static_assert(kind != CascadeKind::AutoCall ||
                    std::is_same_v<ReturnOfF<f>, bool>,
                "The functions of cascade_auto_call MUST return bool!");
};

template<CascadeKind kind, auto... fs>
struct allReturnBool : Bool_t<Logic::And<ReturnsBool<kind, fs>::value...>> {};

template<CascadeKind kind, auto... fs>
constexpr bool returnBool =
    Logic::IfElse<Logic::And<EXT_IS_SAME(ReturnOf<decltype(fs)>, bool)...>,
                  Bool_t<true>, allReturnBool<kind, fs...>>::value;

template<class ValueSet, auto f>
using AutoCallInvokeOf =
    typename AutoCallImpl<ValueSet, ArgsOf<decltype(f)>>::Invoke;

// The counter is the number of the functions that returned false.
template<template<auto...> class AList, auto... fs>
struct CascadeUnpack<CascadeKind::Call, AList<fs...>> {
  static_assert(returnBool<CascadeKind::Call, fs...>,
                "Internal error of cascade_call!");
  static constexpr bool hasMemberPointer =
      Logic::Or<std::is_member_pointer_v<decltype(fs)>...>;
  static_assert(!hasMemberPointer,
                "The functions of cascade_call MUST NOT be pointers to "
                "members!");

  template<class... Args>
  constexpr static int exec(Args&&... args) {
    constexpr bool areCallable =
        Logic::And<std::is_invocable_v<decltype(fs), Args&...>...>;
    static_assert(hasMemberPointer || areCallable,
                  "The functions of cascade_call MUST be callable with the "
                  "supplied values as lvalues!");
    if constexpr (!hasMemberPointer && areCallable) {
      int counter = 0;
      (void)(... || (fs(args...) || (++counter, false)));
      return counter == int(sizeof...(fs)) ? -1 : counter;
    } else {
      return -1;
    }
  }
};

template<template<auto...> class AList, auto... fs>
struct CascadeUnpack<CascadeKind::AutoCall, AList<fs...>> {
  static_assert(returnBool<CascadeKind::AutoCall, fs...>,
                "Internal error of cascade_auto_call!");
  static constexpr bool hasMemberPointer =
      Logic::Or<std::is_member_pointer_v<decltype(fs)>...>;
  static_assert(!hasMemberPointer,
                "The functions of cascade_auto_call MUST NOT be pointers to "
                "members!");

  template<class... Args>
  constexpr static int exec(Args&&... args) {
    if constexpr (hasMemberPointer) {
      return -1;
    } else {
      using ValueSet = AutoCallValues<Args&...>;
      int counter = 0;
      (void)(... ||
             (AutoCallInvokeOf<ValueSet, fs>::template call<fs>(args...) ||
              (++counter, false)));
      return counter == int(sizeof...(fs)) ? -1 : counter;
    }
  }
};

template<CascadeKind kind, class FList,
         bool isCorrect = AL::fast::isList<FList>>
struct CascadeImpl {
  static_assert(kind != CascadeKind::Call || AL::fast::isList<FList>,
                "The template argument of cascade_call MUST be an auto list of "
                "functions returning bool!");
  static_assert(
      kind != CascadeKind::AutoCall || AL::fast::isList<FList>,
      "The template argument of cascade_auto_call MUST be an auto list of "
      "functions returning bool!");
};

template<CascadeKind kind, class FList>
struct CascadeImpl<kind, FList, true> : CascadeUnpack<kind, FList> {};
} // namespace detail

template<class FList, class... Args>
constexpr int cascade_call(Args&&... args) {
  return detail::
      CascadeImpl<detail::CascadeKind::Call, std::remove_cvref_t<FList>>::exec(
          static_cast<Args&&>(args)...);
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

template<class FList, class... Args>
constexpr int cascade_auto_call(Args&&... args) {
  return detail::CascadeImpl<
      detail::CascadeKind::AutoCall,
      std::remove_cvref_t<FList>>::exec(static_cast<Args&&>(args)...);
}
} // namespace Fun
} // namespace ext
