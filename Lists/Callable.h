#pragma once

#include "AnyPtr.h"

#include <functional>
#include <type_traits>
#include <utility>

namespace ext {
namespace poly {
namespace impl {
namespace detail {
// The return types of the members of a type that cannot be called with the
// signature of Callable, so that the mismatch names the reason.
struct NotInvocableWithTheSignatureOfCallable {};
struct NotNothrowInvocableWithTheSignatureOfCallable {};

enum class Except { Throw, NoThrow };

// Self is T& or const T&: the constness of the signature, not of the
// call operator of T, decides how the object is called.
template<class Self, Except except, class R, class... Args>
struct Invoker {
  static R invoke(Self self, Args... args) noexcept(except == Except::NoThrow) {
    return std::invoke_r<R>(self, std::forward<Args>(args)...);
  }
};

template<class Self, class R, class... Args>
  requires(!std::is_invocable_r_v<R, Self, Args...>)
struct Invoker<Self, Except::Throw, R, Args...> {
  static NotInvocableWithTheSignatureOfCallable invoke(Self, Args...) noexcept {
    return {};
  }
};

// Never called: Callable<Sig> under Callable<Sig noexcept> already reports
// a type that cannot be called at all, so the own slot does not report it
// once more.
template<class Self, class R, class... Args>
  requires(!std::is_invocable_r_v<R, Self, Args...>)
struct Invoker<Self, Except::NoThrow, R, Args...> {
  static R invoke(Self, Args...) noexcept { std::unreachable(); }
};

template<class Self, class R, class... Args>
  requires(std::is_invocable_r_v<R, Self, Args...> &&
           !std::is_nothrow_invocable_r_v<R, Self, Args...>)
struct Invoker<Self, Except::NoThrow, R, Args...> {
  static NotNothrowInvocableWithTheSignatureOfCallable invoke(Self,
                                                              Args...) noexcept {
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

#define POLY_CALLABLE(qual, Self)                                              \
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
        &detail::Invoker<Self, detail::Except::Throw, R, Args...>::invoke>;    \
  }

// The own slot keeps the call a tail call; the table of Callable<Sig> inside
// lets Callable<Sig noexcept> convert to Callable<Sig>.
#define POLY_CALLABLE_NOEXCEPT(qual, Self)                                     \
  template<class R, class... Args>                                             \
  struct Callable<R(Args...) qual noexcept>                                    \
      : Extends<Callable<R(Args...) qual>> {                                   \
    using Hides = TL::List<Callable<R(Args...) qual>>;                         \
                                                                               \
    template<class B>                                                          \
    struct Interface : B {                                                     \
      R operator()(Args... args) qual noexcept {                               \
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
        &detail::Invoker<Self, detail::Except::NoThrow, R, Args...>::invoke>;  \
  }

POLY_CALLABLE(, T&);
POLY_CALLABLE(const, const T&);
POLY_CALLABLE_NOEXCEPT(, T&);
POLY_CALLABLE_NOEXCEPT(const, const T&);
#undef POLY_CALLABLE
#undef POLY_CALLABLE_NOEXCEPT

namespace detail {
// A stateless object calling f, so that f is bound at compile time.
template<auto f>
struct FnConstant {
  template<class... Args>
  constexpr decltype(auto) operator()(Args&&... args) const
      noexcept(std::is_nothrow_invocable_v<decltype(f), Args...>) {
    return std::invoke(f, std::forward<Args>(args)...);
  }
};

template<class Sig>
struct FnPointer {
  static_assert(Logic::False<Sig>, "The signature of fnAs MUST be a function "
                                   "type or a pointer to member type!");
  using type = void*;
};

template<class Sig>
  requires std::is_function_v<Sig>
struct FnPointer<Sig> {
  using type = Sig*;
};

template<class Sig>
  requires std::is_member_pointer_v<Sig>
struct FnPointer<Sig> {
  using type = Sig;
};
} // namespace detail
} // namespace impl

using impl::Callable;

// fn<twice> or fn<&Obj::method>. Not const, so that it binds to the
// signatures without const too.
template<auto f>
inline impl::detail::FnConstant<f> fn{};

// fnAs<int(int), over> or fnAs<int (Obj::*)(double) const, &Obj::over>
// chooses an overload.
template<class Sig, typename impl::detail::FnPointer<Sig>::type f>
inline constexpr auto& fnAs = fn<f>;
} // namespace poly
} // namespace ext
