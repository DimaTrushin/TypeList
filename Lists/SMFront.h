#pragma once

#include "SMCore.h"

#include "Signature.h"
#include "TListBasic.h"

#include <bit>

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

using Logic::IfElse;
using Logic::IfElse_t;
using Logic::IfElse_u;
using Logic::IfElse_v;
using Logic::IfElse_w;

using Logic::False;

using Values::Bool_t;
using Values::Value_t;

//--------------------------------------------------------------------------------
// DSL Description
//--------------------------------------------------------------------------------
// Example of Syntax:
// *state<S1> + event<Event> [Guard] / Action == state<S2>
// state<S1> + event<Event> [Guard] == !state<S2>
// state<S2> <= state<S1> [Guard] / Action
// *state<S1> >>= on_exit
// &state<S2> <<= on_entry

// Transition table is constructed using SM::transition function as follows:
// struct SmTable {
//   constexpr auto operator()() const noexcept {
//     return transition(Entry1, Entry2, Entry3, ... );
//   }
// };
// The operator of the struct MUST be constexpr! Entry fields describing the
// transition table MUST be presented in a comma separated list.

// The following entry operations are allowed.
// (I) One node operations:
// 1) Set initial state:
// *state<S1>
// can be used as a separate entry as well as a part of a different entry.
// There MUST be exactly ONE initial state.
//
// 2) Set final (terminal) state:
// !state<S1>
// can be used as a separate entry as well as a part of a different entry.
//
// 3) Set additional entry point to start from:
// &state<S1>
// TBA
//
// The State Machine uses types of the arguments to automatically deliver
// the data for the arguments of all actions. The State Machine does not
// distinguish between types: S, S&, const S, const S&. Each action MUST
// be a function with distinct arguments (up to std::remove_cvrev) otherwise
// the delivery mechanism will not work.
//
// Each guard and action (also on_entry and on_exit) MUST be a function, a
// function pointer, a capture-less lambda or a function object with one
// non-template const operator(); a guard MUST return bool. A function object
// is a template argument of the table, so it MAY hold constants in public
// members (event<E>[Above{5}]) but MUST be a structural type that is
// constexpr value-initializable or trivially copyable without pointers.
// Pointers to members, generic lambdas, lambdas with captures, function
// objects with private or mutable members and overloaded functions are
// rejected where they enter the table.
//
// (II) Entry/Exit actions.
// 1) Set on_entry action.
// There are two different forms:
//   state<S1> <<= on_entry
//   on_entry >>= state<S1>
// Any action taking S1 (and probably other data) is allowed.
// The same action can be specified several times provided it is
// exactly the same function in each case.
//
// 2) Set on_exit action.
// There are two different forms:
//   state<S1> >>= on_exit
//   on_exit <<= state<S1>
// Any action taking S1 (and probably other data) is allowed.
// The same action can be specified several times provided it is
// exactly the same function in each case.
//
// (II) Set transition:
// 1) There are two different forms:
//   *state<S1> + event<Event> [Guard] / Action == state<S2>
//   state<S2> <= *state<S1> + event<Event> [Guard] / Action
// The order of execution:
// (before) State Machine is in the state S<1>
// (execute)
//   a) check Guard(S1, Event)
//       if false: return false and stop
//       if true: proceed
//   b) create S2
//   c) on_exit(S1)
//   d) Action(S1, S2, Event)
//   e) on_entry(S2)
//   f) replace S1 by S2 and return true
// (after) State Machine is either still in S<1> or transfered to S<2>
// The guard sees only S1.
// A self-loop S1 -> S1 creates a new S1: its action MUST take From<S1>&
// (the old object) and To<S1>& (the new one) instead of S1&. From and To
// are allowed nowhere else.
//
// 2) Allowed short forms:
//   state<S1> + event<Event> [Guard] == state<S2>
//   state<S1> + event<Event> / Action == state<S2>
//   state<S1> + event<Event>  == state<S2>
//   state<S1> [Guard] / Action == state<S2>
//   state<S1> [Guard]  == state<S2>
//   state<S1> / Action == state<S2>
// If a Guard is skipped then it says always true. If the Action is skipped
// then it does nothing.
//
// 3) Internal transitions. If a self transition S<1> -> S<1> is an internal
// transition, then it does not trigger on_entry and on_exit actions.
// To specify the internal transition you need to avoid setting the target:
//   state<S1> + event<Event> [Guard] / Action
//   state<S1> + event<Event> / Action
//   state<S1> [Guard] / Action
// Internal transitions without actins do not make any sense (State Machine
// is deterministic, if Guard fires once it will keep firing till eternaty).
//
// 4) Transitions without an Event are called Anonymous transitions. They
// are tried right after the State Machine enters a state (by start() or by
// an external transition, also a self-loop), not after an internal one:
//   state<S1>[Guard] / Action == state<S2>
//   state<S1>[Guard] == state<S2>
//   state<S1> / Action == state<S2>
//   state<S1>[Guard] / Action
//   state<S1> / Action
//   state<S1>[Guard] == state<S1>
// The first enabled one in table order fires. The chain goes on while each
// step enters a state; an anonymous internal transition ends it. A
// self-loop without a Guard is prohibited because it would fire forever,
// and so are cycles of anonymous transitions through other states.
//
// The State Machine can be created as follows:
//   using SM1 = SM::StateMachine<SmTable>;
//   SM1 sm;
//
// Each State Machine has an additional Idle state. Each State Machine is
// created in the Idle state. It does not react to events in Idle or final
// (terminal) states. You should start it manually
//   sm.start();
//
// Event handling
//   bool res = sm.process(E<0>);
// The result is true if the event was accepted and Machine made a transition
// (probably followed by several anonymous ones). The result is false
// if the event was not accepted and Machine did not make any actions.
//
//--------------------------------------------------------------------------------
// Guard and action checks:
// RejectedFunction, GuardFunction, ActionFunction, hasRejectedFunction
//--------------------------------------------------------------------------------

