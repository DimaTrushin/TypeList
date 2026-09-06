#pragma once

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
} // namespace Core
} // namespace SM
} // namespace ext
