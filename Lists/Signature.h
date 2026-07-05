#pragma once
#include "Logic.h"
#include "TListBasic.h"

namespace ext {
namespace Fun {
//--------------------------------------------------------------------------------
// Aliases
//--------------------------------------------------------------------------------
using Logic::False;
using Logic::Or;
using Logic::Or_t;
using Logic::Or_u;
using Logic::Or_w;

using Values::Bool_t;
using Values::ForgetT;
//--------------------------------------------------------------------------------
// sig
//--------------------------------------------------------------------------------

namespace detail {
template<class signature>
struct Sig {
  static_assert(False<signature>,
                "The template argument of sig MUST be a correct signature of "
                "the form R(Args...) or R(Args...) const!");
};

template<class R, class... Args>
struct Sig<R(Args...) const> {
  using signature = R(Args...);
  using consnt_signature = R(Args...) const;

  template<class T>
  constexpr consnt_signature T::*
  operator()(consnt_signature T::* f) const noexcept {
    return static_cast<consnt_signature T::*>(f);
  }
  constexpr signature* operator()(signature* f) const noexcept {
    return static_cast<signature*>(f);
  }
};

template<class R, class... Args>
struct Sig<R(Args...)> {
  using signature = R(Args...);
  using const_signature = R(Args...) const;

  template<class T>
  constexpr const_signature T::* operator()(const_signature T::* f) const
      volatile noexcept {
    return static_cast<const_signature T::*>(f);
  }

  template<class T>
  constexpr signature T::* operator()(signature T::* f) const noexcept {
    return static_cast<signature T::*>(f);
  }

  constexpr signature* operator()(signature* f) const noexcept {
    return static_cast<signature*>(f);
  }
};

template<class R, class Arg1, class... Args>
struct Sig<R(const Arg1*, Args...)> {
  using const_signature = R(const Arg1*, Args...) const;
  using free_const_signature = R(const Arg1*, Args...);

  template<class T>
  constexpr const_signature T::*
  operator()(const_signature T::* f) const noexcept {
    return static_cast<const_signature T::*>(f);
  }

  constexpr free_const_signature* operator()(free_const_signature* f) const
      volatile noexcept {
    return static_cast<free_const_signature*>(f);
  }
};

template<class R, class Arg1, class... Args>
struct Sig<R(Arg1*, Args...)> {
  using signature = R(Arg1*, Args...);
  using const_signature = R(Arg1*, Args...) const;

  using free_signature = R(Arg1*, Args...);
  using free_const_signature = R(const Arg1*, Args...);

  template<class T>
  constexpr const_signature T::* operator()(const_signature T::* f) const
      volatile noexcept {
    return static_cast<const_signature T::*>(f);
  }

  template<class T>
  constexpr signature T::* operator()(signature T::* f) const noexcept {
    return static_cast<signature T::*>(f);
  }

  constexpr free_const_signature* operator()(free_const_signature* f) const
      volatile noexcept {
    return static_cast<free_const_signature*>(f);
  }

  constexpr free_signature* operator()(free_signature* f) const noexcept {
    return static_cast<free_signature*>(f);
  }
};

template<class R, class Arg1, class... Args>
struct Sig<R(const Arg1&, Args...)> {
  using const_signature = R(const Arg1&, Args...) const;
  using free_const_signature = R(const Arg1&, Args...);

  template<class T>
  constexpr const_signature T::*
  operator()(const_signature T::* f) const noexcept {
    return static_cast<const_signature T::*>(f);
  }

  constexpr free_const_signature* operator()(free_const_signature* f) const
      volatile noexcept {
    return static_cast<free_const_signature*>(f);
  }
};

template<class R, class Arg1, class... Args>
struct Sig<R(Arg1&, Args...)> {
  using signature = R(Arg1&, Args...);
  using const_signature = R(Arg1&, Args...) const;

  using free_signature = R(Arg1&, Args...);
  using free_const_signature = R(const Arg1&, Args...);

  template<class T>
  constexpr const_signature T::* operator()(const_signature T::* f) const
      volatile noexcept {
    return static_cast<const_signature T::*>(f);
  }

  template<class T>
  constexpr signature T::* operator()(signature T::* f) const noexcept {
    return static_cast<signature T::*>(f);
  }

  constexpr free_const_signature* operator()(free_const_signature* f) const
      volatile noexcept {
    return static_cast<free_const_signature*>(f);
  }

  constexpr free_signature* operator()(free_signature* f) const noexcept {
    return static_cast<free_signature*>(f);
  }
};

template<class R, class Arg1, class... Args>
struct Sig<R(Arg1&&, Args...)> {
  using signature = R(Arg1&&, Args...);
  using free_signature = R(Arg1&&, Args...);

  template<class T>
  constexpr signature T::* operator()(signature T::* f) const noexcept {
    return static_cast<signature T::*>(f);
  }

