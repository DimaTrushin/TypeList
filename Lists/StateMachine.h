#pragma once

#include "SMBack.h"
#include "SMConverter.h"
#include "SMLogger.h"
#include <type_traits>
#include <utility>

namespace ext {
namespace SM {
namespace Visitors {
//--------------------------------------------------------------------------------
// IsFinalAt
//--------------------------------------------------------------------------------

// A fold over the final states: a table indexed by the state is slower on g++.
template<class StatesExt, class FinalStates>
struct IsFinalAt;

template<class StatesExt, template<class...> class List, class... Finals>
struct IsFinalAt<StatesExt, List<Finals...>> {
  static bool exec(std::size_t index) noexcept {
    return (... || (int(index) == TL::fast::IndexOfFirst<StatesExt, Finals>));
  }
};
//--------------------------------------------------------------------------------
// ProcessAt
//--------------------------------------------------------------------------------

// Sources: the states with an edge triggered by the event, each once.
template<class Steps, class StatesExt, class Sources>
struct ProcessAt;

template<class Steps, class StatesExt, template<class...> class List,
         class... Sources>
struct ProcessAt<Steps, StatesExt, List<Sources...>> {
  template<class AState, class Data, class Event>
  static bool exec(AState& current, Data& data, Event& event) {
    const int index = int(current.index());
    bool isFired = false;
    // Stops at the current state, whether an edge fired or not: g++ makes a
    // switch of it only then, and a helper per source is not inlined.
    static_cast<void>(
        ((index == TL::fast::IndexOfFirst<StatesExt, Sources> &&
          (isFired = Steps::template process<Sources>(current, data, event),
           true)) ||
         ...));
    return isFired;
  }
};
//--------------------------------------------------------------------------------
// ForceMove
//--------------------------------------------------------------------------------

template<class Steps, class AState, class Data, class Target>
struct ForceMove {
  template<class Source>
  void operator()(Source&) const {
    Steps::template force<Source>(state_, data_, target_);
  }

  AState& state_;
  Data& data_;
  Target& target_;
};
} // namespace Visitors

template<class... Ts>
struct Data {};

struct DeducedData {};

template<class T>
constexpr bool isDataSpec = false;

template<class... Ts>
constexpr bool isDataSpec<Data<Ts...>> = true;

template<>
inline constexpr bool isDataSpec<DeducedData> = true;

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

template<class Arg, class DataTypes>
struct CheckDataArgKnown_t {
  static constexpr bool isInternalData = TL::fast::Contains<DataTypes, Arg>;
  static_assert(isInternalData,
                "An argument of the State Machine constructor MUST be of one "
                "of its internal data types (no conversions)!");
  using type = TL::List<>;
};

template<class Arg, class DataTypes>
struct CheckDataArgOnce_t {
  static constexpr bool isPassedOnce = False<Arg>;
  static_assert(isPassedOnce, "An internal data type MUST be passed to the "
                              "State Machine constructor at most once!");
  using type = TL::List<>;
};

template<class Dep, class DataTypes>
struct CheckDataDefault_t {
  static constexpr bool isDefaultConstructible =
      std::is_default_constructible_v<Dep>;
  static_assert(isDefaultConstructible,
                "Internal data not passed to the State Machine constructor "
                "MUST be default constructible!");
  using type = TL::List<>;
};

template<template<class, class> class Check, class Context>
struct Defer {
  template<class T>
  using Of = Type_t<Check<T, Context>>;
};

// The checks of the offending candidates, for Back::ReportFirstCheck.
template<template<class, class> class Check, class Offending, class Context>
using DeferEach =
    TL::fast::Map<Defer<Check, Context>::template Of, Offending>;

template<bool isValid, class Check>
using DeferUnless = IfElse<isValid, TL::List<>, TL::List<Type_t<Check>>>;

template<template<class, class> class Check, class Offending, class Context>
using ReportFirst =
    Back::ReportFirstCheck<DeferEach<Check, Offending, Context>>;

template<class DataTypes, class... Args>
struct CheckDataArgs_t {
  template<class Arg>
  using isUnknown_t = Bool_t<!TL::fast::Contains<DataTypes, Arg>>;
  template<class Arg>
  using isRepeated_t = Bool_t<(0 + ... + (areSame2<Arg, Args> ? 1 : 0)) != 1>;
  template<class Dep>
  using isMissing_t = Bool_t<!(areSame2<Dep, Args> || ...) &&
                             !std::is_default_constructible_v<Dep>>;

