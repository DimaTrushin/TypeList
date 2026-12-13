#pragma once

#include "Core.h"

#include "../Signature.h"
#include "../Tuple.h"

#include <bit>
#include <type_traits>

namespace ext {
namespace SM2 {
namespace DSL {
//------------------------------------------------------------------------------
// Aliases
//------------------------------------------------------------------------------

using Logic::False;

using Values::Bool_t;
//------------------------------------------------------------------------------
// DSL Description
//------------------------------------------------------------------------------
// A transition table is a class whose constexpr operator()() returns
// transition(entries...). The entries:
//   *state<A> + event<E> [guard] / action == state<B>   an edge
//   state<B> <= *state<A> + event<E> [guard] / action   the same edge
//   state<A> [guard] / action == state<B>               an anonymous edge
//   state<A> + event<E> [guard] / action                an internal edge
//   state<A> <<= on_entry, on_entry >>= state<A>        on_entry of A
//   state<A> >>= on_exit, on_exit <<= state<A>          on_exit of A
//   on_entry >>= state<A> >>= on_exit                   both
//   *state<A>, !state<A>                                A initial, final
//   state<A>(make_a)                                    the factory of A
//   init(f)                                             the initializer
// The guard and the action of an edge MAY be omitted. The unary * binds
// weaker than [] and than a call: (*state<A>)[guard] / action == state<B>.
//
// state<B>(make_b) is B with the factory that builds it: in the target of an
// edge it builds B on that edge, on the initial marker *state<B>(make_b) at
// the start, and in an entry of its own at every other entry into B. The
// source of an edge MUST NOT carry a factory, except on the initial marker.
//
// init(f) builds the data of the machine of the table. A region table is a
// class whose operator()() returns parallel(entries...) of region<R> or
// region<R>(init_r), the region R with the initializer of its values, and
// init(f): parallel(region<Sound>, region<Light>(init_light), init(f)).
//
// What names a type is a variable (state<A>, event<E>, region<R>), what
// takes values is a call (transition(...), parallel(...), init(f)).
//
// A guard, action, factory or initializer MUST be a function, a function
// pointer, a capture-less lambda or a function object with one non-template
// const operator(); a guard MUST return bool. A function object is a template
// argument of the table, so it MAY hold constants in public members
// (event<E>[Above{5}]) but MUST be a structural type that is constexpr
// value-initializable or trivially copyable without pointers. Pointers to
// members, generic lambdas, lambdas with captures, function objects with
// private or mutable members and overloaded functions are rejected where
// they enter the table.
//------------------------------------------------------------------------------
// Checks of the functions:
// Rejected, FunctionCheck, CheckedGuard, CheckedAction, CheckedFactory,
// CheckedInit
//------------------------------------------------------------------------------

// Replaces a function or an entry that failed a check of the DSL,
// so that the table adds no errors: Table<T> does not evaluate a table that
// holds it (clang cannot after the failed check). Its type is not TGuard, so
// that an edge with a rejected guard does not count as unguarded.
struct Rejected {};

enum class FunctionRole { Guard, Action, Factory, Initializer };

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
                     !EXT_IS_SAME(std::remove_cv_t<Fun::ReturnOf<F>>, bool))
    return FunctionShape::NonBoolGuard;
  else
    return FunctionShape::Valid;
}
} // namespace detail

template<FunctionShape shape>
struct CheckFunctionShape_t {
  static_assert(shape != FunctionShape::MemberPointer,
                "A guard, action, factory or initializer MUST NOT be a "
                "pointer to member: call the member function from a function "
                "or a lambda!");
  static_assert(shape != FunctionShape::NoUniqueSignature,
                "A guard, action, factory or initializer MUST be a function, "
                "a capture-less lambda or a function object with one "
                "non-template operator()!");
  static_assert(shape != FunctionShape::NotTemplateArgument,
                "A function object used as a guard, action, factory or "
                "initializer MUST be usable as a template argument: no lambda "
                "captures and only public members!");
  static_assert(shape != FunctionShape::NonConstCall,
                "The operator() of a function object used as a guard, "
                "action, factory or initializer MUST be const!");
  static_assert(shape != FunctionShape::NonBoolGuard,
                "A guard MUST return bool!");
  using type = TL::List<>;
};

