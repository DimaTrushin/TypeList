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

namespace detail {
template<class ExtData>
struct Storage {
  ExtData& edata_;
};

template<>
struct Storage<Tuple<>> {};

template<class ExtData>
using EnableIfHasExtDeps = std::enable_if<!TL::isEmpty<ExtData>>;

template<class ExtData>
using EnableIfNoExtDeps = std::enable_if<TL::isEmpty<ExtData>>;

template<class T>
using Ref = std::add_lvalue_reference_t<std::remove_cvref_t<T>>;

template<class... Args1, class... Args2>
Tuple<Ref<Args1>..., Ref<Args2>...> mergeAsRefs(Tuple<Args1...>& t1,
                                                Tuple<Args2...>& t2) {
  using T = Tuple<Ref<Args1>..., Ref<Args2>...>;
  return T(Values::Get<Args1>(t1)..., Values::Get<Args2>(t2)...);
}
} // namespace detail

template<class Edges, class EnExList, class AState, class Data,
         class ExtData = Tuple<>>
struct AnonymousTransitOnce : detail::Storage<ExtData> {
  using Base = detail::Storage<ExtData>;
  template<class = detail::EnableIfNoExtDeps<ExtData>>
  AnonymousTransitOnce(AState& state, Data& data) : state_(state), data_(data) {
  }

  template<class = detail::EnableIfHasExtDeps<ExtData>>
  AnonymousTransitOnce(AState& state, Data& data, ExtData& edata)
      : Base(edata), state_(state), data_(data) {
  }

  template<class Source>
  bool operator()(Source&) const {
    using PSource = std::remove_cvref_t<Source>;
    using ArgList =
        Back::TransitionFromDepList<AState, PSource, void, Edges, EnExList>;
    return impl_call<PSource>(ArgList{});
  }

  template<class From>
  bool call() const {
    static_assert(areSame2<From, std::remove_cvref_t<From>>);
    using ArgList =
        Back::TransitionFromDepList<AState, From, void, Edges, EnExList>;
    return impl_call<From>(ArgList{});
  }

  template<class From, class... Deps>
  bool impl_call(TL::List<Deps...>) const {
    static_assert(areSame2<From, std::remove_cvref_t<From>>);
    if constexpr (TL::isEmpty<ExtData>) {
      return Back::TransitionFrom<AState, From, void, Edges, EnExList>(
          state_, Values::Get<Deps>(data_)...);
    } else {
      auto data = detail::mergeAsRefs(data_, Base::edata_);
      return Back::TransitionFrom<AState, From, void, Edges, EnExList>(
          state_, Values::Get<detail::Ref<Deps>>(data)...);
    }
  }

  AState& state_;
  Data& data_;
};
//--------------------------------------------------------------------------------
// ForceMove
//--------------------------------------------------------------------------------

template<class Edges, class EnExList, class AState, class Target, class Data,
         class ExtData = Tuple<>>
struct ForceMove : detail::Storage<ExtData> {
  using Base = detail::Storage<ExtData>;
  static_assert(areSame2<Target, std::remove_cvref_t<Target>>);
  template<class = detail::EnableIfNoExtDeps<ExtData>>
  ForceMove(AState& state, Target& target, Data& data)
      : state_(state), target_(target), data_(data) {
  }

  template<class = detail::EnableIfHasExtDeps<ExtData>>
  ForceMove(AState& state, Target& target, Data& data, ExtData& edata)
      : Base(edata), state_(state), target_(target), data_(data) {
  }

  template<class Source>
  bool operator()(Source&) const {
    using PSource = std::remove_cvref_t<Source>;
    using ArgList =
        Back::ForceTransitionDepList<AState, PSource, Target, EnExList>;
    return impl_call<PSource>(ArgList{});
  }
  template<class Source, class... Deps>
  bool impl_call(TL::List<Deps...>) const {
    if constexpr (TL::isEmpty<ExtData>) {
      return Back::ForceTransition<AState, Source, Target, EnExList>(
          state_, target_, Values::Get<Deps>(data_)...);
    } else {
      auto data = detail::mergeAsRefs(data_, Base::edata_);
      return Back::ForceTransition<AState, Source, Target, EnExList>(
          state_, target_, Values::Get<detail::Ref<Deps>>(data)...);
    }
  }

  AState& state_;
  Target& target_;
  Data& data_;
};
//--------------------------------------------------------------------------------
// ProcessOnce
//--------------------------------------------------------------------------------

template<class Edges, class EnExList, class AState, class Event, class Data,
         class ExtData = Tuple<>>
