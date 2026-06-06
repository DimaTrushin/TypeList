#pragma once

#include "SMCore.h"

namespace ext {
namespace SM {
namespace DSL {
//--------------------------------------------------------------------------------
// Aliases
//--------------------------------------------------------------------------------

using Logic::areSame2;
using Logic::areSame2_t;

using Logic::areSame;
using Logic::areSame_t;

using Logic::And;
using Logic::And_t;
using Logic::And_u;
using Logic::And_w;

using Logic::Or;
using Logic::Or_t;
using Logic::Or_u;
using Logic::Or_w;

using Logic::False;

using Values::Bool_t;
using Values::Value_t;

//--------------------------------------------------------------------------------
// DSL Description
//--------------------------------------------------------------------------------
// TO DO
// *state<S1> + event<E1> [Guard1] / Action1 = state<S2>;
// state<S1> + event<E1> [Guard1] / Action1 = state<S2>
// state<S2> <= *state<S1> + event<E1> [Guard1] / Action1;
// state<S1> >>= on_exit1
// state<S2> <<= on_entry1
//--------------------------------------------------------------------------------
// hasTrivialGuard, hasTrivialAction, hasTrivialGuardAction
//--------------------------------------------------------------------------------

template<class T>
constexpr bool hasTrivialGuard(T t) noexcept {
  return Core::areSameFunctions(t.guard, &Core::always_true);
}

template<class T>
constexpr bool hasTrivialAction(T t) noexcept {
  return Core::areSameFunctions(t.action, &Core::do_nothing);
}

template<class T>
constexpr bool hasTrivialGuardAction(T t) noexcept {
  return hasTrivialGuard(t) && hasTrivialAction(t);
}
//--------------------------------------------------------------------------------
// DSL Nodes:
// State, StateExit, StateEnter, StateEnterExit,
// StateEvent, StateEventGuard,
// Event, EventGuard, EventGuardAction,
// InternalEdge, Edge
//
// Public:
// state, event
//--------------------------------------------------------------------------------

template<class F, class S, class E, class G, class A, class T, class ST>
struct Edge {
  G guard;
  A action;
};

template<class F, class S>
struct State;
template<class F, class S, class E, class G, class A>
struct InternalEdge;

template<class E, class G, class A>
struct EventGuardAction {
  template<class T, class ST>
  constexpr Edge<void, void, E, G, A, T, ST>
  operator==(State<T, ST>) const noexcept {
    static_assert(False<E>, "Cannot define a transition without source!");
    return {guard, action};
  }
  G guard;
  A action;
};

template<class E, class G>
struct EventGuard {
  template<class A>
  constexpr EventGuardAction<E, G, A> operator/(A action) const noexcept;
  template<class T, class ST>
  constexpr Edge<void, void, E, G, Core::TAction, T, ST>
  operator==(State<T, ST>) const noexcept {
    static_assert(False<E>, "Cannot define a transition without source!");
    return {guard, Core::do_nothing};
  }
  G guard;
};

template<class F, class S, class E, class G>
struct StateEventGuard {
  template<class A>
  constexpr InternalEdge<F, S, E, G, A> operator/(A action) const noexcept;
  template<class T, class ST>
  constexpr Edge<F, S, E, G, Core::TAction, T, ST>
  operator==(State<T, ST>) const noexcept {
    return {guard, Core::do_nothing};
  }
  G guard;
};

template<class F, class S, class E>
struct StateEvent {
  template<class G>
  constexpr StateEventGuard<F, S, E, G> operator[](G guard) const noexcept {
    return {guard};
  }
  template<class A>
  constexpr InternalEdge<F, S, E, Core::TGuard, A>
  operator/(A action) const noexcept;
  template<class T, class ST>
  constexpr Edge<F, S, E, Core::TGuard, Core::TAction, T, ST>
  operator==(State<T, ST>) const noexcept {
    return {Core::always_true, Core::do_nothing};
  }
};

template<class E>
struct Event {
  template<class G>
  constexpr EventGuard<E, G> operator[](G guard) const noexcept {
    return {guard};
  }

