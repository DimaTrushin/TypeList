#pragma once

#include "Logger.h"
#include "StateMachine.h"

#include <cassert>
#include <type_traits>

namespace ext {
namespace SM2 {
//------------------------------------------------------------------------------
// The checks of an object: ObjectChecks
//------------------------------------------------------------------------------

namespace detail {
template<class D>
concept isDescription = requires { typename D::MachineSpec; };

template<class D>
struct CheckDescription_t {
  static constexpr bool isDescription = False<D>;
  static_assert(isDescription,
                "The first argument of SM2::Create<D, Params...> and "
                "SM2::Object<D, Params...> MUST be the description of a State "
                "Machine: SM2::StateMachine<Table, Options...> or a class "
                "derived from it!");
  using type = TL::List<>;
};

template<class Param>
struct CheckObjectParam_t {
  static constexpr bool isObjectParam = False<Param>;
  static_assert(isObjectParam,
                "The arguments of SM2::Create<D, Params...> and "
                "SM2::Object<D, Params...> after the description MUST be "
                "parameters of the object: a logger (derived from "
                "SM2::Logger::Tag) or a queue storage!");
  using type = TL::List<>;
};

template<class Log>
struct CheckOneLogger_t {
  static constexpr bool isOneLogger = False<Log>;
  static_assert(isOneLogger,
                "SM2::Create<D, Params...> and SM2::Object<D, Params...> "
                "MUST get at most one logger!");
  using type = TL::List<>;
};

template<class Log>
struct CheckLoggerDefault_t {
  static constexpr bool isDefaultConstructible = False<Log>;
  static_assert(isDefaultConstructible,
                "A logger MUST be default constructible: the object builds "
                "it!");
  using type = TL::List<>;
};

template<class Param>
using isNotObjectParam_t = Bool_t<!Logger::isLogger<Param>>;

template<class Param>
using isLogger_t = Bool_t<Logger::isLogger<Param>>;

template<class Log>
using isNotDefaultLogger_t = Bool_t<!std::is_default_constructible_v<Log>>;

template<class... Params>
struct ParamChecks {
  using Loggers = TL::fast::Filter<isLogger_t, TL::List<Params...>>;
  using type = TL::fast::Merge<
      DeferEach<CheckObjectParam_t,
                TL::fast::Filter<isNotObjectParam_t, TL::List<Params...>>>,
      DeferEach<CheckOneLogger_t,
                TL::fast::PopFront<Loggers, !TL::fast::isEmpty<Loggers>>>,
      DeferEach<CheckLoggerDefault_t,
                TL::fast::Filter<isNotDefaultLogger_t, Loggers>>>;
};

template<class D, class... Params>
struct ObjectChecks {
  using type = TL::fast::Merge2<
      DeferUnless<isDescription<D>, CheckDescription_t<D>>,
      typename IfElse<sizeof...(Params) == 0, Type_t<TL::List<>>,
                      ParamChecks<Params...>>::type>;
};

// The logger among the parameters of an object that passes the checks, else
// None.
template<bool isValid, class... Params>
struct LoggerOf_t : Type_t<Logger::None> {};

template<class... Params>
struct LoggerOf_t<true, Params...>
    : Type_t<TL::fast::Front<TL::fast::Append<
          typename ParamChecks<Params...>::Loggers, Logger::None>>> {};

template<class D, class... Params>
using LoggerOf = typename LoggerOf_t<
    sizeof...(Params) != 0 &&
        TL::fast::isEmpty<typename ObjectChecks<D, Params...>::type>,
    Params...>::type;
//------------------------------------------------------------------------------
// The checks of Create: CreateChecks
//------------------------------------------------------------------------------

template<class Arg>
struct CheckCreateArgIsData_t {
  static constexpr bool isInternalData = False<Arg>;
  static_assert(isInternalData,
                "An argument of SM2::Create MUST be of one of its internal "
                "data types (no conversions): it becomes that datum!");
  using type = TL::List<>;
};

template<class Arg>
struct CheckCreateArgOnce_t {
  static constexpr bool isPassedOnce = False<Arg>;
  static_assert(isPassedOnce,
                "A type MUST be passed to SM2::Create at most once!");
  using type = TL::List<>;
};

template<class T>
struct CheckCreateDefault_t {
  static constexpr bool isDefaultConstructible = False<T>;
  static_assert(isDefaultConstructible,
                "Internal data not passed to SM2::Create MUST be default "
                "constructible!");
  using type = TL::List<>;
};

template<class Arg>
struct CheckInitTakesArg_t {
  static constexpr bool isTaken = False<Arg>;
  static_assert(isTaken,
                "An argument of SM2::Create MUST be of the type of a "
                "parameter of init(f) of the table (no conversions): a "
                "value that nothing takes is a mistake!");
  using type = TL::List<>;
};

template<class P>
struct CheckInitParamPassed_t {
  static constexpr bool isPassed = False<P>;
  static_assert(isPassed,
                "Every parameter of init(f) of the table MUST be an argument "
                "of SM2::Create (no conversions)!");
  using type = TL::List<>;
};

template<class P>
struct CheckInitParamNotContext_t {
  static constexpr bool isNotContext = False<P>;
  static_assert(isNotContext,
                "init(f) of a machine made by SM2::Create MUST NOT take the "
                "context, which comes with each call: pass the value as an "
                "argument of SM2::Create!");
  using type = TL::List<>;
};

template<class T>
struct CheckInitDefault_t {
  static constexpr bool isDefaultConstructible = False<T>;
  static_assert(isDefaultConstructible,
                "Internal data that init(f) does not return MUST be default "
                "constructible!");
  using type = TL::List<>;
};

template<class Arg, class... Args>
constexpr bool isRepeatedArg = (0 + ... + int(EXT_IS_SAME(Arg, Args))) != 1;

// Each argument is the datum of its type; the other data are built by T{}.
template<class Spec, class... Args>
struct DataArgChecks {
  using DataTypes = typename Spec::DataTypes;
  template<class Arg>
  using isNotData_t = Bool_t<!TL::fast::Contains<DataTypes, Arg>>;
  template<class Arg>
  using isRepeated_t = Bool_t<isRepeatedArg<Arg, Args...>>;
  template<class T>
  using isMissing_t = Bool_t<!(EXT_IS_SAME(T, Args) || ...) &&
                             !std::is_default_constructible_v<T>>;

