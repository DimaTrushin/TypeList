#pragma once

#include "Table.h"

#include <type_traits>
#include <utility>

namespace ext {
namespace SM2 {
template<class T, class... Options>
struct StateMachine;

template<class T, class... Options>
struct Checks;

enum class CheckResult { Passed, Failed };
//------------------------------------------------------------------------------
// The chain of checks: ReportFirstCheck, DeferEach, DeferUnless
//------------------------------------------------------------------------------

namespace detail {
using Logic::False;

// Deferred is a list of Type_t<Check> of the failed checks. Only the first
// Check is instantiated, so that several mistakes give one error.
template<class Deferred>
struct ReportFirstCheck : Type_t<TL::List<>> {};

template<template<class...> class List, class First, class... Rest>
struct ReportFirstCheck<List<First, Rest...>>
    : Type_t<TL::List<typename First::type::type>> {};

template<template<class> class Check>
struct Defer {
  template<class Candidate>
  using type = Type_t<Check<Candidate>>;
};

template<template<class> class Check, class Failed>
using DeferEach = TL::fast::Map<Defer<Check>::template type, Failed>;

template<bool isValid, class Check>
using DeferUnless = IfElse<isValid, TL::List<>, TL::List<Type_t<Check>>>;

template<class L, class Default>
struct FrontOr_t : Type_t<Default> {};

template<template<class...> class List, class First, class... Rest,
         class Default>
struct FrontOr_t<List<First, Rest...>, Default> : Type_t<First> {};

template<class L, class Default>
using FrontOr = typename FrontOr_t<L, Default>::type;

// The number of Ts that are T. A fold, not Logic::detail::countOf: clang
// evaluates a call of it for every instantiation.
template<class T, class... Ts>
constexpr int countIn = (0 + ... + int(EXT_IS_SAME(T, Ts)));
//------------------------------------------------------------------------------
// The checks of the options: OptionChecks
//------------------------------------------------------------------------------
// Specialized for the options in StateMachine.h.

enum class OptionKind { Data, Context, QueueCapacity, Unknown };

template<class Option>
constexpr OptionKind optionKind = OptionKind::Unknown;

template<class Option>
constexpr bool hasNoCapacity = false;

template<class Option>
constexpr int optionCapacity = 0;

// void for DeducedData and for no option.
template<class Option>
struct ListedTypes_t : Type_t<void> {};

template<class Option>
struct CheckOptionKind_t {
  static constexpr bool isKnownOption = False<Option>;
  static_assert(isKnownOption,
                "The arguments of State Machine template after the transition "
                "table MUST be SM2::Data<...>, SM2::DeducedData, "
                "SM2::Context<...> or SM2::QueueCapacity<N> (a logger is a "
                "parameter of the object: SM2::Create<D, Logger>)!");
  using type = TL::List<>;
};

template<class Option>
struct CheckOneOption_t {
  static constexpr OptionKind kind = optionKind<Option>;
  static_assert(kind != OptionKind::Data,
                "State Machine template MUST get at most one data "
                "specification (SM2::Data<...> or SM2::DeducedData)!");
  static_assert(kind != OptionKind::Context,
                "State Machine template MUST get at most one "
                "SM2::Context<...>!");
  static_assert(kind != OptionKind::QueueCapacity,
                "State Machine template MUST get at most one "
                "SM2::QueueCapacity<N>!");
  using type = TL::List<>;
};

template<class Option>
struct CheckCapacity_t {
  static constexpr bool hasCapacity = False<Option>;
  static_assert(hasCapacity,
                "The capacity N of SM2::QueueCapacity<N> MUST be positive!");
  using type = TL::List<>;
};

template<class... Options>
struct OptionChecks {
  template<OptionKind kind>
  struct isKind {
    template<class Option>
    using type = Bool_t<optionKind<Option> == kind>;
  };
  template<OptionKind kind>
  using OfKind =
      TL::fast::Filter<isKind<kind>::template type, TL::List<Options...>>;
  template<OptionKind kind>
  using Repeated =
      TL::fast::PopFront<OfKind<kind>, !TL::fast::isEmpty<OfKind<kind>>>;
  template<class Option>
  using hasNoCapacity_t = Bool_t<hasNoCapacity<Option>>;

  using type = TL::fast::Merge<
      DeferEach<CheckOptionKind_t, OfKind<OptionKind::Unknown>>,
      DeferEach<CheckOneOption_t, Repeated<OptionKind::Data>>,
      DeferEach<CheckOneOption_t, Repeated<OptionKind::Context>>,
      DeferEach<CheckOneOption_t, Repeated<OptionKind::QueueCapacity>>,
      DeferEach<CheckCapacity_t,
                TL::fast::Filter<hasNoCapacity_t,
                                 OfKind<OptionKind::QueueCapacity>>>>;

  using DataListed =
      typename ListedTypes_t<FrontOr<OfKind<OptionKind::Data>, void>>::type;
  using ContextTypes = typename IfElse<
      TL::fast::isEmpty<OfKind<OptionKind::Context>>, Type_t<TL::List<>>,
      ListedTypes_t<FrontOr<OfKind<OptionKind::Context>, void>>>::type;
  static constexpr int listedCapacity = (0 + ... + optionCapacity<Options>);
};
//------------------------------------------------------------------------------
// The checks of the form of a table
//------------------------------------------------------------------------------

struct CallName {
  void operator()();
};

template<class T>
struct CallNameProbe : T, CallName {};

// The name operator() is ambiguous in CallNameProbe<T> if T declares one.
template<class T>
concept hasCallOperator = std::is_class_v<T> && !std::is_final_v<T> &&
                          !requires { &CallNameProbe<T>::operator(); };

enum class TableDiagnostic { Library, Compiler, Regions };

// The operator() of a class that is not callable without arguments, and not
// one non-template function, is overloaded, a template or did not compile.
template<class T>
constexpr TableDiagnostic diagnosticOf =
    Table<T>::isRegionTable ? TableDiagnostic::Regions
    : hasCallOperator<T> && !Fun::isNullaryCallable<T> &&
            !Fun::hasUniqueCallOperator<T>
        ? TableDiagnostic::Compiler
        : TableDiagnostic::Library;

template<class T, TableDiagnostic>
struct ReportNotTable_t {
  static constexpr bool isTransitionTable = False<T>;
  static_assert(isTransitionTable,
                "The first argument of State Machine template MUST be a "
                "transition table: a class whose constexpr operator()() "
                "returns transition(...)!");
  using type = TL::List<>;
};

// The call gives the error of the compiler, or none if the compiler has
// reported the operator() already.
template<class T>
struct ReportNotTable_t<T, TableDiagnostic::Compiler> {
  using Result = decltype(std::declval<T>()());
  using type = TL::List<>;
};

template<class T>
struct ReportNotTable_t<T, TableDiagnostic::Regions> {
  static constexpr bool isParallelIncluded = False<T>;
  static_assert(isParallelIncluded,
                "A region table, whose operator()() returns parallel(...), "
                "MUST be used with Lists/SM2/Parallel.h included!");
  using type = TL::List<>;
};

template<class T>
struct CheckIsTable_t : ReportNotTable_t<T, diagnosticOf<T>> {};

// A part rejected by a check of the DSL has been reported where it entered
// the table: the check only makes the machine inert.
template<class T>
struct CheckNoRejected_t {
  using type = TL::List<>;
};

enum class UnsupportedEntry {
  InternalWithoutAction,
  WithoutSource,
  Region,
  Other
};

template<class Entry>
constexpr UnsupportedEntry unsupportedOf = UnsupportedEntry::Other;

template<class Src, class E>
constexpr UnsupportedEntry unsupportedOf<DSL::StateEvent<Src, E>> =
    UnsupportedEntry::InternalWithoutAction;

template<class Src, class E, class G>
constexpr UnsupportedEntry unsupportedOf<DSL::StateEventGuard<Src, E, G>> =
    UnsupportedEntry::InternalWithoutAction;

template<class E>
constexpr UnsupportedEntry unsupportedOf<DSL::Event<E>> =
    UnsupportedEntry::WithoutSource;

template<class E, class G>
constexpr UnsupportedEntry unsupportedOf<DSL::EventGuard<E, G>> =
    UnsupportedEntry::WithoutSource;

template<class E, class G, class A>
constexpr UnsupportedEntry unsupportedOf<DSL::EventGuardAction<E, G, A>> =
    UnsupportedEntry::WithoutSource;

template<class R, class In>
constexpr UnsupportedEntry unsupportedOf<DSL::Region<R, In>> =
    UnsupportedEntry::Region;

template<class Entry>
struct CheckSupportedEntry_t {
  static constexpr UnsupportedEntry kind = unsupportedOf<Entry>;
  static_assert(kind != UnsupportedEntry::InternalWithoutAction,
                "Cannot define an internal transition without action!");
  static_assert(kind != UnsupportedEntry::WithoutSource,
                "Cannot define a transition without source!");
  static_assert(kind != UnsupportedEntry::Region,
                "region<R> MUST be an entry of parallel(...), not of "
                "transition(...)!");
  static_assert(kind != UnsupportedEntry::Other,
                "Unsupported entry of transition table!");
  using type = TL::List<>;
};

template<class Inits>
struct CheckOneInit_t {
  static constexpr bool isOneInit = False<Inits>;
  static_assert(isOneInit, "A transition table MUST have at most one init(f)!");
  using type = TL::List<>;
};

template<class Edge>
struct CheckGuardedAnonymousInternal_t {
  static constexpr bool isGuarded = False<Edge>;
  static_assert(isGuarded,
                "Cannot define an unguarded anonymous internal transition: "
                "state<A> / action would run without end, give it a guard!");
  using type = TL::List<>;
};
//------------------------------------------------------------------------------
// The checks of the types, the roles and the graph of a table
//------------------------------------------------------------------------------

template<class T>
struct CheckStateNotEvent_t {
  static constexpr bool isEitherStateOrEvent = False<T>;
  static_assert(isEitherStateOrEvent,
                "There MUST be no common type in States and Events!");
  using type = TL::List<>;
};

template<class InitialStates>
struct CheckOneInitial_t {
  static constexpr bool isOneInitial = False<InitialStates>;
  static_assert(isOneInitial, "There MUST be only one initial state!");
  using type = TL::List<>;
};

template<class State>
struct CheckInitialNotFinal_t {
  static constexpr bool isEitherInitialOrFinal = False<State>;
  static_assert(isEitherInitialOrFinal,
                "A state can not be initial and final at the same time!");
  using type = TL::List<>;
};

template<class State>
struct CheckFinalNoOutEdges_t {
  static constexpr bool hasNoOutEdges = False<State>;
  static_assert(hasNoOutEdges, "There MUST be no out edges for final states!");
  using type = TL::List<>;
};

template<class State>
struct CheckFinalCompositeHasFinal_t {
  static constexpr bool hasFinal = False<State>;
  static_assert(hasFinal,
                "A final composite state MUST have a final state in its State "
                "Machine: its parent is complete when that machine is!");
  using type = TL::List<>;
};

template<class State>
struct CheckCompletionHasFinal_t {
  static constexpr bool hasFinal = False<State>;
  static_assert(hasFinal,
                "A composite state with anonymous out edges MUST have a final "
                "state in its State Machine: the edges fire when it is "
                "complete!");
  using type = TL::List<>;
};

template<class Edge>
using SourceOfEdge = typename Edge::Source;

template<class Edge>
using TargetOfEdge = typename Edge::Target;

template<class Edge>
using SourceEvent = TL::List<typename Edge::Source, typename Edge::Event>;

template<class Edge>
using isUnguarded_t = Bool_t<EXT_IS_SAME(typename Edge::Guard, Core::NoGuard)>;

template<class EdgesAt>
constexpr bool hasNoDeadEdges =
    TL::fast::CountIf<isUnguarded_t, TL::fast::PopBack<EdgesAt>> == 0;

template<class Source, class Event, class EdgesAt>
struct CheckNoDeadEdgesAt_t {
  static_assert(
      hasNoDeadEdges<EdgesAt>,
      "Among the edges with the same source and event (or the anonymous "
      "edges of a source) only the last one MAY be without a guard: the "
      "edges after it are never tried!");
  using type = TL::List<Source, Event>;
};

enum class EdgeGuard { Present, Absent };

// keys[i] is the index of the first edge with the key of edge i. Returns the
// first key with an unguarded edge followed by an edge of the same key, or -1.
template<std::size_t size>
constexpr int firstDeadKey(const int (&keys)[size],
                           const EdgeGuard (&guards)[size]) noexcept {
  int dead = -1;
  for (std::size_t i = 0; i < size; ++i) {
    if (guards[i] == EdgeGuard::Present || (dead != -1 && keys[i] >= dead))
      continue;
    for (std::size_t j = i + 1; j < size; ++j) {
      if (keys[j] == keys[i]) {
        dead = keys[i];
        break;
      }
    }
  }
  return dead;
}

template<class Edges, int deadKey>
struct DeadKeyCheck {
  using Key = SourceEvent<TL::fast::At<Edges, deadKey>>;

