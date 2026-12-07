#pragma once

#include "SMBack.h"
#include "SMConverter.h"
#include "SMLogger.h"
#include <type_traits>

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

template<class Log, class Edges, class EnExList, class AState, class Data,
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
      return Back::TransitionFrom<AState, From, void, Edges, EnExList, Log>(
          state_, Values::Get<Deps>(data_)...);
    } else {
      auto data = detail::mergeAsRefs(data_, Base::edata_);
      return Back::TransitionFrom<AState, From, void, Edges, EnExList, Log>(
          state_, Values::Get<detail::Ref<Deps>>(data)...);
    }
  }

  AState& state_;
  Data& data_;
};
//--------------------------------------------------------------------------------
// ForceMove
//--------------------------------------------------------------------------------

template<class Log, class Edges, class EnExList, class AState, class Target,
         class Data, class ExtData = Tuple<>>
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
      return Back::ForceTransition<AState, Source, Target, EnExList, Log>(
          state_, target_, Values::Get<Deps>(data_)...);
    } else {
      auto data = detail::mergeAsRefs(data_, Base::edata_);
      return Back::ForceTransition<AState, Source, Target, EnExList, Log>(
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

template<class Log, class Edges, class EnExList, class AState, class Event,
         class Data, class ExtData = Tuple<>>
struct ProcessOnce : detail::Storage<ExtData> {
  using Base = detail::Storage<ExtData>;
  using PEvent = std::remove_const_t<Event>;
  static_assert(areSame2<PEvent, std::remove_cvref_t<Event>>);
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
        Back::TransitionFromDepList<AState, PSource, PEvent, Edges, EnExList>;
    return impl_call<PSource>(ArgList{});
  }

  template<class Source, class... Deps>
  bool impl_call(TL::List<Deps...>) const {
    if constexpr (TL::isEmpty<ExtData>) {
      return Back::TransitionFrom<AState, Source, PEvent, Edges, EnExList, Log,
                                  Event>(state_, event_,
                                         Values::Get<Deps>(data_)...);
    } else {
      auto data = detail::mergeAsRefs(data_, Base::edata_);
      return Back::TransitionFrom<AState, Source, PEvent, Edges, EnExList, Log,
                                  Event>(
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
    return Data{pick<Deps>(std::forward<Args>(args)...)...};
  }

private:
  template<class Dep, class... Args>
  static Dep pick(Args&&... args) {
    using ArgList = TL::List<std::remove_cvref_t<Args>...>;
    constexpr int index = TL::IndexOfFirst<ArgList, Dep>;
    if constexpr (index == -1)
      return Dep{};
    else
      return Values::Get<index>(
          Values::ForwardAsTuple(std::forward<Args>(args)...));
  }
};
//--------------------------------------------------------------------------------
// isSmData
//--------------------------------------------------------------------------------

template<class TEdges, class TEnExList, class TStates, class InitStates,
         class TFinalStates, class TEvents, class TDeps, class TExtDeps,
         class TLog>
class SmData;

namespace detail {
template<class TEdges, class TEnExList, class TStates, class InitStates,
         class TFinalStates, class TEvents, class TDeps, class TExtDeps,
         class TLog>
void bindSmData(const SmData<TEdges, TEnExList, TStates, InitStates,
                             TFinalStates, TEvents, TDeps, TExtDeps, TLog>&);
} // namespace detail

template<class T>
constexpr bool isSmData = requires(const T& t) { detail::bindSmData(t); };
//--------------------------------------------------------------------------------
// State Machine implementation
//--------------------------------------------------------------------------------

template<class TEdges, class TEnExList, class TStates, class InitStates,
         class TFinalStates, class TEvents, class TDeps, class TExtDeps,
         class TLog>
class SmData {
public:
  using States = TStates;
  using Edges = TEdges;
  using Idle = Back::IdleState;

protected:
  using StatesExt = TL::PushFront1<Idle, States>;
  using EnExListExt = TL::PushFront1<Back::IdleEnEx, TEnExList>;
  using AState = TL::Convert<StatesExt, std::variant>;
  using Data = TDeps;
  using ExtData = TExtDeps;
  static constexpr bool hasExtDeps = !TL::isEmpty<TExtDeps>;
  using Log = TLog;
  using BLog = Log::Base;
  using LogSilent = Logger::Silent;
  using Self = SmData;
  using SelfSilent = SmData<TEdges, TEnExList, TStates, InitStates,
                            TFinalStates, TEvents, TDeps, TExtDeps, LogSilent>;

public:
  using DepList = TL::Convert<TDeps, TL::List>;
  using ExtDepList = TL::Convert<ExtData, TL::List>;
  using Initial = TL::Front<InitStates>;
  using FinalStates = TFinalStates;
  using Events = TEvents;

private:
  template<class TEdges2, class TEnExList2, class TStates2, class InitStates2,
           class TFinalStates2, class TEvents2, class TDeps2, class TExtDeps2,
           class TLog2>
  friend class SmData;

  struct Silent {};

  template<class TLog2>
  SmData(const SmData<TEdges, TEnExList, TStates, InitStates, TFinalStates,
                      TEvents, TDeps, TExtDeps, TLog2>& other,
         Silent)
      : state_(other.state_), data_(other.data_) {
  }

  template<class TLog2>
  SmData(SmData<TEdges, TEnExList, TStates, InitStates, TFinalStates, TEvents,
                TDeps, TExtDeps, TLog2>&& other,
         Silent) noexcept
      : state_(std::exchange(other.state_, Idle{})),
        data_(std::move(other.data_)) {
  }

  SmData(const SmData& other, Silent)
      : state_(other.state_), data_(other.data_) {
  }

  SmData(SmData&& other, Silent) noexcept
      : state_(std::exchange(other.state_, Idle{})),
        data_(std::move(other.data_)) {
  }

  static void move_asignment_silent(SmData* This, SelfSilent&& other) noexcept {
    SelfSilent tmp = std::move(other);
    std::swap(This->state_, tmp.state_);
    std::swap(This->data_, tmp.data_);
  }

public:
  // static constexpr auto p = (print<Tuple<Deps...>>(), 0);
  // I do not know what is the correct behaviour for copy!
  SmData() {
    Log() << "SM()\n";
  }

  template<class... Args>
    requires((!isSmData<std::remove_cvref_t<Args>> ||
              TL::Contains<DepList, std::remove_cvref_t<Args>>) &&
             ...)
  explicit SmData(Args&&... args)
      : data_(TupleHelper<Data>::make(std::forward<Args>(args)...)) {
    Log() << "SM(";
    BLog().template printCommaSplit<Args...>();
    BLog() << ") -> " << Values::type_t<Data> << '\n';
  }

  SmData(const SmData& other) : SmData(other, Silent{}) {
    Log() << "SM(const SM&)\n";
  }

  SmData(SmData&& other) noexcept : SmData(std::move(other), Silent{}) {
    Log() << "SM(SM&&)\n";
  }

  SmData& operator=(const SmData& other) {
    move_asignment_silent(this, SelfSilent(other, Silent{}));
    Log() << "op=(const SM&)\n";
    return *this;
  }

  SmData& operator=(SmData&& other) noexcept {
    SelfSilent tmp = SelfSilent(std::move(other), Silent{});
    std::swap(state_, tmp.state_);
    std::swap(data_, tmp.data_);
    Log() << "op=(SM&&)\n";
    return *this;
  }

  ~SmData() noexcept {
    Log() << "~SM()\n";
    using NLog = Log::Next;
    reset();
  }

  template<class TLog2>
  SmData(const SmData<TEdges, TEnExList, TStates, InitStates, TFinalStates,
                      TEvents, TDeps, TExtDeps, TLog2>& other)
      : SmData(other, Silent{}) {
    Log() << "SM<Log1>(const SM(Log2>&)\n";
  }

  template<class TLog2>
  SmData(SmData<TEdges, TEnExList, TStates, InitStates, TFinalStates, TEvents,
                TDeps, TExtDeps, TLog2>&& other) noexcept
      : SmData(std::move(other), Silent{}) {
    Log() << "SM<Log1>(SM(Log2>&&)\n";
  }

  template<class State>
  bool isAt() const {
    using PState = std::remove_cvref_t<State>;
    bool res = std::visit(Visitors::IsAt<PState>{}, state_);
    Log() << "isAt<" << Values::type_t<State> << ">() -> " << res << '\n';
    return res;
  }

  void reset() {
    reset_<Log>();
  }

  bool isComplete() const {
    return isComplete_<Log>();
  }

  bool isStarted() const {
    return isStarted_<Log>();
  }

  bool isRunning() const {
    return isRunning_<Log>();
  }

protected:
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

  template<class FLog, class State>
  bool forceMoveTo(State&& target) {
    using PState = std::remove_cvref_t<State>;
    using NLog = FLog::Next;
    FLog() << "forceMoveTo(" << Values::type_t<State&&> << ")\n";
    using ActionVisitor =
        Visitors::ForceMove<NLog, Edges, EnExListExt, AState, PState, Data>;
    std::visit(ActionVisitor(state_, target, data_), state_);
    return true;
  }

  template<class FLog = Log>
  void reset_() {
    using NLog = FLog::Next;
    FLog() << "reset()\n";
    forceMoveTo<NLog>(Idle{});
  }

  template<class FLog = Log>
  bool isComplete_() const {
    bool res = std::visit(Visitors::IsComplete<FinalStates>{}, state_);
    FLog() << "isComplete() -> " << res << "\n";
    return res;
  }

  template<class FLog = Log>
  bool isStarted_() const {
    bool res = !std::holds_alternative<Idle>(state_);
    FLog() << "isStarted() -> " << res << "\n";
    return res;
  }

  template<class FLog = Log>
  bool isRunning_() const {
    bool res = isStarted_<LogSilent>() && !isComplete_<LogSilent>();
    FLog() << "isRunning() -> " << res << "\n";
    return res;
  }

  AState state_ = Idle{};
  Data data_;
};

template<class Edges, class TEnExList, class States, class InitStates,
         class TFinalStates, class TEvents, class TDeps, class TExtDeps,
         class TLog, bool isCorrect = true>
class SM {
  static_assert(false, "Incorrect data for State Machine!");
};

template<class TEdges, class TEnExList, class TStates, class InitStates,
         class TFinalStates, class TEvents, class... Deps, class TExtDeps,
         class TLog>
class SM<TEdges, TEnExList, TStates, InitStates, TFinalStates, TEvents,
         Tuple<Deps...>, TExtDeps, TLog, true>
    : public SmData<TEdges, TEnExList, TStates, InitStates, TFinalStates,
                    TEvents, Tuple<Deps...>, TExtDeps, TLog> {
  using Base = SmData<TEdges, TEnExList, TStates, InitStates, TFinalStates,
                      TEvents, Tuple<Deps...>, TExtDeps, TLog>;
  using Base::Base;

public:
  using States = Base::States;
  using Edges = Base::Edges;
  using Idle = Base::Idle;

private:
  using StatesExt = Base::StatesExt;
  using EnExListExt = Base::EnExListExt;
  using AState = Base::AState;
  using Data = Base::Data;
  using ExtData = Base::ExtData;
  using Log = Base::Log;
  using LogSilent = Logger::Silent;

public:
  using DepList = Base::DepList;
  using ExtDepList = Base::ExtDepList;
  using Initial = Base::Initial;
  using FinalStates = Base::FinalStates;
  using Events = Base::Events;

  using Base::isAt;
  using Base::isComplete;
  using Base::isRunning;
  using Base::isStarted;
  using Base::reset;

  using Base::acceptEvent;
  using Base::isFinalState;
  using Base::isInitialState;
  using Base::isValidState;

  template<class Event>
  bool process(Event&& event, ExtData& ext) {
    using PEvent = std::remove_cvref_t<Event>;
    using BLog = Log::Base;
    using NLog = Log::Next;
    Log() << "process(";
    BLog().template printCommaSplit<Event&&, ExtData&>();
    BLog() << ")\n";
    if (!Base::template isRunning_<NLog>())
      return false;
    if constexpr (Base::template acceptEvent<PEvent>()) {
      if (!processOnce<NLog>(event, ext)) {
        return false;
      }
      processAnonymous<NLog>(ext);
      return true;
    } else {
      return false;
    }
  }

  template<class State>
  bool start(State&& s, ExtData& ext) {
    using PState = std::remove_cvref_t<State>;
    using BLog = Log::Base;
    using NLog = Log::Next;
    Log() << "start(";
    BLog().template printCommaSplit<PState, ExtData&>() << ")\n";
    if constexpr (Base::template isValidState<PState>()) {
      if constexpr (areSame2<State, PState>)
        forceMoveTo<PState, NLog>(std::move(s), ext);
      else
        forceMoveTo<PState, NLog>(PState(s), ext);
      processAnonymous<PState, NLog>(ext);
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

private:
  template<class FLog, class Event>
  bool processOnce(Event& event, ExtData& ext) {
    assert(Base::template isRunning_<LogSilent>());
    static_assert(areSame2<std::remove_const_t<Event>,
                           std::remove_cvref_t<Event>>);
    using BLog = FLog::Base;
    using NLog = FLog::Next;
    FLog() << "processOnce(";
    BLog().template printCommaSplit<Event&, ExtData&>() << ")\n";
    using ActionVisitor = Visitors::ProcessOnce<NLog, Edges, EnExListExt,
                                                AState, Event, Data, ExtData>;
    return std::visit(ActionVisitor(state_, event, data_, ext), state_);
  }

  // Force move should not trigger on_entry and on_exit actions
  // It MUST be allowed for transition between pseudostates only
  template<class State, class FLog>
  bool forceMoveTo(State&& target, ExtData& ext) {
    static_assert(areSame2<State, std::remove_cvref_t<State>>);
    using BLog = FLog::Base;
    using NLog = FLog::Next;
    FLog() << "forceMoveTo<" << Values::type_t<State> << ">("
           << Values::type_t<ExtData&> << ")\n";
    using ActionVisitor = Visitors::ForceMove<NLog, Edges, EnExListExt, AState,
                                              State, Data, ExtData>;
    std::visit(ActionVisitor(state_, target, data_, ext), state_);
    return true;
  }

  template<class State, class FLog>
  bool processAnonymousOnce(ExtData& ext) {
    static_assert(areSame2<State, std::remove_cvref_t<State>>);
    using BLog = FLog::Base;
    using NLog = FLog::Next;
    FLog() << "processAnonymousOnce<" << Values::type_t<State> << ">("
           << Values::type_t<ExtData&> << ")\n";
    using ActionVisitor =
        Visitors::AnonymousTransitOnce<NLog, Edges, EnExListExt, AState, Data,
                                       ExtData>;
    return ActionVisitor(state_, data_, ext).template call<State>();
  }

  template<class FLog>
  bool processAnonymousOnce(ExtData& ext) {
    using BLog = FLog::Base;
    using NLog = FLog::Next;
    FLog() << "processAnonymousOnce(" << Values::type_t<ExtData&> << ")\n";
    using ActionVisitor =
        Visitors::AnonymousTransitOnce<NLog, Edges, EnExListExt, AState, Data,
                                       ExtData>;
    return std::visit(ActionVisitor(state_, data_, ext), state_);
  }

  template<class State, class FLog>
  bool processAnonymous(ExtData& ext) {
    static_assert(areSame2<State, std::remove_cvref_t<State>>);
    using BLog = FLog::Base;
    using NLog = FLog::Next;
    FLog() << "processAnonymous<" << Values::type_t<State> << ">("
           << Values::type_t<ExtData&> << ")\n";
    if (!processAnonymousOnce<State, NLog>(ext))
      return false;
    while (processAnonymousOnce<NLog>(ext)) {
    }
    return true;
  }

  template<class FLog>
  bool processAnonymous(ExtData& ext) {
    using BLog = FLog::Base;
    using NLog = FLog::Next;
    FLog() << "processAnonymous(" << Values::type_t<ExtData&> << ")\n";
    if (!processAnonymousOnce<NLog>(ext))
      return false;
    while (processAnonymousOnce<NLog>(ext)) {
    }
    return true;
  }

  using Base::data_;
  using Base::state_;
};

template<class TEdges, class TEnExList, class TStates, class InitStates,
         class TFinalStates, class TEvents, class... Deps, class TLog>
class SM<TEdges, TEnExList, TStates, InitStates, TFinalStates, TEvents,
         Tuple<Deps...>, Tuple<>, TLog, true>
    : public SmData<TEdges, TEnExList, TStates, InitStates, TFinalStates,
                    TEvents, Tuple<Deps...>, Tuple<>, TLog> {
  using Base = SmData<TEdges, TEnExList, TStates, InitStates, TFinalStates,
                      TEvents, Tuple<Deps...>, Tuple<>, TLog>;
  using Base::Base;

public:
  using States = Base::States;
  using Edges = Base::Edges;
  using Idle = Base::Idle;

private:
  using StatesExt = Base::StatesExt;
  using EnExListExt = Base::EnExListExt;
  using AState = Base::AState;
  using Data = Base::Data;
  using ExtData = Base::ExtData;
  using Log = Base::Log;
  using LogSilent = Logger::Silent;

public:
  using DepList = Base::DepList;
  using ExtDepList = Base::ExtDepList;
  using Initial = Base::Initial;
  using FinalStates = Base::FinalStates;
  using Events = Base::Events;

  using Base::isAt;
  using Base::isComplete;
  using Base::isRunning;
  using Base::isStarted;
  using Base::reset;

  using Base::acceptEvent;
  using Base::isFinalState;
  using Base::isInitialState;
  using Base::isValidState;

  template<class Event>
  bool process(Event&& event) {
    using PEvent = std::remove_cvref_t<Event>;
    using BLog = Log::Base;
    using NLog = Log::Next;
    Log() << "process(" << Values::type_t<Event&&> << ")\n";
    if (!Base::template isRunning_<NLog>())
      return false;
    if constexpr (Base::template acceptEvent<PEvent>()) {
      if (!processOnce<NLog>(event)) {
        return false;
      }
      processAnonymous<NLog>();
      return true;
    } else {
      return false;
    }
  }

  template<class State>
  bool start(State&& s) {
    using PState = std::remove_cvref_t<State>;
    using BLog = Log::Base;
    using NLog = Log::Next;
    Log() << "start(" << Values::type_t<State&&> << ")\n";
    if constexpr (Base::template isValidState<PState>()) {
      if constexpr (areSame2<State, PState>)
        forceMoveTo<PState, NLog>(std::move(s));
      else
        forceMoveTo<PState, NLog>(auto(s));
      processAnonymous<PState, NLog>();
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

private:
  template<class FLog, class Event>
  bool processOnce(Event& event) {
    assert(Base::template isRunning_<LogSilent>());
    static_assert(areSame2<std::remove_const_t<Event>,
                           std::remove_cvref_t<Event>>);
    using BLog = FLog::Base;
    using NLog = FLog::Next;
    FLog() << "processOnce(" << Values::type_t<Event&> << ")\n";
    using ActionVisitor =
        Visitors::ProcessOnce<NLog, Edges, EnExListExt, AState, Event, Data>;
    return std::visit(ActionVisitor(state_, event, data_), state_);
  }

  // Force move should not trigger on_entry and on_exit actions
  // It MUST be allowed for transition between pseudostates
  template<class State, class FLog>
  bool forceMoveTo(State&& target) {
    static_assert(areSame2<State, std::remove_cvref_t<State>>);
    using BLog = FLog::Base;
    using NLog = FLog::Next;
    FLog() << "forceMoveTo(" << Values::type_t<State&&> << ")\n";
    using ActionVisitor =
        Visitors::ForceMove<NLog, Edges, EnExListExt, AState, State, Data>;
    std::visit(ActionVisitor(state_, target, data_), state_);
    return true;
  }

  template<class State, class FLog>
  bool processAnonymousOnce() {
    static_assert(areSame2<State, std::remove_cvref_t<State>>);
    using BLog = FLog::Base;
    using NLog = FLog::Next;
    FLog() << "processAnonymousOnce<" << Values::type_t<State> << ">()\n";
    using ActionVisitor =
        Visitors::AnonymousTransitOnce<NLog, Edges, EnExListExt, AState, Data>;
    return ActionVisitor(state_, data_).template call<State>();
  }

  template<class FLog>
  bool processAnonymousOnce() {
    using BLog = FLog::Base;
    using NLog = FLog::Next;
    FLog() << "processAnonymousOnce()\n";
    using ActionVisitor =
        Visitors::AnonymousTransitOnce<NLog, Edges, EnExListExt, AState, Data>;
    return std::visit(ActionVisitor(state_, data_), state_);
  }

  template<class State, class FLog>
  bool processAnonymous() {
    static_assert(areSame2<State, std::remove_cvref_t<State>>);
    using BLog = FLog::Base;
    using NLog = FLog::Next;
    FLog() << "processAnonymous<" << Values::type_t<State> << ">()\n";
    if (!processAnonymousOnce<State, NLog>())
      return false;
    while (processAnonymousOnce<NLog>()) {
    }
    return true;
  }

  template<class FLog>
  bool processAnonymous() {
    using BLog = FLog::Base;
    using NLog = FLog::Next;
    FLog() << "processAnonymous()\n";
    if (!processAnonymousOnce<NLog>())
      return false;
    while (processAnonymousOnce<NLog>()) {
    }
    return true;
  }

  using Base::data_;
  using Base::state_;
};

template<class SmTable, class ExtDepList, class Log>
struct SmFromTable_t {
  static_assert(Fun::isNullaryCallable<SmTable>,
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
  // Fails inside CheckEntryExit with a message naming the state.
  static_assert(TL::isList<Convert::CheckEntryExit<EnExList, States>>);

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
                  Deps, ExtDeps, Log>;
};

template<class SmTable, class ExtDepList, class Log>
using SmFromTable = typename SmFromTable_t<SmTable, ExtDepList, Log>::type;
} // namespace Implementation
//--------------------------------------------------------------------------------
// State Machine
//--------------------------------------------------------------------------------

template<class SmTable, class ExtDepList = TL::List<>,
         class Log = Logger::Silent>
class StateMachine
    : public Implementation::SmFromTable<SmTable, ExtDepList, Log> {
  using Base = Implementation::SmFromTable<SmTable, ExtDepList, Log>;
  using Base::Base;
};
} // namespace SM
} // namespace ext