  template<class A>
  constexpr EventGuardAction<E, Core::TGuard, A>
  operator/(A action) const noexcept;
  template<class T, class ST>
  constexpr Edge<void, void, E, Core::TGuard, Core::TAction, T, ST>
  operator==(State<T, ST>) const noexcept {
    static_assert(False<E>, "Cannot define a transition without source!");
    return {Core::always_true, Core::do_nothing};
  }
};

template<class E>
constexpr Event<E> event = {};

template<class F, class S, class En, class Ex>
struct StateEntryExit {
  En on_entry;
  Ex on_exit;
};

template<class F, class S, class Ex>
struct StateExit;

template<class F, class S, class En, class Ex>
constexpr StateEntryExit<F, S, En, Ex>
operator>>=(En on_entry, StateExit<F, S, Ex> s) noexcept;

template<class F, class S, class En>
struct StateEntry {
  template<class Ex>
  constexpr StateEntryExit<F, S, En, Ex>
  operator>>=(Ex on_exit) const noexcept {
    return {on_entry, on_exit};
  }
  En on_entry;
};

template<class F, class S, class En, class Ex>
constexpr StateEntryExit<F, S, En, Ex>
operator<<=(Ex on_exit, StateEntry<F, S, En> s) noexcept {
  return s >>= on_exit;
}

template<class F, class S, class Ex>
struct StateExit {
  template<class En>
  constexpr StateEntryExit<F, S, En, Ex>
  operator<<=(En on_entry) const noexcept {
    return on_entry >>= *this;
  }
  Ex on_exit;
};

template<class F, class S, class En, class Ex>
constexpr StateEntryExit<F, S, En, Ex>
operator>>=(En on_entry, StateExit<F, S, Ex> s) noexcept {
  return {on_entry, s.on_exit};
}

template<class F, class S>
struct State {
  constexpr State<F, Core::Initial> operator*() const noexcept {
    return State<F, Core::Initial>{};
  }
  constexpr State<F, Core::Final> operator!() const noexcept {
    return State<F, Core::Final>{};
  }

  template<class Ex, class = std::enable_if_t<
                         !areSame2<State<F, S>, std::remove_cv_t<Ex>>>>
  constexpr StateExit<F, S, Ex> operator>>=(Ex on_exit) const noexcept {
    return {on_exit};
  }

  template<class En, class = std::enable_if_t<
                         !areSame2<State<F, S>, std::remove_cv_t<En>>>>
  constexpr StateEntry<F, S, En> operator<<=(En on_entry) const noexcept {
    return on_entry >>= *this;
  }
  template<class E, class G, class A>
  constexpr InternalEdge<F, S, E, G, A>
  operator+(EventGuardAction<E, G, A> edg) const noexcept {
    return {edg.guard, edg.action};
  }

  template<class E, class G>
  constexpr StateEventGuard<F, S, E, G>
  operator+(EventGuard<E, G> eg) const noexcept {
    return {eg.guard};
  }

  template<class E>
  constexpr StateEvent<F, S, E> operator+(Event<E>) const noexcept {
    return StateEvent<F, S, E>{};
  }
  template<class G>
  constexpr StateEventGuard<F, S, void, G> operator[](G guard) const noexcept {
    return {guard};
  }
  template<class A>
  constexpr InternalEdge<F, S, void, Core::TGuard, A>
  operator/(A action) const noexcept;
  template<class T, class ST>

