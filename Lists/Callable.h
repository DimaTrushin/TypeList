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
  static NotNothrowInvocableWithTheSignatureOfCallable
  invoke(Self, Args...) noexcept {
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

// Callable<Overloads<int(int), int(double) const>> has one operator() per
// signature.
template<class... Sigs>
struct Overloads {};

namespace detail {
// What two call operators MUST differ in to overload each other: neither the
// return type nor noexcept counts.
template<class Sig>
struct OverloadKey {
  using type = Sig;
};

// Self is the Interface of Callable<Overloads<...>>: the call goes through
// the slot of the hidden Callable<Sig>.
template<class Self, class Sig>
struct OverloadCall;

#define POLY_OVERLOAD(cv, nx)                                                  \
  template<class R, class... Args>                                             \
  struct OverloadKey<R(Args...) cv nx> {                                       \
    using type = void(Args...) cv;                                             \
  };                                                                           \
                                                                               \
  template<class Self, class R, class... Args>                                 \
  struct OverloadCall<Self, R(Args...) cv nx> {                                \
    R operator()(Args... args) cv nx {                                         \
      if constexpr (std::is_void_v<R>) {                                       \
        call<Callable<R(Args...) cv nx>, 0>(static_cast<cv Self*>(this),       \
                                            std::forward<Args>(args)...);      \
      } else {                                                                 \
        return call<Callable<R(Args...) cv nx>, 0>(                            \
            static_cast<cv Self*>(this), std::forward<Args>(args)...);         \
      }                                                                        \
    }                                                                          \
  }

POLY_OVERLOAD(, );
POLY_OVERLOAD(const, );
POLY_OVERLOAD(, noexcept);
POLY_OVERLOAD(const, noexcept);
#undef POLY_OVERLOAD

template<class... Sigs>
constexpr bool overloadEachOther =
    TL::fast::Size<TL::fast::NoDuplicates<
        TL::List<typename OverloadKey<Sigs>::type...>>> == sizeof...(Sigs);

template<class... Sigs>
struct OverloadsCheck : Values::Bool_t<overloadEachOther<Sigs...>> {
  static_assert(overloadEachOther<Sigs...>,
                "The signatures of Overloads MUST differ in the arguments or "
                "in const!");
};
} // namespace detail

template<class... Sigs>
struct Callable<Overloads<Sigs...>> : Extends<Callable<Sigs>...> {
  // Checked here, as every handle type reads Hides.
  using Hides = Logic::IfElse<detail::OverloadsCheck<Sigs...>::value,
                              TL::List<Callable<Sigs>...>, TL::List<>>;

  template<class B>
  struct Interface : B, detail::OverloadCall<Interface<B>, Sigs>... {
    using detail::OverloadCall<Interface<B>, Sigs>::operator()...;
  };

  template<class T>
  using Members = AL::List<>;
};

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
using impl::Overloads;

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
