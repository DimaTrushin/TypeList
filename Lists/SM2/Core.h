#pragma once

#include "../ValuesBasic.h"

namespace ext {
namespace SM2 {
namespace Core {
//------------------------------------------------------------------------------
// Trivial guard, action and factory: NoGuard, NoAction, NoFactory
//------------------------------------------------------------------------------

constexpr bool always_true() noexcept {
  return true;
}

using TGuard = decltype(&always_true);

constexpr void do_nothing() noexcept {
}

using TAction = decltype(&do_nothing);

using NoGuard = Values::Value_t<TGuard, always_true>;
using NoAction = Values::Value_t<TAction, do_nothing>;

// The factory of a state without one: the library builds the state by S{}.
struct NoFactory {};
//------------------------------------------------------------------------------
// Marks of a state: Initial, Final, Regular
//------------------------------------------------------------------------------

struct Initial;
struct Final;
struct Regular;
} // namespace Core
} // namespace SM2
} // namespace ext