// Replaces a rejected guard or action in the node types, so that the table
// adds no errors: the State Machine does not evaluate a table with it (clang
// cannot after the failed check) and has no transitions. Its type is not
// TGuard, so that the edge does not count as unguarded.
struct RejectedFunction {
  constexpr bool operator()() const noexcept {
    return false;
  }
};

enum class FunctionRole { Guard, Action };

enum class FunctionShape {
  Valid,
  MemberPointer,
  NoUniqueSignature,
  NotTemplateArgument,
  NonConstCall,
  NonBoolGuard
};

namespace detail {
template<class Callee, class... Params>
concept isCallableAs = requires(Callee f, Params&&... params) {
  f(static_cast<Params&&>(params)...);
};

template<class T, T>
struct ValueProbe {};

template<class T>
struct ZeroBytes {
  unsigned char bytes[sizeof(T)];
};

// g++ checks the type of a template argument only on a value: a constant of
// T is made by T{} or, if T is trivially copyable, from zero bytes. A lambda
// with captures has no default constructor, is not an aggregate and is not
// copy assignable; g++ accepts it as a template argument.
template<class T>
concept isValueInitArgument = requires { typename ValueProbe<T, T{}>; };

template<class T>
concept mayBeLambdaWithCaptures =
    !std::is_aggregate_v<T> && !std::is_copy_assignable_v<T>;

template<class T>
concept isZeroBytesArgument =
    std::is_trivially_copyable_v<T> && !mayBeLambdaWithCaptures<T> &&
    requires { typename ValueProbe<T, std::bit_cast<T>(ZeroBytes<T>{})>; };

template<class T>
concept isTemplateArgument = isValueInitArgument<T> || isZeroBytesArgument<T>;

template<class F, class Params>
struct isNonConstCall_t;

template<class F, template<class...> class List, class... Params>
struct isNonConstCall_t<F, List<Params...>>
    : Bool_t<!isCallableAs<const F&, Params...> &&
             isCallableAs<F&, Params...>> {};

template<FunctionRole role, class F>
consteval FunctionShape shapeOf() {
  if constexpr (std::is_member_pointer_v<F>)
    return FunctionShape::MemberPointer;
  else if constexpr (!Fun::hasUniqueCallSignature<F>)
    return FunctionShape::NoUniqueSignature;
  else if constexpr (std::is_class_v<F> && !isTemplateArgument<F>)
    return FunctionShape::NotTemplateArgument;
  else if constexpr (std::is_class_v<F> &&
                     isNonConstCall_t<F, Fun::ArgsOf<F>>::value)
    return FunctionShape::NonConstCall;
  else if constexpr (role == FunctionRole::Guard &&
                     !areSame2<std::remove_cv_t<Fun::ReturnOf<F>>, bool>)
    return FunctionShape::NonBoolGuard;
  else
    return FunctionShape::Valid;
}
} // namespace detail