template<FunctionRole role, class F>
struct FunctionCheck {
  static constexpr FunctionShape shape = detail::shapeOf<role, F>();
  static constexpr bool isValid = shape == FunctionShape::Valid;
  using type = Logic::IfElse<isValid, F, Rejected>;

  static constexpr type pick(F f) noexcept {
    static_assert(TL::isList<typename CheckFunctionShape_t<shape>::type>);
    if constexpr (isValid)
      return f;
    else
      return Rejected{};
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

template<class F>
using FactoryFunction = FunctionCheck<FunctionRole::Factory, F>;

template<class F>
using CheckedFactory = typename FactoryFunction<F>::type;

template<class F>
using InitFunction = FunctionCheck<FunctionRole::Initializer, F>;

template<class F>
using CheckedInit = typename InitFunction<F>::type;
//------------------------------------------------------------------------------
// Entries of the table and their parts:
// State, StateEntry, StateExit, StateEntryExit,
// Event, EventGuard, EventGuardAction, StateEvent, StateEventGuard,
// InternalEdge, Edge, Init, Region, Regions
//
// Public:
// state, event, transition, init, region, parallel
//------------------------------------------------------------------------------

// Factory is the type of the factory of S, Core::NoFactory if there is none.
template<class S, class Mark, class Factory>
struct State;

template<class T>
constexpr bool isState = false;

template<class S, class Mark, class Factory>
constexpr bool isState<State<S, Mark, Factory>> = true;

template<class Src, class E, class G, class A, class Tgt>
struct Edge {
  Src source;
  G guard;
  A action;
  Tgt target;
};

namespace detail {
template<class T>
constexpr bool isRejected = EXT_IS_SAME(T, Rejected);

template<class S, class Mark, class Factory>
constexpr bool isRejected<State<S, Mark, Factory>> =
    EXT_IS_SAME(Factory, Rejected);

// A factory of the source of an edge that is not the initial marker.
template<class Mark, class Factory>
constexpr bool isRejectedSourceFactory =
    !EXT_IS_SAME(Factory, Core::NoFactory) && !EXT_IS_SAME(Factory, Rejected) &&
    !EXT_IS_SAME(Mark, Core::Initial);

template<class E, class Src, class G, class A, class Tgt>
constexpr auto makeEdge(Src source, G guard, A action, Tgt target) noexcept {
  constexpr bool isUnguardedAnonymousLoop =
      !isRejected<Src> && !isRejected<A> && !isRejected<Tgt> &&
      EXT_IS_SAME(E, void) && EXT_IS_SAME(G, Core::TGuard) &&
      EXT_IS_SAME(std::remove_cv_t<typename Src::StateType>,
                  std::remove_cv_t<typename Tgt::StateType>);
  static_assert(!isUnguardedAnonymousLoop,
                "Cannot define unguarded anonymous transitions from a state "
                "to itself!");
  if constexpr (isUnguardedAnonymousLoop)
    return Rejected{};
  else
    return Edge<Src, E, G, A, Tgt>{source, guard, action, target};
}

template<class E>
constexpr Rejected withoutSource() noexcept {
  static_assert(False<E>, "Cannot define a transition without source!");
  return {};
}
} // namespace detail

template<class Src, class E, class G, class A>
struct InternalEdge {
  template<class TargetState, class TargetMark, class TargetFactory>
  constexpr auto
  operator==(State<TargetState, TargetMark, TargetFactory> target) const
      noexcept {
    return detail::makeEdge<E>(source, guard, action, target);
  }
  Src source;
  G guard;
  A action;
};

template<class E, class G, class A>
struct EventGuardAction {
  template<class TargetState, class TargetMark, class TargetFactory>
  constexpr Rejected
  operator==(State<TargetState, TargetMark, TargetFactory>) const
      noexcept {
    return detail::withoutSource<E>();
  }
  G guard;
  A action;
};

template<class E, class G>
struct EventGuard {
  template<class A>
  constexpr EventGuardAction<E, G, CheckedAction<A>>
  operator/(A action) const noexcept {
    return {guard, ActionFunction<A>::pick(action)};
  }

  template<class TargetState, class TargetMark, class TargetFactory>
  constexpr Rejected
  operator==(State<TargetState, TargetMark, TargetFactory>) const
      noexcept {
    return detail::withoutSource<E>();
  }
  G guard;
};

template<class E>
struct Event {
  template<class G>
  constexpr EventGuard<E, CheckedGuard<G>> operator[](G guard) const noexcept {
    return {GuardFunction<G>::pick(guard)};
  }

  template<class A>
  constexpr EventGuardAction<E, Core::TGuard, CheckedAction<A>>
  operator/(A action) const noexcept {
    return {Core::always_true, ActionFunction<A>::pick(action)};
  }

  template<class TargetState, class TargetMark, class TargetFactory>
  constexpr Rejected
  operator==(State<TargetState, TargetMark, TargetFactory>) const
      noexcept {
    return detail::withoutSource<E>();
  }
};

template<class E>
constexpr Event<E> event = {};

template<class Src, class E, class G>
struct StateEventGuard {
  template<class A>
  constexpr InternalEdge<Src, E, G, CheckedAction<A>>
  operator/(A action) const noexcept {
    return {source, guard, ActionFunction<A>::pick(action)};
  }

  template<class TargetState, class TargetMark, class TargetFactory>
  constexpr auto
  operator==(State<TargetState, TargetMark, TargetFactory> target) const
      noexcept {
    return detail::makeEdge<E>(source, guard, Core::do_nothing, target);
  }
  Src source;
  G guard;
};

template<class Src, class E>
struct StateEvent {
  template<class TargetState, class TargetMark, class TargetFactory>
  constexpr auto
  operator==(State<TargetState, TargetMark, TargetFactory> target) const
      noexcept {
    return detail::makeEdge<E>(source, Core::always_true, Core::do_nothing,
                               target);
  }
  Src source;
};

template<class St, class En, class Ex>
struct StateEntryExit {
  St state;
  En on_entry;
  Ex on_exit;
};

template<class St, class En>
struct StateEntry {
  template<class Ex>
  constexpr StateEntryExit<St, En, CheckedAction<Ex>>
  operator>>=(Ex on_exit) const noexcept {
    return {state, on_entry, ActionFunction<Ex>::pick(on_exit)};
  }
  St state;
  En on_entry;
};

template<class St, class Ex>
struct StateExit {
  template<class En>
  constexpr StateEntryExit<St, CheckedAction<En>, Ex>
  operator<<=(En on_entry) const noexcept {
    return {state, ActionFunction<En>::pick(on_entry), on_exit};
  }
  St state;
  Ex on_exit;
};

template<class S, class Mark, class Factory>
struct State {
  using StateType = S;
  static constexpr bool isRejectedSource =
      detail::isRejectedSourceFactory<Mark, Factory>;
  // The state as the source of an edge.
  using Source =
      Logic::IfElse<isRejectedSource, State<S, Mark, Rejected>, State>;

  constexpr Source source() const noexcept {
    static_assert(!isRejectedSource,
                  "The source of an edge MUST NOT have a factory, except on "
                  "the initial marker *state<A>(make_a): give the factory of "
                  "A in an entry of its own, state<A>(make_a)!");
    if constexpr (isRejectedSource)
      return {};
    else
      return *this;
  }

  constexpr State<S, Core::Initial, Factory> operator*() const noexcept {
    return {factory};
  }

  constexpr State<S, Core::Final, Factory> operator!() const noexcept {
    return {factory};
  }

  template<class F>
    requires(EXT_IS_SAME(Factory, Core::NoFactory))
  constexpr State<S, Mark, CheckedFactory<F>>
  operator()(F make) const noexcept {
    return {FactoryFunction<F>::pick(make)};
  }

  template<class En>
    requires(!isState<En>)
  constexpr StateEntry<State, CheckedAction<En>>
  operator<<=(En on_entry) const noexcept {
    return {*this, ActionFunction<En>::pick(on_entry)};
  }

  template<class Ex>
    requires(!isState<Ex>)
  constexpr StateExit<State, CheckedAction<Ex>>
  operator>>=(Ex on_exit) const noexcept {
    return {*this, ActionFunction<Ex>::pick(on_exit)};
  }

  template<class E, class G, class A>
  constexpr InternalEdge<Source, E, G, A>
  operator+(EventGuardAction<E, G, A> part) const noexcept {
    return {source(), part.guard, part.action};
  }

  template<class E, class G>
  constexpr StateEventGuard<Source, E, G>
  operator+(EventGuard<E, G> part) const noexcept {
    return {source(), part.guard};
  }

  template<class E>
  constexpr StateEvent<Source, E> operator+(Event<E>) const noexcept {
    return {source()};
  }

  template<class G>
  constexpr StateEventGuard<Source, void, CheckedGuard<G>>
  operator[](G guard) const noexcept {
    return {source(), GuardFunction<G>::pick(guard)};
  }

  template<class A>
  constexpr InternalEdge<Source, void, Core::TGuard, CheckedAction<A>>
  operator/(A action) const noexcept {
    return {source(), Core::always_true, ActionFunction<A>::pick(action)};
  }

  template<class TargetState, class TargetMark, class TargetFactory>
  constexpr auto
  operator==(State<TargetState, TargetMark, TargetFactory> target) const
      noexcept {
    return detail::makeEdge<void>(source(), Core::always_true, Core::do_nothing,
                                  target);
  }

  template<class Part>
    requires requires(Part part, State target) { part == target; }
  constexpr auto operator<=(Part part) const noexcept {
    return part == *this;
  }

  Factory factory;
};

template<class S>
constexpr State<S, Core::Regular, Core::NoFactory> state = {};

template<class En, class S, class Mark, class Factory>
  requires(!isState<En>)
constexpr StateEntry<State<S, Mark, Factory>, CheckedAction<En>>
operator>>=(En on_entry, State<S, Mark, Factory> owner) noexcept {
  return owner <<= on_entry;
}

template<class Ex, class S, class Mark, class Factory>
  requires(!isState<Ex>)
constexpr StateExit<State<S, Mark, Factory>, CheckedAction<Ex>>
operator<<=(Ex on_exit, State<S, Mark, Factory> owner) noexcept {
  return owner >>= on_exit;
}

template<class En, class St, class Ex>
constexpr StateEntryExit<St, CheckedAction<En>, Ex>
operator>>=(En on_entry, StateExit<St, Ex> part) noexcept {
  return part <<= on_entry;
}

template<class Ex, class St, class En>
constexpr StateEntryExit<St, En, CheckedAction<Ex>>
operator<<=(Ex on_exit, StateEntry<St, En> part) noexcept {
  return part >>= on_exit;
}

template<class... Entries>
constexpr Values::Tuple<Entries...> transition(Entries... entries) noexcept {
  return Values::Tuple<Entries...>(entries...);
}

template<class F>
struct Init {
  F init;
};

template<class F>
constexpr Init<CheckedInit<F>> init(F f) noexcept {
  return {InitFunction<F>::pick(f)};
}

// In is the type of the initializer of R, Core::NoInit if there is none.
template<class R, class In>
struct Region {
  template<class F>
    requires(EXT_IS_SAME(In, Core::NoInit))
  constexpr Region<R, CheckedInit<F>> operator()(F init_r) const noexcept {
    return {InitFunction<F>::pick(init_r)};
  }
  In init;
};

template<class R>
constexpr Region<R, Core::NoInit> region = {};

// The result of a region table: a Tuple of another type, so that the type
// of the result tells the kind of the table.
template<class... Entries>
struct Regions : Values::Tuple<Entries...> {};

template<class Result>
constexpr bool isRegions = false;

template<class... Entries>
constexpr bool isRegions<Regions<Entries...>> = true;

template<class... Entries>
constexpr Regions<Entries...> parallel(Entries... entries) noexcept {
  return {Values::Tuple<Entries...>(entries...)};
}
//------------------------------------------------------------------------------
// hasRejected
//------------------------------------------------------------------------------

namespace detail {
template<class Entry>
constexpr bool hasRejectedPart = isRejected<Entry>;

template<template<class...> class Entry, class... Parts>
constexpr bool hasRejectedPart<Entry<Parts...>> = (isRejected<Parts> || ...);
} // namespace detail

template<class Result>
struct hasRejected_t : Bool_t<false> {};

template<class... Entries>
struct hasRejected_t<Values::Tuple<Entries...>>
    : Bool_t<(detail::hasRejectedPart<Entries> || ...)> {};

template<class... Entries>
struct hasRejected_t<Regions<Entries...>>
    : hasRejected_t<Values::Tuple<Entries...>> {};

template<class Result>
constexpr bool hasRejected = hasRejected_t<Result>::value;
} // namespace DSL

using DSL::event;
using DSL::init;
using DSL::parallel;
using DSL::region;
using DSL::state;
using DSL::transition;
} // namespace SM2
} // namespace ext
