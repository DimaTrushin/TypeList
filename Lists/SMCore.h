#pragma once

#include "Builtins.h"
#include "LContainers.h"
#include "ValuesBasic.h"

namespace ext {
namespace SM {
namespace Core {
//--------------------------------------------------------------------------------
// Trivial Guard and Action
//--------------------------------------------------------------------------------

constexpr bool always_true() noexcept {
  return true;
}

using TGuard = decltype(&always_true);

constexpr void do_nothing() noexcept {
}

using TAction = decltype(&do_nothing);

using NoAction = Values::Value_t<TAction, do_nothing>;
using NoGuard = Values::Value_t<TGuard, always_true>;
//--------------------------------------------------------------------------------
// Status
//--------------------------------------------------------------------------------

struct Initial;
struct Final;
struct Regular;

using StateStatusList = TL::List<Initial, Final, Regular>;
//--------------------------------------------------------------------------------
// StateRef
//--------------------------------------------------------------------------------

template<class S>
class StateRef {
public:
  constexpr explicit StateRef(S& state) noexcept
      : state_(EXT_ADDRESSOF(state)) {
  }

  constexpr S& get() const noexcept {
    return *state_;
  }

  constexpr S& operator*() const noexcept {
    return *state_;
  }

  constexpr S* operator->() const noexcept {
    return state_;
  }

private:
  S* state_;
};
} // namespace Core
//--------------------------------------------------------------------------------
// From, To
//--------------------------------------------------------------------------------

template<class S>
class From : public Core::StateRef<S> {
public:
  using Core::StateRef<S>::StateRef;
};

template<class S>
class To : public Core::StateRef<S> {
public:
  using Core::StateRef<S>::StateRef;
};

namespace Core {
template<class T>
constexpr bool isStateRef = false;

template<class S>
constexpr bool isStateRef<From<S>> = true;

template<class S>
constexpr bool isStateRef<To<S>> = true;

template<class T>
struct isNotStateRef_t : Values::Bool_t<!isStateRef<T>> {};
} // namespace Core
} // namespace SM
} // namespace ext