  template<class Edge>
  using isAt_t = Bool_t<EXT_IS_SAME(Key, SourceEvent<Edge>)>;

  using type = TL::List<
      Type_t<CheckNoDeadEdgesAt_t<TL::fast::Front<Key>, TL::fast::Back<Key>,
                                  TL::fast::Filter<isAt_t, Edges>>>>;
};

template<class Edges>
struct DeadKeyCheck<Edges, -1> : Type_t<TL::List<>> {};

template<class Edges>
struct DeadEdgeChecks_t;

// CheckNoDeadEdgesAt_t names the source and the event.
template<template<class...> class List, class... Edges>
struct DeadEdgeChecks_t<List<Edges...>> {
  using Keys = TL::List<SourceEvent<Edges>...>;
  // Inert last elements: an array can not be empty.
  static constexpr int keys[] = {
      TL::fast::IndexOfFirst<Keys, SourceEvent<Edges>>..., -1};
  static constexpr EdgeGuard guards[] = {
      (isUnguarded_t<Edges>::value ? EdgeGuard::Absent : EdgeGuard::Present)...,
      EdgeGuard::Present};

  using type =
      typename DeadKeyCheck<List<Edges...>, firstDeadKey(keys, guards)>::type;
};

// The keys are compared only if some edges share one.
template<class Edges>
using DeadEdgeChecks = typename IfElse<
    TL::fast::Size<TL::fast::NoDuplicates<TL::fast::Map<SourceEvent, Edges>>> ==
        TL::fast::Size<Edges>,
    Type_t<TL::List<>>, DeadEdgeChecks_t<Edges>>::type;

template<class State>
struct CheckAnonymousDAG_t {
  static constexpr bool isWithoutLoops = False<State>;
  static_assert(isWithoutLoops, "Anonymous transitions MUST be without loops!");
  using type = TL::List<>;
};

enum class Visit { New, Open, Done };

// Edge i goes from state sources[i] to state targets[i], both below nStates.
// Returns a state on a cycle, or -1.
template<std::size_t nStates, std::size_t nEdges>
constexpr int stateOnCycle(const int (&sources)[nEdges],
                           const int (&targets)[nEdges]) noexcept {
  // The targets of the edges from state s are outTargets[outBegin[s]] up to
  // outTargets[outBegin[s + 1]] exclusive.
  int outBegin[nStates + 1] = {};
  for (std::size_t i = 0; i < nEdges; ++i)
    ++outBegin[sources[i]];
  for (std::size_t s = 1; s <= nStates; ++s)
    outBegin[s] += outBegin[s - 1];
  int outTargets[nEdges] = {};
  for (std::size_t i = 0; i < nEdges; ++i)
    outTargets[--outBegin[sources[i]]] = targets[i];

  // A depth-first search: the states on the path are Open, nextOut[s] is
  // the next edge of s to follow.
  int nextOut[nStates] = {};
  for (std::size_t s = 0; s < nStates; ++s)
    nextOut[s] = outBegin[s];
  Visit visits[nStates] = {};
  int path[nStates] = {};
  for (std::size_t root = 0; root < nStates; ++root) {
    if (visits[root] != Visit::New)
      continue;
    visits[root] = Visit::Open;
    path[0] = int(root);
    int depth = 0;
    while (depth >= 0) {
      const int s = path[depth];
      if (nextOut[s] == outBegin[s + 1]) {
        visits[s] = Visit::Done;
        --depth;
        continue;
      }
      const int target = outTargets[nextOut[s]++];
      if (visits[target] == Visit::Open)
        return target;
      if (visits[target] == Visit::New) {
        visits[target] = Visit::Open;
        path[++depth] = target;
      }
    }
  }
  return -1;
}

template<class States, int state>
struct StateAt : Type_t<TL::List<TL::fast::At<States, state>>> {};

template<class States>
struct StateAt<States, -1> : Type_t<TL::List<>> {};

// States contains the sources and the targets of Edges.
template<class Edges, class States>
struct StateOnCycle_t;

template<template<class...> class List, class States>
struct StateOnCycle_t<List<>, States> : Type_t<TL::List<>> {};

template<template<class...> class List, class... Edges, class States>
struct StateOnCycle_t<List<Edges...>, States> {
  static constexpr int sources[] = {
      TL::fast::IndexOfFirst<States, typename Edges::Source>...};
  static constexpr int targets[] = {
      TL::fast::IndexOfFirst<States, typename Edges::Target>...};

  using type = typename StateAt<States, stateOnCycle<TL::fast::Size<States>>(
                                            sources, targets)>::type;
};
//------------------------------------------------------------------------------
// The checks of the functions of a table
//------------------------------------------------------------------------------

template<class State>
struct CheckOneOnEntry_t {
  static constexpr bool isOneOnEntry = False<State>;
  static_assert(isOneOnEntry, "A state MUST have at most one on_entry action!");
  using type = TL::List<>;
};

template<class State>
struct CheckOneOnExit_t {
  static constexpr bool isOneOnExit = False<State>;
  static_assert(isOneOnExit, "A state MUST have at most one on_exit action!");
  using type = TL::List<>;
};

template<class State>
struct CheckOneMarkerFactory_t {
  static constexpr bool isOneMarkerFactory = False<State>;
  static_assert(isOneMarkerFactory,
                "The initial state MUST have at most one factory on the "
                "initial marker *state<A>(make_a)!");
  using type = TL::List<>;
};

template<class State>
struct CheckOneStateFactory_t {
  static constexpr bool isOneStateFactory = False<State>;
  static_assert(isOneStateFactory,
                "A state MUST have at most one factory in an entry of its "
                "own, state<A>(make_a)!");
  using type = TL::List<>;
};

template<class State>
struct CheckFactoryOfUsedState_t {
  static constexpr bool isUsedState = False<State>;
  static_assert(isUsedState,
                "A state with a factory in an entry of its own, "
                "state<A>(make_a), MUST be the initial state or the source "
                "or the target of an edge!");
  using type = TL::List<>;
};

template<class Rows>
struct RepeatedStates_t {
  using States = TL::fast::Map<StateOfRow, Rows>;
  template<class S>
  using isRepeated_t = Bool_t<(TL::fast::Count<States, S> > 1)>;
  using type = TL::fast::Filter<isRepeated_t, TL::fast::NoDuplicates<States>>;
};

template<class Rows>
using RepeatedStates = typename IfElse<
    TL::fast::Size<TL::fast::NoDuplicates<TL::fast::Map<StateOfRow, Rows>>> ==
        TL::fast::Size<Rows>,
    Type_t<TL::List<>>, RepeatedStates_t<Rows>>::type;

template<class S, class FactoryType>
struct FactoryRow {
  using State = S;
  using Factory = FactoryType;
};

template<class Mention>
using FactoryRowOf =
    FactoryRow<typename Mention::State, typename Mention::Factory>;

template<class Mentions>
using StatesWithFactories = RepeatedStates<
    TL::fast::NoDuplicates<TL::fast::Map<FactoryRowOf, Mentions>>>;

enum class FunctionKind {
  OnEntry,
  OnExit,
  Guard,
  Action,
  Factory,
  StartFactory,
  Init
};

// The places that F does not have are void.
template<FunctionKind what, class Src, class Ev, class Tgt, class F>
struct FunctionUse {
  static constexpr FunctionKind kind = what;
  using Source = Src;
  using Event = Ev;
  using Target = Tgt;
  using Function = F;
};

template<class R>
using OnEntryUse = FunctionUse<FunctionKind::OnEntry, typename R::State, void,
                               void, typename R::Action::value_type>;

template<class R>
using OnExitUse = FunctionUse<FunctionKind::OnExit, typename R::State, void,
                              void, typename R::Action::value_type>;

template<class Edge>
using GuardUse = FunctionUse<FunctionKind::Guard, typename Edge::Source,
                             typename Edge::Event, typename Edge::Target,
                             typename Edge::Guard::value_type>;

template<class Edge>
using ActionUse = FunctionUse<FunctionKind::Action, typename Edge::Source,
                              typename Edge::Event, typename Edge::Target,
                              typename Edge::Action::value_type>;

template<class R>
using InitUse = FunctionUse<FunctionKind::Init, void, void, void,
                            typename R::Function::value_type>;

template<class Use>
using ParamsOfUse = Fun::ArgsOf<typename Use::Function>;

template<class Use>
using ResultOfUse = Fun::ReturnOf<typename Use::Function>;

// An edge without a factory of its own has the factory of its target
// in an entry of its own.
template<class T>
struct Factories {
  using Lists = Table<T>;
  static constexpr bool hasStateFactories =
      !TL::fast::isEmpty<typename Lists::StateFactories>;

