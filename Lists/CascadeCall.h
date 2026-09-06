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

template<CascadeKind kind, auto f, int ind>
struct FWrap {
  static_assert(kind != CascadeKind::Call || std::is_same_v<ReturnOfF<f>, bool>,
                "The functions of cascade_call MUST return bool!");
  static_assert(kind != CascadeKind::AutoCall ||
                    std::is_same_v<ReturnOfF<f>, bool>,
                "The functions of cascade_auto_call MUST return bool!");

  template<class... Args>
  constexpr static bool exec(int& counter, Args&&... args) {
    bool ok;
    if constexpr (kind == CascadeKind::Call) {
      static_assert(std::is_invocable_v<decltype(f), Args&...>,
                    "The functions of cascade_call MUST be callable with the "
                    "supplied values!");
      ok = f(args...);
    } else if constexpr (kind == CascadeKind::AutoCall) {
      ok = auto_call<f>(args...);
    } else {
      static_assert(kind != kind, "Internal error: unhandled CascadeKind!");
      ok = false;
    }
    if (ok) {
      counter = ind;
      return true;
    }
    return false;
  }
};

template<CascadeKind kind, class FList>
struct CascadeUnpack {
  static_assert(kind != CascadeKind::Call || Logic::False<FList>,
                "Internal error of cascade_call!");
  static_assert(kind != CascadeKind::AutoCall || Logic::False<FList>,
                "Internal error of cascade_auto_call!");
};

template<CascadeKind kind, template<class...> class TList, auto... fs,
         int... inds>
struct CascadeUnpack<kind, TList<EL::Pair<inds, fs>...>> {
  template<class... Args>
  constexpr static int exec(Args&&... args) {
    int counter = -1;
    (void)(... || FWrap<kind, fs, inds>::exec(counter, args...));
    return counter;
  }
};

template<CascadeKind kind, class FList,
         bool isCorrect = AL::fast::isList<FList>>
struct CascadeImpl {
  static_assert(
      kind != CascadeKind::Call || AL::fast::isList<FList>,
      "The template argument of cascade_call MUST be an element list of "
      "functions returning bool!");
  static_assert(
      kind != CascadeKind::AutoCall || AL::fast::isList<FList>,
      "The template argument of cascade_auto_call MUST be an element list of "
      "functions returning bool!");
};

template<CascadeKind kind, class FList>
struct CascadeImpl<kind, FList, true> {
  template<class... Args>
  constexpr static int call(Args&&... args) {
    return CascadeUnpack<kind, AL::fast::Enum<FList>>::exec(
        std::forward<Args>(args)...);
  }
};
} // namespace detail

template<class FList, class... Args>
constexpr int cascade_call(Args&&... args) {
  return detail::
      CascadeImpl<detail::CascadeKind::Call, std::remove_cvref_t<FList>>::call(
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

template<class FList, class... Args>
constexpr int cascade_auto_call(Args&&... args) {
  return detail::CascadeImpl<
      detail::CascadeKind::AutoCall,
      std::remove_cvref_t<FList>>::call(std::forward<Args>(args)...);
}
} // namespace Fun
} // namespace ext