struct ProcessOnce : detail::Storage<ExtData> {
  using Base = detail::Storage<ExtData>;
  static_assert(areSame2<Event, std::remove_cvref_t<Event>>);
  template<class = detail::EnableIfNoExtDeps<ExtData>>
  ProcessOnce(AState& state, Event& event, Data& data)
      : state_(state), event_(event), data_(data) {
  }

  template<class = detail::EnableIfHasExtDeps<ExtData>>
  ProcessOnce(AState& state, Event& event, Data& data, ExtData& edata)
      : Base(edata), state_(state), event_(event), data_(data) {
  }

  template<class Source>
  bool operator()(Source&) const {
    using PSource = std::remove_cvref_t<Source>;
    using ArgList =
        Back::TransitionFromDepList<AState, PSource, Event, Edges, EnExList>;
    return impl_call<PSource>(ArgList{});
  }

  template<class Source, class... Deps>
  bool impl_call(TL::List<Deps...>) const {
    if constexpr (TL::isEmpty<ExtData>) {
      return Back::TransitionFrom<AState, Source, Event, Edges, EnExList>(
          state_, event_, Values::Get<Deps>(data_)...);
    } else {
      auto data = detail::mergeAsRefs(data_, Base::edata_);
      return Back::TransitionFrom<AState, Source, Event, Edges, EnExList>(
          state_, event_, Values::Get<detail::Ref<Deps>>(data)...);
    }
  }

  AState& state_;
  Event& event_;
  Data& data_;
};
} // namespace Visitors