  template<class Mention>
  using FactoryOfMention = typename Mention::Factory;

  template<class S>
  struct StateFactoryOf_t
      : Type_t<FrontOr<
            TL::fast::Map<FactoryOfMention,
                          TL::fast::Filter<isRowOf<S>::template type,
                                           typename Lists::StateFactories>>,
            Core::NoFactory>> {};

  template<class FactoryType, class S>
  using EffectiveFactory =
      typename IfElse<EXT_IS_SAME(FactoryType, Core::NoFactory) &&
                          hasStateFactories,
                      StateFactoryOf_t<S>, Type_t<FactoryType>>::type;

  template<class Edge>
  using FactoryOfEdge =
      EffectiveFactory<typename Edge::Factory, typename Edge::Target>;

  template<class Edge>
  using hasFactory_t =
      Bool_t<!EXT_IS_SAME(FactoryOfEdge<Edge>, Core::NoFactory)>;

  template<class Edge>
  using FactoryUse = FunctionUse<FunctionKind::Factory, typename Edge::Source,
                                 typename Edge::Event, typename Edge::Target,
                                 typename FactoryOfEdge<Edge>::value_type>;

  using Initial = FrontOr<typename Lists::InitialStates, void>;
  using StartFactory = EffectiveFactory<
      FrontOr<TL::fast::Map<FactoryOfMention, typename Lists::MarkerFactories>,
              Core::NoFactory>,
      Initial>;
};

template<class Initial, class FactoryType>
struct StartUses_t
    : Type_t<TL::List<FunctionUse<FunctionKind::StartFactory, void, void,
                                  Initial, typename FactoryType::value_type>>> {
};

template<class Initial>
struct StartUses_t<Initial, Core::NoFactory> : Type_t<TL::List<>> {};

template<class T>
struct FactoryUses_t {
  using FactoryLists = Factories<T>;
  using Edges = TL::fast::Filter<FactoryLists::template hasFactory_t,
                                 typename Table<T>::Edges>;
  using type = TL::fast::Merge2<
      TL::fast::Map<FactoryLists::template FactoryUse, Edges>,
      typename StartUses_t<typename FactoryLists::Initial,
                           typename FactoryLists::StartFactory>::type>;
};

// A composite state is built as its machine.
template<class S>
using isNotDefaultConstructible_t =
    Bool_t<!isDescription<S> && !std::is_default_constructible_v<S>>;

template<class T, template<class> class isChosen_t>
struct BuiltByDefault_t {
  using FactoryLists = Factories<T>;
  template<class Edge>
  using hasNoFactory_t =
      Bool_t<!FactoryLists::template hasFactory_t<Edge>::value>;
  using type = TL::fast::Filter<
      isChosen_t,
      TL::fast::NoDuplicates<TL::fast::EraseAll<
          TL::fast::Append<
              TL::fast::Map<
                  TargetOfEdge,
                  TL::fast::Filter<hasNoFactory_t, typename Table<T>::Edges>>,
              IfElse<EXT_IS_SAME(typename FactoryLists::StartFactory,
                                 Core::NoFactory),
                     typename FactoryLists::Initial, void>>,
          void>>>;
};

enum class ParamFault {
  None,
  Event,
  OtherState,
  Target,
  ForeignState,
  ForeignEvent,
  AtStart,
  Repeated,
  RvalueRef,
  CompositeTaken,
  RefNotConst,
  RefOfSimple
};

enum class TableRole { None, State, Event, StateAndEvent };

enum class ParamMatch { Source, Target, Event, Other };

template<class Use, class P>
constexpr ParamMatch matchOf =
    EXT_IS_SAME(P, typename Use::Source)   ? ParamMatch::Source
    : EXT_IS_SAME(P, typename Use::Target) ? ParamMatch::Target
    : EXT_IS_SAME(P, typename Use::Event)  ? ParamMatch::Event
                                           : ParamMatch::Other;

// A function takes a composite state X as StateRef<X>.
template<class Use, class X>
constexpr ParamMatch matchOf<Use, StateRef<X>> = matchOf<Use, X>;

// The fault of a parameter by its role in the table: on_entry and on_exit
// see only their state, a guard, an action and the factory of an edge see
// only its source and event (the target is not built yet), the start factory
// sees no state or event, init(f) sees its explicit values.
constexpr ParamFault faultOfRole(FunctionKind kind, TableRole role,
                                 ParamMatch match) noexcept {
  const bool isState =
      role == TableRole::State || role == TableRole::StateAndEvent;
  const bool isEvent =
      role == TableRole::Event || role == TableRole::StateAndEvent;
  switch (kind) {
  case FunctionKind::OnEntry:
  case FunctionKind::OnExit:
    return isEvent                                  ? ParamFault::Event
           : isState && match != ParamMatch::Source ? ParamFault::OtherState
                                                    : ParamFault::None;
  case FunctionKind::StartFactory:
    return isState || isEvent ? ParamFault::AtStart : ParamFault::None;
  case FunctionKind::Init:
    return ParamFault::None;
  default:
    if (isState && match != ParamMatch::Source)
      return match == ParamMatch::Target && kind != FunctionKind::Guard
                 ? ParamFault::Target
                 : ParamFault::ForeignState;
    return isEvent && !isState && match != ParamMatch::Event
               ? ParamFault::ForeignEvent
               : ParamFault::None;
  }
}

constexpr ParamFault firstFault(ParamFault fault, ParamFault next) noexcept {
  return fault != ParamFault::None ? fault : next;
}

template<class T>
constexpr bool isStateRef = false;

template<class X>
constexpr bool isStateRef<StateRef<X>> = true;

template<class Q, class P>
constexpr bool isStateRefOf = false;

template<class P>
constexpr bool isStateRefOf<StateRef<P>, P> = true;

template<class P, class Params>
constexpr int decayedCount = 0;

template<class P, template<class...> class List, class... Params>
constexpr int decayedCount<P, List<Params...>> =
    (0 + ... +
     int(EXT_IS_SAME(P, std::remove_cvref_t<Params>) ||
         isStateRefOf<std::remove_cvref_t<Params>, P>));

// A composite state is taken as StateRef<C> or const StateRef<C>&.
template<class Param>
constexpr ParamFault refFault =
    isDescription<std::remove_cvref_t<Param>> ? ParamFault::CompositeTaken
                                              : ParamFault::None;

template<class X>
constexpr ParamFault refFault<StateRef<X>> =
    isDescription<X> ? ParamFault::None : ParamFault::RefOfSimple;

template<class X>
constexpr ParamFault refFault<const StateRef<X>> = refFault<StateRef<X>>;

template<class X>
constexpr ParamFault refFault<const StateRef<X>&> = refFault<StateRef<X>>;

template<class X>
constexpr ParamFault refFault<StateRef<X>&> = ParamFault::RefNotConst;

template<class Param, class Params>
constexpr ParamFault commonFault =
    decayedCount<std::remove_cvref_t<Param>, Params> > 1
        ? ParamFault::Repeated
        : (std::is_rvalue_reference_v<Param> ? ParamFault::RvalueRef
                                             : refFault<Param>);

template<class T, class P>
constexpr TableRole roleIn =
    TL::fast::Contains<typename Table<T>::States, P>
        ? (TL::fast::Contains<typename Table<T>::Events, P>
               ? TableRole::StateAndEvent
               : TableRole::State)
        : (TL::fast::Contains<typename Table<T>::Events, P> ? TableRole::Event
                                                            : TableRole::None);

// StateRef<X> has the role of X; of a state other than the source if X is
// not a state of the table.
template<class T, class X>
constexpr TableRole roleIn<T, StateRef<X>> =
    roleIn<T, X> == TableRole::None ? TableRole::State : roleIn<T, X>;

template<class T, class Use, class Param, class Params>
constexpr ParamFault paramFault =
    firstFault(faultOfRole(Use::kind, roleIn<T, std::remove_cvref_t<Param>>,
                           matchOf<Use, std::remove_cvref_t<Param>>),
               commonFault<Param, Params>);

// The faults are found without the checks: the checks of every parameter
// of a large valid table cost much more.
template<class T, class Use, class Params = ParamsOfUse<Use>>
constexpr bool hasFaultyParam = false;

template<class T, class Use, template<class...> class List, class... Params>
constexpr bool hasFaultyParam<T, Use, List<Params...>> =
    (... || (paramFault<T, Use, Params, List<Params...>> != ParamFault::None));

template<class Use, class Param, ParamFault fault>
struct CheckParam_t {
  static constexpr FunctionKind kind = Use::kind;
  static constexpr bool isOnEntry = kind == FunctionKind::OnEntry;
  static constexpr bool isFactory = kind == FunctionKind::Factory;
  static_assert(fault != ParamFault::Repeated,
                "A guard, action, on_entry, on_exit, factory or init(f) MUST "
                "NOT take two parameters of the same type!");
  static_assert(fault != ParamFault::RvalueRef,
                "A guard, action, on_entry, on_exit, factory or init(f) MUST "
                "NOT take an rvalue reference: take T&, const T& or T!");
  static_assert(!(isOnEntry && fault == ParamFault::Event),
                "on_entry MUST NOT take an event: it gets only its own state "
                "and internal data!");
  static_assert(!(!isOnEntry && fault == ParamFault::Event),
                "on_exit MUST NOT take an event: it gets only its own state "
                "and internal data!");
  static_assert(!(isOnEntry && fault == ParamFault::OtherState),
                "on_entry MUST NOT take another state: it gets only its own "
                "state and internal data!");
  static_assert(!(!isOnEntry && fault == ParamFault::OtherState),
                "on_exit MUST NOT take another state: it gets only its own "
                "state and internal data!");
  static_assert(!(!isFactory && fault == ParamFault::Target),
                "An action MUST NOT take the target of its edge: the target "
                "is not built yet; build it by a factory, == state<B>(make_b), "
                "or use its on_entry!");
  static_assert(!(isFactory && fault == ParamFault::Target),
                "A factory MUST NOT take the state that it builds!");
  static_assert(!(kind == FunctionKind::Guard &&
                  fault == ParamFault::ForeignState),
                "A guard MUST NOT take a state other than the source of its "
                "edge (the target does not exist yet)!");
  static_assert(!(kind == FunctionKind::Action &&
                  fault == ParamFault::ForeignState),
                "An action MUST NOT take a state other than the source of its "
                "edge!");
  static_assert(!(isFactory && fault == ParamFault::ForeignState),
                "A factory MUST NOT take a state other than the source of its "
                "edge!");
  static_assert(!(!isFactory && fault == ParamFault::ForeignEvent),
                "A guard or action MUST NOT take an event other than the "
                "event of its edge (an anonymous edge has none)!");
  static_assert(!(isFactory && fault == ParamFault::ForeignEvent),
                "A factory MUST NOT take an event other than the event of its "
                "edge (an anonymous edge has none)!");
  static_assert(fault != ParamFault::AtStart,
                "The factory of the initial state MUST NOT take a state or an "
                "event: at the start there are only internal data!");
  static_assert(fault != ParamFault::CompositeTaken,
                "A function MUST take a composite state C as "
                "SM2::StateRef<C> or const SM2::StateRef<C>&: the library "
                "holds the machine of C, not an object of C!");
  static_assert(fault != ParamFault::RefNotConst,
                "SM2::StateRef<C> MUST be taken by value or as const "
                "SM2::StateRef<C>&: the library makes it for the call!");
  static_assert(fault != ParamFault::RefOfSimple,
                "SM2::StateRef<S> MUST name a composite state: take a simple "
                "state as S&, const S& or S!");
  using type = std::remove_cvref_t<Param>;
};

template<class T, class Use, class Params = ParamsOfUse<Use>>
struct ParamChecks_t;

template<class T, class Use, template<class...> class List, class... Params>
struct ParamChecks_t<T, Use, List<Params...>> {
  template<class Param>
  static constexpr ParamFault faultOf =
      paramFault<T, Use, Param, List<Params...>>;
  template<class Param>
  using isFaulty_t = Bool_t<faultOf<Param> != ParamFault::None>;
  template<class Param>
  using Deferred = Type_t<CheckParam_t<Use, Param, faultOf<Param>>>;
  using type =
      TL::fast::Map<Deferred, TL::fast::Filter<isFaulty_t, List<Params...>>>;
};

template<class Use>
struct CheckReturnsVoid_t {
  static constexpr bool isVoidReturned = False<Use>;
  static_assert(isVoidReturned,
                "An action, on_entry or on_exit MUST return void: to build a "
                "state with a value, give the state a factory!");
  using type = TL::List<>;
};

template<class Use>
struct CheckFactoryResult_t {
  static constexpr bool isTargetReturned = False<Use>;
  static_assert(isTargetReturned,
                "A factory MUST return the state that it builds, by value!");
  using type = TL::List<>;
};

template<class Use>
struct CheckNothrowTarget_t {
  static constexpr bool isNothrowMovable = False<Use>;
  static_assert(isNothrowMovable,
                "A factory that takes the source of its edge MUST build a "
                "nothrow move constructible state: the state is built while "
                "the source lives, then moved into place!");
  using type = TL::List<>;
};

template<class Use>
struct CheckInitResult_t {
  static constexpr bool areDataReturned = False<Use>;
  static_assert(areDataReturned,
                "init(f) MUST return the internal data: not void, a state or "
                "an event!");
  using type = TL::List<>;
};

template<class Use>
struct CheckInitData_t {
  static constexpr bool areDataReturned = False<Use>;
  static_assert(areDataReturned,
                "The types of SM2::InitData<...> that init(f) returns MUST be "
                "internal data, each once: not a state, an event, a "
                "reference or cv-qualified!");
  using type = TL::List<>;
};

template<class R>
struct InitResultTypes_t : Type_t<TL::List<R>> {};

template<class... Rs>
struct InitResultTypes_t<InitData<Rs...>> : Type_t<TL::List<Rs...>> {};

template<class T, class R>
constexpr bool hasInvalidInitData = false;

template<class T, class... Rs>
constexpr bool hasInvalidInitData<T, InitData<Rs...>> =
    Logic::detail::anyOf({false, (!EXT_IS_SAME(Rs, std::remove_cvref_t<Rs>) ||
                                  roleIn<T, Rs> != TableRole::None ||
                                  decayedCount<Rs, TL::List<Rs...>> != 1)...});

template<class State>
struct CheckDefaultConstructible_t {
  static constexpr bool isDefaultConstructible = False<State>;
  static_assert(isDefaultConstructible,
                "A state without a factory MUST be default constructible: "
                "give it a factory, == state<A>(make_a), *state<A>(make_a) "
                "or state<A>(make_a)!");
  using type = TL::List<>;
};
//------------------------------------------------------------------------------
// Post in the function group
//------------------------------------------------------------------------------

template<class P>
struct PostedEventsOf_t : Type_t<TL::List<>> {};

template<class... Es>
struct PostedEventsOf_t<Post<Es...>> : Type_t<TL::List<Es...>> {};

template<class Params>
struct PostedInParams_t;

template<template<class...> class List>
struct PostedInParams_t<List<>> : Type_t<TL::List<>> {};

template<template<class...> class List, class... Ps>
struct PostedInParams_t<List<Ps...>>
    : Type_t<TL::fast::Merge<
          typename PostedEventsOf_t<std::remove_cvref_t<Ps>>::type...>> {};

template<class Use>
using PostedInUse = typename PostedInParams_t<ParamsOfUse<Use>>::type;

template<class Uses>
struct PostedHereOf_t : Type_t<TL::fast::NoDuplicates<
                            TL::fast::Join<TL::fast::Map<PostedInUse, Uses>>>> {
};

template<class Params>
constexpr int postParamCount = 0;

template<template<class...> class List, class... Ps>
constexpr int postParamCount<List<Ps...>> =
    (0 + ... + int(isPost<std::remove_cvref_t<Ps>>));

template<class Use>
constexpr bool hasPostParam = postParamCount<ParamsOfUse<Use>> != 0;

template<class Use>
using hasPostParam_t = Bool_t<hasPostParam<Use>>;

template<class Use>
constexpr bool hasTwoPostParams = postParamCount<ParamsOfUse<Use>> > 1;

template<class Use>
struct CheckPostForbidden_t {
  static constexpr FunctionKind kind = Use::kind;
  static_assert(kind != FunctionKind::Guard,
                "A guard MUST NOT take SM2::Post: a guard has no side "
                "effects!");
  static_assert(kind != FunctionKind::Factory &&
                    kind != FunctionKind::StartFactory,
                "A factory MUST NOT take SM2::Post: posting is a side "
                "effect of a step, not of building a state!");
  static_assert(kind != FunctionKind::Init,
                "init(f) MUST NOT take SM2::Post: posting is a side effect "
                "of a step, not of building the data!");
  using type = TL::List<>;
};

template<class Use>
struct CheckOnePost_t {
  static constexpr bool isOnePost = False<Use>;
  static_assert(isOnePost,
                "A guard, action, on_entry, on_exit, factory or init(f) "
                "MUST NOT take two SM2::Post parameters!");
  using type = TL::List<>;
};

template<class E>
struct CheckPostEventNothrow_t {
  static constexpr bool isNothrowMovable = False<E>;
  static_assert(isNothrowMovable,
                "Each event type in SM2::Post<Es...> MUST be nothrow move "
                "constructible!");
  using type = TL::List<>;
};

template<class Use, class Events = PostedInUse<Use>>
struct PostEventChecks_t;

template<class Use, template<class...> class List, class... Es>
struct PostEventChecks_t<Use, List<Es...>> {
  template<class E>
  using isThrowing_t = Bool_t<!std::is_nothrow_move_constructible_v<E>>;
  using type = DeferEach<CheckPostEventNothrow_t,
                         TL::fast::Filter<isThrowing_t, List<Es...>>>;
};

template<class Use>
using isPostForbiddenKind_t =
    Bool_t<hasPostParam<Use> && (Use::kind == FunctionKind::Guard ||
                                 Use::kind == FunctionKind::Factory ||
                                 Use::kind == FunctionKind::StartFactory ||
                                 Use::kind == FunctionKind::Init)>;
//------------------------------------------------------------------------------
// init(f) rows of T. A region table's lists in Table are empty; Parallel.h
// specializes this so the data checks still see that init(f).
template<class T>
struct TableInitRows : Type_t<typename Table<T>::Inits> {};
//------------------------------------------------------------------------------
// The checks of the composite states of a table
//------------------------------------------------------------------------------

template<class T>
struct CheckNotSelfContained_t {
  static constexpr bool isNotSelfContained = False<T>;
  static_assert(isNotSelfContained,
                "A State Machine MUST NOT contain itself as a composite "
                "state, directly or through other composite states!");
  using type = TL::List<>;
};

// A composite state whose machine fails a check, which has reported it: the
// machine of the table is inert and adds no error.
template<class T>
struct CheckValidChildren_t {
  using type = TL::List<>;
};

template<class S>
using isComposite_t = Bool_t<isDescription<S>>;

template<class D>
struct TableOf_t;

template<class T, class... Options>
struct TableOf_t<StateMachine<T, Options...>> : Type_t<T> {};

template<class C>
using TableOfComposite = typename TableOf_t<typename C::MachineSpec>::type;

template<class T>
using ChildTables =
    TL::fast::Map<TableOfComposite,
                  TL::fast::Filter<isComposite_t, typename Table<T>::States>>;

// The tables of Visited are not followed again.
template<class T, class Visited, class Frontier>
struct isAmong_t : Bool_t<false> {};

template<class T, class Visited, template<class...> class List, class Next,
         class... Rest>
struct isAmong_t<T, Visited, List<Next, Rest...>>
    : IfElse<EXT_IS_SAME(Next, T), Bool_t<true>,
             IfElse<TL::fast::Contains<Visited, Next>,
                    isAmong_t<T, Visited, TL::List<Rest...>>,
                    isAmong_t<T, TL::fast::Append<Visited, Next>,
                              TL::fast::Merge2<TL::List<Rest...>,
                                               ChildTables<Next>>>>> {};

template<class D>
struct isValidMachine_t;

template<class T, class... Options>
struct isValidMachine_t<StateMachine<T, Options...>>
    : Bool_t<Checks<T, Options...>::result == CheckResult::Passed> {};

template<class C>
using isInvalidChild_t =
    Bool_t<!isValidMachine_t<typename C::MachineSpec>::value>;

template<class T, class Composites>
struct ChildChecks_t
    : Type_t<DeferUnless<
          TL::fast::isEmpty<TL::fast::Filter<isInvalidChild_t, Composites>>,
          CheckValidChildren_t<T>>> {};

// The machines of the composite states are checked only if none of them
// contains the machine of T: else the checks would not end.
template<class T, class Composites>
struct CompositeChecks_t
    : IfElse<isAmong_t<T, TL::List<>,
                       TL::fast::Map<TableOfComposite, Composites>>::value,
             Type_t<TL::List<Type_t<CheckNotSelfContained_t<T>>>>,
             ChildChecks_t<T, Composites>> {};
//------------------------------------------------------------------------------
// The checks of the explicit values of a machine: ExplicitValueChecks
//------------------------------------------------------------------------------

// The lists of a level, defined after Checks.
template<class Machine>
struct Level;

template<class D>
struct SpecOf_t : Type_t<D> {};

template<class D>
  requires requires { typename D::MachineSpec; }
struct SpecOf_t<D> : Type_t<typename D::MachineSpec> {};

template<class D>
using LevelOf = Level<typename SpecOf_t<D>::type>;

enum class ValueSite { Create, Factory };

// The checks name the place of the values: the machine of Create, or the
// use of the factory, or the composite state built without one.
template<ValueSite site, class Place, class Arg>
struct CheckValueIsData_t {
  static constexpr bool isInternalData = False<Arg>;
  static_assert(site != ValueSite::Create || isInternalData,
                "An argument of SM2::Create MUST be of one of its internal "
                "data types (no conversions): it becomes that datum!");
  static_assert(site != ValueSite::Factory || isInternalData,
                "A value that the factory of a composite state returns MUST "
                "be of one of the internal data types of its machine (no "
                "conversions): it becomes that datum!");
  using type = TL::List<>;
};

template<ValueSite site, class Place, class Arg>
struct CheckValueOnce_t {
  static constexpr bool isPassedOnce = False<Arg>;
  static_assert(site != ValueSite::Create || isPassedOnce,
                "A type MUST be passed to SM2::Create at most once!");
  static_assert(site != ValueSite::Factory || isPassedOnce,
                "A type MUST be returned by the factory of a composite state "
                "at most once!");
  using type = TL::List<>;
};

template<ValueSite site, class Place, class T>
struct CheckDatumDefault_t {
  static constexpr bool isDefaultConstructible = False<T>;
  static_assert(site != ValueSite::Create || isDefaultConstructible,
                "Internal data not passed to SM2::Create MUST be default "
                "constructible!");
  static_assert(site != ValueSite::Factory || isDefaultConstructible,
                "Internal data of a composite state that its factory does "
                "not return MUST be default constructible: give the state a "
                "factory that returns the datum!");
  using type = TL::List<>;
};

template<ValueSite site, class Place, class Arg>
struct CheckInitTakesValue_t {
  static constexpr bool isTaken = False<Arg>;
  static_assert(site != ValueSite::Create || isTaken,
                "An argument of SM2::Create MUST be of the type of a "
                "parameter of init(f) of the table (no conversions): a "
                "value that nothing takes is a mistake!");
  static_assert(site != ValueSite::Factory || isTaken,
                "A value that the factory of a composite state returns MUST "
                "be of the type of a parameter of init(f) of its table (no "
                "conversions): a value that nothing takes is a mistake!");
  using type = TL::List<>;
};

template<ValueSite site, class Place, class P>
struct CheckInitParamGiven_t {
  static constexpr bool isGiven = False<P>;
  static_assert(site != ValueSite::Create || isGiven,
                "Every parameter of init(f) of the table MUST be an argument "
                "of SM2::Create (no conversions)!");
  static_assert(site != ValueSite::Factory || isGiven,
                "Every parameter of init(f) of the table of a composite state "
                "MUST be returned by the factory of the state (no "
                "conversions)!");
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
constexpr bool isRepeatedArg = countIn<Arg, Args...> != 1;

// Each value is the datum of its type; the other data are built by T{}.
template<ValueSite site, class Place, class Spec, class... Args>
struct DataArgChecks {
  using DataTypes = typename Spec::DataTypes;
  template<class Arg>
  using isNotData_t = Bool_t<!TL::fast::Contains<DataTypes, Arg>>;
  template<class Arg>
  using isRepeated_t = Bool_t<isRepeatedArg<Arg, Args...>>;
  template<class T>
  using isMissing_t = Bool_t<!(EXT_IS_SAME(T, Args) || ...) &&
                             !std::is_default_constructible_v<T>>;
  template<class Arg>
  using CheckIsData = CheckValueIsData_t<site, Place, Arg>;
  template<class Arg>
  using CheckOnce = CheckValueOnce_t<site, Place, Arg>;
  template<class T>
  using CheckDefault = CheckDatumDefault_t<site, Place, T>;