  using type = TL::fast::Merge<
      DeferEach<CheckCreateArgIsData_t,
                TL::fast::Filter<isNotData_t, TL::List<Args...>>>,
      DeferEach<CheckCreateArgOnce_t,
                TL::fast::Filter<isRepeated_t, TL::List<Args...>>>,
      DeferEach<CheckCreateDefault_t,
                TL::fast::Filter<isMissing_t, DataTypes>>>;
};

// The arguments are the arguments of init(f); the data that it does not
// return are built by T{}.
template<class Spec, class... Args>
struct InitArgChecks {
  using F = typename Spec::Init::Function::value_type;
  using Params = TL::fast::Map<std::remove_cvref_t, Fun::ArgsOf<F>>;
  using Results =
      typename InitResultTypes_t<std::remove_cvref_t<Fun::ReturnOf<F>>>::type;
  template<class Arg>
  using isUntaken_t = Bool_t<!TL::fast::Contains<Params, Arg>>;
  template<class Arg>
  using isRepeated_t = Bool_t<isRepeatedArg<Arg, Args...>>;
  template<class P>
  using isContext_t =
      Bool_t<TL::fast::Contains<typename Spec::ContextTypes, P>>;
  template<class P>
  using isNotPassed_t =
      Bool_t<!(EXT_IS_SAME(P, Args) || ...) && !isContext_t<P>::value>;
  template<class T>
  using isMissing_t = Bool_t<!TL::fast::Contains<Results, T> &&
                             !std::is_default_constructible_v<T>>;

