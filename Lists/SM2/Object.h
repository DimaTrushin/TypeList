#pragma once

#include "Logger.h"
#include "Queue.h"
#include "StateMachine.h"

#include <cassert>
#include <type_traits>

namespace ext {
namespace SM2 {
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
//   | queue: Member and Size > 0, one byte[Size] for the tree     |
//   |        Stack keeps its rings on the call, not here          |
//   |        Heap, later: a pointer, not this array               |
//   +-------------------------------------------------------------+
//
// Values all the way down: no pointers, no heap; a copy copies the
// current state of every level. A node is the same box at every level.
// Only the object has what the root needs: the checks of Create and of
// the calls, the logger and the queue. Stack keeps the ring of each
// posting level on the frame of that call. Member with Size > 0 keeps
// the slots of every ring in one slab of the object, each level at its
// offset; the indices of a ring stay on the frame of the call. Between
// calls the slab holds no event, so copy and move skip it. The flag of
// a call in progress lies in the tail padding of the root node.
// Functions of a table see a nested machine only through StateRef,
// which has no step methods, so every reentry goes through the object
// and its flag.
//------------------------------------------------------------------------------
// The checks of an object: ObjectChecks
//------------------------------------------------------------------------------

namespace detail {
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

template<class Storage>
struct CheckOneStorage_t {
  static constexpr bool isOneStorage = False<Storage>;
  static_assert(isOneStorage,
                "SM2::Create<D, Params...> and SM2::Object<D, Params...> "
                "MUST get at most one queue storage!");
  using type = TL::List<>;
};

template<class Param>
using isNotObjectParam_t =
    Bool_t<!Logger::isLogger<Param> && !isQueueStorage<Param>>;

template<class Param>
using isLogger_t = Bool_t<Logger::isLogger<Param>>;

template<class Param>
using isQueueStorage_t = Bool_t<isQueueStorage<Param>>;

template<class Log>
using isNotDefaultLogger_t = Bool_t<!std::is_default_constructible_v<Log>>;

template<class... Params>
struct ParamChecks {
  using Loggers = TL::fast::Filter<isLogger_t, TL::List<Params...>>;
  using Storages = TL::fast::Filter<isQueueStorage_t, TL::List<Params...>>;
  using type = TL::fast::Merge<
      DeferEach<CheckObjectParam_t,
                TL::fast::Filter<isNotObjectParam_t, TL::List<Params...>>>,
      DeferEach<CheckOneLogger_t,
                TL::fast::PopFront<Loggers, !TL::fast::isEmpty<Loggers>>>,
      DeferEach<CheckLoggerDefault_t,
                TL::fast::Filter<isNotDefaultLogger_t, Loggers>>,
      DeferEach<CheckOneStorage_t,
                TL::fast::PopFront<Storages, !TL::fast::isEmpty<Storages>>>>;
};

template<class D, class... Params>
struct ObjectChecks {
  using type = TL::fast::Merge2<
      DeferUnless<isDescription<D>, CheckDescription_t<D>>,
      typename IfElse<sizeof...(Params) == 0, Type_t<TL::List<>>,
                      ParamChecks<Params...>>::type>;
};

template<bool isValid, class... Params>
struct LoggerOf_t : Type_t<Logger::None> {};

template<class... Params>
struct LoggerOf_t<true, Params...>
    : Type_t<FrontOr<typename ParamChecks<Params...>::Loggers, Logger::None>> {
};

template<class D, class... Params>
using LoggerOf = typename LoggerOf_t<
    sizeof...(Params) != 0 &&
        TL::fast::isEmpty<typename ObjectChecks<D, Params...>::type>,
    Params...>::type;

template<bool isValid, class... Params>
struct StorageOf_t : Type_t<QueueStorage::Stack> {};

template<class... Params>
struct StorageOf_t<true, Params...>
    : Type_t<FrontOr<typename ParamChecks<Params...>::Storages,
                     QueueStorage::Stack>> {};

template<class... Params>
using StorageOf = typename StorageOf_t<
    sizeof...(Params) == 0 ||
        TL::fast::isEmpty<typename ParamChecks<Params...>::type>,
    Params...>::type;
//------------------------------------------------------------------------------
// The checks of Create: CreateChecks
//------------------------------------------------------------------------------

template<class Spec, class... Args>
using CreateChecks =
    ExplicitValueChecks<ValueSite::Create, Spec, Spec, TL::List<Args...>>;

template<class D, class... Args>
constexpr bool isCreatable =
    TL::fast::isEmpty<typename CreateChecks<LevelOf<D>, Args...>::type>;
//------------------------------------------------------------------------------
// The checks of the calls of an object: CheckEventInTable_t
//------------------------------------------------------------------------------

template<class Event, class Spec>
struct CheckEventInTable_t {
  static constexpr bool isKnown =
      TL::fast::Contains<typename Spec::Events, Event> || !Spec::isValid;
  static_assert(isKnown,
                "The event of process() MUST be an event of the transition "
                "table (acceptsEvent<Event> tells whether it is)!");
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
    Logger::notify(logger, Logger::Lifetime<D>{member, 0, -1});
  }