  using type = TL::fast::Merge<
      DeferEach<CheckIsData, TL::fast::Filter<isNotData_t, TL::List<Args...>>>,
      DeferEach<CheckOnce, TL::fast::Filter<isRepeated_t, TL::List<Args...>>>,
      DeferEach<CheckDefault, TL::fast::Filter<isMissing_t, DataTypes>>>;
};

// The values are the arguments of init(f); the data that it does not return
// are built by T{}. The context comes with each call, so only the root,
// which has none at its creation, rejects it.
template<ValueSite site, class Place, class Spec, class... Args>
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
  template<class Arg>
  using CheckTakes = CheckInitTakesValue_t<site, Place, Arg>;
  template<class Arg>
  using CheckOnce = CheckValueOnce_t<site, Place, Arg>;
  template<class P>
  using CheckGiven = CheckInitParamGiven_t<site, Place, P>;

  using type = TL::fast::Merge<
      DeferEach<CheckTakes, TL::fast::Filter<isUntaken_t, TL::List<Args...>>>,
      DeferEach<CheckOnce, TL::fast::Filter<isRepeated_t, TL::List<Args...>>>,
      DeferEach<CheckInitParamNotContext_t,
                IfElse<site == ValueSite::Create,
                       TL::fast::Filter<isContext_t, Params>, TL::List<>>>,
      DeferEach<CheckGiven, TL::fast::Filter<isNotPassed_t, Params>>,
      DeferEach<CheckInitDefault_t,
                TL::fast::Filter<isMissing_t, typename Spec::DataTypes>>>;
};

// None for a machine that fails a check.
template<ValueSite site, class Place, class Spec, class Args>
struct ExplicitValueChecks;

template<class In>
struct RegionInitParams_t : Type_t<TL::List<>> {};

template<class In>
  requires(!EXT_IS_SAME(In, void))
struct RegionInitParams_t<In>
    : Type_t<TL::fast::Map<std::remove_cvref_t,
                           Fun::ArgsOf<typename In::Function::value_type>>> {};

template<class In>
using RegionInitParams = typename RegionInitParams_t<In>::type;

template<class Stored, class Context>
struct ContextNotStored {
  template<class P>
  using pred =
      Bool_t<TL::fast::Contains<Context, P> && !TL::fast::Contains<Stored, P>>;
};

template<class P>
struct CheckRootRegionContext_t {
  static constexpr bool isDatum = False<P>;
  static_assert(isDatum,
                "A machine made by SM2::Create has no call context: an "
                "initializer of a region and init(f) of a region MUST NOT "
                "take a context type that is not a datum of the region "
                "table. Pass the value as an argument of SM2::Create!");
  using type = TL::List<>;
};

template<class Spec>
struct RootRegionInitContext_t {
  using Data = typename Spec::DataTypes;
  using Context = typename Spec::ContextTypes;
  template<class P>
  using isContextOnly_t =
      Bool_t<TL::fast::Contains<Context, P> && !TL::fast::Contains<Data, P>>;
  using InitParams = TL::fast::Join<
      TL::fast::Map<RegionInitParams, typename Spec::RegionInits>>;