  constexpr free_signature* operator()(free_signature* f) const noexcept {
    return static_cast<free_signature*>(f);
  }
};
} // namespace detail

// TO DO
// Add specification of the signature for callable objects

template<class signature>
constexpr detail::Sig<signature> sig = {};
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

template<class R, class... Args>
struct SigOfImpl<R (*)(Args...), void> {
  using type = TL::List<R, Args...>;
};

template<class R, class... Args>
struct SigOfImpl<R (*)(Args...) noexcept, void> {
  using type = TL::List<R, Args...>;
};

template<class T, class R, class... Args>
struct SigOfImpl<R (T::*)(Args...), void> {
  using type = TL::List<R, Args...>;
};

template<class T, class R, class... Args>
struct SigOfImpl<R (T::*)(Args...) noexcept, void> {
  using type = TL::List<R, Args...>;
};

template<class T, class R, class... Args>
struct SigOfImpl<R (T::*)(Args...) const, void> {
  using type = TL::List<R, Args...>;
};

template<class T, class R, class... Args>
struct SigOfImpl<R (T::*)(Args...) const noexcept, void> {
  using type = TL::List<R, Args...>;
};

template<class F>
struct SigOfImpl<F, ForgetT<decltype(&F::operator())>> {
  using type = typename SigOfImpl<decltype(&F::operator())>::type;
};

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
// isFunction
//--------------------------------------------------------------------------------

namespace detail {
template<class T>
struct isFunctionImpl : Bool_t<false> {};

template<class R, class... Args>
struct isFunctionImpl<R(Args...)> : Bool_t<true> {};

template<class R, class... Args>
struct isFunctionImpl<R(Args...) noexcept> : Bool_t<true> {};

template<class R, class... Args>
struct isFunctionImpl<R (*)(Args...)> : Bool_t<true> {};

template<class R, class... Args>
struct isFunctionImpl<R (*)(Args...) noexcept> : Bool_t<true> {};
} // namespace detail

template<class T>
struct isFunction_t : detail::isFunctionImpl<std::remove_cv_t<T>> {};

template<class T>
constexpr bool isFunction = isFunction_t<T>::value;

template<class WT>
struct isFunction_w : isFunction_t<typename WT::type> {};

template<class WT>
constexpr bool isFunction_u = isFunction_w<WT>::value;

template<auto f>
struct isFunctionF_t : detail::isFunctionImpl<std::remove_cv_t<decltype(f)>> {};

template<auto f>
constexpr bool isFunctionF = isFunctionF_t<f>::value;

template<class WF>
struct isFunctionF_w : isFunctionF_t<WF::value> {};

template<class WF>
constexpr bool isFunctionF_u = isFunctionF_w<WF>::value;
//--------------------------------------------------------------------------------
// hasUniqueOperator
//--------------------------------------------------------------------------------

namespace detail {
template<class T, class Flag = void>
struct hasUniqueOperatorImpl : Bool_t<false> {};

template<class T>
struct hasUniqueOperatorImpl<T, ForgetT<decltype(&T::operator())>>
    : Bool_t<true> {};

} // namespace detail

template<class T>
struct hasUniqueOperator_t
    : detail::hasUniqueOperatorImpl<std::remove_cvref_t<T>> {};

template<class T>
constexpr bool hasUniqueOperator = hasUniqueOperator_t<T>::value;

template<class WT>
struct hasUniqueOperator_w : hasUniqueOperator_t<typename WT::type> {};

template<class WT>
constexpr bool hasUniqueOperator_u = hasUniqueOperator_w<WT>::value;

template<auto f>
struct hasUniqueOperatorF_t
    : hasUniqueOperator_t<std::remove_cv_t<decltype(f)>> {};

template<auto f>
constexpr bool hasUniqueOperatorF = hasUniqueOperatorF_t<f>::value;

template<class WF>
struct hasUniqueOperatorF_w : hasUniqueOperatorF_t<WF::value> {};

template<class WF>
constexpr bool hasUniqueOperatorF_u = hasUniqueOperatorF_w<WF>::value;
//--------------------------------------------------------------------------------
// hasUniqueOperator
//--------------------------------------------------------------------------------

namespace detail {
template<class T, class Flag = void>
struct hasDefaultOperatorImpl : Bool_t<false> {};

template<class T>
struct hasDefaultOperatorImpl<T, ForgetT<decltype(std::declval<T>()())>>
    : Bool_t<true> {};
} // namespace detail

template<class T>
struct hasDefaultOperator_t
    : detail::hasDefaultOperatorImpl<std::remove_cvref_t<T>> {};

template<class T>
constexpr bool hasDefaultOperator = hasDefaultOperator_t<T>::value;

template<class WT>
struct hasDefaultOperator_w : hasDefaultOperator_t<typename WT::type> {};

template<class WT>
constexpr bool hasDefaultOperator_u = hasDefaultOperator_w<WT>::value;

template<auto f>
struct hasDefaultOperatorF_t
    : hasDefaultOperator_t<std::remove_cv_t<decltype(f)>> {};

template<auto f>
constexpr bool hasDefaultOperatorF = hasDefaultOperatorF_t<f>::value;

template<class WF>
struct hasDefaultOperatorF_w : hasDefaultOperatorF_t<WF::value> {};

template<class WF>
constexpr bool hasDefaultOperatorF_u = hasDefaultOperatorF_w<WF>::value;
//--------------------------------------------------------------------------------
// isUniquelyCallable
//--------------------------------------------------------------------------------

template<class T>
struct isUniquelyCallable_t : Or_w<isFunction_t<T>, hasUniqueOperator_t<T>> {};

template<class T>
constexpr bool isUniquelyCallable = isUniquelyCallable_t<T>::value;

template<class WT>
struct isUniquelyCallable_w : isUniquelyCallable_t<typename WT::type> {};

template<class WT>
constexpr bool isUniquelyCallable_u = isUniquelyCallable_w<WT>::value;
} // namespace Fun
} // namespace ext