  constexpr Edge<F, S, void, Core::TGuard, Core::TAction, T, ST>
  operator==(State<T, ST>) const noexcept {
    static_assert(
        !areSame2<std::remove_cv_t<F>, std::remove_cv_t<T>>,
        "Cannot define anonymous transitions from a state to itself!");
    return {Core::always_true, Core::do_nothing};
  }
  template<class T, class ST>
  constexpr Edge<T, ST, void, Core::TGuard, Core::TAction, F, S>
  operator<=(State<T, ST> s) const noexcept {
    return s == *this;
  }
  template<class E>
  constexpr Edge<void, void, E, Core::TGuard, Core::TAction, F, S>
  operator<=(Event<E> s) const noexcept {
    return s == *this;
  }
  template<class T, class ST, class E>
  constexpr Edge<T, ST, E, Core::TGuard, Core::TAction, F, S>
  operator<=(StateEvent<T, ST, E> s) const noexcept {
    return s == *this;
  }
  template<class T, class ST, class E, class G>
  constexpr Edge<T, ST, E, G, Core::TAction, F, S>
  operator<=(StateEventGuard<T, ST, E, G> s) const noexcept {
    return s == *this;
  }
  template<class E, class G>
  constexpr Edge<void, void, E, G, Core::TAction, F, S>
  operator<=(EventGuard<E, G> s) const noexcept {
    return s == *this;
  }
  template<class E, class G, class A>
  constexpr Edge<void, void, E, G, A, F, S>
  operator<=(EventGuardAction<E, G, A> s) const noexcept {
    return s == *this;
  }
};

template<class F, class Status = Core::Regular>
constexpr State<F, Core::Regular> state = {};

template<class F, class S, class En,
         class = std::enable_if_t<!areSame2<State<F, S>, std::remove_cv_t<En>>>>
constexpr StateEntry<F, S, En> operator>>=(En on_entry, State<F, S>) noexcept {
  return {on_entry};
}

template<class F, class S, class Ex,
         class = std::enable_if_t<!areSame2<State<F, S>, std::remove_cv_t<Ex>>>>
constexpr StateExit<F, S, Ex> operator<<=(Ex on_exit, State<F, S> s) noexcept {
  return s >>= on_exit;
}

template<class F, class S, class E, class G, class A>
struct InternalEdge {
  constexpr InternalEdge(G guard, A action) : guard(guard), action(action) {
  }
  constexpr InternalEdge(Event<E>) {
    static_assert(False<E>, "Cannot define a transition without Source state!");
  }
  constexpr InternalEdge(StateEvent<F, S, E>)
      : guard(Core::always_true), action(Core::do_nothing) {
  }
  constexpr InternalEdge(StateEventGuard<F, S, E, G> seg)
      : guard(seg.guard), action(Core::do_nothing) {
  }
  constexpr InternalEdge(State<F, S>) {
    static_assert(
        False<F>,
        "Cannot define an anonymous transition from a state to itself!");
  }
  template<class T, class ST>
  constexpr Edge<F, S, E, G, A, T, ST> operator==(State<T, ST>) const noexcept {
    return {guard, action};
  }
  G guard;
  A action;
};

template<class F, class S, class E, class G, class A, class T, class ST>
Edge<T, ST, E, G, A, F, S> operator<=(State<F, S> s,
                                      InternalEdge<T, ST, E, G, A> edge) {
  return edge == s;
}

template<class E>
InternalEdge(Event<E>)
    -> InternalEdge<void, void, E, Core::TGuard, Core::TAction>;

template<class F, class S, class E>
InternalEdge(StateEvent<F, S, E>)
    -> InternalEdge<F, S, E, Core::TGuard, Core::TAction>;

template<class F, class S, class E, class G>
InternalEdge(StateEventGuard<F, S, E, G> seg)
    -> InternalEdge<F, S, E, G, Core::TAction>;

template<class F, class S>
InternalEdge(State<F, S>)
    -> InternalEdge<F, S, void, Core::TGuard, Core::TAction>;

template<class E, class G>
template<class A>
constexpr EventGuardAction<E, G, A>
EventGuard<E, G>::operator/(A action) const noexcept {
  return {guard, action};
}

template<class E>
template<class A>
constexpr EventGuardAction<E, Core::TGuard, A>
Event<E>::operator/(A action) const noexcept {
  return {Core::always_true, action};
}
template<class F, class S, class E>
template<class A>
constexpr InternalEdge<F, S, E, Core::TGuard, A>
StateEvent<F, S, E>::operator/(A action) const noexcept {
  return {Core::always_true, action};
}

template<class F, class S, class E, class G>
template<class A>
constexpr InternalEdge<F, S, E, G, A>
StateEventGuard<F, S, E, G>::operator/(A action) const noexcept {
  return {guard, action};
}

template<class F, class S>
template<class A>
constexpr InternalEdge<F, S, void, Core::TGuard, A>
State<F, S>::operator/(A action) const noexcept {
  return {Core::always_true, action};
}
//--------------------------------------------------------------------------------
// Node checks: isEdge, isInternalEdge, isAnyState
//--------------------------------------------------------------------------------

namespace detail {
template<class T>
struct isEdgeImpl : Bool_t<false> {};

template<class F, class S, class E, class G, class A, class T, class ST>
struct isEdgeImpl<Edge<F, S, E, G, A, T, ST>> : Bool_t<true> {};
} // namespace detail

template<class T>
struct isEdge_t : detail::isEdgeImpl<std::remove_cv_t<T>> {};

template<class T>
constexpr bool isEdge = isEdge_t<T>::value;

template<class WT>
struct isEdge_w : isEdge_t<typename WT::type> {};

template<class WT>
constexpr bool isEdge_u = isEdge_w<WT>::value;

namespace detail {
template<class T>
struct isInternalEdgeImpl : Bool_t<false> {};

template<class F, class S, class E, class G, class A>
struct isInternalEdgeImpl<InternalEdge<F, S, E, G, A>> : Bool_t<true> {};
} // namespace detail

template<class T>
struct isInternalEdge_t : detail::isInternalEdgeImpl<std::remove_cv_t<T>> {};

template<class T>
constexpr bool isInternalEdge = isInternalEdge_t<T>::value;

template<class WT>
struct isInternalEdge_w : isInternalEdge_t<typename WT::type> {};

template<class WT>
constexpr bool isInternalEdge_u = isInternalEdge_w<WT>::value;

template<class T>
struct isAnyEdge_t : Or_w<isEdge_t<T>, isInternalEdge_t<T>> {};

template<class T>
constexpr bool isAnyEdge = isAnyEdge_t<T>::value;

template<class WT>
struct isAnyEdge_w : isAnyEdge_w<typename WT::type> {};

template<class WT>
constexpr bool isAnyEdge_u = isAnyEdge_w<WT>::value;

namespace detail {
template<class T>
struct isStateImpl : Bool_t<false> {};

template<class F, class S>
struct isStateImpl<State<F, S>> : Bool_t<true> {};

template<class T>
struct isStateExitImpl : Bool_t<false> {};

template<class F, class S, class Ex>
struct isStateExitImpl<StateExit<F, S, Ex>> : Bool_t<true> {};

template<class T>
struct isStateEnterImpl : Bool_t<false> {};

template<class F, class S, class En>
struct isStateEnterImpl<StateEntry<F, S, En>> : Bool_t<true> {};

template<class T>
struct isStateEnterExit : Bool_t<false> {};

template<class F, class S, class En, class Ex>
struct isStateEnterExit<StateEntryExit<F, S, En, Ex>> : Bool_t<true> {};

template<class T>
struct isAnyStateImpl : Or_w<isStateImpl<T>, isStateExitImpl<T>,
                             isStateEnterImpl<T>, isStateEnterExit<T>> {};

} // namespace detail

template<class T>
struct isAnyState_t : detail::isAnyStateImpl<T> {};

template<class T>
constexpr bool isAnyState = isAnyState_t<T>::value;

template<class WT>
struct isAnyState_w : isAnyState_t<WT> {};

template<class WT>
constexpr bool isAnyState_u = isAnyState_w<WT>::value;
//--------------------------------------------------------------------------------
// Access State Node:
// State, Status, OnEnterType, OnEnter, OnExitType, OnExit
// Bind<T>:: is, isSame
//--------------------------------------------------------------------------------

namespace StateOp {
template<class Node>
using State = TL::At<Node, 1>;

template<class Node>
using Status = TL::At<Node, 2>;

template<class Node>
using OnEnterW = TL::At<Node, 0>;

template<class Node>
using OnEnterType = typename OnEnterW<Node>::value_type;

template<class Node>
constexpr auto OnEnter = OnEnterW<Node>::value;

template<class Node>
using OnExitW = TL::At<Node, 3>;

template<class Node>
using OnExitType = typename OnExitW<Node>::value_type;

template<class Node>
constexpr auto OnExit = OnExitW<Node>::value;

template<class T>
struct Bind {
  template<class Node>
  using is_t = Logic::areSame2_t<T, Status<Node>>;
  template<class Node>
  static constexpr bool is = is_t<Node>::value;