  [[no_unique_address]] Log logger;
};

template<class D>
struct ObjectLogger<D, Logger::None> {};

// The result of a Create that failed a check, which has been reported: it is
// never called.
template<class T>
T rejected() noexcept;

template<class T, class... Args>
constexpr int contextArgCount =
    (0 + ... +
     int(EXT_IS_SAME(T, std::remove_cvref_t<Args>) &&
         !std::is_const_v<std::remove_reference_t<Args>>));

template<class Types, class... Args>
constexpr bool contextArgsMatch = false;

template<class... Ts, class... Args>
constexpr bool contextArgsMatch<TL::List<Ts...>, Args...> =
    ((contextArgCount<Ts, Args...> == 1) && ...) &&
    ((contextArgCount<std::remove_cvref_t<Args>, Ts...> == 1) && ...);

template<class Spec, class... Args>
constexpr bool isCallContext =
    !TL::fast::isEmpty<typename Spec::ContextTypes> &&
    sizeof...(Args) == TL::fast::Size<typename Spec::ContextTypes> &&
    contextArgsMatch<typename Spec::ContextTypes, Args...>;

template<class Spec, class... Args>
constexpr void checkCallContext() noexcept {
  static_assert(isCallContext<Spec, Args...>,
                "start(), process() and reset() MUST get each type of "
                "SM2::Context<...> once, by non-const lvalue reference, in "
                "any order, and nothing else!");
}

template<class T, class A, class... Rest>
T& pickContext(A& arg, Rest&... rest) noexcept {
  if constexpr (EXT_IS_SAME(T, std::remove_cvref_t<A>) &&
                !std::is_const_v<std::remove_reference_t<A>>)
    return arg;
  else
    return pickContext<T>(rest...);
}

template<class Types, class... Args>
struct BindContext;

template<class... Ts, class... Args>
struct BindContext<TL::List<Ts...>, Args...> {
  static UserContext<Ts...> make(Args&... args) noexcept {
    return UserContext<Ts...>(pickContext<Ts>(args...)...);
  }
};

template<class Types, class... Args>
auto bindContext(Args&... args) noexcept {
  return BindContext<Types, Args...>::make(args...);
}

template<class Context, class Params>
constexpr bool paramsTakeContext = false;

template<class Context, template<class...> class List, class... Ps>
constexpr bool paramsTakeContext<Context, List<Ps...>> =
    (TL::fast::Contains<Context, std::remove_cvref_t<Ps>> || ...);

template<class Context, class Rows>
constexpr bool rowsTakeContext = false;

template<class Context>
constexpr bool rowsTakeContext<Context, TL::List<>> = false;

template<class Context, class Row, class... Rows>
constexpr bool rowsTakeContext<Context, TL::List<Row, Rows...>> =
    paramsTakeContext<Context, Fun::ArgsOf<typename Row::Action::value_type>> ||
    rowsTakeContext<Context, TL::List<Rows...>>;

// Destruction can pass a context type that an ancestor stores as data
// (a parent supplies its child, §5.1). A type that exists only in the
// external context cannot be passed here (decisions 13, 76).
template<class Supplied, class Context, class Params>
constexpr bool paramsNeedExternalContext = false;

template<class Supplied, class Context, template<class...> class List,
         class... Ps>
constexpr bool paramsNeedExternalContext<Supplied, Context, List<Ps...>> =
    ((TL::fast::Contains<Context, std::remove_cvref_t<Ps>> &&
      !TL::fast::Contains<Supplied, std::remove_cvref_t<Ps>>) ||
     ...);

template<class Supplied, class Context, class Rows>
constexpr bool rowsNeedExternalContext = false;

template<class Supplied, class Context>
constexpr bool rowsNeedExternalContext<Supplied, Context, TL::List<>> = false;

template<class Supplied, class Context, class Row, class... Rows>
constexpr bool rowsNeedExternalContext<Supplied, Context,
                                       TL::List<Row, Rows...>> =
    paramsNeedExternalContext<Supplied, Context,
                              Fun::ArgsOf<typename Row::Action::value_type>> ||
    rowsNeedExternalContext<Supplied, Context, TL::List<Rows...>>;

template<class Supplied, class Spec>
constexpr bool levelExitNeedsExternalContext();

template<class Supplied, class Children>
constexpr bool anyChildExitNeedsExternalContext = false;

template<class Supplied, class C, class... Cs>
constexpr bool anyChildExitNeedsExternalContext<Supplied, TL::List<C, Cs...>> =
    levelExitNeedsExternalContext<Supplied, LevelOf<C>>() ||
    anyChildExitNeedsExternalContext<Supplied, TL::List<Cs...>>;

// Supplied is what the parent can pass. This level adds its own data, and
// the part of its context that the parent already has.
template<class Supplied, class Spec>
constexpr bool levelExitNeedsExternalContext() {
  using Passed = TL::fast::Merge2<
      typename Spec::DataTypes,
      TL::fast::Intersect2<typename Spec::ContextTypes, Supplied>>;
  return rowsNeedExternalContext<Supplied, typename Spec::ContextTypes,
                                 typename Spec::OnExits> ||
         anyChildExitNeedsExternalContext<Passed, typename Spec::Composites>;
}

template<class D>
constexpr bool exitNeedsContext = false;

template<class D>
  requires isDescription<D>
constexpr bool exitNeedsContext<D> =
    levelExitNeedsExternalContext<typename LevelOf<D>::DataTypes, LevelOf<D>>();
} // namespace detail
//------------------------------------------------------------------------------
// Object
//------------------------------------------------------------------------------

// The object of the machine D, made by Create<D, Params...>. A copy is exact;
// a moved-from object is Idle, its data moved from. Destruction of a started
// object runs the same exit as reset (76); copy and move do not. Exceptions
// from that exit are swallowed. data<T>() const reads a root datum (§3.3).
template<class D, class... Params>
class ObjectCore {
  static_assert(TL::isList<typename detail::ReportFirstCheck<
                    typename detail::ObjectChecks<D, Params...>::type>::type>);