  template<class R>
  using ownParams = TL::fast::Filter<
      ContextNotStored<Data, typename LevelOf<R>::ContextTypes>::template pred,
      RegionInitParams<typename LevelOf<R>::Init>>;

  using OwnParams =
      TL::fast::Join<TL::fast::Map<ownParams, typename Spec::Regions>>;
  using type =
      DeferEach<CheckRootRegionContext_t,
                TL::fast::NoDuplicates<TL::fast::Merge2<
                    TL::fast::Filter<isContextOnly_t, InitParams>, OwnParams>>>;
};

template<ValueSite site, class Place, class Spec, template<class...> class List,
         class... Args>
struct ExplicitValueChecks<site, Place, Spec, List<Args...>> {
  using Values =
      typename IfElse<!Spec::isValid, Type_t<TL::List<>>,
                      IfElse<EXT_IS_SAME(typename Spec::Init, void),
                             DataArgChecks<site, Place, Spec, Args...>,
                             InitArgChecks<site, Place, Spec, Args...>>>::type;
  using Regions =
      typename IfElse<Spec::isValid && site == ValueSite::Create &&
                          Spec::isRegionTable,
                      RootRegionInitContext_t<Spec>, Type_t<TL::List<>>>::type;
  using type = TL::fast::Merge2<Values, Regions>;
};

template<class Use>
struct CheckChildResult_t {
  static constexpr bool areValuesReturned = False<Use>;
  static_assert(areValuesReturned,
                "A factory of a composite state C MUST return the explicit "
                "values of its machine, the arguments of its init(f) or its "
                "data, not C: the library builds the machine of C!");
  using type = TL::List<>;
};

template<class Use, class R = std::remove_cvref_t<ResultOfUse<Use>>>
struct ChildResultChecks_t
    : IfElse<EXT_IS_SAME(R, typename Use::Target),
             Type_t<TL::List<Type_t<CheckChildResult_t<Use>>>>,
             ExplicitValueChecks<
                 ValueSite::Factory, Use, LevelOf<typename Use::Target>,
                 TL::fast::Map<std::remove_cvref_t,
                               typename InitResultTypes_t<R>::type>>> {};

// A composite state built without a factory has no explicit values.
template<class C>
using ChildDefaultChecks =
    typename ExplicitValueChecks<ValueSite::Factory, C, LevelOf<C>,
                                 TL::List<>>::type;
//------------------------------------------------------------------------------
// TableChecks
//------------------------------------------------------------------------------

template<class T>
struct TableChecks {
  using Lists = Table<T>;
  using Edges = typename Lists::Edges;
  using States = typename Lists::States;
  using Events = typename Lists::Events;
  using InitialStates = typename Lists::InitialStates;
  using FinalStates = typename Lists::FinalStates;
  using Sources = TL::fast::NoDuplicates<TL::fast::Map<SourceOfEdge, Edges>>;