  using type = TL::fast::Merge<
      DeferEach<CheckInitTakesArg_t,
                TL::fast::Filter<isUntaken_t, TL::List<Args...>>>,
      DeferEach<CheckCreateArgOnce_t,
                TL::fast::Filter<isRepeated_t, TL::List<Args...>>>,
      DeferEach<CheckInitParamNotContext_t,
                TL::fast::Filter<isContext_t, Params>>,
      DeferEach<CheckInitParamPassed_t,
                TL::fast::Filter<isNotPassed_t, Params>>,
      DeferEach<CheckInitDefault_t,
                TL::fast::Filter<isMissing_t, typename Spec::DataTypes>>>;
};

// The checks of the explicit values of Create, the decayed Args, for the
// level Spec; none for a machine that fails a check.
template<class Spec, class... Args>
struct CreateChecks
    : IfElse<
          !Spec::isValid, Type_t<TL::List<>>,
          IfElse<EXT_IS_SAME(typename Spec::Init, void),
                 DataArgChecks<Spec, Args...>, InitArgChecks<Spec, Args...>>> {
};

template<class D, class... Args>
constexpr bool isCreatable =
    TL::fast::isEmpty<typename CreateChecks<LevelOf<D>, Args...>::type>;
//------------------------------------------------------------------------------
// The checks of the calls of an object: StateChecks, CheckEventInTable_t
//------------------------------------------------------------------------------

enum class StateQuery { IsAt, StateIf };

template<StateQuery query, class State>
struct CheckStateInTable_t {
  static constexpr bool isState = False<State>;
  static_assert(query != StateQuery::IsAt || isState,
                "The state of isAt<State>() MUST be a state of the "
                "transition table (isValidState<State> tells whether it is)!");
  static_assert(query != StateQuery::StateIf || isState,
                "The state of stateIf<State>() MUST be a state of the "
                "transition table (isValidState<State> tells whether it is)!");
  using type = TL::List<>;
};

// A machine that fails a check accepts any type, so that it adds no errors.
template<class Spec, class State>
constexpr bool isKnownState =
    !Spec::isValid || TL::fast::Contains<typename Spec::States, State>;

template<class Spec, StateQuery query, class State>
using StateChecks =
    DeferUnless<isKnownState<Spec, State>, CheckStateInTable_t<query, State>>;

template<class Event, class Spec>
struct CheckEventInTable_t {
  static constexpr bool isKnown =
      TL::fast::Contains<typename Spec::Events, Event> || !Spec::isValid;
  static_assert(isKnown,
                "The event of process() MUST be an event of the transition "
                "table (accepts<Event> tells whether it is)!");
  using type = TL::List<>;
};
//------------------------------------------------------------------------------
// Running
//------------------------------------------------------------------------------

// Whether a call of an object that changes its state runs.
enum class Step : bool { Idle, Running };

// The step of an object. A copy of the object is a new object, not in a call.
struct StepFlag {
  StepFlag() = default;
  StepFlag(const StepFlag&) noexcept {
  }
  StepFlag& operator=(const StepFlag&) noexcept {
    return *this;
  }

  Step step = Step::Idle;
};

// Marks a call that changes the state of an object, so that a debug build
// catches a function of the table that calls the object again.
#ifndef NDEBUG
class Running {
public:
  explicit Running(Step& step) noexcept : step_(step) {
    assert(step == Step::Idle &&
           "A function of a State Machine MUST NOT start, process or reset "
           "its own machine!");
    step = Step::Running;
  }
  Running(const Running&) = delete;
  Running& operator=(const Running&) = delete;
  ~Running() {
    step_ = Step::Idle;
  }

private:
  Step& step_;
};
#else
class Running {
public:
  explicit Running(Step&) noexcept {
  }
  Running(const Running&) = delete;
  Running& operator=(const Running&) = delete;
};
#endif

//------------------------------------------------------------------------------
// ObjectLogger
//------------------------------------------------------------------------------

// The logger of an object of the machine D; it tells the logger of the
// copies, moves, assignments and the destruction of the object. A copy or
// an assignment of the object copies its logger.
template<class D, class Log>
struct ObjectLogger {
  ObjectLogger() = default;

  ObjectLogger(const ObjectLogger& other)
    requires(std::is_copy_constructible_v<Log>)
      : logger(other.logger) {
    tell(Logger::Special::Copy);
  }

  ObjectLogger(ObjectLogger&& other) noexcept(
      std::is_nothrow_move_constructible_v<Log>)
      : logger(static_cast<Log&&>(other.logger)) {
    tell(Logger::Special::Move);
  }