  template<class Node>
  using isSame_t = Logic::areSame2_t<T, State<Node>>;
  template<class Node>
  static constexpr bool isSame = isSame_t<Node>::value;
};

namespace detail {
// TO DO
// checks
template<class Node, bool isCorrect = TL::isList<Node>>
struct isOnEnterTrivialImpl {};

template<class Node>
struct isOnEnterTrivialImpl<Node, true>
    : Bool_t<Core::areSameFunctions(OnEnter<Node>, Core::do_nothing)> {};
} // namespace detail

template<class Node>
struct isOnEnterTrivial_t : detail::isOnEnterTrivialImpl<Node> {};

template<class Node>
constexpr bool isOnEnterTrivial = isOnEnterTrivial_t<Node>::value;

template<class WNode>
struct isOnEnterTrivial_w : isOnEnterTrivial_t<typename WNode::type> {};

template<class WNode>
constexpr bool isOnEnterTrivial_u = isOnEnterTrivial_w<WNode>::value;

namespace detail {
// TO DO
// checks
template<class Node, bool isCorrect = TL::isList<Node>>
struct isOnExitTrivialImpl {};

template<class Node>
struct isOnExitTrivialImpl<Node, true>
    : Bool_t<Core::areSameFunctions(OnExit<Node>, Core::do_nothing)> {};
} // namespace detail

template<class Node>
struct isOnExitTrivial_t : detail::isOnExitTrivialImpl<Node> {};

template<class Node>
constexpr bool isOnExitTrivial = isOnExitTrivial_t<Node>::value;

template<class WNode>
struct isOnExitTrivial_w : isOnExitTrivial_t<typename WNode::type> {};

template<class WNode>
constexpr bool isOnExitTrivial_u = isOnExitTrivial_w<WNode>::value;
} // namespace StateOp
//--------------------------------------------------------------------------------
// Access Edge Node:
// Source, SourceStatus, Event, GuardType, Guard, ActionType, Action,
// Target, TargetStatus
// Bind<T>:: isSource, isSourceSame, isTarget, isTargetSame
//--------------------------------------------------------------------------------

namespace EdgeOp {
template<class Edge>
using Source = TL::At<Edge, 0>;

template<class Edge>
using SourceStatus = TL::At<Edge, 1>;

template<class Edge>
using Event = TL::At<Edge, 2>;

template<class Edge>
using GuardW = TL::At<Edge, 3>;

template<class Edge>
using GuardType = typename GuardW<Edge>::value_type;

template<class Edge>
constexpr auto Guard = GuardW<Edge>::value;

template<class Edge>
using ActionW = TL::At<Edge, 4>;

template<class Edge>
using ActionType = typename ActionW<Edge>::value_type;

template<class Edge>
constexpr auto Action = ActionW<Edge>::value;

template<class Edge>
using Target = TL::At<Edge, 5>;

template<class Edge>
using TargetStatus = TL::At<Edge, 6>;

template<class T>
struct Bind {
  template<class Edge>
  using isSource_t = Logic::areSame2_t<T, std::remove_cv_t<SourceStatus<Edge>>>;
  template<class Edge>
  static constexpr bool isSource = isSource_t<Edge>::value;

  template<class Edge>
  using isSourceSame_t = Logic::areSame2_t<T, std::remove_cv_t<Source<Edge>>>;
  template<class Edge>
  static constexpr bool isSourceSame = isSourceSame_t<Edge>::value;

  template<class Edge>
  using isTarget_t = Logic::areSame2_t<T, std::remove_cv_t<TargetStatus<Edge>>>;
  template<class Edge>
  static constexpr bool isTarget = isTarget_t<Edge>::value;

  template<class Edge>
  using isTargetSame_t = Logic::areSame2_t<T, std::remove_cv_t<Target<Edge>>>;
  template<class Edge>
  static constexpr bool isTargetSame = isTargetSame_t<Edge>::value;
};
} // namespace EdgeOp
} // namespace DSL

using DSL::event;
using DSL::state;
} // namespace SM
} // namespace ext