template<FunctionShape shape>
struct CheckFunctionShape_t {
  static_assert(shape != FunctionShape::MemberPointer,
                "A guard or action MUST NOT be a pointer to member: call the "
                "member function from a function or a lambda!");
  static_assert(shape != FunctionShape::NoUniqueSignature,
                "A guard or action MUST be a function, a capture-less lambda "
                "or a function object with one non-template operator()!");
  static_assert(shape != FunctionShape::NotTemplateArgument,
                "A function object used as a guard or action MUST be usable "
                "as a template argument: no lambda captures and only public "
                "members!");
  static_assert(shape != FunctionShape::NonConstCall,
                "The operator() of a function object used as a guard or "
                "action MUST be const!");
  static_assert(shape != FunctionShape::NonBoolGuard,
                "A guard MUST return bool!");
  using type = TL::List<>;
};

// The type and the value stored for the guard or action f of the DSL: f
// itself, or RejectedFunction after a failed check.
template<FunctionRole role, class F>
struct FunctionCheck {
  static constexpr FunctionShape shape = detail::shapeOf<role, F>();
  static constexpr bool isValid = shape == FunctionShape::Valid;
  using type = IfElse<isValid, F, RejectedFunction>;

  static constexpr type pick(F f) noexcept {
    static_assert(TL::isList<typename CheckFunctionShape_t<shape>::type>);
    if constexpr (isValid)
      return f;
    else
      return RejectedFunction{};
  }
};

template<class G>
using GuardFunction = FunctionCheck<FunctionRole::Guard, G>;

template<class G>
using CheckedGuard = typename GuardFunction<G>::type;

template<class A>
using ActionFunction = FunctionCheck<FunctionRole::Action, A>;

template<class A>
using CheckedAction = typename ActionFunction<A>::type;

namespace detail {
template<class Node>
struct holdsRejectedFunction_t : Bool_t<false> {};

template<template<class...> class Node, class... Args>
struct holdsRejectedFunction_t<Node<Args...>>
    : Bool_t<(EXT_IS_SAME(Args, RejectedFunction) || ...)> {};
} // namespace detail

// Whether the result type of a table, a Tuple of nodes, holds a rejected
// guard or action.
template<class Table>
struct hasRejectedFunction_t : Bool_t<false> {};

template<template<class...> class Tuple, class... Nodes>
struct hasRejectedFunction_t<Tuple<Nodes...>>
    : Bool_t<(detail::holdsRejectedFunction_t<Nodes>::value || ...)> {};

template<class Table>
constexpr bool hasRejectedFunction = hasRejectedFunction_t<Table>::value;
//--------------------------------------------------------------------------------
// DSL Nodes:
// State, StateExit, StateEntry, StateEntryExit,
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
  constexpr EventGuardAction<E, G, CheckedAction<A>>
  operator/(A action) const noexcept;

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
  constexpr InternalEdge<F, S, E, G, CheckedAction<A>>
  operator/(A action) const noexcept;

  template<class T, class ST>
  constexpr Edge<F, S, E, G, Core::TAction, T, ST>
  operator==(State<T, ST>) const noexcept {
    return {guard, Core::do_nothing};
  }
  G guard;
};

template<class F, class S, class E>
struct StateEvent {
  template<class T, class ST>
  constexpr Edge<F, S, E, Core::TGuard, Core::TAction, T, ST>
  operator==(State<T, ST>) const noexcept {
    return {Core::always_true, Core::do_nothing};
  }
};