  using Spec = detail::LevelOf<D>;
  using Node = detail::Node<D>;
  using Storage = detail::StorageOf<Params...>;
  static constexpr std::size_t queueBytes =
      detail::MemberBytes<Spec, Storage>::value;
  static constexpr detail::MemberSlabKind slabKind =
      queueBytes > 0 ? detail::MemberSlabKind::Bytes
                     : detail::MemberSlabKind::Empty;

public:
  using Description = D;
  using Log = detail::LoggerOf<D, Params...>;

  template<class State>
  static constexpr bool isValidState =
      TL::fast::Contains<typename Spec::States, std::remove_cvref_t<State>>;

  template<class Event>
  static constexpr bool acceptsEvent =
      TL::fast::Contains<typename Spec::Events, std::remove_cvref_t<Event>>;

  ~ObjectCore() {
    exitOnDestroy();
  }

  ObjectCore()
    requires(detail::isCreatable<D>)
      : node_(detail::FromValues{}) {
    if constexpr (Logger::isOn<Log>)
      Logger::notify(log_.logger, Logger::Construct<D>{0, -1});
  }

  template<class... Args>
  explicit ObjectCore(detail::FromValues tag, Args&&... args)
      : node_(tag, static_cast<Args&&>(args)...) {
    if constexpr (Logger::isOn<Log>)
      Logger::notify(log_.logger,
                     Logger::Construct<D, Args...>{0, -1});
  }

