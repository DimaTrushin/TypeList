#pragma once

#include "SMBack.h"
#include "SMConverter.h"

namespace ext {
namespace SM {
namespace Visitors {
//--------------------------------------------------------------------------------
// IsAt
//--------------------------------------------------------------------------------

template<class State>
struct IsAt {
  static_assert(areSame2<State, std::remove_cvref_t<State>>);
  template<class CState>
  bool operator()(CState&) const {
    using PState = std::remove_cvref_t<CState>;
    return areSame2<State, PState>;
  }
};
//--------------------------------------------------------------------------------
// IsComplete
//--------------------------------------------------------------------------------

template<class FinalStates>
struct IsComplete {
  template<class CState>
  bool operator()(CState&) const {
    using PState = std::remove_cvref_t<CState>;
    return TL::Contains<FinalStates, PState>;
  }
};
//--------------------------------------------------------------------------------
// AnonymousTransitOnce
//--------------------------------------------------------------------------------

template<class Edges, class EnExList, class AState>
struct AnonymousTransitOnce {
  AnonymousTransitOnce(AState& state) : state_(state) {
    // need to capture sm.data
  }

  template<class Source>
  bool operator()(Source& state) const {
    using PSource = std::remove_cvref_t<Source>;
    return call<PSource>();
  }

  template<class From>
  bool call() const {
    static_assert(areSame2<From, std::remove_cvref_t<From>>);
    return Back::TransitionFrom<AState, From, void, Edges, EnExList>(state_);
  }
  AState& state_;
};
//--------------------------------------------------------------------------------
// ForceMove
//--------------------------------------------------------------------------------

template<class Edges, class EnExList, class AState, class Target>
struct ForceMove {
  static_assert(areSame2<Target, std::remove_cvref_t<Target>>);
  ForceMove(AState& state, Target& target) : state_(state), target_(target) {
  }

  template<class Source>
  bool operator()(Source&) const {
    using PSource = std::remove_cvref_t<Source>;
    return Back::ForceTransition<AState, PSource, Target, EnExList>(state_,
                                                                    target_);
  }

  AState& state_;
  Target& target_;
};
//--------------------------------------------------------------------------------
// ProcessOnce
//--------------------------------------------------------------------------------

template<class Edges, class EnExList, class AState, class Event>
struct ProcessOnce {
  static_assert(areSame2<Event, std::remove_cvref_t<Event>>);
  ProcessOnce(AState& state, Event& event) : state_(state), event_(event) {
  }

  template<class Source>
  bool operator()(Source&) const {
    using PSource = std::remove_cvref_t<Source>;
    return Back::TransitionFrom<AState, PSource, Event, Edges, EnExList>(
        state_, event_);
  }

  AState& state_;
  Event& event_;
};
} // namespace Visitors

namespace Implementation {
//--------------------------------------------------------------------------------
// State Machine check functions
//--------------------------------------------------------------------------------

// TO DO

//--------------------------------------------------------------------------------
// State Machine implementation
//--------------------------------------------------------------------------------
template<class Edges, class TEnExList, class States, class InitStates,
         class TFinalStates, class TEvents, bool isCorrect = true>
class SM {
  /*error messages*/
};

template<class TEdges, class TEnExList, class TStates, class InitStates,
         class TFinalStates, class TEvents>
class SM<TEdges, TEnExList, TStates, InitStates, TFinalStates, TEvents, true> {
public:
  using States = TStates;
  using Edges = TEdges;
  using Idle = Back::IdleState;

private:
  using StatesExt = TL::PushFront1<Idle, States>;
  using EnExListExt = TL::PushFront1<Back::IdleEnEx, TEnExList>;
  using AState = TL::Convert<StatesExt, std::variant>;
  using Self = SM;

public:
  using Initial = TL::Front<InitStates>;
  using FinalStates = TFinalStates;
  using Events = TEvents;

  // I do not know what is the correct behaviour!
  SM() = default;
  SM(const SM&) = default;
  SM(SM&& other) noexcept : state_(std::exchange(other.state_, Idle{})) {
  }
  SM& operator=(const SM& other) = default;
  SM& operator=(SM&& other) noexcept {
    SM tmp = std::move(other);
    std::swap(state_, tmp.state_);
    return *this;
  }
  ~SM() noexcept {
    reset();
  }

  template<class Event>
  bool process(Event&& event) {
    using PEvent = std::remove_cvref_t<Event>;
    if (!isRunning())
      return false;
    if constexpr (acceptEvent<PEvent>()) {
      if (!processOnce(std::forward<Event>(event))) {
        return false;
      }
      processAnonymous();
      return true;
    } else {
      return false;
    }
  }

