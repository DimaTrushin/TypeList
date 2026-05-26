#pragma once
#include "Logic.h"
#include "TListBasic.h"

namespace ext {
namespace Fun {
//--------------------------------------------------------------------------------
// sig
//--------------------------------------------------------------------------------

namespace detail {
template<class signature>
struct Sig {
  static_assert(Logic::False<signature>,
                "The template argument of sig MUST be a correct signature of "
                "the form R(Args...) or R(Args...) const!");
};

template<class R, class... Args>
struct Sig<R(Args...) const> {
  using consnt_signature = R(Args...) const;

  template<class T>
  constexpr consnt_signature T::*
  operator()(consnt_signature T::*f) const noexcept {
    return static_cast<consnt_signature T::*>(f);
  }
};

template<class R, class... Args>
struct Sig<R(Args...)> {
  using signature = R(Args...);
  using const_signature = R(Args...) const;

  template<class T>
  constexpr const_signature T::*operator()(const_signature T::*f) const
      volatile noexcept {
    return static_cast<const_signature T::*>(f);
  }

  template<class T>
  constexpr signature T::*operator()(signature T::*f) const noexcept {
    return static_cast<signature T::*>(f);
  }
};

template<class R, class Arg1, class... Args>
struct Sig<R(const Arg1*, Args...)> {
  using const_signature = R(const Arg1*, Args...) const;
  using free_const_signature = R(const Arg1*, Args...);

  template<class T>
  constexpr const_signature T::*
  operator()(const_signature T::*f) const noexcept {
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
  constexpr const_signature T::*operator()(const_signature T::*f) const
      volatile noexcept {
    return static_cast<const_signature T::*>(f);
  }

  template<class T>
  constexpr signature T::*operator()(signature T::*f) const noexcept {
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
  operator()(const_signature T::*f) const noexcept {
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
  constexpr const_signature T::*operator()(const_signature T::*f) const
      volatile noexcept {
    return static_cast<const_signature T::*>(f);
  }

  template<class T>
  constexpr signature T::*operator()(signature T::*f) const noexcept {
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
  constexpr signature T::*operator()(signature T::*f) const noexcept {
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
      Logic::False<F>,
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
struct SigOfImpl<F, Values::ForgetV<&F::operator()>> {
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
struct ReturnOf_t : TL::Front_t<SigOf<F>> {};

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
struct ArgsOf_t : TL::PopFront_t<SigOf<F>> {};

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
} // namespace Fun
} // namespace ext