  template<class Edge>
  using isUnguardedAnonymousInternal_t =
      Bool_t<EXT_IS_SAME(typename Edge::Event, void) &&
             EXT_IS_SAME(typename Edge::Target, void) &&
             isUnguarded_t<Edge>::value>;

  using FormChecks = TL::fast::Merge<
      DeferUnless<Lists::isTable, CheckIsTable_t<T>>,
      DeferEach<CheckSupportedEntry_t, typename Lists::Unsupported>,
      DeferUnless<TL::fast::Size<typename Lists::Inits> <= 1,
                  CheckOneInit_t<typename Lists::Inits>>,
      DeferEach<CheckGuardedAnonymousInternal_t,
                TL::fast::Filter<isUnguardedAnonymousInternal_t, Edges>>>;

  using Composites = TL::fast::Filter<isComposite_t, States>;
  using CompositeChecks =
      typename IfElse<TL::fast::isEmpty<Composites>, Type_t<TL::List<>>,
                      CompositeChecks_t<T, Composites>>::type;

  // Only valid children have a level.
  template<class Lazy>
  using ForValidChildren =
      typename IfElse<TL::fast::isEmpty<Composites> ||
                          !TL::fast::isEmpty<CompositeChecks>,
                      Type_t<TL::List<>>, Lazy>::type;

  template<class C>
  using EventsOfChild = typename LevelOf<C>::Events;

  template<class C>
  using hasNoFinal_t =
      Bool_t<TL::fast::isEmpty<typename LevelOf<C>::FinalStates>>;

  struct ChildEventStates_t {
    using type = TL::fast::Intersect2<
        States, TL::fast::Join<TL::fast::Map<EventsOfChild, Composites>>>;
  };

  struct FinalCompositesWithoutFinal_t {
    using type =
        TL::fast::Filter<hasNoFinal_t,
                         TL::fast::Intersect2<Composites, FinalStates>>;
  };

  template<class Edge>
  using isAnonymous_t = Bool_t<EXT_IS_SAME(typename Edge::Event, void)>;

  struct CompletionsWithoutFinal_t {
    using type = TL::fast::Filter<
        hasNoFinal_t,
        TL::fast::Intersect2<
            Composites, TL::fast::Map<SourceOfEdge,
                                      TL::fast::Filter<isAnonymous_t, Edges>>>>;
  };

  template<class Edge>
  using changesState_t =
      Bool_t<EXT_IS_SAME(typename Edge::Event, void) &&
             !EXT_IS_SAME(typename Edge::Target, void) &&
             !EXT_IS_SAME(typename Edge::Target, typename Edge::Source)>;

  using GraphChecks = TL::fast::Merge<
      DeferEach<CheckStateNotEvent_t, TL::fast::Intersect2<States, Events>>,
      DeferEach<CheckStateNotEvent_t, ForValidChildren<ChildEventStates_t>>,
      DeferUnless<TL::fast::Size<InitialStates> == 1,
                  CheckOneInitial_t<InitialStates>>,
      DeferEach<CheckInitialNotFinal_t,
                TL::fast::Intersect2<InitialStates, FinalStates>>,
      DeferEach<CheckFinalCompositeHasFinal_t,
                ForValidChildren<FinalCompositesWithoutFinal_t>>,
      DeferEach<CheckFinalNoOutEdges_t,
                TL::fast::Intersect2<FinalStates, Sources>>,
      DeadEdgeChecks<Edges>,
      DeferEach<CheckAnonymousDAG_t,
                typename StateOnCycle_t<TL::fast::Filter<changesState_t, Edges>,
                                        States>::type>,
      DeferEach<CheckCompletionHasFinal_t,
                ForValidChildren<CompletionsWithoutFinal_t>>>;

  struct UnusedFactoryStates_t {
    using Used = TL::fast::Merge<InitialStates, Sources,
                                 TL::fast::Map<TargetOfEdge, Edges>>;
    template<class S>
    using isUnused_t = Bool_t<!TL::fast::Contains<Used, S>>;
    using type =
        TL::fast::Filter<isUnused_t,
                         TL::fast::NoDuplicates<TL::fast::Map<
                             StateOfRow, typename Lists::StateFactories>>>;
  };

  // A factory of an edge is in a Mention of its target.
  template<class Mention>
  using hasFactory_t =
      Bool_t<!EXT_IS_SAME(typename Mention::Factory, Core::NoFactory)>;
  static constexpr bool hasFactories =
      TL::fast::CountIf<hasFactory_t, typename Lists::Mentions> != 0;

  using FactoryUses =
      typename IfElse<hasFactories, FactoryUses_t<T>, Type_t<TL::List<>>>::type;
  using InitUses = TL::fast::Map<InitUse, typename TableInitRows<T>::type>;
  using StateActionUses =
      TL::fast::Merge2<TL::fast::Map<OnEntryUse, typename Lists::OnEntries>,
                       TL::fast::Map<OnExitUse, typename Lists::OnExits>>;
  using EdgeActionUses = TL::fast::Map<ActionUse, Edges>;
  using ActionUses = TL::fast::Merge2<StateActionUses, EdgeActionUses>;
  // But init(f), in the order of the checks.
  using FunctionUses =
      TL::fast::Merge<StateActionUses, TL::fast::Map<GuardUse, Edges>,
                      EdgeActionUses, FactoryUses>;

  template<class Use>
  using hasFaultyParam_t = Bool_t<hasFaultyParam<T, Use>>;

  template<class Use>
  using ParamChecksOf = typename ParamChecks_t<T, Use>::type;

  template<class Use>
  using hasResult_t = Bool_t<!EXT_IS_SAME(ResultOfUse<Use>, void)>;

  template<class Use>
  using isForComposite_t = Bool_t<isDescription<typename Use::Target>>;

  template<class Use>
  using hasWrongResult_t =
      Bool_t<!isForComposite_t<Use>::value &&
             !EXT_IS_SAME(std::remove_cv_t<ResultOfUse<Use>>,
                          typename Use::Target)>;

  template<class Use>
  using isSourceTaken_t =
      Bool_t<Use::kind == FunctionKind::Factory &&
             decayedCount<typename Use::Source, ParamsOfUse<Use>> != 0>;

  // The result of the factory of a composite state is moved into its data.
  template<class Use>
  using isThrowingMove_t =
      Bool_t<!std::is_nothrow_move_constructible_v<typename IfElse<
          isForComposite_t<Use>::value, std::remove_cv<ResultOfUse<Use>>,
          Type_t<typename Use::Target>>::type>>;

  template<class Use>
  using ChildResultChecksOf = typename ChildResultChecks_t<Use>::type;