  // Not explicit: auto b = std::move(a) is copy-initialization.
  // The template constructors below stay explicit; they convert loggers.
  ObjectCore(const ObjectCore& other)
    requires(std::is_copy_constructible_v<Node>)
      : node_(other.node_), log_(other.log_) {
    guardIdle(other.step_);
  }

  // Same logger: it moves, and that move tells Special::Move.
  // A different logger is the template below (MoveFromOtherLogger).
  ObjectCore(ObjectCore&& other) noexcept(
      std::is_nothrow_move_constructible_v<Node> &&
      std::is_nothrow_move_constructible_v<detail::ObjectLogger<D, Log>>)
    requires(std::is_move_constructible_v<Node>)
      : node_(static_cast<Node&&>(other.node_)),
        log_(static_cast<detail::ObjectLogger<D, Log>&&>(other.log_)) {
    guardIdle(other.step_);
  }

  template<class... Others>
  explicit ObjectCore(const ObjectCore<D, Others...>& other)
    requires(std::is_copy_constructible_v<Node>)
      : node_(other.node_) {
    guardIdle(other.step_);
    tellConverted(Logger::Special::CopyFromOtherLogger);
  }

  template<class... Others>
  explicit ObjectCore(ObjectCore<D, Others...>&& other) noexcept(
      std::is_nothrow_move_constructible_v<Node>)
    requires(std::is_move_constructible_v<Node>)
      : node_(static_cast<Node&&>(other.node_)) {
    guardIdle(other.step_);
    tellConverted(Logger::Special::MoveFromOtherLogger);
  }

  // Declaring the move constructor deletes the implicit copy assignment.
  ObjectCore& operator=(const ObjectCore& other) noexcept(
      std::is_nothrow_copy_assignable_v<Node> &&
      std::is_nothrow_copy_assignable_v<detail::ObjectLogger<D, Log>>)
    requires(std::is_copy_assignable_v<Node>)
  {
    guardIdle(other.step_);
    if (this != &other) {
      node_ = other.node_;
      log_ = other.log_;
    }
    return *this;
  }

  ObjectCore& operator=(ObjectCore&& other) noexcept(
      std::is_nothrow_move_assignable_v<Node> &&
      std::is_nothrow_move_assignable_v<detail::ObjectLogger<D, Log>>)
    requires(std::is_move_assignable_v<Node>)
  {
    guardIdle(other.step_);
    if (this != &other) {
      node_ = static_cast<Node&&>(other.node_);
      log_ = static_cast<detail::ObjectLogger<D, Log>&&>(other.log_);
    }
    return *this;
  }

  template<class... Others>
  ObjectCore& operator=(ObjectCore<D, Others...>&& other) noexcept(
      std::is_nothrow_move_assignable_v<Node> &&
      std::is_nothrow_move_assignable_v<detail::ObjectLogger<D, Log>>)
    requires(std::is_move_assignable_v<Node>)
  {
    guardIdle(other.step_);
    if (static_cast<const void*>(this) != static_cast<const void*>(&other)) {
      node_ = static_cast<Node&&>(other.node_);
      if constexpr (EXT_IS_SAME(Log, typename ObjectCore<D, Others...>::Log))
        log_ = static_cast<detail::ObjectLogger<D, Log>&&>(other.log_);
    }
    return *this;
  }

  void start() {
    static_assert(TL::fast::isEmpty<typename Spec::ContextTypes>,
                  "start() MUST get each type of SM2::Context<...> once, by "
                  "non-const lvalue reference, in any order!");
    if constexpr (TL::fast::isEmpty<typename Spec::ContextTypes>) {
      detail::Running guard(step_.step);
      callNode([this](auto... env) { node_.start(env...); });
    }
  }

  template<class A, class... Args>
  void start(A& first, Args&... rest) {
    detail::checkCallContext<Spec, A, Args...>();
    if constexpr (detail::isCallContext<Spec, A, Args...>) {
      detail::Running guard(step_.step);
      auto ctx =
          detail::bindContext<typename Spec::ContextTypes>(first, rest...);
      callNode([this, &ctx](auto... env) { node_.start(env..., ctx); });
    } else {
      static_cast<void>(first);
      (static_cast<void>(rest), ...);
    }
  }