namespace Implementation {
//--------------------------------------------------------------------------------
// State Machine check functions
//--------------------------------------------------------------------------------

// final -> no out edges
// guards and actions no repetitions among arguments

// TO DO
//--------------------------------------------------------------------------------
// TupleFromData
//--------------------------------------------------------------------------------

template<class Data>
struct TupleHelper {};

template<class... Deps>
struct TupleHelper<Tuple<Deps...>> {
  using Data = Tuple<Deps...>;
  template<class... Args>
  static Data make(Args&&... args) {
    using ArgList = TL::List<Args...>;
    return Data{
        (TL::IndexOfFirst<ArgList, Deps> == -1
             ? Deps{}
             : Values::Get<TL::IndexOfFirst<ArgList, Deps>>(
                   Values::ForwardAsTuple(std::forward<Args>(args)...)))...};
  }
};
//--------------------------------------------------------------------------------
// State Machine implementation
//--------------------------------------------------------------------------------
template<class Edges, class TEnExList, class States, class InitStates,
         class TFinalStates, class TEvents, class TDeps, class TExtDeps,
         bool isCorrect = true>
class SM {
  static_assert(false, "Incorrect data for State Machine!");
};

template<class TEdges, class TEnExList, class TStates, class InitStates,
         class TFinalStates, class TEvents, class... Deps, class TExtDeps>
class SM<TEdges, TEnExList, TStates, InitStates, TFinalStates, TEvents,
         Tuple<Deps...>, TExtDeps, true> {
public:
  using States = TStates;
  using Edges = TEdges;
  using Idle = Back::IdleState;

private:
  using StatesExt = TL::PushFront1<Idle, States>;
  using EnExListExt = TL::PushFront1<Back::IdleEnEx, TEnExList>;
  using AState = TL::Convert<StatesExt, std::variant>;
  using Self = SM;
  using Data = Tuple<Deps...>;
  using ExtData = TExtDeps;
  static constexpr bool hasExtDeps = true;

public:
  using DepList = TL::List<Deps...>;
  using ExtDepList = TL::Convert<ExtData, TL::List>;
  using Initial = TL::Front<InitStates>;
  using FinalStates = TFinalStates;
  using Events = TEvents;

  // static constexpr auto p = (print<Tuple<Deps...>>(), 0);
  // I do not know what is the correct behaviour for copy!
  SM() = default;
  template<class... Args>
  SM(Args&&... args)
      : data_(TupleHelper<Data>::make(std::forward<Args>(args)...)) {
  }
  SM(const SM&) = default;
  SM(SM&& other)
  noexcept
      : state_(std::exchange(other.state_, Idle{})),
        data_(std::move(other.data_)) {
  }
  SM& operator=(const SM& other) = default;
  SM& operator=(SM&& other) noexcept {
    SM tmp = std::move(other);
    std::swap(state_, tmp.state_);
    std::swap(data_, tmp.data_);
    return *this;
  }
  ~SM() noexcept {
    reset();
  }

  template<class Event>
  bool process(Event&& event, ExtData& ext) {
    using PEvent = std::remove_cvref_t<Event>;
    if (!isRunning())
      return false;
    if constexpr (acceptEvent<PEvent>()) {
      if (!processOnce(std::forward<Event>(event), ext)) {
        return false;
      }
      processAnonymous(ext);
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
  bool start(State&& s, ExtData& ext) {
    using PState = std::remove_cvref_t<State>;
    if constexpr (isValidState<PState>()) {
      forceMoveTo<PState>(std::forward<State>(s), ext);
      processAnonymous<PState>(ext);
      return true;
    } else {
      return false;
    }
  }

  template<class State>
  bool start(ExtData& ext) {
    using PState = std::remove_cvref_t<State>;
    return start<PState>(PState{}, ext);
  }

  bool start(ExtData& ext) {
    return start<Initial>(ext);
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
  bool processOnce(Event&& event, ExtData& ext) {
    assert(isRunning());
    static_assert(areSame2<Event, std::remove_cvref_t<Event>>);
    using ActionVisitor =
        Visitors::ProcessOnce<Edges, EnExListExt, AState, Event, Data, ExtData>;
    return std::visit(ActionVisitor(state_, event, data_, ext), state_);
  }

  // Force move should not trigger on_entry and on_exit actions
  // It MUST be allowed for transition between pseudostates
  template<class State>
  bool forceMoveTo(State&& target, ExtData& ext) {
    using PState = std::remove_cvref_t<State>;
    using ActionVisitor =
        Visitors::ForceMove<Edges, EnExListExt, AState, PState, Data, ExtData>;
    std::visit(ActionVisitor(state_, target, data_, ext), state_);
    return true;
  }

  // required for the reset method
  template<class State>
  bool forceMoveTo(State&& target) {
    using PState = std::remove_cvref_t<State>;
    using ActionVisitor =
        Visitors::ForceMove<Edges, EnExListExt, AState, PState, Data>;
    std::visit(ActionVisitor(state_, target, data_), state_);
    return true;
  }

  template<class State>
  bool processAnonymousOnce(ExtData& ext) {
    static_assert(areSame2<State, std::remove_cvref_t<State>>);
    using ActionVisitor = Visitors::AnonymousTransitOnce<Edges, EnExListExt,
                                                         AState, Data, ExtData>;
    return ActionVisitor(state_, data_, ext).template call<State>();
  }

  bool processAnonymousOnce(ExtData& ext) {
    using ActionVisitor = Visitors::AnonymousTransitOnce<Edges, EnExListExt,
                                                         AState, Data, ExtData>;
    return std::visit(ActionVisitor(state_, data_, ext), state_);
  }

  template<class State>
  bool processAnonymous(ExtData& ext) {
    static_assert(areSame2<State, std::remove_cvref_t<State>>);
    if (!processAnonymousOnce<State>(ext))
      return false;
    while (processAnonymousOnce(ext)) {
    }
    return true;
  }

  bool processAnonymous(ExtData& ext) {
    if (!processAnonymousOnce(ext))
      return false;
    while (processAnonymousOnce(ext)) {
    }
    return true;
  }

  AState state_ = Idle{};
  Data data_;
};

template<class TEdges, class TEnExList, class TStates, class InitStates,
         class TFinalStates, class TEvents, class... Deps>
class SM<TEdges, TEnExList, TStates, InitStates, TFinalStates, TEvents,
         Tuple<Deps...>, Tuple<>, true> {
public:
  using States = TStates;
  using Edges = TEdges;
  using Idle = Back::IdleState;

private:
  using StatesExt = TL::PushFront1<Idle, States>;
  using EnExListExt = TL::PushFront1<Back::IdleEnEx, TEnExList>;
  using AState = TL::Convert<StatesExt, std::variant>;
  using Self = SM;
  using Data = Tuple<Deps...>;
  static constexpr bool hasExtDeps = false;

public:
  using DepList = TL::List<Deps...>;
  using ExtDepList = TL::List<>;
  using Initial = TL::Front<InitStates>;
  using FinalStates = TFinalStates;
  using Events = TEvents;

  // static constexpr auto p = (print<Tuple<Deps...>>(), 0);
  // I do not know what is the correct behaviour for copy!
  SM() = default;
  template<class... Args>
  SM(Args&&... args)
      : data_(TupleHelper<Data>::make(std::forward<Args>(args)...)) {
  }
  SM(const SM&) = default;
  SM(SM&& other)
  noexcept
      : state_(std::exchange(other.state_, Idle{})),
        data_(std::move(other.data_)) {
  }
  SM& operator=(const SM& other) = default;
  SM& operator=(SM&& other) noexcept {
    SM tmp = std::move(other);
    std::swap(state_, tmp.state_);
    std::swap(data_, tmp.data_);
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
    using ActionVisitor =
        Visitors::ProcessOnce<Edges, EnExListExt, AState, Event, Data>;
    return std::visit(ActionVisitor(state_, event, data_), state_);
  }

  // Force move should not trigger on_entry and on_exit actions
  // It MUST be allowed for transition between pseudostates
  template<class State>
  bool forceMoveTo(State&& target) {
    using PState = std::remove_cvref_t<State>;
    using ActionVisitor =
        Visitors::ForceMove<Edges, EnExListExt, AState, PState, Data>;
    std::visit(ActionVisitor(state_, target, data_), state_);
    return true;
  }

  template<class State>
  bool processAnonymousOnce() {
    static_assert(areSame2<State, std::remove_cvref_t<State>>);
    using ActionVisitor =
        Visitors::AnonymousTransitOnce<Edges, EnExListExt, AState, Data>;
    return ActionVisitor(state_, data_).template call<State>();
  }

  bool processAnonymousOnce() {
    using ActionVisitor =
        Visitors::AnonymousTransitOnce<Edges, EnExListExt, AState, Data>;
    return std::visit(ActionVisitor(state_, data_), state_);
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
  Data data_;
};

template<class SmTable, class ExtDepList>
struct SmFromTable_t {
  static_assert(Fun::hasDefaultOperator<SmTable>,
                "The first argument of State Machine template MUST be a "
                "transition table!");
  using Data = Convert::ExtractTransitionData<SmTable>;

  using EdgeList = Convert::EdgeList<Data>;
  using EnExList = Convert::EnExList<Data>;
  using States = Convert::ExtractStates<Data>;
  using InitStates = Convert::ExtractInitialStates<Data>;
  using FinalStates = Convert::ExtractFinalStates<Data>;
  using Events = Convert::ExtractEvents<EdgeList>;
  using Edges = Convert::TrimEdges<EdgeList>;
  using EnExListT = Convert::ExtractEntryExit<EnExList, States>;

  using AEdges = TL::Filter<Back::EdgeOp::isAnonymous_t, Edges>;
  static_assert(Back::isDAG<AEdges>,
                "Anonymous transitions MUST be without loops!");
  static_assert(
      Back::areAnonymousValid<AEdges>,
      "There MUST be no anonymous edges with the trivial guard from the "
      "same state!");

  static_assert(TL::Size<InitStates> == 1,
                "There MUST be only one initial state!");
  static_assert(Back::areFinalValid<Edges, FinalStates>,
                "There MUST be no out edges for final states!");
  static_assert(TL::isEmpty<TL::Intersect2<States, Events>>,
                "There MUST be no commont type in States and Events!");
  static_assert(TL::isEmpty<TL::Intersect2<InitStates, FinalStates>>,
                "A state can not be initial and final at the same time!");
  static_assert(TL::isList<ExtDepList>,
                "The second argument of State Machine template MUST be a list "
                "of external dependencies!");
  using ExtDepsList =
      TL::NoDuplicates<TL::Map<std::remove_cvref_t, ExtDepList>>;

  static_assert(TL::isEmpty<TL::Intersect2<ExtDepsList, States>>,
                "A state can not be an external dependecy!");
  static_assert(TL::isEmpty<TL::Intersect2<ExtDepsList, Events>>,
                "An event can not be an external dependecy!");

  using ExtDeps =
      TL::Map<std::remove_cvref_t, TL::Convert<ExtDepsList, Values::Tuple>>;
  using Deps = TL::Diff<Back::ExtractDependencies<Edges, EnExListT>, ExtDeps>;

  using type = SM<Edges, EnExListT, States, InitStates, FinalStates, Events,
                  Deps, ExtDeps>;
};

template<class SmTable, class ExtDepList>
using SmFromTable = typename SmFromTable_t<SmTable, ExtDepList>::type;
} // namespace Implementation
//--------------------------------------------------------------------------------
// State Machine
//--------------------------------------------------------------------------------

template<class SmTable, class ExtDepList = TL::List<>>
class StateMachine : public Implementation::SmFromTable<SmTable, ExtDepList> {
  using Base = Implementation::SmFromTable<SmTable, ExtDepList>;
  using Base::Base;
};
} // namespace SM
} // namespace ext