  // A composite state without a factory is checked as in a table without
  // factories.
  struct ChildValueChecks_t {
    using type = TL::fast::Merge2<
        TL::fast::Join<
            TL::fast::Map<ChildResultChecksOf,
                          TL::fast::Filter<isForComposite_t, FactoryUses>>>,
        TL::fast::Join<TL::fast::Map<
            ChildDefaultChecks,
            typename IfElse<hasFactories, BuiltByDefault_t<T, isComposite_t>,
                            Type_t<Composites>>::type>>>;
  };

  template<class Use>
  using isNotData_t = Bool_t<EXT_IS_SAME(ResultOfUse<Use>, void) ||
                             roleIn<T, std::remove_cvref_t<ResultOfUse<Use>>> !=
                                 TableRole::None>;

  template<class Use>
  using hasInvalidInitData_t =
      Bool_t<hasInvalidInitData<T, std::remove_cvref_t<ResultOfUse<Use>>>>;

  using NotDefaultConstructible =
      TL::fast::Filter<isNotDefaultConstructible_t, States>;

  using AllUses = TL::fast::Merge2<FunctionUses, InitUses>;

  template<class Use>
  using hasTwoPosts_t = Bool_t<hasTwoPostParams<Use>>;

  template<class Use>
  using PostEventsOf = typename PostEventChecks_t<Use>::type;

  using FunctionChecks = TL::fast::Merge<
      DeferEach<CheckOneOnEntry_t, RepeatedStates<typename Lists::OnEntries>>,
      DeferEach<CheckOneOnExit_t, RepeatedStates<typename Lists::OnExits>>,
      DeferEach<CheckOneMarkerFactory_t,
                StatesWithFactories<typename Lists::MarkerFactories>>,
      DeferEach<CheckOneStateFactory_t,
                StatesWithFactories<typename Lists::StateFactories>>,
      DeferEach<
          CheckFactoryOfUsedState_t,
          typename IfElse<TL::fast::isEmpty<typename Lists::StateFactories>,
                          Type_t<TL::List<>>, UnusedFactoryStates_t>::type>,
      TL::fast::Join<TL::fast::Map<
          ParamChecksOf, TL::fast::Filter<hasFaultyParam_t, AllUses>>>,
      DeferEach<CheckPostForbidden_t,
                TL::fast::Filter<isPostForbiddenKind_t, AllUses>>,
      DeferEach<CheckOnePost_t, TL::fast::Filter<hasTwoPosts_t, AllUses>>,
      TL::fast::Join<TL::fast::Map<PostEventsOf,
                                   TL::fast::Filter<hasPostParam_t, AllUses>>>,
      DeferEach<CheckReturnsVoid_t, TL::fast::Filter<hasResult_t, ActionUses>>,
      DeferEach<CheckFactoryResult_t,
                TL::fast::Filter<hasWrongResult_t, FactoryUses>>,
      ForValidChildren<ChildValueChecks_t>,
      DeferEach<
          CheckNothrowTarget_t,
          TL::fast::Filter<isThrowingMove_t,
                           TL::fast::Filter<isSourceTaken_t, FactoryUses>>>,
      DeferEach<CheckInitResult_t, TL::fast::Filter<isNotData_t, InitUses>>,
      DeferEach<CheckInitData_t,
                TL::fast::Filter<hasInvalidInitData_t, InitUses>>,
      DeferEach<
          CheckDefaultConstructible_t,
          typename IfElse<
              TL::fast::isEmpty<NotDefaultConstructible>, Type_t<TL::List<>>,
              BuiltByDefault_t<T, isNotDefaultConstructible_t>>::type>>;

  using type =
      TL::fast::Merge<FormChecks, CompositeChecks, GraphChecks, FunctionChecks>;
};
//------------------------------------------------------------------------------
// DataChecks
//------------------------------------------------------------------------------

template<class T>
struct CheckListedDataType_t {
  static constexpr bool isDecayed = EXT_IS_SAME(T, std::remove_cvref_t<T>);
  static_assert(isDecayed, "The types in SM2::Data<...> MUST NOT be "
                           "references or cv-qualified!");
  static_assert(!isDecayed,
                "The types in SM2::Data<...> MUST NOT be states or events!");
  using type = TL::List<>;
};

template<class T>
struct CheckListedOnce_t {
  static constexpr bool isListedOnce = False<T>;
  static_assert(isListedOnce,
                "Each type MUST be listed in SM2::Data<...> only once!");
  using type = TL::List<>;
};

template<class Use, class P>
struct CheckDataListed_t {
  static constexpr bool isInit = Use::kind == FunctionKind::Init;
  static_assert(isInit,
                "Every internal data type in the parameters of a guard, "
                "action, on_entry, on_exit or factory MUST be in the "
                "SM2::Data<...> list of the State Machine!");
  static_assert(!isInit, "The result of init(f) MUST be in the "
                         "SM2::Data<...> list of the State Machine!");
  using type = TL::List<>;
};

template<class Dep, class Derived>
struct CheckDeducedNotBase_t {
  static constexpr bool isNotBase = False<Dep>;
  static_assert(isNotBase,
                "A deduced internal data type MUST NOT be a base class of a "
                "state or event: take the state or event itself, or list the "
                "type in SM2::Data<...> if it is internal data!");
  using type = TL::List<>;
};

template<class T>
struct CheckContextType_t {
  static constexpr bool isDecayed = EXT_IS_SAME(T, std::remove_cvref_t<T>);
  static_assert(isDecayed, "The types in SM2::Context<...> MUST NOT be "
                           "references or cv-qualified!");
  static_assert(!isDecayed, "The types in SM2::Context<...> MUST NOT be "
                            "states or events!");
  using type = TL::List<>;
};

template<class T>
struct CheckContextOnce_t {
  static constexpr bool isListedOnce = False<T>;
  static_assert(isListedOnce,
                "Each type MUST be listed in SM2::Context<...> only once!");
  using type = TL::List<>;
};

template<class T>
struct CheckContextNotData_t {
  static constexpr bool isNotData = False<T>;
  static_assert(isNotData, "A type MUST NOT be both internal data and a type "
                           "of SM2::Context<...>!");
  using type = TL::List<>;
};

template<class Child, class T>
struct ChildContext {};

template<class Miss>
struct CheckChildContext_t {
  static constexpr bool isSupplied = False<Miss>;
  static_assert(isSupplied,
                "Every type of SM2::Context<...> of a nested machine MUST be "
                "a datum or a context type of the parent!");
  using type = TL::List<>;
};

template<class Have, class Child>
struct MissingContextOf_t {
  template<class T>
  using isMissing_t = Bool_t<!TL::fast::Contains<Have, T>>;
  template<class T>
  using AsMiss = ChildContext<Child, T>;
  using type = TL::fast::Map<
      AsMiss,
      TL::fast::Filter<isMissing_t, typename LevelOf<Child>::ContextTypes>>;
};

template<class Have, class Children>
struct ChildContextChecks_t : Type_t<TL::List<>> {};

template<class Have>
struct ChildContextChecks_t<Have, TL::List<>> : Type_t<TL::List<>> {};

template<class Have, class C, class... Cs>
struct ChildContextChecks_t<Have, TL::List<C, Cs...>> {
  using type = TL::fast::Merge2<
      DeferEach<CheckChildContext_t,
                typename MissingContextOf_t<Have, C>::type>,
      typename ChildContextChecks_t<Have, TL::List<Cs...>>::type>;
};

template<class TableT, class List>
struct ContextListChecks_t;

template<class TableT, class... Cs>
struct ContextListChecks_t<TableT, TL::List<Cs...>> {
  template<class C>
  using isBad_t =
      Bool_t<!EXT_IS_SAME(C, std::remove_cvref_t<C>) ||
             roleIn<TableT, std::remove_cvref_t<C>> != TableRole::None>;
  template<class C>
  using isRepeated_t = Bool_t<countIn<C, Cs...> != 1>;
  using type = TL::fast::Merge2<
      DeferEach<CheckContextType_t, TL::fast::Filter<isBad_t, TL::List<Cs...>>>,
      DeferEach<CheckContextOnce_t,
                TL::fast::Filter<isRepeated_t, TL::List<Cs...>>>>;
};

template<class T, class DataListed>
struct DataSpecOf_t {
  using ListChecks = TL::List<>;
  using Listed = void;
};

template<class T, template<class...> class List, class... Ts>
struct DataSpecOf_t<T, List<Ts...>> {
  template<class D>
  static constexpr bool isStateOrEvent =
      roleIn<T, std::remove_cvref_t<D>> != TableRole::None;
  template<class D>
  using isInvalid_t =
      Bool_t<!EXT_IS_SAME(D, std::remove_cvref_t<D>) || isStateOrEvent<D>>;
  template<class D>
  using isRepeated_t = Bool_t<countIn<D, Ts...> != 1>;
  template<class D>
  using isData_t = Bool_t<!isStateOrEvent<D>>;

  using ListChecks = TL::fast::Merge2<
      DeferEach<CheckListedDataType_t,
                TL::fast::Filter<isInvalid_t, TL::List<Ts...>>>,
      DeferEach<CheckListedOnce_t,
                TL::fast::Filter<isRepeated_t, TL::List<Ts...>>>>;
  using Listed = TL::fast::Filter<
      isData_t, TL::fast::NoDuplicates<TL::List<std::remove_cvref_t<Ts>...>>>;
};

template<class T, class... Options>
struct DataChecks {
  using Checked = TableChecks<T>;
  using Opts = OptionChecks<Options...>;
  using Spec = DataSpecOf_t<T, typename Opts::DataListed>;
  using ContextTypes = typename Opts::ContextTypes;

  template<class P>
  using isData_t = Bool_t<roleIn<T, P> == TableRole::None &&
                          !TL::fast::Contains<ContextTypes, P> && !isPost<P>>;

  template<class Params>
  using DataOf = TL::fast::Filter<
      isData_t,
      TL::fast::NoDuplicates<TL::fast::Map<std::remove_cvref_t, Params>>>;

  template<class Use>
  using FunctionOf = typename Use::Function;

  // Over the functions, which are fewer than their uses.
  using DataParams = DataOf<TL::fast::Join<TL::fast::Map<
      Fun::ArgsOf, TL::fast::NoDuplicates<TL::fast::Map<
                       FunctionOf, typename Checked::FunctionUses>>>>>;