template<class E>
struct Event {
  template<class G>
  constexpr EventGuard<E, CheckedGuard<G>> operator[](G guard) const noexcept {
    return {GuardFunction<G>::pick(guard)};
  }

  template<class A>
  constexpr EventGuardAction<E, Core::TGuard, CheckedAction<A>>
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
constexpr StateEntryExit<F, S, CheckedAction<En>, Ex>
operator>>=(En on_entry, StateExit<F, S, Ex> s) noexcept;

template<class F, class S, class En>
struct StateEntry {
  template<class Ex>
  constexpr StateEntryExit<F, S, En, CheckedAction<Ex>>
  operator>>=(Ex on_exit) const noexcept {
    return {on_entry, ActionFunction<Ex>::pick(on_exit)};
  }
  En on_entry;
};

template<class F, class S, class En, class Ex>
constexpr StateEntryExit<F, S, En, CheckedAction<Ex>>
operator<<=(Ex on_exit, StateEntry<F, S, En> s) noexcept {
  return s >>= on_exit;
}

template<class F, class S, class Ex>
struct StateExit {
  template<class En>
  constexpr StateEntryExit<F, S, CheckedAction<En>, Ex>
  operator<<=(En on_entry) const noexcept {
    return on_entry >>= *this;
  }
  Ex on_exit;
};

template<class F, class S, class En, class Ex>
constexpr StateEntryExit<F, S, CheckedAction<En>, Ex>
operator>>=(En on_entry, StateExit<F, S, Ex> s) noexcept {
  return {ActionFunction<En>::pick(on_entry), s.on_exit};
}

template<class F, class S>
struct State {
  constexpr State<F, Core::Initial> operator*() const noexcept {
    return State<F, Core::Initial>{};
  }

  constexpr State<F, Core::Final> operator!() const noexcept {
    return State<F, Core::Final>{};
  }

  template<class Ex>
    requires(!areSame2<State<F, S>, std::remove_cv_t<Ex>>)
  constexpr StateExit<F, S, CheckedAction<Ex>>
  operator>>=(Ex on_exit) const noexcept {
    return {ActionFunction<Ex>::pick(on_exit)};
  }

