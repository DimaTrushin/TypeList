#pragma once

#include "AnyPtr.h"

#include <functional>
#include <type_traits>
#include <utility>

namespace ext {
namespace poly {
namespace impl {
namespace detail {
// The return type of the member of a type that cannot be called with the
// signature of Callable, so that the mismatch names the reason.
struct NotInvocableWithTheSignatureOfCallable {};

enum class Except { Throw, NoThrow };

template<class Self, Except except, class R, class... Args>
constexpr bool invocableAs =
    except == Except::NoThrow ? std::is_nothrow_invocable_r_v<R, Self, Args...>
                              : std::is_invocable_r_v<R, Self, Args...>;

// Self is T& or const T&: the constness of the signature, not of the
// call operator of T, decides how the object is called.
template<class Self, Except except, class R, class... Args>
struct Invoker {
  static R invoke(Self self, Args... args) noexcept(except == Except::NoThrow) {
    return std::invoke_r<R>(self, std::forward<Args>(args)...);
  }
};

template<class Self, Except except, class R, class... Args>
  requires(!invocableAs<Self, except, R, Args...>)
struct Invoker<Self, except, R, Args...> {
  static NotInvocableWithTheSignatureOfCallable invoke(Self, Args...) noexcept {
    return {};
  }
};
} // namespace detail

// Callable<R(Args...)>, optionally const and/or noexcept.
template<class Sig>
struct Callable {
  static_assert(Logic::False<Sig>,
                "The argument of Callable MUST be a function type, optionally "
                "const and/or noexcept!");
};

#define POLY_CALLABLE(qual, Self, except)                                      \
  template<class R, class... Args>                                             \
  struct Callable<R(Args...) qual> {                                           \
    template<class B>                                                          \
    struct Interface : B {                                                     \
      R operator()(Args... args) qual {                                        \
        if constexpr (std::is_void_v<R>) {                                     \
          call<0>(this, std::forward<Args>(args)...);                          \
        } else {                                                               \
          return call<0>(this, std::forward<Args>(args)...);                   \
        }                                                                      \
      }                                                                        \
    };                                                                         \
                                                                               \
    template<class T>                                                          \
    using Members = AL::List<                                                  \
        &detail::Invoker<Self, detail::Except::except, R, Args...>::invoke>;   \
  }

POLY_CALLABLE(, T&, Throw);
POLY_CALLABLE(noexcept, T&, NoThrow);
POLY_CALLABLE(const, const T&, Throw);
POLY_CALLABLE(const noexcept, const T&, NoThrow);
#undef POLY_CALLABLE
} // namespace impl

using impl::Callable;
} // namespace poly
} // namespace ext
