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
// Posted, Post (body in Queue.h)
//------------------------------------------------------------------------------

// Ok does not mean the event will be drained: a post into the empty sink of
// reset (I.6) also returns Ok. An endless post/drain ping-pong inside one
// level is not capacity overflow; same class of mistake as a cycle of
// anonymous edges.
enum class Posted { Ok, Overflow };

// Small object: void* to the queue and a writer per event (decision 61).
// The user takes Post<Es...>&; the type depends only on Es....
template<class... Es>
class Post;

template<class T>
constexpr bool isPost = false;

template<class... Es>
constexpr bool isPost<Post<Es...>> = true;

namespace detail {
// A buffer Post can write into. The node sees this concept, not Stack /
// Member / Heap (decision 39).
template<class Q>
concept isEventQueue = requires {
  typename Q::LocalTypes;
  requires Q::capacity > 0;
};
} // namespace detail
//------------------------------------------------------------------------------
// InitData
//------------------------------------------------------------------------------

template<class... Ts>
struct InitData : Values::Tuple<Ts...> {
  using Values::Tuple<Ts...>::Tuple;
};
} // namespace SM2
} // namespace ext