  template<class En>
    requires(!areSame2<State<F, S>, std::remove_cv_t<En>>)
  constexpr StateEntry<F, S, CheckedAction<En>>
  operator<<=(En on_entry) const noexcept {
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
  constexpr StateEventGuard<F, S, void, CheckedGuard<G>>
  operator[](G guard) const noexcept {
    return {GuardFunction<G>::pick(guard)};
  }

  template<class A>
  constexpr InternalEdge<F, S, void, Core::TGuard, CheckedAction<A>>
  operator/(A action) const noexcept;

  template<class T, class ST>
  constexpr Edge<F, S, void, Core::TGuard, Core::TAction, T, ST>
  operator==(State<T, ST>) const noexcept {
    static_assert(
        !areSame2<std::remove_cv_t<F>, std::remove_cv_t<T>>,
        "Cannot define unguarded anonymous transitions from a state to "
        "itself!");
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

template<class F>
constexpr State<F, Core::Regular> state = {};

template<class F, class S, class En>
  requires(!areSame2<State<F, S>, std::remove_cv_t<En>>)
constexpr StateEntry<F, S, CheckedAction<En>>
operator>>=(En on_entry, State<F, S>) noexcept {
  return {ActionFunction<En>::pick(on_entry)};
}

template<class F, class S, class Ex>
  requires(!areSame2<State<F, S>, std::remove_cv_t<Ex>>)
constexpr StateExit<F, S, CheckedAction<Ex>>
operator<<=(Ex on_exit, State<F, S> s) noexcept {
  return s >>= on_exit;
}

template<class F, class S, class E, class G, class A>
struct InternalEdge {
  constexpr InternalEdge(G guard, A action) : guard(guard), action(action) {
  }
  constexpr InternalEdge(Event<E>) {
    static_assert(False<E>, "Cannot define a transition without Source state!");
  }
  constexpr InternalEdge(StateEvent<F, S, E>) {
    static_assert(False<E>,
                  "Cannot define an internal transition without action!");
  }
  constexpr InternalEdge(StateEventGuard<F, S, E, G>) {
    static_assert(False<E>,
                  "Cannot define an internal transition without action!");
  }
  constexpr InternalEdge(State<F, S>) {
    static_assert(False<F>,
                  "Cannot define an internal transition without action!");
  }
  template<class T, class ST>
  constexpr Edge<F, S, E, G, A, T, ST> operator==(State<T, ST>) const noexcept {
    static_assert(!(areSame2<E, void> && areSame2<G, Core::TGuard> &&
                    areSame2<std::remove_cv_t<F>, std::remove_cv_t<T>>),
                  "Cannot define unguarded anonymous transitions from a state "
                  "to itself!");
    return {guard, action};
  }
  G guard;
  A action;
};

template<class F, class S, class E, class G, class A, class T, class ST>
constexpr Edge<T, ST, E, G, A, F, S>
operator<=(State<F, S> s, InternalEdge<T, ST, E, G, A> edge) noexcept {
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
constexpr EventGuardAction<E, G, CheckedAction<A>>
EventGuard<E, G>::operator/(A action) const noexcept {
  return {guard, ActionFunction<A>::pick(action)};
}

template<class E>
template<class A>
constexpr EventGuardAction<E, Core::TGuard, CheckedAction<A>>
Event<E>::operator/(A action) const noexcept {
  return {Core::always_true, ActionFunction<A>::pick(action)};
}

// template<class F, class S, class E>
// template<class A>
// constexpr InternalEdge<F, S, E, Core::TGuard, A>
// StateEvent<F, S, E>::operator/(A action) const noexcept {
//   return {Core::always_true, action};
// }

template<class F, class S, class E, class G>
template<class A>
constexpr InternalEdge<F, S, E, G, CheckedAction<A>>
StateEventGuard<F, S, E, G>::operator/(A action) const noexcept {
  return {guard, ActionFunction<A>::pick(action)};
}

template<class F, class S>
template<class A>
constexpr InternalEdge<F, S, void, Core::TGuard, CheckedAction<A>>
State<F, S>::operator/(A action) const noexcept {
  return {Core::always_true, ActionFunction<A>::pick(action)};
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
struct isAnyEdge_w : isAnyEdge_t<typename WT::type> {};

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
struct isStateEntryImpl : Bool_t<false> {};

template<class F, class S, class En>
struct isStateEntryImpl<StateEntry<F, S, En>> : Bool_t<true> {};

template<class T>
struct isStateEntryExitImpl : Bool_t<false> {};

template<class F, class S, class En, class Ex>
struct isStateEntryExitImpl<StateEntryExit<F, S, En, Ex>> : Bool_t<true> {};

template<class T>
struct isAnyStateImpl : Or_w<isStateImpl<T>, isStateExitImpl<T>,
                             isStateEntryImpl<T>, isStateEntryExitImpl<T>> {};

} // namespace detail

template<class T>
struct isAnyState_t : detail::isAnyStateImpl<std::remove_cv_t<T>> {};

template<class T>
constexpr bool isAnyState = isAnyState_t<T>::value;

template<class WT>
struct isAnyState_w : isAnyState_t<typename WT::type> {};

template<class WT>
constexpr bool isAnyState_u = isAnyState_w<WT>::value;
//--------------------------------------------------------------------------------
// Access State Node:
// State, Status, OnEntryType, OnEntry, OnExitType, OnExit
// Bind<T>:: is, isSame
//--------------------------------------------------------------------------------

namespace StateOp {
template<class Node>
using State = TL::fast::At<Node, 1>;

template<class Node>
using Status = TL::fast::At<Node, 2>;

template<class Node>
using OnEntryW = TL::fast::At<Node, 0>;

template<class Node>
using OnEntryType = typename OnEntryW<Node>::value_type;

template<class Node>
constexpr auto OnEntry = OnEntryW<Node>::value;

template<class Node>
using OnExitW = TL::fast::At<Node, 3>;

template<class Node>
using OnExitType = typename OnExitW<Node>::value_type;

template<class Node>
constexpr auto OnExit = OnExitW<Node>::value;

template<class T>
struct Bind {
  template<class Node>
  using is_t = areSame2_t<T, Status<Node>>;
  template<class Node>
  static constexpr bool is = is_t<Node>::value;

  template<class Node>
  using isSame_t = areSame2_t<T, State<Node>>;
  template<class Node>
  static constexpr bool isSame = isSame_t<Node>::value;
};

namespace detail {
// TO DO
// checks
template<class Node, bool isCorrect = TL::fast::isList<Node>>
struct isOnEntryTrivialImpl {};

template<class Node>
struct isOnEntryTrivialImpl<Node, true>
    : areSame2_t<OnEntryW<Node>, Core::NoAction> {};
} // namespace detail

template<class Node>
struct isOnEntryTrivial_t
    : detail::isOnEntryTrivialImpl<std::remove_cv_t<Node>> {};

template<class Node>
constexpr bool isOnEntryTrivial = isOnEntryTrivial_t<Node>::value;

template<class WNode>
struct isOnEntryTrivial_w : isOnEntryTrivial_t<typename WNode::type> {};

template<class WNode>
constexpr bool isOnEntryTrivial_u = isOnEntryTrivial_w<WNode>::value;

namespace detail {
// TO DO
// checks
template<class Node, bool isCorrect = TL::fast::isList<Node>>
struct isOnExitTrivialImpl {};

template<class Node>
struct isOnExitTrivialImpl<Node, true>
    : areSame2_t<OnExitW<Node>, Core::NoAction> {};
} // namespace detail

template<class Node>
struct isOnExitTrivial_t : detail::isOnExitTrivialImpl<std::remove_cv_t<Node>> {
};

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
using Source = TL::fast::At<Edge, 0>;

template<class Edge>
using SourceStatus = TL::fast::At<Edge, 1>;

template<class Edge>
using Event = TL::fast::At<Edge, 2>;

template<class Edge>
using GuardW = TL::fast::At<Edge, 3>;

template<class Edge>
using GuardType = typename GuardW<Edge>::value_type;

template<class Edge>
constexpr auto Guard = GuardW<Edge>::value;

template<class Edge>
using ActionW = TL::fast::At<Edge, 4>;

template<class Edge>
using ActionType = typename ActionW<Edge>::value_type;

template<class Edge>
constexpr auto Action = ActionW<Edge>::value;

template<class Edge>
using Target = IfElse<areSame2<TL::fast::At<Edge, 5>, void>, Source<Edge>,
                      TL::fast::At<Edge, 5>>;

template<class Edge>
using TargetStatus = TL::fast::At<Edge, 6>;

template<class Edge>
struct isInternal_t : areSame2_t<TL::fast::At<Edge, 5>, void> {};

template<class Edge>
constexpr bool isInternal = isInternal_t<Edge>::value;

template<class Edge>
constexpr bool isAnonymous = areSame2<Event<Edge>, void>;

template<class Edge>
struct isAnonymous_t : Bool_t<isAnonymous<Edge>> {};

template<class T>
struct Bind {
  template<class Edge>
  using isSource_t = areSame2_t<T, std::remove_cv_t<SourceStatus<Edge>>>;
  template<class Edge>
  static constexpr bool isSource = isSource_t<Edge>::value;

  template<class Edge>
  using isSourceSame_t = areSame2_t<T, std::remove_cv_t<Source<Edge>>>;
  template<class Edge>
  static constexpr bool isSourceSame = isSourceSame_t<Edge>::value;

  template<class Edge>
  using isTarget_t = areSame2_t<T, std::remove_cv_t<TargetStatus<Edge>>>;
  template<class Edge>
  static constexpr bool isTarget = isTarget_t<Edge>::value;

  template<class Edge>
  using isTargetSame_t = areSame2_t<T, std::remove_cv_t<Target<Edge>>>;
  template<class Edge>
  static constexpr bool isTargetSame = isTargetSame_t<Edge>::value;
};
} // namespace EdgeOp
} // namespace DSL

using DSL::event;
using DSL::state;
} // namespace SM
} // namespace ext
