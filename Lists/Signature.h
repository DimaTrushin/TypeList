#pragma once
#include "Logic.h"

namespace ext {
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

template<class signature>
constexpr detail::Sig<signature> sig = {};
} // namespace ext