  ObjectLogger& operator=(const ObjectLogger& other)
    requires(std::is_copy_assignable_v<Log>)
  {
    logger = other.logger;
    tell(Logger::Special::CopyAssign);
    return *this;
  }

  ObjectLogger& operator=(ObjectLogger&& other) noexcept(
      std::is_nothrow_move_assignable_v<Log>) {
    logger = static_cast<Log&&>(other.logger);
    tell(Logger::Special::MoveAssign);
    return *this;
  }

  ~ObjectLogger() {
    tell(Logger::Special::Destroy);
  }

  void tell(Logger::Special member) {
    Logger::notify(logger, Logger::Lifetime<D>{member, 0});
  }

  [[no_unique_address]] Log logger;
};

template<class D>
struct ObjectLogger<D, Logger::None> {};

// The result of a Create that failed a check, which has been reported: it is
// never called.
template<class T>
T rejected() noexcept;
} // namespace detail
//------------------------------------------------------------------------------
// Object
//------------------------------------------------------------------------------

// The object of a machine and its nodes, e.g. Player with the data Name
// and Health, whose state Combat is a machine with the data Ammo:
//
//   Object<Player>                       what the user holds
//   +-------------------------------------------------------------+
//   | Node<Player>                      the level: data and state |
//   | +---------------------------------------------------------+ |
//   | | data:  Name  Health                                     | |
//   | | state: Variant, one of Idle, Walking, Combat, Dead      | |
//   | |   +-------------------------------------------------+   | |
//   | |   | Node<Combat>: the same box for Combat           |   | |
//   | |   |   data:  Ammo                                   |   | |
//   | |   |   state: Aiming or Firing                       |   | |
//   | |   +-------------------------------------------------+   | |
//   | | index                          tail padding: [flag]     | |
//   | +---------------------------------------------------------+ |
//   | logger: Log of Create<Player, Log>; none takes no byte      |
//   +-------------------------------------------------------------+
//
// Values all the way down: no pointers, no heap; a copy copies the
// current state of every level. A node is the same box at every level.
// Only the object has what the root needs: the checks of Create and of
// the calls, the logger and the queue, which a child gets with each call
// and never keeps, and the flag of a call in progress, which lies in the
// tail padding of the root node. Functions of a table see a nested machine
// only through StateRef, which has no step methods, so every reentry goes
// through the object and its flag.

// The object of the machine D, made by Create<D, Params...>. A copy is exact;
// a moved-from object is Idle, its data moved from. The destruction, the copy
// and the move call no on_exit.
template<class D, class... Params>
class Object {
  static_assert(TL::isList<typename detail::ReportFirstCheck<
                    typename detail::ObjectChecks<D, Params...>::type>::type>);

  using Spec = detail::LevelOf<D>;
  using Node = detail::Node<D>;

public:
  using Description = D;
  using Log = detail::LoggerOf<D, Params...>;

  template<class State>
  static constexpr bool isValidState =
      TL::fast::Contains<typename Spec::States, std::remove_cvref_t<State>>;

  template<class Event>
  static constexpr bool accepts =
      TL::fast::Contains<typename Spec::Events, std::remove_cvref_t<Event>>;

  // As Create<D, Params...>().
  Object()
    requires(detail::isCreatable<D>)
      : node_(detail::FromValues{}) {
    if constexpr (Logger::isOn<Log>)
      Logger::notify(log_.logger, Logger::Construct<D>{0});
  }

  // Made by Create, which checks the values.
  template<class... Args>
  explicit Object(detail::FromValues tag, Args&&... args)
      : node_(tag, static_cast<Args&&>(args)...) {
    if constexpr (Logger::isOn<Log>)
      Logger::notify(log_.logger, Logger::Construct<D, Args...>{0});
  }

  // From an object of D with other parameters: a copy or a move of the node,
  // with a logger of its own.
  template<class... Others>
  explicit Object(const Object<D, Others...>& other)
    requires(std::is_copy_constructible_v<Node>)
      : node_(other.node_) {
    tellConverted(Logger::Special::CopyFromOtherLogger);
  }

  template<class... Others>
  explicit Object(Object<D, Others...>&& other) noexcept(
      std::is_nothrow_move_constructible_v<Node>)
    requires(std::is_move_constructible_v<Node>)
      : node_(static_cast<Node&&>(other.node_)) {
    tellConverted(Logger::Special::MoveFromOtherLogger);
  }