  template<class State>
  bool isAt() const {
    using PState = std::remove_cvref_t<State>;
    return std::visit(Visitors::IsAt<PState>{}, state_);
  }

  void reset() {
    forceMoveTo(Idle{});
  }

  template<class State>
  bool start(State&& s) {
    using PState = std::remove_cvref_t<State>;
    if constexpr (isValidState<PState>()) {
      forceMoveTo<PState>(std::forward<State>(s));
      processAnonymous<PState>();
      return true;
    } else {
      return false;
    }
  }

  template<class State>
  bool start() {
    using PState = std::remove_cvref_t<State>;
    return start<PState>(PState{});
  }

  bool start() {
    return start<Initial>();
  }

  bool isComplete() const {
    return std::visit(Visitors::IsComplete<FinalStates>{}, state_);
  }

  bool isStarted() const {
    return !std::holds_alternative<Idle>(state_);
  }

  bool isRunning() const {
    return isStarted() && !isComplete();
  }

  template<class Event>
  static constexpr bool acceptEvent() noexcept {
    using PEvent = std::remove_cvref_t<Event>;
    return TL::Contains<Events, PEvent>;
  }

  template<class State>
  static constexpr bool isValidState() noexcept {
    using PState = std::remove_cvref_t<State>;
    return TL::Contains<States, PState>;
  }

  template<class State>
  static constexpr bool isFinalState() noexcept {
    using PState = std::remove_cvref_t<State>;
    return TL::Contains<FinalStates, PState>;
  }

  template<class State>
  static constexpr bool isInitialState() noexcept {
    using PState = std::remove_cvref_t<State>;
    return areSame2<Initial, PState>;
  }

private:
  template<class Event>
  bool processOnce(Event&& event) {
    assert(isRunning());
    static_assert(areSame2<Event, std::remove_cvref_t<Event>>);
    return std::visit(
        Visitors::ProcessOnce<Edges, EnExListExt, AState, Event>(state_, event),
        state_);
  }

  // Force move should not trigger on_entry and on_exit actions
  // It MUST be allowed to use for transition between pseudostates
  template<class State>
  bool forceMoveTo(State&& target) {
    using PState = std::remove_cvref_t<State>;
    std::visit(
        Visitors::ForceMove<Edges, EnExListExt, AState, PState>(state_, target),
        state_);
    return true;
  }

  template<class State>
  bool processAnonymousOnce() {
    static_assert(areSame2<State, std::remove_cvref_t<State>>);
    return Visitors::AnonymousTransitOnce<Edges, EnExListExt, AState>(state_)
        .template call<State>();
  }

  bool processAnonymousOnce() {
    return std::visit(
        Visitors::AnonymousTransitOnce<Edges, EnExListExt, AState>(state_),
        state_);
  }

  template<class State>
  bool processAnonymous() {
    static_assert(areSame2<State, std::remove_cvref_t<State>>);
    if (!processAnonymousOnce<State>())
      return false;
    while (processAnonymousOnce()) {
    }
    return true;
  }

  bool processAnonymous() {
    if (!processAnonymousOnce())
      return false;
    while (processAnonymousOnce()) {
    }
    return true;
  }

  AState state_ = Idle{};
};

template<class SmTable>
struct SmFromTable_t {
  using Data = Convert::ExtractTransitionData<SmTable>;

  using EdgeList = Convert::EdgeList<Data>;
  using EnExList = Convert::EnExList<Data>;
  using States = Convert::ExtractStates<Data>;
  using InitStates = Convert::ExtractInitialStates<Data>;
  using FinalStates = Convert::ExtractFinalStates<Data>;
  using Events = Convert::ExtractEvents<EdgeList>;
  using Edges = Convert::TrimEdges<EdgeList>;
  using EnExListT = Convert::ExtractEntryExit<EnExList, States>;

  using type = SM<Edges, EnExListT, States, InitStates, FinalStates, Events>;
};

template<class SmTable>
using SmFromTable = typename SmFromTable_t<SmTable>::type;
} // namespace Implementation
//--------------------------------------------------------------------------------
// State Machine
//--------------------------------------------------------------------------------

template<class SmTable>
class StateMachine : public Implementation::SmFromTable<SmTable> {
  using Base = Implementation::SmFromTable<SmTable>;
  using Base::Base;
};
} // namespace SM
} // namespace ext