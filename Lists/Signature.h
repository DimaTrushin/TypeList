#pragma once

#include "Logic.h"
#include "TListBasic.h"

#include <type_traits>

namespace ext {
namespace Fun {
//--------------------------------------------------------------------------------
// Aliases
//--------------------------------------------------------------------------------
using Logic::False;
using Logic::Or_w;

using Values::Bool_t;
using Values::ForgetT;
//--------------------------------------------------------------------------------
// sig
//--------------------------------------------------------------------------------

namespace detail {
template<class S>
struct add_fn_const {
  using type = S;
};

template<class R, class... Args>
struct add_fn_const<R(Args...)> {
  using type = R(Args...) const;
};

template<class R, class... Args>
struct add_fn_const<R(Args...) noexcept> {
  using type = R(Args...) const noexcept;
};

template<class S>
using add_fn_const_t = typename add_fn_const<S>::type;

template<class Signature>
struct Sig {
  static_assert(std::is_function_v<Signature>,
                "The template argument of sig MUST be a function type "
                "of the form R(Args...) or R(Args...) const!");

  template<class S = Signature>
    requires std::is_same_v<std::add_pointer_t<S>, S*>
  constexpr S* operator()(S* p) const noexcept {
    return p;
  }

  template<class T>
  constexpr Signature T::*operator()(Signature T::*p) const noexcept {
    return p;
  }