  template<class E>
  bool process(E&& event) {
    using Event = std::remove_cvref_t<E>;
    static_assert(TL::fast::isEmpty<typename Spec::ContextTypes>,
                  "process() MUST get each type of SM2::Context<...> once, "
                  "by non-const lvalue reference, in any order!");
    static_assert(
        TL::isList<typename detail::CheckEventInTable_t<Event, Spec>::type>);
    if constexpr (TL::fast::isEmpty<typename Spec::ContextTypes> &&
                  acceptsEvent<Event>) {
      detail::Running guard(step_.step);
      return callNode(
          [this, &event](auto... env) { return node_.process(event, env...); });
    } else {
      return false;
    }
  }

  template<class E, class A, class... Args>
  bool process(E&& event, A& first, Args&... rest) {
    using Event = std::remove_cvref_t<E>;
    static_assert(
        TL::isList<typename detail::CheckEventInTable_t<Event, Spec>::type>);
    detail::checkCallContext<Spec, A, Args...>();
    if constexpr (detail::isCallContext<Spec, A, Args...> &&
                  acceptsEvent<Event>) {
      detail::Running guard(step_.step);
      auto ctx =
          detail::bindContext<typename Spec::ContextTypes>(first, rest...);
      return callNode([this, &event, &ctx](auto... env) {
        return node_.process(event, env..., ctx);
      });
    } else {
      static_cast<void>(first);
      (static_cast<void>(rest), ...);
      return false;
    }
  }

  void reset() {
    static_assert(TL::fast::isEmpty<typename Spec::ContextTypes>,
                  "reset() MUST get each type of SM2::Context<...> once, by "
                  "non-const lvalue reference, in any order!");
    if constexpr (TL::fast::isEmpty<typename Spec::ContextTypes>) {
      detail::Running guard(step_.step);
      callNode([this](auto... env) { node_.reset(env...); });
    }
  }

  template<class A, class... Args>
  void reset(A& first, Args&... rest) {
    detail::checkCallContext<Spec, A, Args...>();
    if constexpr (detail::isCallContext<Spec, A, Args...>) {
      detail::Running guard(step_.step);
      auto ctx =
          detail::bindContext<typename Spec::ContextTypes>(first, rest...);
      callNode([this, &ctx](auto... env) { node_.reset(env..., ctx); });
    } else {
      static_cast<void>(first);
      (static_cast<void>(rest), ...);
    }
  }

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

  template<class S>
  auto stateIf() noexcept {
    return stateIn<S>(node_);
  }

  template<class S>
  auto stateIf() const noexcept {
    return stateIn<S>(node_);
  }

  template<class T>
  const T& data() const noexcept {
    static_assert(TL::isList<typename detail::ReportFirstCheck<
                      detail::DatumChecks<Spec, T>>::type>);
    return node_.template data<T>();
  }

  bool isComplete() const noexcept {
    return node_.isComplete();
  }

  bool isStarted() const noexcept {
    return node_.isStarted();
  }

  bool isRunning() const noexcept {
    return isStarted() && !isComplete();
  }

  // Region table only (Lists/SM2/Parallel.h).
  template<class R>
  auto region()
    requires(Spec::isRegionTable)
  {
    static_assert(Spec::template countOf<R> == 1,
                  "The type of region<Region>() MUST be a region of the "
                  "region table exactly once: use region<index>() for a "
                  "repeated region!");
    if constexpr (Spec::template countOf<R> == 1)
      return detail::RefAccess::make(&node_.template region<R>());
    else
      return detail::RefAccess::make(
          static_cast<const detail::Node<D>*>(nullptr));
  }

  template<class R>
  auto region() const
    requires(Spec::isRegionTable)
  {
    static_assert(Spec::template countOf<R> == 1,
                  "The type of region<Region>() MUST be a region of the "
                  "region table exactly once: use region<index>() for a "
                  "repeated region!");
    if constexpr (Spec::template countOf<R> == 1)
      return detail::RefAccess::make(&node_.template region<R>());
    else
      return detail::RefAccess::make(
          static_cast<const detail::Node<D>*>(nullptr));
  }

