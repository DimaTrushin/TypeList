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
  template<class CState>
  bool operator()(CState&) const {
    return Back::areSimilar<State, CState>;
  }
};
//--------------------------------------------------------------------------------
// IsComplete
//--------------------------------------------------------------------------------

template<class FinalStates>
struct IsComplete {
  template<class CState>
  bool operator()(CState&) const {
    return Back::ContainsSimilar<FinalStates, CState>;
  }
};
//--------------------------------------------------------------------------------
// AnonymousTransitOnce
//--------------------------------------------------------------------------------

namespace detail {
struct Unknown;
}

template<class Edges, class StatesEnEx, class AState,
         class From = detail::Unknown>
struct AnonymousTransitOnce {
  using PFrom = std::remove_cvref_t<From>;

  AnonymousTransitOnce(AState& state) : state_(state) {
    // need to capture sm.data
  }

  template<class Source>
  bool operator()(Source& state) const {
    using PSource = std::remove_cvref_t<Source>;
    using Transit = AnonymousTransitOnce<Edges, StatesEnEx, AState, PSource>;
    return Transit(state_).call(state);
  }

  template<class T>
  using EnableIfKnown =
      std::enable_if_t<!Back::areSimilar<From, detail::Unknown>, T>;

  EnableIfKnown<bool> call(PFrom&) const {
    return Back::TransitionFrom<AState, PFrom, void, Edges, StatesEnEx>(state_);
  }
  AState& state_;
};
//--------------------------------------------------------------------------------
// ForceMove
//--------------------------------------------------------------------------------

template<class Edges, class StatesEnEx, class AState, class Target>
struct ForceMove {
  using PTarget = std::remove_cvref_t<Target>;
  ForceMove(AState& state, Target& target) : state_(state), target_(target) {
  }

  template<class Source>
  bool operator()(Source&) const {
    using PSource = std::remove_cvref_t<Source>;
    return Back::ForceTransition<AState, PSource, PTarget, TL::List<>,
                                 StatesEnEx>(state_, target_);
  }

  AState& state_;
  Target& target_;
};
//--------------------------------------------------------------------------------
// ProcessOnce
//--------------------------------------------------------------------------------

template<class Edges, class StatesEnEx, class AState, class Event>
struct ProcessOnce {
  using PEvent = std::remove_cvref_t<Event>;
  ProcessOnce(AState& state, Event& event) : state_(state), event_(event) {
  }

  template<class Source>
  bool operator()(Source&) const {
    using PSource = std::remove_cvref_t<Source>;
    return Back::TransitionFrom<AState, PSource, PEvent, Edges, StatesEnEx>(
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
template<class Edges, class TEnExList, class InitStates, class TFinalStates,
         class TEvents, bool isCorrect = true>
class SM {
  /*error messages*/
};

template<class Edges, class TEnExList, class InitStates, class TFinalStates,
         class TEvents>
class SM<Edges, TEnExList, InitStates, TFinalStates, TEvents, true> {
public:
  using States = TL::Map<Back::StateOp::template State, TEnExList>;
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
  SM(const SM&) = delete;
  SM(SM&& other) noexcept : state_(std::exchange(other.state_, Idle{})) {
  }
  SM& operator=(const SM& other) = delete;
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
    return Back::ContainsSimilar<Events, Event>;
  }

  template<class State>
  static constexpr bool isValidState() noexcept {
    return Back::ContainsSimilar<States, State>;
  }

  template<class State>
  static constexpr bool isFinalState() noexcept {
    return Back::ContainsSimilar<FinalStates, State>;
  }

  template<class State>
  static constexpr bool isInitialState() noexcept {
    return Back::areSimilar<Initial, State>;
  }

private:
  template<class Event>
  bool processOnce(Event&& event) {
    assert(isRunning());
    using PEvent = std::remove_cvref_t<Event>;
    return std::visit(Visitors::ProcessOnce<Edges, EnExListExt, AState, PEvent>(
                          state_, event),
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
    using PState = std::remove_cvref_t<State>;
    return Visitors::AnonymousTransitOnce<Edges, EnExListExt, AState, PState>(
               state_)
        .call(*std::get_if<PState>(&state_));
  }

  bool processAnonymousOnce() {
    return std::visit(
        Visitors::AnonymousTransitOnce<Edges, EnExListExt, AState, FinalStates>(
            state_),
        state_);
  }

  template<class State>
  bool processAnonymous() {
    using PState = std::remove_cvref_t<State>;
    if (!processAnonymousOnce<PState>())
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

  using type = SM<Edges, EnExListT, InitStates, FinalStates, Events>;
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