  template<class Use>
  using ResultTypesOf =
      typename InitResultTypes_t<std::remove_cvref_t<ResultOfUse<Use>>>::type;

  using InitResults =
      TL::fast::Join<TL::fast::Map<ResultTypesOf, typename Checked::InitUses>>;

  struct UnlistedUses {
    using Listed = typename Spec::Listed;
    template<class Use>
    using Unlisted = TL::fast::Diff<DataOf<ParamsOfUse<Use>>, Listed>;
    template<class Use>
    using hasUnlisted_t = Bool_t<!TL::fast::isEmpty<Unlisted<Use>>>;
    template<class Use>
    using Deferred =
        Type_t<CheckDataListed_t<Use, TL::fast::Front<Unlisted<Use>>>>;
    using type = TL::fast::Map<
        Deferred,
        TL::fast::Filter<hasUnlisted_t, typename Checked::FunctionUses>>;
  };

  struct Explicit {
    using Listed = typename Spec::Listed;
    template<class Use>
    using UnlistedResults = TL::fast::Diff<ResultTypesOf<Use>, Listed>;
    template<class Use>
    using isUnlistedInit_t = Bool_t<!TL::fast::isEmpty<UnlistedResults<Use>>>;
    template<class Use>
    using DeferredInit =
        Type_t<CheckDataListed_t<Use, TL::fast::Front<UnlistedResults<Use>>>>;

    using Checks = TL::fast::Merge2<
        typename IfElse<TL::fast::isEmpty<TL::fast::Diff<DataParams, Listed>>,
                        Type_t<TL::List<>>, UnlistedUses>::type,
        TL::fast::Map<
            DeferredInit,
            TL::fast::Filter<isUnlistedInit_t, typename Checked::InitUses>>>;
    using type = Listed;
  };

  struct Deduced {
    using type = TL::fast::NoDuplicates<
        TL::fast::Merge2<DataParams, TL::fast::EraseAll<InitResults, void>>>;
    using StatesEvents =
        TL::fast::Merge2<typename Checked::States, typename Checked::Events>;
    template<class D>
    struct DerivedOf {
      template<class S>
      using isDerived_t = Bool_t<EXT_IS_BASE_OF(D, S)>;
      using type = TL::fast::Filter<isDerived_t, StatesEvents>;
    };
    template<class D>
    using hasDerived_t =
        Bool_t<!TL::fast::isEmpty<typename DerivedOf<D>::type>>;
    template<class D>
    using Deferred = Type_t<
        CheckDeducedNotBase_t<D, TL::fast::Front<typename DerivedOf<D>::type>>>;

    using Checks =
        TL::fast::Map<Deferred, TL::fast::Filter<hasDerived_t, type>>;
  };

  using Data =
      IfElse<EXT_IS_SAME(typename Spec::Listed, void), Deduced, Explicit>;
  using DataTypes = typename Data::type;
  using ContextChecks = typename ContextListChecks_t<T, ContextTypes>::type;
  using Supplied = TL::fast::Merge2<DataTypes, ContextTypes>;
  using Children = IfElse<TL::fast::isEmpty<typename Checked::CompositeChecks>,
                          typename Checked::Composites, TL::List<>>;
  using type =
      TL::fast::Merge<typename Spec::ListChecks, ContextChecks,
                      typename Data::Checks,
                      DeferEach<CheckContextNotData_t,
                                TL::fast::Intersect2<ContextTypes, DataTypes>>,
                      typename ChildContextChecks_t<Supplied, Children>::type>;
};
//------------------------------------------------------------------------------
// The checks of the queries of a machine: StateChecks, DatumChecks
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

template<class T>
struct CheckDatumOfMachine_t {
  static constexpr bool isDatum = False<T>;
  static_assert(isDatum,
                "The type of data<T>() MUST be an internal datum of the "
                "queried machine (SM2::Object or SM2::StateRef)!");
  using type = TL::List<>;
};

template<class Spec, class State>
constexpr bool isStateOf = TL::fast::Contains<typename Spec::States, State>;

// A machine that fails a check accepts any type, so that it adds no errors.
template<class Spec, StateQuery query, class State>
using StateChecks = DeferUnless<!Spec::isValid || isStateOf<Spec, State>,
                                CheckStateInTable_t<query, State>>;

template<class Spec, class T>
using DatumChecks =
    DeferUnless<!Spec::isValid ||
                    TL::fast::Contains<typename Spec::DataTypes, T>,
                CheckDatumOfMachine_t<T>>;
} // namespace detail
//------------------------------------------------------------------------------
// Checks
//------------------------------------------------------------------------------

// The checks of the machine of the table T with the Options, in the order:
// a part rejected by the DSL (reported already), the options, the form of
// the table, its types, roles and graph, its functions, the data. Only the
// first failed check is reported, so that a machine gives one error.
template<class T, class... Options>
struct Checks {
  using DataChecks = detail::DataChecks<T, Options...>;
  using Chain = TL::fast::Merge<
      detail::DeferUnless<!Table<T>::hasRejected, detail::CheckNoRejected_t<T>>,
      typename detail::OptionChecks<Options...>::type,
      typename detail::TableChecks<T>::type, typename DataChecks::type>;
  static_assert(TL::isList<typename detail::ReportFirstCheck<Chain>::type>);
  static constexpr CheckResult result =
      TL::fast::isEmpty<Chain> ? CheckResult::Passed : CheckResult::Failed;
  using DataTypes = typename DataChecks::DataTypes;
};
//------------------------------------------------------------------------------
// The lists of a level: Level
//------------------------------------------------------------------------------

namespace detail {
struct NoFactories {
  template<class Edge>
  using FactoryOfEdge = Core::NoFactory;

  using StartFactory = Core::NoFactory;
};

template<bool isValid, class T>
constexpr bool hasFactoriesIn = false;

template<class T>
constexpr bool hasFactoriesIn<true, T> = TableChecks<T>::hasFactories;

// A child gets the events of its level first.
template<class Own, class Composites>
struct AllEvents_t : Type_t<Own> {};

template<class Own, template<class...> class List, class C, class... Cs>
struct AllEvents_t<Own, List<C, Cs...>>
    : Type_t<TL::fast::NoDuplicates<TL::fast::Merge<
          Own, typename LevelOf<C>::Events, typename LevelOf<Cs>::Events...>>> {
};

// The level of a type that is not a description: no states, edges or data,
// so that its use adds no error to the one of its check.
template<class Machine>
struct Level {
  static constexpr bool isValid = false;
  static constexpr bool isRegionTable = false;
  using States = TL::List<>;
  using Composites = TL::List<>;
  using Edges = TL::List<>;
  using Events = TL::List<>;
  using FinalStates = TL::List<>;
  using OnExits = TL::List<>;
  using DataTypes = TL::List<>;
  using ContextTypes = TL::List<>;
  using LocalTypes = TL::List<>;
  using Initial = void;
  using Init = void;
  using Regions = TL::List<>;
  using RegionInits = TL::List<>;
  static constexpr int queueCapacity = 0;

  template<class S>
  using OnEntryOf = void;

  template<class S>
  using OnExitOf = void;

  template<class Edge>
  using FactoryOfEdge = Core::NoFactory;

  using StartFactory = Core::NoFactory;
};

// A machine that fails a check is inert, as the level of a type that is not
// a description.
template<class T, class... Options>
struct Level<StateMachine<T, Options...>> {
  using Checked = Checks<T, Options...>;
  static constexpr bool isValid = Checked::result == CheckResult::Passed;
  static constexpr bool isRegionTable = false;
  using Lists = Table<T>;
  using FactoryLists =
      IfElse<hasFactoriesIn<isValid, T>, Factories<T>, NoFactories>;
  using States = IfElse<isValid, typename Lists::States, TL::List<>>;
  using Composites =
      IfElse<isValid, typename TableChecks<T>::Composites, TL::List<>>;
  using Edges = IfElse<isValid, typename Lists::Edges, TL::List<>>;
  using Events =
      typename IfElse<isValid, AllEvents_t<typename Lists::Events, Composites>,
                      Type_t<TL::List<>>>::type;
  using FinalStates = IfElse<isValid, typename Lists::FinalStates, TL::List<>>;
  using OnExits = IfElse<isValid, typename Lists::OnExits, TL::List<>>;
  using DataTypes = IfElse<isValid, typename Checked::DataTypes, TL::List<>>;
  using ContextTypes =
      IfElse<isValid, typename Checked::DataChecks::ContextTypes, TL::List<>>;
  using PostedHere =
      typename IfElse<isValid,
                      PostedHereOf_t<typename TableChecks<T>::FunctionUses>,
                      Type_t<TL::List<>>>::type;
  // I.1: flat Local only; children add nothing until I.2.
  using LocalTypes =
      typename IfElse<isValid, Type_t<TL::fast::Intersect2<PostedHere, Events>>,
                      Type_t<TL::List<>>>::type;
  using Initial =
      FrontOr<IfElse<isValid, typename Lists::InitialStates, TL::List<>>, void>;
  using Init =
      FrontOr<IfElse<isValid, typename Lists::Inits, TL::List<>>, void>;
  using Regions = TL::List<>;
  using Opts = OptionChecks<Options...>;
  static constexpr int queueCapacity =
      TL::fast::isEmpty<LocalTypes>
          ? 0
          : (Opts::listedCapacity != 0 ? Opts::listedCapacity : 8);

  template<class S>
  using OnEntryOf = FrontOr<typename Lists::template OnEntriesOf<S>, void>;

  template<class S>
  using OnExitOf = FrontOr<typename Lists::template OnExitsOf<S>, void>;

  template<class Edge>
  using FactoryOfEdge = typename FactoryLists::template FactoryOfEdge<Edge>;

  using StartFactory = typename FactoryLists::StartFactory;
};
} // namespace detail
} // namespace SM2
} // namespace ext