  template<int i>
  auto region()
    requires(Spec::isRegionTable)
  {
    static_assert(0 <= i && i < Spec::regionCount,
                  "The index of region<index>() MUST be less than the number "
                  "of regions!");
    if constexpr (0 <= i && i < Spec::regionCount)
      return detail::RefAccess::make(&node_.template region<i>());
    else
      return detail::RefAccess::make(
          static_cast<const detail::Node<D>*>(nullptr));
  }

  template<int i>
  auto region() const
    requires(Spec::isRegionTable)
  {
    static_assert(0 <= i && i < Spec::regionCount,
                  "The index of region<index>() MUST be less than the number "
                  "of regions!");
    if constexpr (0 <= i && i < Spec::regionCount)
      return detail::RefAccess::make(&node_.template region<i>());
    else
      return detail::RefAccess::make(
          static_cast<const detail::Node<D>*>(nullptr));
  }

private:
  template<class, class...>
  friend class ObjectCore;

  void tellConverted(Logger::Special member) {
    if constexpr (Logger::isOn<Log>)
      log_.tell(member);
  }

  void runDestroyExit() {
    detail::Running guard(step_.step);
    callNode([this](auto... env) { node_.reset(env...); });
  }

  void exitOnDestroy() noexcept {
    if (!isStarted())
      return;
    // if constexpr return would not discard the call below.
    // External context cannot be supplied here; ObjectWatched asserts.
    if constexpr (!detail::exitNeedsContext<D>) {
      if constexpr (!detail::areExceptionsOn ||
                    detail::isNothrowDestroyExit<D, Log>) {
        runDestroyExit();
      } else {
        try {
          runDestroyExit();
        } catch (...) {
        }
      }
    }
  }

  static void guardIdle(const detail::StepFlag& step) noexcept {
    if constexpr (EXT_IS_SAME(Storage, QueueStorage::Member))
      assert(step.step == detail::Step::Idle &&
             "copy or move while a step runs");
    static_cast<void>(step);
  }

  template<class NodeCall>
  decltype(auto) callNode(NodeCall call) {
    if constexpr (slabKind == detail::MemberSlabKind::Bytes) {
      auto root = store_.root();
      auto access = root.access();
      if constexpr (detail::isLoggedBy<D, Log>)
        return call(detail::Logging<Log>{log_.logger, 0, -1}, access);
      else
        return call(access);
    } else if constexpr (detail::hasLocalQueue<Spec>) {
      detail::LocalQueue<Spec> local;
      auto access = local.access();
      if constexpr (detail::isLoggedBy<D, Log>)
        return call(detail::Logging<Log>{log_.logger, 0, -1}, access);
      else
        return call(access);
    } else if constexpr (detail::isLoggedBy<D, Log>) {
      return call(detail::Logging<Log>{log_.logger, 0, -1});
    } else {
      return call();
    }
  }

  template<class S, class N>
  static auto stateIn(N& node) noexcept {
    using State = std::remove_cvref_t<S>;
    static_assert(
        TL::isList<typename detail::ReportFirstCheck<detail::StateChecks<
            Spec, detail::StateQuery::StateIf, State>>::type>);
    if constexpr (isValidState<State>)
      return detail::stateViewIf<State>(node);
    else
      return static_cast<State*>(nullptr);
  }

  [[no_unique_address]] Node node_;
  detail::StepFlag step_;
  [[no_unique_address]] detail::ObjectLogger<D, Log> log_;
  [[no_unique_address]] detail::QueueMemberStorage<Spec, Storage, slabKind>
      store_;
};

template<class D, class... Params>
class ObjectWatched : public ObjectCore<D, Params...> {
public:
  using ObjectCore<D, Params...>::ObjectCore;

  ObjectWatched(const ObjectWatched&) = default;
  ObjectWatched(ObjectWatched&&) = default;
  ObjectWatched& operator=(const ObjectWatched&) = default;
  ObjectWatched& operator=(ObjectWatched&&) = default;

  ~ObjectWatched() {
    assert(!this->isStarted() &&
           "An object destroyed while started, whose on_exit needs a "
           "context type that destruction cannot supply from data, does "
           "not call that on_exit!");
  }
};

template<class D, class... Params>
using Object =
    TL::IfElse<detail::exitNeedsContext<D>, ObjectWatched<D, Params...>,
               ObjectCore<D, Params...>>;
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
