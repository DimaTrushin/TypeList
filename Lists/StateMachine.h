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
  static bool exec([[maybe_unused]] std::size_t index) noexcept {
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
using DeferEach = TL::fast::Map<Defer<Check, Context>::template Of, Offending>;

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

enum class StateQuery { IsAt, Start };

// A machine with a failed check accepts any type, so that it adds no
// errors.
template<StateQuery query, class State, class Spec>
struct CheckStateInTable_t {
  static constexpr bool isAt = query == StateQuery::IsAt;
  using Known = IfElse<isAt, typename Spec::StatesExt, typename Spec::States>;
  static constexpr bool isKnown =
      TL::fast::Contains<Known, State> || !Spec::isValid;
  static_assert(!isAt || isKnown,
                "The state of isAt<State>() MUST be a state of the transition "
                "table or Idle (isValidState<State> tells whether it is)!");
  static_assert(isAt || isKnown,
                "The state of start() MUST be a state of the transition table "
                "(isValidState<State> tells whether it is)!");
  using type = TL::List<State>;
};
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

public:
  using DepList = TL::fast::Convert<Data, TL::List>;
  using Initial = Spec::Initial;
  using FinalStates = Spec::FinalStates;
  using Events = Spec::Events;

private:
  template<class Spec2, class TLog2>
  friend class SmData;

  static constexpr bool isCopyable = std::is_copy_constructible_v<AState> &&
                                     std::is_copy_constructible_v<Data>;
  static constexpr bool isNothrowMovable =
      std::is_nothrow_move_constructible_v<Data>;

  // Copy and move from the machine with any logger.
  struct Transfer {};

  template<class TLog2>
  SmData(const SmData<Spec, TLog2>& other, Transfer)
      : data_(other.data_), state_(other.state_) {
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(EXT_IS_SAME(TLog2, Log)
                              ? Logger::Lifetime::Copy
                              : Logger::Lifetime::CopyFromOtherLogger);
  }

  template<class TLog2>
  SmData(SmData<Spec, TLog2>&& other, Transfer)
      : data_(std::move(other.data_)),
        state_(std::exchange(other.state_, Idle{})) {
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(EXT_IS_SAME(TLog2, Log)
                              ? Logger::Lifetime::Move
                              : Logger::Lifetime::MoveFromOtherLogger);
  }

  // Takes state, leaving it in Idle, and data. The machine is in Idle if an
  // on_exit or the assignment of the data throws.
  void replaceBy(AState&& state, Data&& data) {
    using IdleOnThrow =
        typename Steps::template IdleOnThrow<Steps::areNothrowExits_t::value>;
    IdleOnThrow guard(state_);
    forceMoveTo(Idle{});
    guard.done();
    data_ = std::move(data);
    state_ = std::exchange(state, Idle{});
  }

public:
  SmData() : data_(TupleHelper<Data>::make()) {
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(Logger::Construct<>{});
  }

  template<class... Args>
    requires((!isSmData<std::remove_cvref_t<Args>> ||
              TL::fast::Contains<DepList, std::remove_cvref_t<Args>>) &&
             ...)
  explicit SmData(Args&&... args)
      : data_(TupleHelper<Data>::make(std::forward<Args>(args)...)) {
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(Logger::Construct<Args...>{});
  }

  SmData(const SmData& other)
    requires(isCopyable)
      : SmData(other, Transfer{}) {
  }

  SmData(SmData&& other) noexcept(isNothrowMovable)
      : SmData(std::move(other), Transfer{}) {
  }

  template<class TLog2>
  SmData(const SmData<Spec, TLog2>& other)
    requires(isCopyable)
      : SmData(other, Transfer{}) {
  }

  template<class TLog2>
  SmData(SmData<Spec, TLog2>&& other) noexcept(isNothrowMovable)
      : SmData(std::move(other), Transfer{}) {
  }

  SmData& operator=(const SmData& other)
    requires(isCopyable)
  {
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(Logger::Lifetime::CopyAssign);
    replaceBy(auto(other.state_), auto(other.data_));
    return *this;
  }

  SmData&
  operator=(SmData&& other) noexcept(std::is_nothrow_move_assignable_v<Data> &&
                                     Steps::areNothrowExits_t::value) {
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(Logger::Lifetime::MoveAssign);
    if (this != EXT_ADDRESSOF(other))
      replaceBy(std::move(other.state_), std::move(other.data_));
    return *this;
  }

  // An on_exit that throws here terminates the program.
  ~SmData() noexcept {
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(Logger::Lifetime::Destroy);
    forceMoveTo(Idle{});
  }

  template<class State>
  bool isAt() const {
    using PState = std::remove_cvref_t<State>;
    static_assert(TL::isList<typename CheckStateInTable_t<StateQuery::IsAt,
                                                          PState, Spec>::type>);
    constexpr int index = TL::fast::IndexOfFirst<StatesExt, PState>;
    return int(state_.index()) == index;
  }

  void reset() {
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(Logger::Reset{});
    forceMoveTo(Idle{});
  }

  bool isComplete() const {
    return Visitors::IsFinalAt<StatesExt, FinalStates>::exec(state_.index());
  }

  bool isStarted() const {
    constexpr std::size_t idle = TL::fast::IndexOfFirst<StatesExt, Idle>;
    return state_.index() != idle;
  }

  bool isRunning() const {
    return isStarted() && !isComplete();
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

  using Steps = Back::Transitions<Spec, Log>;

  template<class State>
  void forceMoveTo(State&& target) {
    static_assert(areSame2<State, std::remove_cvref_t<State>>);
    using Visitor = Visitors::ForceMove<Steps, AState, Data, State>;
    std::visit(Visitor{state_, data_, target}, state_);
  }

  // The data first: a throwing move of the data leaves the state of the
  // source machine in place.
  Data data_;
  AState state_ = Idle{};
};

// A machine with a failed check accepts any type, so that it adds no errors.
template<class Event, class Spec>
struct CheckEventInTable_t {
  static constexpr bool isKnown =
      TL::fast::Contains<typename Spec::Events, Event> || !Spec::isValid;
  static_assert(isKnown,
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
  using Steps = Base::Steps;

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
    static_assert(TL::isList<typename CheckEventInTable_t<PEvent, Spec>::type>);
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(Logger::Process<PEvent>{event});
    if (!Base::isRunning())
      return false;
    return processOnce(event);
  }

  template<class State>
  bool start(State&& s) {
    using PState = std::remove_cvref_t<State>;
    static_assert(TL::isList<typename CheckStateInTable_t<StateQuery::Start,
                                                          PState, Spec>::type>);
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(Logger::Start<PState>{s});
    if constexpr (Base::template isValidState<PState>()) {
      if constexpr (areSame2<State, PState>)
        Base::forceMoveTo(std::move(s));
      else
        Base::forceMoveTo(auto(s));
      Steps::template complete<PState>(state_, data_);
      return true;
    } else {
      // Only after a failed check.
      return false;
    }
  }

  template<class State>
  bool start() {
    using PState = std::remove_cvref_t<State>;
    static_assert(TL::isList<typename CheckStateInTable_t<StateQuery::Start,
                                                          PState, Spec>::type>);
    // A type that is not a state is not constructed, so that a type without
    // a default constructor adds no error.
    if constexpr (Base::template isValidState<PState>())
      return start<PState>(PState{});
    else
      return false;
  }

  bool start() {
    return start<Initial>();
  }

private:
  template<class Event>
  bool processOnce(Event& event) {
    assert(Base::isRunning());
    static_assert(
        areSame2<std::remove_const_t<Event>, std::remove_cvref_t<Event>>);
    using Sources =
        typename Steps::template SourcesOf<std::remove_const_t<Event>>;
    return Visitors::ProcessAt<Steps, StatesExt, Sources>::exec(state_, data_,
                                                                event);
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
  using Checks = TL::fast::Merge<
      DeferEach<CheckOptionKind_t, Unknown, void>,
      DeferEach<CheckOneDataSpec_t, AllButFirst<DataSpecs>, void>,
      DeferEach<CheckOneLogger_t, AllButFirst<Loggers>, void>>;

  using DataSpec = TL::fast::Front<TL::fast::Append<DataSpecs, DeducedData>>;
  using Log = TL::fast::Front<TL::fast::Append<Loggers, Logger::None>>;
};

template<class DataSpec, class StatesEvents>
struct DataSpecOf_t;

template<class StatesEvents>
struct DataSpecOf_t<DeducedData, StatesEvents> {
  static constexpr bool isExplicit = false;
  using Checks = TL::List<>;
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
  using Checks =
      TL::fast::Merge2<DeferEach<CheckListedDataType_t, Invalid, StatesEvents>,
                       DeferEach<CheckListedOnce_t, Repeated, StatesEvents>>;

  static constexpr bool isExplicit = true;
  using type = TL::fast::Diff<
      TL::fast::NoDuplicates<TL::List<std::remove_cvref_t<Ts>...>>,
      StatesEvents>;
};

template<class Dep, class Derived>
struct CheckDeducedNotBase_t {
  static constexpr bool isNotBase = False<Dep>;
  static_assert(isNotBase,
                "A deduced internal data type MUST NOT be a base class of a "
                "state or event: take the state or event itself, or list the "
                "type in SM::Data<...> if it is internal data!");
  using type = TL::List<>;
};

template<class StatesEvents>
struct DerivedIn {
  template<class Dep>
  struct Of {
    template<class T>
    using isDerived_t = Bool_t<EXT_IS_BASE_OF(Dep, T)>;
    using type = TL::fast::Filter<isDerived_t, StatesEvents>;
  };

  template<class Dep>
  using hasDerived_t = Bool_t<!TL::fast::isEmpty<typename Of<Dep>::type>>;
  template<class Dep>
  using Deferred = Type_t<
      CheckDeducedNotBase_t<Dep, TL::fast::Front<typename Of<Dep>::type>>>;
};

// The checks of the deduced data types that are base classes of states or
// events, for Back::ReportFirstCheck; CheckDeducedNotBase_t names the data
// type and the first state or event derived from it.
template<class Deps, class StatesEvents>
using DeducedDataChecks = TL::fast::Map<
    DerivedIn<StatesEvents>::template Deferred,
    TL::fast::Filter<DerivedIn<StatesEvents>::template hasDerived_t, Deps>>;

struct CallName {
  void operator()();
};

template<class T>
struct CallNameProbe : T, CallName {};

// The name operator() is ambiguous in CallNameProbe<T> if T declares one.
template<class T>
concept declaresCallOperator = std::is_class_v<T> && !std::is_final_v<T> &&
                               !requires { &CallNameProbe<T>::operator(); };

enum class TableDiagnostic { Library, Compiler };

// The operator() of a class that is not callable without arguments, and not
// one non-template function, is overloaded, a template or did not compile.
template<class SmTable>
constexpr TableDiagnostic diagnosticOf =
    declaresCallOperator<SmTable> && !Fun::isNullaryCallable<SmTable> &&
            !Fun::hasUniqueCallOperator<SmTable>
        ? TableDiagnostic::Compiler
        : TableDiagnostic::Library;

template<class SmTable, TableDiagnostic>
struct ReportNotTable_t {
  static constexpr bool isTransitionTable = False<SmTable>;
  static_assert(isTransitionTable,
                "The first argument of State Machine template MUST be a "
                "transition table: a class whose constexpr operator()() "
                "returns transition(...)!");
  using type = TL::List<>;
};

// The call gives the error of the compiler, or none if the compiler has
// reported the operator() already.
template<class SmTable>
struct ReportNotTable_t<SmTable, TableDiagnostic::Compiler> {
  using Result = decltype(std::declval<SmTable>()());
  using type = TL::List<>;
};

template<class SmTable>
struct CheckIsTable_t : ReportNotTable_t<SmTable, diagnosticOf<SmTable>> {};

// A rejected guard or action has been reported where it entered the table
// (DSL::FunctionCheck): the check only makes the machine inert.
template<class SmTable>
struct CheckNoRejectedFunction_t {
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

template<class State, class Context>
struct CheckAnonymousDAG_t {
  static constexpr bool isWithoutLoops = False<State>;
  static_assert(isWithoutLoops, "Anonymous transitions MUST be without loops!");
  using type = TL::List<>;
};

// The lists of a table and the table checks. No check fails here: clang
// reports each use of a class with a failed static_assert.
template<class SmTable>
struct TableLists {
  using Result =
      typename IfElse<Fun::isNullaryCallable<SmTable>,
                      std::invoke_result<SmTable>, Type_t<void>>::type;
  static constexpr bool isTable = Values::isTuple<Result>;
  static constexpr bool hasRejectedFunction = DSL::hasRejectedFunction<Result>;
  using Data = typename IfElse<isTable && !hasRejectedFunction,
                               Convert::ExtractTransitionData_t<SmTable>,
                               Type_t<TL::List<TL::List<>, TL::List<>>>>::type;

  using EdgeList = Convert::EdgeList<Data>;
  using EnExList = Convert::EnExList<Data>;
  using States = Convert::ExtractStates<Data>;
  using InitStates = Convert::ExtractInitialStates<Data>;
  using FinalStates = Convert::ExtractFinalStates<Data>;
  using Events = Convert::ExtractEvents<EdgeList>;
  using Edges = TL::fast::NoDuplicates<Convert::TrimEdges<EdgeList>>;
  using EnExListT = Convert::ExtractEntryExit<EnExList, States>;

  using AEdges =
      TL::fast::Filter<Back::EdgeOp::changesState_t,
                       TL::fast::Filter<Back::EdgeOp::isAnonymous_t, Edges>>;
  template<class State>
  using hasOutEdges_t = Bool_t<!Back::hasNoOutEdges<Edges, State>>;
  template<class State>
  using isThrowing_t = Bool_t<!std::is_nothrow_move_constructible_v<State>>;
  using RejectedFunctionChecks =
      DeferUnless<!hasRejectedFunction, CheckNoRejectedFunction_t<SmTable>>;
  // In this order; only the first failed check is reported.
  using TableChecks = TL::fast::Merge<
      DeferUnless<isTable, CheckIsTable_t<SmTable>>,
      DeferEach<CheckStateNotEvent_t, TL::fast::Intersect2<States, Events>,
                void>,
      DeferEach<CheckNothrowMove_t, TL::fast::Filter<isThrowing_t, States>,
                void>,
      DeferUnless<TL::fast::Size<InitStates> == 1,
                  CheckOneInitial_t<InitStates>>,
      DeferEach<CheckInitialNotFinal_t,
                TL::fast::Intersect2<InitStates, FinalStates>, void>,
      DeferEach<CheckFinalNoOutEdges_t,
                TL::fast::Filter<hasOutEdges_t, FinalStates>, void>,
      Back::DeadEdgeChecks<Edges>,
      DeferEach<CheckAnonymousDAG_t, Back::StateOnCycle<AEdges, States>, void>,
      Convert::EntryExitChecks<EnExList, States>,
      Back::EntryExitParamChecks<EnExListT, States, Events>,
      Back::EdgeParamChecks<Edges, States, Events>>;
};

template<class Spec>
class StateVariant
    : public TL::fast::Convert<typename Spec::StatesExt, std::variant> {
  using Base = TL::fast::Convert<typename Spec::StatesExt, std::variant>;

public:
  using Base::Base;
  using Base::operator=;
};

enum class CheckResult { Passed, Failed };

// SM and Back::Transitions are parametrised by this tag instead of the lists,
// so that the names of their instances stay short.
template<class SmTable, class TData, CheckResult result>
struct SmSpec {
  using Table = TableLists<SmTable>;
  static constexpr bool isValid = result == CheckResult::Passed;
  template<class State>
  using InertNode = TL::List<Core::NoAction, State, Core::NoAction>;
  // After a failed check the machine has no transitions and no entry or exit
  // actions, so that it adds no errors (an anonymous cycle would be unrolled
  // without end).
  using States = Table::States;
  using Edges = IfElse<isValid, typename Table::Edges, TL::List<>>;
  using StatesExt = TL::fast::PushFront1<Back::IdleState, States>;
  using EnExListExt =
      TL::fast::PushFront1<Back::IdleEnEx,
                           IfElse<isValid, typename Table::EnExListT,
                                  TL::fast::Map<InertNode, States>>>;
  using AState = StateVariant<SmSpec>;
  using Initial = TL::fast::Front<
      IfElse<isValid, typename Table::InitStates, TL::List<Back::IdleState>>>;
  using FinalStates = IfElse<isValid, typename Table::FinalStates, TL::List<>>;
  using Events = Table::Events;
  using Data = TData;
};

template<class SmTable, class... Options>
struct SmFromTable_t {
  using SmOpts = SmOptions<Options...>;
  using Log = SmOpts::Log;
  using Table = TableLists<SmTable>;
  using States = Table::States;
  using Events = Table::Events;
  using Edges = Table::Edges;
  using EnExListT = Table::EnExListT;

  using StatesEvents = TL::fast::Merge2<States, Events>;
  using DataSpec = DataSpecOf_t<typename SmOpts::DataSpec, StatesEvents>;
  using Listed = DataSpec::type;
  using SignatureDeps = Back::ExtractDependencies<Edges, EnExListT>;
  using SignatureDepList = TL::fast::Convert<SignatureDeps, TL::List>;
  using DataChecks = typename IfElse<
      DataSpec::isExplicit, Back::DataListedChecks_t<Edges, EnExListT, Listed>,
      Type_t<DeducedDataChecks<SignatureDepList, StatesEvents>>>::type;
  // In this order; only the first failed check is reported. A rejected guard
  // or action comes first: it has been reported already.
  using Checks =
      TL::fast::Merge<typename Table::RejectedFunctionChecks,
                      typename SmOpts::Checks, typename Table::TableChecks,
                      typename DataSpec::Checks, DataChecks>;
  static_assert(TL::isList<typename Back::ReportFirstCheck<Checks>::type>);
  static constexpr CheckResult result =
      TL::fast::isEmpty<Checks> ? CheckResult::Passed : CheckResult::Failed;
  using Deps =
      IfElse<DataSpec::isExplicit,
             TL::fast::Convert<TL::fast::NoDuplicates<
                                   TL::fast::Merge2<Listed, SignatureDepList>>,
                               Values::Tuple>,
             SignatureDeps>;

  using type = SM<SmSpec<SmTable, Deps, result>, Log>;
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
