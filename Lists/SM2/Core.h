#pragma once

#include "../Tuple.h"
#include "../ValuesBasic.h"

namespace ext {
namespace SM2 {
namespace Core {
//------------------------------------------------------------------------------
// Trivial functions: NoGuard, NoAction, NoFactory, NoInit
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

// The initializer of the data where there is none: an explicit value of
// exactly the type of a datum becomes that datum, the other data are built
// by T{}. A region without an initializer gets no explicit values.
struct NoInit {};
//------------------------------------------------------------------------------
// Marks of a state: Initial, Final, Regular
//------------------------------------------------------------------------------

struct Initial;
struct Final;
struct Regular;
} // namespace Core
//------------------------------------------------------------------------------
// isDescription, StateRef
//------------------------------------------------------------------------------

namespace detail {
template<class D>
concept isDescription = requires { typename D::MachineSpec; };
} // namespace detail

template<class D>
class StateRef;
//------------------------------------------------------------------------------
// InitData
//------------------------------------------------------------------------------

template<class... Ts>
struct InitData : Values::Tuple<Ts...> {
  using Values::Tuple<Ts...>::Tuple;
};
} // namespace SM2
} // namespace ext