  using Unknown = TL::fast::Filter<isUnknown_t, TL::List<Args...>>;
  using Repeated = TL::fast::Filter<isRepeated_t, TL::List<Args...>>;
  using Missing = TL::fast::Filter<isMissing_t, DataTypes>;

  using type = typename IfElse<
      !TL::fast::isEmpty<Unknown>,
      ReportFirst<CheckDataArgKnown_t, Unknown, DataTypes>,
      IfElse<!TL::fast::isEmpty<Repeated>,
             ReportFirst<CheckDataArgOnce_t, Repeated, DataTypes>,
             ReportFirst<CheckDataDefault_t, Missing, DataTypes>>>::type;
};

template<class... Deps>
struct TupleHelper<Tuple<Deps...>> {
  using Data = Tuple<Deps...>;
  template<class... Args>
  static Data make(Args&&... args) {
    using Check =
        CheckDataArgs_t<TL::List<Deps...>, std::remove_cvref_t<Args>...>;
    static_assert(TL::isList<typename Check::type>);
    return Data{pick<Deps>(std::forward<Args>(args)...)...};
  }

private:
  template<class Dep, class... Args>
  static Dep pick(Args&&... args) {
    using ArgList = TL::List<std::remove_cvref_t<Args>...>;
    constexpr int index = TL::fast::IndexOfFirst<ArgList, Dep>;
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

template<class Spec, class TLog>
class SmData;

namespace detail {
template<class Spec, class TLog>
void bindSmData(const SmData<Spec, TLog>&);
} // namespace detail

template<class T>
constexpr bool isSmData = requires(const T& t) { detail::bindSmData(t); };
//--------------------------------------------------------------------------------
// State Machine implementation
//--------------------------------------------------------------------------------

template<class Spec, class TLog>
class SmData {
public:
  using States = Spec::States;
  using Edges = Spec::Edges;
  using Idle = Back::IdleState;

protected:
  using StatesExt = Spec::StatesExt;
  using EnExListExt = Spec::EnExListExt;
  using AState = Spec::AState;
  using Data = Spec::Data;
  using Log = TLog;
  using BLog = Log::Base;
  using LogSilent = Logger::None;
  using Self = SmData;
  using SelfSilent = SmData<Spec, LogSilent>;

public:
  using DepList = TL::fast::Convert<Data, TL::List>;
  using Initial = Spec::Initial;
  using FinalStates = Spec::FinalStates;
  using Events = Spec::Events;

private:
  template<class Spec2, class TLog2>
  friend class SmData;

  struct Silent {};

  template<class TLog2>
  SmData(const SmData<Spec, TLog2>& other, Silent)
      : state_(other.state_), data_(other.data_) {
  }

  template<class TLog2>
  SmData(SmData<Spec, TLog2>&& other, Silent) noexcept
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
  SmData() : data_(TupleHelper<Data>::make()) {
    if constexpr (Logger::isOn<Log>)
      Log() << "SM()\n";
  }

  template<class... Args>
    requires((!isSmData<std::remove_cvref_t<Args>> ||
              TL::fast::Contains<DepList, std::remove_cvref_t<Args>>) &&
             ...)
  explicit SmData(Args&&... args)
      : data_(TupleHelper<Data>::make(std::forward<Args>(args)...)) {
    if constexpr (Logger::isOn<Log>) {
      Log() << "SM(";
      BLog().template printCommaSplit<Args...>();
      BLog() << ") -> " << Values::type_t<Data> << '\n';
    }
  }

  SmData(const SmData& other) : SmData(other, Silent{}) {
    if constexpr (Logger::isOn<Log>)
      Log() << "SM(const SM&)\n";
  }

  SmData(SmData&& other) noexcept : SmData(std::move(other), Silent{}) {
    if constexpr (Logger::isOn<Log>)
      Log() << "SM(SM&&)\n";
  }

  SmData& operator=(const SmData& other) {
    move_asignment_silent(this, SelfSilent(other, Silent{}));
    if constexpr (Logger::isOn<Log>)
      Log() << "op=(const SM&)\n";
    return *this;
  }

  SmData& operator=(SmData&& other) noexcept {
    SelfSilent tmp = SelfSilent(std::move(other), Silent{});
    std::swap(state_, tmp.state_);
    std::swap(data_, tmp.data_);
    if constexpr (Logger::isOn<Log>)
      Log() << "op=(SM&&)\n";
    return *this;
  }

  // An on_exit that throws here terminates the program.
  ~SmData() noexcept {
    if constexpr (Logger::isOn<Log>)
      Log() << "~SM()\n";
    reset();
  }

  template<class TLog2>
  SmData(const SmData<Spec, TLog2>& other) : SmData(other, Silent{}) {
    if constexpr (Logger::isOn<Log>)
      Log() << "SM<Log1>(const SM<Log2>&)\n";
  }

  template<class TLog2>
  SmData(SmData<Spec, TLog2>&& other) noexcept
      : SmData(std::move(other), Silent{}) {
    if constexpr (Logger::isOn<Log>)
      Log() << "SM<Log1>(SM<Log2>&&)\n";
  }

  template<class State>
  bool isAt() const {
    using PState = std::remove_cvref_t<State>;
    constexpr int index = TL::fast::IndexOfFirst<StatesExt, PState>;
    bool res = int(state_.index()) == index;
    if constexpr (Logger::isOn<Log>)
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
  template<class State>
  static constexpr bool isValidState() noexcept {
    using PState = std::remove_cvref_t<State>;
    return TL::fast::Contains<States, PState>;
  }

  template<class State>
  static constexpr bool isFinalState() noexcept {
    using PState = std::remove_cvref_t<State>;
    return TL::fast::Contains<FinalStates, PState>;
  }

  template<class State>
  static constexpr bool isInitialState() noexcept {
    using PState = std::remove_cvref_t<State>;
    return areSame2<Initial, PState>;
  }

  template<class FLog>
  using Steps = Back::Transitions<Spec, FLog>;

  template<class FLog, class State>
  void forceMoveTo(State&& target) {
    static_assert(areSame2<State, std::remove_cvref_t<State>>);
    using NLog = FLog::Next;
    if constexpr (Logger::isOn<FLog>)
      FLog() << "forceMoveTo(" << Values::type_t<State&&> << ")\n";
    using Visitor = Visitors::ForceMove<Steps<NLog>, AState, Data, State>;
    std::visit(Visitor{state_, data_, target}, state_);
  }

  template<class FLog = Log>
  void reset_() {
    using NLog = FLog::Next;
    if constexpr (Logger::isOn<FLog>)
      FLog() << "reset()\n";
    forceMoveTo<NLog>(Idle{});
  }

  template<class FLog = Log>
  bool isComplete_() const {
    bool res =
        Visitors::IsFinalAt<StatesExt, FinalStates>::exec(state_.index());
    if constexpr (Logger::isOn<FLog>)
      FLog() << "isComplete() -> " << res << "\n";
    return res;
  }

  template<class FLog = Log>
  bool isStarted_() const {
    constexpr std::size_t idle = TL::fast::IndexOfFirst<StatesExt, Idle>;
    bool res = state_.index() != idle;
    if constexpr (Logger::isOn<FLog>)
      FLog() << "isStarted() -> " << res << "\n";
    return res;
  }

  template<class FLog = Log>
  bool isRunning_() const {
    bool res = isStarted_<LogSilent>() && !isComplete_<LogSilent>();
    if constexpr (Logger::isOn<FLog>)
      FLog() << "isRunning() -> " << res << "\n";
    return res;
  }

  AState state_ = Idle{};
  Data data_;
};

template<class Event, class Events>
struct CheckEventInTable_t {
  static_assert(TL::fast::Contains<Events, Event>,
                "The event of process() MUST be an event of the transition "
                "table (accepts<Event> tells whether it is)!");
  using type = TL::List<Event>;
};

template<class Spec, class TLog>
class SM : public SmData<Spec, TLog> {
  using Base = SmData<Spec, TLog>;
  using Base::Base;

public:
  using States = Base::States;
  using Edges = Base::Edges;
  using Idle = Base::Idle;

private:
  using StatesExt = Base::StatesExt;
  using EnExListExt = Base::EnExListExt;
  using Log = Base::Log;
  using LogSilent = Logger::None;
  template<class FLog>
  using Steps = Base::template Steps<FLog>;

public:
  using DepList = Base::DepList;
  using Initial = Base::Initial;
  using FinalStates = Base::FinalStates;
  using Events = Base::Events;

  using Base::isAt;
  using Base::isComplete;
  using Base::isRunning;
  using Base::isStarted;
  using Base::reset;

  using Base::isFinalState;
  using Base::isInitialState;
  using Base::isValidState;

  template<class Event>
  static constexpr bool accepts =
      TL::fast::Contains<Events, std::remove_cvref_t<Event>>;

  template<class Event>
  bool process(Event&& event) {
    using PEvent = std::remove_cvref_t<Event>;
    static_assert(
        TL::isList<typename CheckEventInTable_t<PEvent, Events>::type>);
    using NLog = Log::Next;
    if constexpr (Logger::isOn<Log>)
      Log() << "process(" << Values::type_t<Event&&> << ")\n";
    if (!Base::template isRunning_<NLog>())
      return false;
    return processOnce<NLog>(event);
  }

  template<class State>
  bool start(State&& s) {
    using PState = std::remove_cvref_t<State>;
    using NLog = Log::Next;
    if constexpr (Logger::isOn<Log>)
      Log() << "start(" << Values::type_t<State&&> << ")\n";
    if constexpr (Base::template isValidState<PState>()) {
      if constexpr (areSame2<State, PState>)
        Base::template forceMoveTo<NLog>(std::move(s));
      else
        Base::template forceMoveTo<NLog>(auto(s));
      Steps<NLog>::template complete<PState>(state_, data_);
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
    static_assert(
        areSame2<std::remove_const_t<Event>, std::remove_cvref_t<Event>>);
    using NLog = FLog::Next;
    if constexpr (Logger::isOn<FLog>)
      FLog() << "processOnce(" << Values::type_t<Event&> << ")\n";
    using Sources =
        typename Steps<NLog>::template SourcesOf<std::remove_const_t<Event>>;
    return Visitors::ProcessAt<Steps<NLog>, StatesExt, Sources>::exec(
        state_, data_, event);
  }

  using Base::data_;
  using Base::state_;
};

template<class Option, class Context>
struct CheckOptionKind_t {
  static constexpr bool isKnownOption = False<Option>;
  static_assert(isKnownOption,
                "The arguments of State Machine template after the transition "
                "table MUST be SM::Data<...>, SM::DeducedData or a logger "
                "(derived from SM::Logger::Tag)!");
  using type = TL::List<>;
};

template<class Option, class Context>
struct CheckOneDataSpec_t {
  static constexpr bool isOnlyDataSpec = False<Option>;
  static_assert(isOnlyDataSpec,
                "State Machine template MUST get at most one data "
                "specification (SM::Data<...> or SM::DeducedData)!");
  using type = TL::List<>;
};

template<class Option, class Context>
struct CheckOneLogger_t {
  static constexpr bool isOnlyLogger = False<Option>;
  static_assert(isOnlyLogger,
                "State Machine template MUST get at most one logger!");
  using type = TL::List<>;
};

template<class... Options>
struct SmOptions {
  template<class T>
  using isDataSpec_t = Bool_t<isDataSpec<T>>;
  template<class T>
  using isLogger_t = Bool_t<Logger::isLogger<T>>;
  template<class T>
  using isUnknown_t = Bool_t<!isDataSpec<T> && !Logger::isLogger<T>>;
  template<class List>
  using AllButFirst = TL::fast::PopFront<List, !TL::fast::isEmpty<List>>;

  using DataSpecs = TL::fast::Filter<isDataSpec_t, TL::List<Options...>>;
  using Loggers = TL::fast::Filter<isLogger_t, TL::List<Options...>>;
  using Unknown = TL::fast::Filter<isUnknown_t, TL::List<Options...>>;
  using Check = IfElse<
      !TL::fast::isEmpty<Unknown>,
      ReportFirst<CheckOptionKind_t, Unknown, void>,
      IfElse<(TL::fast::Size<DataSpecs> > 1),
             ReportFirst<CheckOneDataSpec_t, AllButFirst<DataSpecs>, void>,
             ReportFirst<CheckOneLogger_t, AllButFirst<Loggers>, void>>>;

  using DataSpec = TL::fast::Front<TL::fast::Append<DataSpecs, DeducedData>>;
  using Log = TL::fast::Front<TL::fast::Append<Loggers, Logger::None>>;
};

template<class DataSpec, class StatesEvents>
struct DataSpecOf_t;

template<class StatesEvents>
struct DataSpecOf_t<DeducedData, StatesEvents> {
  static constexpr bool isExplicit = false;
  using type = TL::List<>;
};

template<class T, class StatesEvents>
struct CheckListedDataType_t {
  static constexpr bool isDecayed = areSame2<T, std::remove_cvref_t<T>>;
  static constexpr bool isStateOrEvent = TL::fast::Contains<StatesEvents, T>;
  static_assert(isDecayed, "The types in SM::Data<...> MUST NOT be "
                           "references or cv-qualified!");
  static_assert(!isDecayed || !isStateOrEvent,
                "The types in SM::Data<...> MUST NOT be states or events!");
  using type = TL::List<>;
};

template<class T, class StatesEvents>
struct CheckListedOnce_t {
  static constexpr bool isListedOnce = False<T>;
  static_assert(isListedOnce,
                "Each type MUST be listed in SM::Data<...> only once!");
  using type = TL::List<>;
};

template<class... Ts, class StatesEvents>
struct DataSpecOf_t<Data<Ts...>, StatesEvents> {
  template<class T>
  using isInvalid_t =
      Bool_t<!areSame2<T, std::remove_cvref_t<T>> ||
             TL::fast::Contains<StatesEvents, std::remove_cvref_t<T>>>;
  template<class T>
  using isRepeated_t = Bool_t<(0 + ... + (areSame2<T, Ts> ? 1 : 0)) != 1>;

  using Invalid = TL::fast::Filter<isInvalid_t, TL::List<Ts...>>;
  using Repeated = TL::fast::Filter<isRepeated_t, TL::List<Ts...>>;
  using Check = typename IfElse<
      !TL::fast::isEmpty<Invalid>,
      ReportFirst<CheckListedDataType_t, Invalid, StatesEvents>,
      ReportFirst<CheckListedOnce_t, Repeated, StatesEvents>>::type;

  static constexpr bool isExplicit = true;
  using type = TL::fast::Diff<
      TL::fast::NoDuplicates<TL::List<std::remove_cvref_t<Ts>...>>,
      StatesEvents>;
};

template<class SmTable>
struct CheckIsTable_t {
  static constexpr bool isTransitionTable = False<SmTable>;
  static_assert(isTransitionTable, "The first argument of State Machine "
                                   "template MUST be a transition table!");
  using type = TL::List<>;
};

template<class InitStates>
struct CheckOneInitial_t {
  static constexpr bool isOneInitial = False<InitStates>;
  static_assert(isOneInitial, "There MUST be only one initial state!");
  using type = TL::List<>;
};

template<class State, class Context>
struct CheckFinalNoOutEdges_t {
  static constexpr bool hasNoOutEdges = False<State>;
  static_assert(hasNoOutEdges, "There MUST be no out edges for final states!");
  using type = TL::List<>;
};

template<class T, class Context>
struct CheckStateNotEvent_t {
  static constexpr bool isEitherStateOrEvent = False<T>;
  static_assert(isEitherStateOrEvent,
                "There MUST be no common type in States and Events!");
  using type = TL::List<>;
};

template<class State, class Context>
struct CheckInitialNotFinal_t {
  static constexpr bool isEitherInitialOrFinal = False<State>;
  static_assert(isEitherInitialOrFinal,
                "A state can not be initial and final at the same time!");
  using type = TL::List<>;
};

template<class State, class Context>
struct CheckNothrowMove_t {
  static constexpr bool isNothrowMovable = False<State>;
  static_assert(isNothrowMovable,
                "Every state MUST be nothrow move constructible!");
  using type = TL::List<>;
};

template<class AEdges>
struct CheckAnonymousDAG_t {
  static constexpr bool isWithoutLoops = False<AEdges>;
  static_assert(isWithoutLoops,
                "Anonymous transitions MUST be without loops!");
  using type = TL::List<>;
};

// The lists of the machine of a table and the table checks. No check fails
// here: clang reports each use of a class with a failed static_assert.
template<class SmTable>
struct TableLists {
  static constexpr bool isTable = Fun::isNullaryCallable<SmTable>;
  using Data = typename IfElse<isTable,
                               Convert::ExtractTransitionData_t<SmTable>,
                               Type_t<TL::List<TL::List<>, TL::List<>>>>::type;

  using EdgeList = Convert::EdgeList<Data>;
  using EnExList = Convert::EnExList<Data>;
  using States = Convert::ExtractStates<Data>;
  using InitStates = Convert::ExtractInitialStates<Data>;
  using FinalStates = Convert::ExtractFinalStates<Data>;
  using Events = Convert::ExtractEvents<EdgeList>;
  using EdgesAll = Convert::TrimEdges<EdgeList>;
  using Edges = Back::DropInvalidEdgeFunctions<EdgesAll>;
  using EnExListAll = Convert::ExtractEntryExit<EnExList, States>;
  using EnExListT = Back::DropInvalidEntryExit<EnExListAll, States, Events>;

  using AEdges = TL::fast::Filter<
      Back::EdgeOp::changesState_t,
      TL::fast::Filter<Back::EdgeOp::isAnonymous_t, Edges>>;
  template<class State>
  using hasOutEdges_t = Bool_t<!Back::hasNoOutEdges<Edges, State>>;
  template<class State>
  using isThrowing_t = Bool_t<!std::is_nothrow_move_constructible_v<State>>;
  // In this order; only the first failed check is reported.
  using TableChecks = TL::fast::Merge<
      DeferUnless<isTable, CheckIsTable_t<SmTable>>,
      Convert::EntryExitChecks<EnExList, States>,
      DeferUnless<TL::fast::Size<InitStates> == 1,
                  CheckOneInitial_t<InitStates>>,
      DeferEach<CheckFinalNoOutEdges_t,
                TL::fast::Filter<hasOutEdges_t, FinalStates>, void>,
      DeferEach<CheckStateNotEvent_t, TL::fast::Intersect2<States, Events>,
                void>,
      DeferEach<CheckInitialNotFinal_t,
                TL::fast::Intersect2<InitStates, FinalStates>, void>,
      DeferEach<CheckNothrowMove_t, TL::fast::Filter<isThrowing_t, States>,
                void>,
      Back::DeadEdgeChecks<Edges>,
      DeferUnless<Back::isDAG<AEdges>, CheckAnonymousDAG_t<AEdges>>>;

  static constexpr bool isValid = TL::fast::isEmpty<TableChecks>;
  template<class State>
  using InertNode = TL::List<Core::NoAction, State, Core::NoAction>;
  // After a failed table check the machine has no transitions and no entry
  // or exit actions, so that it adds no errors (an anonymous cycle would be
  // unrolled without end).
  using MachineEdges = IfElse<isValid, Edges, TL::List<>>;
  using MachineEnExList =
      IfElse<isValid, EnExListT, TL::fast::Map<InertNode, States>>;
  using MachineInitial = TL::fast::Front<
      IfElse<isValid, InitStates, TL::List<Back::IdleState>>>;
  using MachineFinalStates = IfElse<isValid, FinalStates, TL::List<>>;
};

template<class Spec>
class StateVariant
    : public TL::fast::Convert<typename Spec::StatesExt, std::variant> {
  using Base = TL::fast::Convert<typename Spec::StatesExt, std::variant>;

public:
  using Base::Base;
  using Base::operator=;
};

// SM and Back::Transitions are parametrised by this tag instead of the lists,
// so that the names of their instances stay short.
template<class SmTable, class TData>
struct SmSpec {
  using Table = TableLists<SmTable>;
  using States = Table::States;
  using Edges = Table::MachineEdges;
  using StatesExt = TL::fast::PushFront1<Back::IdleState, States>;
  using EnExListExt =
      TL::fast::PushFront1<Back::IdleEnEx, typename Table::MachineEnExList>;
  using AState = StateVariant<SmSpec>;
  using Initial = Table::MachineInitial;
  using FinalStates = Table::MachineFinalStates;
  using Events = Table::Events;
  using Data = TData;
};

template<class SmTable, class... Options>
struct SmFromTable_t {
  using SmOpts = SmOptions<Options...>;
  static_assert(TL::isList<typename SmOpts::Check::type>);
  using Log = SmOpts::Log;
  using Table = TableLists<SmTable>;
  using States = Table::States;
  using Events = Table::Events;
  using Edges = Table::Edges;
  using EnExListT = Table::EnExListT;
  // Fails inside CheckEdgeParamAt_t with a message naming the edge.
  static_assert(TL::isList<Back::CheckEdgeParams<typename Table::EdgesAll>>);
  static_assert(TL::isList<Back::CheckEntryExitParams<
                    typename Table::EnExListAll, States, Events>>);
  static_assert(TL::isList<
                typename Back::ReportFirstCheck<typename Table::TableChecks>::
                    type>);

  using DataSpec =
      DataSpecOf_t<typename SmOpts::DataSpec, TL::fast::Merge2<States, Events>>;
  static_assert(TL::isList<typename DataSpec::type>);
  using Listed = DataSpec::type;
  using SignatureDeps = Back::ExtractDependencies<Edges, EnExListT>;
  static_assert(
      TL::isList<
          typename IfElse<DataSpec::isExplicit,
                          Back::CheckDataListed_t<Edges, EnExListT, Listed>,
                          Type_t<TL::List<>>>::type>);
  using Deps =
      IfElse<DataSpec::isExplicit,
             TL::fast::Convert<
                 TL::fast::NoDuplicates<TL::fast::Merge2<
                     Listed, TL::fast::Convert<SignatureDeps, TL::List>>>,
                 Values::Tuple>,
             SignatureDeps>;

  using type = SM<SmSpec<SmTable, Deps>, Log>;
};

template<class SmTable, class... Options>
using SmFromTable = typename SmFromTable_t<SmTable, Options...>::type;
} // namespace Implementation
//--------------------------------------------------------------------------------
// State Machine
//--------------------------------------------------------------------------------

// Options, in any order, each at most once: the data specification
// (SM::Data<...> or SM::DeducedData, the default) and the logger
// (Logger::None by default, see Logger::Tag).
template<class SmTable, class... Options>
class StateMachine : public Implementation::SmFromTable<SmTable, Options...> {
  using Base = Implementation::SmFromTable<SmTable, Options...>;
  using Base::Base;
};
} // namespace SM
} // namespace ext