  // Resets, then enters the initial state.
  void start() {
    detail::Running running(step_.step);
    callNode([this](auto... env) { node_.start(env...); });
  }

  // Fires the first enabled edge of the event from the current state; the
  // functions get the event as the lvalue given.
  template<class E>
  bool process(E&& event) {
    using Event = std::remove_cvref_t<E>;
    static_assert(
        TL::isList<typename detail::CheckEventInTable_t<Event, Spec>::type>);
    if constexpr (accepts<Event>) {
      detail::Running running(step_.step);
      return callNode(
          [this, &event](auto... env) { return node_.process(event, env...); });
    } else {
      return false;
    }
  }

  // Exits the current state, if any, and destroys it; Idle even if its
  // on_exit throws.
  void reset() {
    detail::Running running(step_.step);
    callNode([this](auto... env) { node_.reset(env...); });
  }

  // The logger, built by its default constructor with the object.
  Log& logger() noexcept
    requires(Logger::isOn<Log>)
  {
    return log_.logger;
  }

  const Log& logger() const noexcept
    requires(Logger::isOn<Log>)
  {
    return log_.logger;
  }

  template<class S>
  bool isAt() const noexcept {
    using State = std::remove_cvref_t<S>;
    static_assert(
        TL::isList<typename detail::ReportFirstCheck<
            detail::StateChecks<Spec, detail::StateQuery::IsAt, State>>::type>);
    if constexpr (isValidState<State>)
      return node_.template isAt<State>();
    else
      return false;
  }

  // The current state if it is State, else nullptr.
  template<class S>
  std::remove_cvref_t<S>* stateIf() noexcept {
    return stateIn<S>(node_);
  }

  template<class S>
  const std::remove_cvref_t<S>* stateIf() const noexcept {
    return stateIn<S>(node_);
  }

  // In a final state that is final as a node.
  bool isComplete() const noexcept {
    return node_.isComplete();
  }

  bool isStarted() const noexcept {
    return node_.isStarted();
  }

  bool isRunning() const noexcept {
    return isStarted() && !isComplete();
  }

private:
  template<class, class...>
  friend class Object;

  void tellConverted(Logger::Special member) {
    if constexpr (Logger::isOn<Log>)
      log_.tell(member);
  }

  // Calls the node with the logging of the root: one Logging if the logger
  // has a hook for a notice of the node, else none.
  template<class NodeCall>
  decltype(auto) callNode(NodeCall call) {
    if constexpr (detail::isLoggedBy<D, Log>)
      return call(detail::Logging<Log>{log_.logger, 0});
    else
      return call();
  }

  template<class S, class N>
  static auto stateIn(N& node) noexcept {
    using State = std::remove_cvref_t<S>;
    static_assert(
        TL::isList<typename detail::ReportFirstCheck<detail::StateChecks<
            Spec, detail::StateQuery::StateIf, State>>::type>);
    if constexpr (isValidState<State>)
      return node.template stateIf<State>();
    else
      return static_cast<State*>(nullptr);
  }

  [[no_unique_address]] Node node_;
  detail::StepFlag step_;
  [[no_unique_address]] detail::ObjectLogger<D, Log> log_;
};
//------------------------------------------------------------------------------
// Create
//------------------------------------------------------------------------------

// The object of the machine D with the explicit values args: the arguments
// of init(f) of the table, else each argument the datum of its type; the
// other data T{}. Params are the parameters of the object. The object is
// Idle until start().
template<class D, class... Params, class... Args>
Object<D, Params...> Create(Args&&... args) {
  using Checks =
      typename detail::CreateChecks<detail::LevelOf<D>,
                                    std::remove_cvref_t<Args>...>::type;
  static_assert(TL::isList<typename detail::ReportFirstCheck<Checks>::type>);
  if constexpr (TL::fast::isEmpty<Checks>)
    return Object<D, Params...>(detail::FromValues{},
                                static_cast<Args&&>(args)...);
  else
    return detail::rejected<Object<D, Params...>>();
}
} // namespace SM2
} // namespace ext