  template<class T>
    requires(!std::is_const_v<Signature>)
  constexpr add_fn_const_t<Signature> T::*
  operator()(add_fn_const_t<Signature> T::*p) const volatile noexcept {
    return p;
  }
};
} // namespace detail

template<class Signature>
constexpr detail::Sig<Signature> sig = {};
//--------------------------------------------------------------------------------
// SigOf, ReturnOf, ArgsOf
//--------------------------------------------------------------------------------

namespace detail {

template<class F, class = void>
struct SigOfImpl {
  static_assert(
      False<F>,
      "The argument of SigOf MUST be a function with no overloads, or "
      "a function with specified signature via sig template, or "
      "a callable object with a unique operator()!");
};

template<class R, class... Args>
struct SigOfImpl<R(Args...), void> {
  using type = TL::List<R, Args...>;
};

template<class R, class... Args>
struct SigOfImpl<R(Args...) noexcept, void> {
  using type = TL::List<R, Args...>;
};

template<class F>
struct SigOfImpl<F*, void> : SigOfImpl<F, void> {};

template<class M>
struct MemPtrToFn {};

#define SIGOF_MEM(qual)                                                        \
  template<class R, class T, class... Args>                                    \
  struct MemPtrToFn<R (T::*)(Args...) qual> {                                  \
    using type = R(Args...);                                                   \
  }

SIGOF_MEM();
SIGOF_MEM(noexcept);
SIGOF_MEM(const);
SIGOF_MEM(const noexcept);
SIGOF_MEM(volatile);
SIGOF_MEM(volatile noexcept);
SIGOF_MEM(const volatile);
SIGOF_MEM(const volatile noexcept);
SIGOF_MEM(&);
SIGOF_MEM(& noexcept);
SIGOF_MEM(const&);
SIGOF_MEM(const& noexcept);
SIGOF_MEM(volatile&);
SIGOF_MEM(volatile& noexcept);
SIGOF_MEM(const volatile&);
SIGOF_MEM(const volatile& noexcept);
SIGOF_MEM(&&);
SIGOF_MEM(&& noexcept);
SIGOF_MEM(const&&);
SIGOF_MEM(const&& noexcept);
SIGOF_MEM(volatile&&);
SIGOF_MEM(volatile&& noexcept);
SIGOF_MEM(const volatile&&);
SIGOF_MEM(const volatile&& noexcept);
#undef SIGOF_MEM

template<class M>
struct SigOfImpl<M, ForgetT<typename MemPtrToFn<M>::type>>
    : SigOfImpl<typename MemPtrToFn<M>::type, void> {};

template<class F>
struct SigOfImpl<F, ForgetT<decltype(&F::operator())>>
    : SigOfImpl<decltype(&F::operator()), void> {};

template<class F>
using Clear = std::remove_cvref_t<F>;
} // namespace detail

template<class F>
struct SigOf_t : detail::SigOfImpl<detail::Clear<F>> {};

template<class F>
using SigOf = typename SigOf_t<F>::type;

template<class WF>
struct SigOf_w : SigOf_t<typename WF::type> {};

template<class WF>
using SigOf_u = typename SigOf_w<WF>::type;

template<auto f>
struct SigOfF_t : SigOf_t<decltype(f)> {};

template<auto f>
using SigOfF = typename SigOfF_t<f>::type;

template<class WF>
struct SigOfF_w : SigOfF_t<WF::value> {};

template<class WF>
using SigOfF_u = typename SigOfF_w<WF>::type;

template<class F>
struct ReturnOf_t : TL::fast::Front_t<SigOf<F>> {};

template<class F>
using ReturnOf = typename ReturnOf_t<F>::type;

template<class WF>
struct ReturnOf_w : ReturnOf_t<typename WF::type> {};

template<class WF>
using ReturnOf_u = typename ReturnOf_w<WF>::type;

template<auto f>
struct ReturnOfF_t : ReturnOf_t<decltype(f)> {};

template<auto f>
using ReturnOfF = typename ReturnOfF_t<f>::type;

template<class WF>
struct ReturnOfF_w : ReturnOfF_t<WF::value> {};

template<class WF>
using ReturnOfF_u = typename ReturnOfF_w<WF>::type;

template<class F>
struct ArgsOf_t : TL::fast::PopFront1_t<SigOf<F>> {};

template<class F>
using ArgsOf = typename ArgsOf_t<F>::type;

template<class WF>
struct ArgsOf_w : ArgsOf_t<typename WF::type> {};

template<class WF>
using ArgsOf_u = typename ArgsOf_w<WF>::type;

template<auto f>
struct ArgsOfF_t : ArgsOf_t<decltype(f)> {};

template<auto f>
using ArgsOfF = typename ArgsOfF_t<f>::type;

template<class WF>
struct ArgsOfF_w : ArgsOfF_t<WF::value> {};

template<class WF>
using ArgsOfF_u = typename ArgsOfF_w<WF>::type;
//--------------------------------------------------------------------------------
// isFreeFunction
//--------------------------------------------------------------------------------

namespace detail {
template<class T>
struct isFreeFunctionImpl : Bool_t<false> {};

template<class R, class... Args>
struct isFreeFunctionImpl<R(Args...)> : Bool_t<true> {};

template<class R, class... Args>
struct isFreeFunctionImpl<R(Args...) noexcept> : Bool_t<true> {};
} // namespace detail

template<class T>
struct isFreeFunction_t : detail::isFreeFunctionImpl<
                              std::remove_pointer_t<std::remove_cvref_t<T>>> {};

template<class T>
constexpr bool isFreeFunction = isFreeFunction_t<T>::value;

template<class WT>
struct isFreeFunction_w : isFreeFunction_t<typename WT::type> {};

template<class WT>
constexpr bool isFreeFunction_u = isFreeFunction_w<WT>::value;

template<auto f>
struct isFreeFunctionF_t : isFreeFunction_t<decltype(f)> {};

template<auto f>
constexpr bool isFreeFunctionF = isFreeFunctionF_t<f>::value;

template<class WF>
struct isFreeFunctionF_w : isFreeFunctionF_t<WF::value> {};

template<class WF>
constexpr bool isFreeFunctionF_u = isFreeFunctionF_w<WF>::value;
//--------------------------------------------------------------------------------
// hasUniqueCallOperator
//--------------------------------------------------------------------------------

namespace detail {
template<class T, class Flag = void>
struct hasUniqueCallOperatorImpl : Bool_t<false> {};

template<class T>
struct hasUniqueCallOperatorImpl<T, ForgetT<decltype(&T::operator())>>
    : Bool_t<true> {};
} // namespace detail

template<class T>
struct hasUniqueCallOperator_t
    : detail::hasUniqueCallOperatorImpl<std::remove_cvref_t<T>> {};

template<class T>
constexpr bool hasUniqueCallOperator = hasUniqueCallOperator_t<T>::value;

template<class WT>
struct hasUniqueCallOperator_w : hasUniqueCallOperator_t<typename WT::type> {};

template<class WT>
constexpr bool hasUniqueCallOperator_u = hasUniqueCallOperator_w<WT>::value;

template<auto f>
struct hasUniqueCallOperatorF_t : hasUniqueCallOperator_t<decltype(f)> {};

template<auto f>
constexpr bool hasUniqueCallOperatorF = hasUniqueCallOperatorF_t<f>::value;

template<class WF>
struct hasUniqueCallOperatorF_w : hasUniqueCallOperatorF_t<WF::value> {};

template<class WF>
constexpr bool hasUniqueCallOperatorF_u = hasUniqueCallOperatorF_w<WF>::value;
//--------------------------------------------------------------------------------
// isNullaryCallable
//--------------------------------------------------------------------------------

template<class T>
struct isNullaryCallable_t
    : Bool_t<std::is_invocable_v<std::remove_cvref_t<T>>> {};

template<class T>
constexpr bool isNullaryCallable = isNullaryCallable_t<T>::value;

template<class WT>
struct isNullaryCallable_w : isNullaryCallable_t<typename WT::type> {};

template<class WT>
constexpr bool isNullaryCallable_u = isNullaryCallable_w<WT>::value;

template<auto f>
struct isNullaryCallableF_t : isNullaryCallable_t<decltype(f)> {};

template<auto f>
constexpr bool isNullaryCallableF = isNullaryCallableF_t<f>::value;

template<class WF>
struct isNullaryCallableF_w : isNullaryCallableF_t<WF::value> {};

template<class WF>
constexpr bool isNullaryCallableF_u = isNullaryCallableF_w<WF>::value;
//--------------------------------------------------------------------------------
// hasUniqueCallSignature
//--------------------------------------------------------------------------------

template<class T>
struct hasUniqueCallSignature_t
    : Or_w<isFreeFunction_t<T>, hasUniqueCallOperator_t<T>> {};

template<class T>
constexpr bool hasUniqueCallSignature = hasUniqueCallSignature_t<T>::value;

template<class WT>
struct hasUniqueCallSignature_w : hasUniqueCallSignature_t<typename WT::type> {
};

template<class WT>
constexpr bool hasUniqueCallSignature_u = hasUniqueCallSignature_w<WT>::value;

template<auto f>
struct hasUniqueCallSignatureF_t : hasUniqueCallSignature_t<decltype(f)> {};

template<auto f>
constexpr bool hasUniqueCallSignatureF = hasUniqueCallSignatureF_t<f>::value;

template<class WF>
struct hasUniqueCallSignatureF_w : hasUniqueCallSignatureF_t<WF::value> {};

template<class WF>
constexpr bool hasUniqueCallSignatureF_u = hasUniqueCallSignatureF_w<WF>::value;
} // namespace Fun
} // namespace ext
