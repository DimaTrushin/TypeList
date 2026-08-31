#pragma once

#include "LContainers.h"
#include "Logic.h"

namespace ext {
namespace SM {
namespace Core {
//--------------------------------------------------------------------------------
// Aliases
//--------------------------------------------------------------------------------

using Logic::areSame2;
using Logic::areSame2_t;

using Logic::areSame;
using Logic::areSame_t;

using Values::Bool_t;
using Values::Value_t;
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

using NoAction = Value_t<TAction, do_nothing>;
using NoGuard = Value_t<TGuard, always_true>;

// TO DO
// Move to the same spot where areSame2/areSame are located
template<class A, class B>
constexpr std::enable_if_t<!areSame2<A, B>, bool> areSameFunctions(A,
                                                                   B) noexcept {
  return false;
}

template<class A>
constexpr bool areSameFunctions(A f, A g) noexcept {
  return f == g;
}
//--------------------------------------------------------------------------------
// Status
//--------------------------------------------------------------------------------

struct Initial;
struct Final;
struct Regular;

using StateStatusList = TL::List<Initial, Final, Regular>;
} // namespace Core
} // namespace SM
} // namespace ext
