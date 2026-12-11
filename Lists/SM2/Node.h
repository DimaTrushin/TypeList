#pragma once

#include "Checks.h"
#include "Logger.h"
#include "Variant.h"

#include <cstddef>
#include <type_traits>
#include <utility>

namespace ext {
namespace SM2 {
template<class T, class... Options>
struct StateMachine;

namespace detail {
//------------------------------------------------------------------------------
// The lists of a level: Level
//------------------------------------------------------------------------------

// The factories of a table without any.
struct NoFactories {
  template<class Edge>
  using FactoryOfEdge = Core::NoFactory;

  using StartFactory = Core::NoFactory;
};

template<bool isValid, class T>
constexpr bool hasFactoriesIn = false;

template<class T>
constexpr bool hasFactoriesIn<true, T> = TableChecks<T>::hasFactories;

// The level of a type that is not a description: no states, edges or data,
// so that its use adds no error to the one of its check.
template<class Machine>
struct Level {
  static constexpr bool isValid = false;
  using States = TL::List<>;
  using Edges = TL::List<>;
  using Events = TL::List<>;
  using FinalStates = TL::List<>;
  using OnExits = TL::List<>;
  using DataTypes = TL::List<>;
  using ContextTypes = TL::List<>;
  using Initial = void;
  using Init = void;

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
  using Lists = Table<T>;
  using FactoryLists =
      IfElse<hasFactoriesIn<isValid, T>, Factories<T>, NoFactories>;
  using States = IfElse<isValid, typename Lists::States, TL::List<>>;
  using Edges = IfElse<isValid, typename Lists::Edges, TL::List<>>;
  using Events = IfElse<isValid, typename Lists::Events, TL::List<>>;
  using FinalStates = IfElse<isValid, typename Lists::FinalStates, TL::List<>>;
  using OnExits = IfElse<isValid, typename Lists::OnExits, TL::List<>>;
  using DataTypes = IfElse<isValid, typename Checked::DataTypes, TL::List<>>;
  using ContextTypes =
      IfElse<isValid, typename Checked::DataChecks::ContextTypes, TL::List<>>;
  using Initial = TL::fast::Front<TL::fast::Append<
      IfElse<isValid, typename Lists::InitialStates, TL::List<>>, void>>;
  // The Row::Init of the table, void without init(f).
  using Init = TL::fast::Front<TL::fast::Append<
      IfElse<isValid, typename Lists::Inits, TL::List<>>, void>>;

  template<class S>
  using OnEntryOf = TL::fast::Front<
      TL::fast::Append<typename Lists::template OnEntriesOf<S>, void>>;

  template<class S>
  using OnExitOf = TL::fast::Front<
      TL::fast::Append<typename Lists::template OnExitsOf<S>, void>>;

  // The factory of the edge, else of its target in an entry of its own.
  template<class Edge>
  using FactoryOfEdge = typename FactoryLists::template FactoryOfEdge<Edge>;

  // The factory of the initial marker, else of the initial state in an entry
  // of its own.
  using StartFactory = typename FactoryLists::StartFactory;
};
//------------------------------------------------------------------------------
// The edges of a level by their indices: EdgeIndices, EdgeTable
//------------------------------------------------------------------------------

template<int... edges>
struct EdgeIndices {};

template<std::size_t count, std::size_t n>
constexpr Logic::detail::Array<int, count>
keptEdges(const int (&edges)[n], const bool (&keeps)[n]) noexcept {
  Logic::detail::Array<int, count> kept{};
  std::size_t k = 0;
  for (std::size_t i = 0; i < n; ++i) {
    if (keeps[i]) {
      kept[k++] = edges[i];
    }
  }
  return kept;
}

// The edges among `edges` whose `keeps` are true, in their order.
template<int... edges>
struct EdgesWhere {
  template<bool... keeps>
  struct Kept {
    static constexpr auto kept =
        keptEdges<std::size_t(Logic::detail::countOf({false, keeps...}))>(
            {edges..., -1}, {keeps..., false});
    using type =
        typename Logic::detail::KeptAt<kept>::template Apply<EdgeIndices>;
  };
};

template<class Edges,
         class Indices = EL::fast::MakeList0<int, TL::fast::Size<Edges>>>
struct EdgeTable;

template<template<class...> class List, class... Es,
         template<class U, U...> class Ints, int... is>
struct EdgeTable<List<Es...>, Ints<int, is...>> {
  using Indexer = builtin::PackIndexer<Es...>;

  template<int i>
  using At = typename Indexer::template at<i>;

  // The edges of the event E; void gives the anonymous edges.
  template<class E>
  using On = typename EdgesWhere<is...>::template Kept<EXT_IS_SAME(
      typename Es::Event, E)...>::type;
};

// The edges sorted by group, in their order within a group; the edges of
// group g are at [begins[g], begins[g + 1]).
template<std::size_t count, std::size_t groupCount>
struct EdgeGroups {
  Logic::detail::Array<int, count> edges;
  Logic::detail::Array<int, groupCount + 1> begins;
};

// The last elements of edges and groupOf are not edges.
template<std::size_t count, std::size_t groupCount, std::size_t n>
constexpr EdgeGroups<count, groupCount>
groupedEdges(const int (&edges)[n], const int (&groupOf)[n]) noexcept {
  EdgeGroups<count, groupCount> grouped{};
  for (std::size_t i = 0; i < count; ++i) {
    ++grouped.begins[std::size_t(groupOf[i]) + 1];
  }
  for (std::size_t g = 0; g < groupCount; ++g) {
    grouped.begins[g + 1] += grouped.begins[g];
  }
  Logic::detail::Array<int, groupCount + 1> next = grouped.begins;
  for (std::size_t i = 0; i < count; ++i) {
    grouped.edges[std::size_t(next[std::size_t(groupOf[i])]++)] = edges[i];
  }
  return grouped;
}

// The edges of an event by the variant index of their source, computed
// once per event, not once per source.
template<class Table, class States, class Edges>
struct EventEdges;

template<class Table, class States, int... is>
struct EventEdges<Table, States, EdgeIndices<is...>> {
  using Sources = TL::fast::NoDuplicates<
      TL::List<typename Table::template At<is>::Source...>>;

  static constexpr auto groups = groupedEdges<sizeof...(is), States::count + 1>(
      {is..., -1}, {int(States::template indexOf<
                        typename Table::template At<is>::Source>)...,
                    0});

  template<std::size_t begin, class Ks>
  struct Slice_t;

  template<std::size_t begin, std::size_t... ks>
  struct Slice_t<begin, std::index_sequence<ks...>>
      : Type_t<EdgeIndices<groups.edges[begin + ks]...>> {};

  // No static member per source: gcc builds its call graph over each of them
  // (+1.3 s at 64 states and 4 events).
  template<std::size_t index>
  using FromIndex = typename Slice_t<
      std::size_t(groups.begins[index]),
      std::make_index_sequence<std::size_t(groups.begins[index + 1] -
                                           groups.begins[index])>>::type;

  template<class S>
  using From = FromIndex<States::template indexOf<S>>;
};
//------------------------------------------------------------------------------
// The calls of the functions of a table: NoEvent, Datum, valueOf, Call
//------------------------------------------------------------------------------

// The event of an anonymous edge: no function takes it.
struct NoEvent {};

// A datum of a node. An aggregate: a datum that can be neither copied nor
// moved is built in place from the prvalue of a conversion function, which a
// constructor would move.
template<class T>
struct Datum {
  T value;
};

// g++ copies a prvalue that initializes a potentially-overlapping member, so
// only an empty datum is one.
template<class T>
  requires(EXT_IS_EMPTY(T))
struct Datum<T> {
  [[no_unique_address]] T value;
};

// The value of type P among the values of the call, else the datum P.
template<class P, class Data>
constexpr P& valueOf(Data& data) noexcept {
  return static_cast<Datum<P>&>(data).value;
}

template<class P, class Data, class V, class... Vs>
constexpr auto& valueOf(Data& data, V& value, Vs&... values) noexcept {
  if constexpr (EXT_IS_SAME(P, std::remove_cv_t<V>))
    return value;
  else
    return valueOf<P>(data, values...);
}

// Calls the function Fn, a Values::Value_t, with the values of its
// parameters picked by type.
template<class Fn, class Params = Fun::ArgsOf<typename Fn::value_type>>
struct Call;

template<class Fn, template<class...> class List, class... Ps>
struct Call<Fn, List<Ps...>> {
  static constexpr bool isNothrow =
      noexcept(Fn::value(std::declval<std::remove_cvref_t<Ps>&>()...));

  template<class Data, class... Vs>
  static constexpr decltype(auto) call(Data& data,
                                       Vs&... values) noexcept(isNothrow) {
    return Fn::value(valueOf<std::remove_cvref_t<Ps>>(data, values...)...);
  }
};

template<class Fn>
constexpr bool isNothrowCall = Call<Fn>::isNothrow;

// Calls the factory with the source, if given, the event and the data.
template<class Factory, class Data, class E>
struct MakeByFactory {
  Data& data;
  E& event;

  template<class... Source>
  auto operator()(Source&... source) const noexcept(isNothrowCall<Factory>)
      -> std::remove_cv_t<Fun::ReturnOf<typename Factory::value_type>> {
    return Call<Factory>::call(data, source..., event);
  }
};
//------------------------------------------------------------------------------
// NodeOps
//------------------------------------------------------------------------------

// The operations of a node in the variant of a level, the same for a simple
// state, a machine and a region table. A simple state is final at once.
template<class S>
struct NodeOps {
  static constexpr bool isFinal(const S&) noexcept {
    return true;
  }
};
//------------------------------------------------------------------------------
// Node
//------------------------------------------------------------------------------

// The result of an edge. Again: an anonymous self-loop entered its state
// again, so the completion tries the anonymous edges of the state again. An
// internal edge enters nothing: after it the completion stops.
enum class Fired { No, Done, Again };

//------------------------------------------------------------------------------
// The data of a node: SpecOf_t, Default, InitCall, datumOf, NodeData
//------------------------------------------------------------------------------

// D::MachineSpec of a description D, else D, whose level is inert.
template<class D>
struct SpecOf_t : Type_t<D> {};

template<class D>
  requires requires { typename D::MachineSpec; }
struct SpecOf_t<D> : Type_t<typename D::MachineSpec> {};

template<class D>
using LevelOf = Level<typename SpecOf_t<D>::type>;

// Converts to T{}, the datum without an explicit value.
template<class T>
struct Default {
  operator T() const noexcept(std::is_nothrow_default_constructible_v<T>) {
    return T{};
  }
};

// Calls init(f), the Values::Value_t Fn, with the explicit values by
// type: a parameter by value gets the value as it was passed.
template<class Fn, class... Args>
struct InitCall {
  using Result = std::remove_cv_t<Fun::ReturnOf<typename Fn::value_type>>;

  Values::Tuple<Args&&...> values;

  Result operator()() const {
    return call(Fun::ArgsOf<typename Fn::value_type>{});
  }

private:
  template<template<class...> class List, class... Ps>
  Result call(List<Ps...>) const {
    return Fn::value(argOf<Ps>()...);
  }

  template<class P>
  decltype(auto) argOf() const noexcept {
    constexpr int i = Logic::detail::indexOfFirst(
        {EXT_IS_SAME(std::remove_cvref_t<P>, std::remove_cvref_t<Args>)...,
         false});
    using Arg = typename builtin::PackIndexer<Args...>::template at<i>;
    if constexpr (std::is_lvalue_reference_v<P>)
      return Values::GetAs<i, Arg&&>(values);
    else
      return static_cast<Arg&&>(Values::GetAs<i, Arg&&>(values));
  }
};

template<class R>
constexpr bool isInitData = false;

template<class... Rs>
constexpr bool isInitData<InitData<Rs...>> = true;

// The explicit values of the data: the arguments, or the call of init(f),
// made at once if it returns several data.
template<class Init, class... Args>
auto explicitValues(Args&&... args) {
  if constexpr (EXT_IS_SAME(Init, void)) {
    return Values::ForwardAsTuple(static_cast<Args&&>(args)...);
  } else {
    using Call = InitCall<typename Init::Function, Args...>;
    if constexpr (isInitData<typename Call::Result>)
      return Call{Values::ForwardAsTuple(static_cast<Args&&>(args)...)}();
    else
      return Call{Values::ForwardAsTuple(static_cast<Args&&>(args)...)};
  }
}

// The value of the datum T among explicit values: the element of exactly
// its type, moved or forwarded, else T{}.
template<class T, class... Es>
constexpr decltype(auto) datumOf(Values::Tuple<Es...>& values) noexcept {
  constexpr int i = Logic::detail::indexOfFirst(
      {EXT_IS_SAME(T, std::remove_cvref_t<Es>)..., true});
  if constexpr (i == int(sizeof...(Es))) {
    return Default<T>{};
  } else {
    using E = typename builtin::PackIndexer<Es...>::template at<i>;
    return static_cast<E&&>(Values::GetAs<i, E>(values));
  }
}

// The datum T made by the call of init(f) if it returns T, else T{}.
template<class T, class Fn, class... Args>
constexpr auto datumOf(InitCall<Fn, Args...>& call) noexcept {
  using Call = InitCall<Fn, Args...>;
  if constexpr (EXT_IS_SAME(T, typename Call::Result))
    return MadeBy<T, Call>{call};
  else
    return Default<T>{};
}

// The tag of the construction of a node from the explicit values of its
// data.
struct FromValues {};

// The internal data of the machine D. Each datum is built in place from its
// explicit value or by T{}.
template<class D, class DataTypes = typename LevelOf<D>::DataTypes>
struct NodeData;

template<class D, template<class...> class List, class... Ts>
struct NodeData<D, List<Ts...>> : Datum<Ts>... {
  NodeData() = default;

  template<class Explicit>
  NodeData(FromValues, Explicit&& values) : Datum<Ts>{datumOf<Ts>(values)}... {
  }
};

// Which notices of the node of D the logger Log has hooks for, by kind.
template<class D, class Log, class States = typename LevelOf<D>::States,
         class Events = typename LevelOf<D>::Events,
         class Edges = typename LevelOf<D>::Edges>
struct WantedNotices;

template<class D, class Log, template<class...> class SL, class... Ss,
         template<class...> class EL, class... Es, template<class...> class GL,
         class... Gs>
struct WantedNotices<D, Log, SL<Ss...>, EL<Es...>, GL<Gs...>> {
  template<class Notice>
  static constexpr bool is = Logger::wants<Log, Notice>;

  template<class Target>
  static constexpr bool force = (is<Logger::Force<D, Ss, Target>> || ... ||
                                 is<Logger::Force<D, Logger::Idle, Target>>);
  static constexpr bool exit = (is<Logger::Exit<D, Ss>> || ...);
  static constexpr bool step =
      exit || (is<Logger::Enter<D, Ss>> || ...) || is<Logger::Guard<D>> ||
      is<Logger::Action<D>> ||
      (is<Logger::Try<D, typename Gs::Source, typename Gs::Event,
                      typename Gs::Target>> ||
       ...);
  static constexpr bool any =
      step || is<Logger::Start<D>> || is<Logger::Reset<D>> ||
      force<typename LevelOf<D>::Initial> || force<Logger::Idle> ||
      (is<Logger::Process<D, Es>> || ...);
};

// Whether the node of D gets the logging of Log: the logger has a hook for
// one of its notices.
template<class D, class Log>
constexpr bool isLoggedBy = WantedNotices<D, Log>::any;

template<class D>
constexpr bool isLoggedBy<D, Logger::None> = false;

// The level of the machine D: the variant of its states and its data. The
// transitions go in the order A1: guard, on_exit of the source, action,
// destruction of the source, construction of the target, on_entry of the
// target, completion.
//
// The calls take the logging of the tree as Env... env: one Logging, or
// nothing if the logger has no hook for a notice of the node, so that then
// nothing of the logging is passed, captured or instantiated. A notice is a
// fold over env, and is built only if the logger has a hook for it.
template<class D>
class Node {
  using Spec = LevelOf<D>;

  template<class Env>
  using Wanted = WantedNotices<D, typename Env::Log>;

  struct StateList {
    using type = typename Spec::States;
  };

  using States = Variant<StateList>;
  using Table = EdgeTable<typename Spec::Edges>;
  using ExitStates = TL::fast::Map<StateOfRow, typename Spec::OnExits>;
  static constexpr bool hasExits = !TL::fast::isEmpty<ExitStates>;

  template<int i>
  using EdgeAt = typename Table::template At<i>;

  template<class E>
  using EdgesOn = EventEdges<Table, States, typename Table::template On<E>>;

public:
  // The destruction, the copy and the move call no on_exit: destroying a
  // machine leaves no state.
  Node() = default;

  // The data from the explicit values: the arguments of init(f), else each
  // argument the datum of its type; the other data T{}. Idle.
  template<class... Args>
  explicit Node(FromValues tag, Args&&... args)
      : data_(tag, explicitValues<typename Spec::Init>(
                       static_cast<Args&&>(args)...)) {
  }

  // Resets, then enters the initial state.
  template<class... Env>
  void start(Env... env) {
    if constexpr (Spec::isValid) {
      using Initial = typename Spec::Initial;
      (notifyForce<Logger::Start<D>, Initial>(env), ...);
      clear(env...);
      enter(build<Initial, typename Spec::StartFactory>(), env...);
      complete<Initial>(env...);
    }
  }

  // Exits the current state, if any, and destroys it; Idle even if its
  // on_exit throws.
  template<class... Env>
  void reset(Env... env) {
    (notifyForce<Logger::Reset<D>, Logger::Idle>(env), ...);
    clear(env...);
  }

  // Fires the first enabled edge of the event from the current state. The
  // functions get the event as the lvalue given.
  template<class E, class... Env>
  bool process(E&& event, Env... env) {
    using Event = std::remove_cvref_t<E>;
    (tell<Logger::Process<D, Event>>(env, event), ...);
    return step(event, env...);
  }

  // S MUST be a state of the level.
  template<class S>
  bool isAt() const noexcept {
    return states_.template holds<S>();
  }

  template<class S>
  S* stateIf() noexcept {
    return isAt<S>() ? &states_.template get<S>() : nullptr;
  }

  template<class S>
  const S* stateIf() const noexcept {
    return isAt<S>() ? &states_.template get<S>() : nullptr;
  }

  bool isComplete() const noexcept {
    return states_.template visitOrDefault<typename Spec::FinalStates, bool>(
        [](const auto& state) {
          using S = std::remove_cvref_t<decltype(state)>;
          return NodeOps<S>::isFinal(state);
        });
  }

  bool isStarted() const noexcept {
    return !states_.isIdle();
  }

private:
  // Calls Fn with the values; destroys S, the current state, and leaves
  // Idle if it throws.
  template<class Fn, class S, class... Vs>
  void callOrReset(Vs&... values) {
    ResetIfThrows<States, S, isNothrowCall<Fn>> resetOnThrow(states_);
    Call<Fn>::call(data_, values...);
    resetOnThrow.dismiss();
  }

  // The step of process() from the current state, with env if the logger
  // wants a notice of a step (an edge, an exit or an entry), else with
  // nothing.
  template<class E, class... Env>
  bool step(E& event, Env... env) {
    if constexpr ((Wanted<Env>::step || ...))
      return stepFromCurrent(event, env...);
    else
      return stepFromCurrent(event);
  }

  // The edges are an alias here, not a template argument: that would be in
  // the mangled names.
  template<class E, class... Env>
  bool stepFromCurrent(E& event, Env... env) {
    using On = EdgesOn<std::remove_cv_t<E>>;
    return states_.template visitOrDefault<typename On::Sources, bool>(
        [this, &event, env...](auto& source) {
          using S = std::remove_reference_t<decltype(source)>;
          return this->fireFirst(typename On::template From<S>{}, source, event,
                                 env...) != Fired::No;
        });
  }

  // Notifies the call, then the move from the current state to Target
  // without an edge, if anything moves.
  template<class Call, class Target, class Env>
  void notifyForce(Env env) {
    tell<Call>(env);
    if constexpr (Wanted<Env>::template force<Target>) {
      const bool isMoved =
          states_.template visit<typename Spec::States>([env](auto& state) {
            using S = std::remove_reference_t<decltype(state)>;
            tell<Logger::Force<D, S, Target>>(env);
          });
      if constexpr (!EXT_IS_SAME(Target, Logger::Idle)) {
        if (!isMoved)
          tell<Logger::Force<D, Logger::Idle, Target>>(env);
      }
    }
  }

  // Exits the current state, if any, and destroys it.
  template<class... Env>
  void clear(Env... env) {
    exitCurrent(env...);
    states_.reset();
  }

  // Calls the on_exit of S; destroys S and leaves Idle if it throws.
  template<class S, class... Env>
  void exit(S& state, Env... env) {
    using OnExit = typename Spec::template OnExitOf<S>;
    (tell<Logger::Exit<D, S>>(env, state), ...);
    if constexpr (!EXT_IS_SAME(OnExit, void))
      callOrReset<typename OnExit::Action, S>(state);
  }

  // The internal exit: the on_exit of the current state, which is destroyed
  // only if that throws. A parent that leaves a composite state calls it on
  // the child and then destroys the child with the state. A logger with a
  // hook for Exit is told of every exit.
  template<class... Env>
  void exitCurrent(Env... env) {
    constexpr bool isLogged = (Wanted<Env>::exit || ...);
    if constexpr (hasExits || isLogged) {
      using Exited = IfElse<isLogged, typename Spec::States, ExitStates>;
      states_.template visit<Exited>(
          [this, env...](auto& state) { this->exit(state, env...); });
    }
  }

  // MUST be Idle. Builds S by the factory, S{} without one; stays Idle if that
  // throws.
  template<class S, class Factory>
  S& build() {
    if constexpr (EXT_IS_SAME(Factory, Core::NoFactory)) {
      return states_.template emplace<S>();
    } else {
      NoEvent none;
      MakeByFactory<Factory, NodeData<D>, NoEvent> make{data_, none};
      return states_.template emplace<S>(MadeBy<S, decltype(make)>{make});
    }
  }

  // Destroys the source S and builds the target of the edge in its place; a
  // factory that takes the source builds the target before that. Idle if the
  // factory or the constructor throws.
  template<class Edge, class S, class E>
  auto& rebuild(E& event) {
    using Target = typename Edge::Target;
    using Factory = typename Spec::template FactoryOfEdge<Edge>;
    if constexpr (EXT_IS_SAME(Factory, Core::NoFactory)) {
      return states_.template replace<S, Target>();
    } else {
      MakeByFactory<Factory, NodeData<D>, E> make{data_, event};
      using Params = Fun::ArgsOf<typename Factory::value_type>;
      if constexpr (decayedCount<S, Params> != 0)
        return states_.template replaceBy<S, Target>(make);
      else
        return states_.template replace<S, Target>(
            MadeBy<Target, decltype(make)>{make});
    }
  }

  // Calls the on_entry of S; destroys S and leaves Idle if it throws.
  template<class S, class... Env>
  void enter(S& state, Env... env) {
    using OnEntry = typename Spec::template OnEntryOf<S>;
    (tell<Logger::Enter<D, S>>(env, state), ...);
    if constexpr (!EXT_IS_SAME(OnEntry, void))
      callOrReset<typename OnEntry::Action, S>(state);
  }

  // Fires the anonymous edges of S while S is final and they fire again.
  template<class S, class... Env>
  void complete(Env... env) {
    using Anonymous = typename EdgesOn<void>::template From<S>;
    if constexpr (!EXT_IS_SAME(Anonymous, EdgeIndices<>)) {
      NoEvent none;
      while (NodeOps<S>::isFinal(states_.template get<S>()) &&
             fireFirst(Anonymous{}, states_.template get<S>(), none, env...) ==
                 Fired::Again) {
      }
    }
  }

  template<int... is, class S, class E, class... Env>
  Fired fireFirst(EdgeIndices<is...>, S& source, E& event, Env... env) {
    Fired fired = Fired::No;
    static_cast<void>(
        (((fired = fire<is>(source, event, env...)) != Fired::No) || ...));
    return fired;
  }

  // A logger is told of the guard and the action of every edge, also of
  // those that have none.
  template<int i, class S, class E, class... Env>
  Fired fire(S& source, E& event, Env... env) {
    using Edge = EdgeAt<i>;
    using Target = typename Edge::Target;
    using Action = typename Edge::Action;
    using GuardNotice = Logger::Guard<D>;
    constexpr bool isAnonymous = EXT_IS_SAME(E, NoEvent);
    constexpr bool isGuarded =
        !EXT_IS_SAME(typename Edge::Guard, Core::NoGuard);
    using Event = IfElse<isAnonymous, void, std::remove_cv_t<E>>;
    (tell<Logger::Try<D, S, Event, Target>>(env), ...);
    if constexpr (isGuarded) {
      const bool isPassed =
          Call<typename Edge::Guard>::call(data_, source, event);
      (tell<GuardNotice>(env, isPassed ? Logger::GuardResult::Passed
                                       : Logger::GuardResult::Rejected),
       ...);
      if (!isPassed)
        return Fired::No;
    } else {
      (tell<GuardNotice>(env, Logger::GuardResult::Passed), ...);
    }
    if constexpr (EXT_IS_SAME(Target, void)) {
      (tell<Logger::Action<D>>(env), ...);
      Call<Action>::call(data_, source, event);
      return Fired::Done;
    } else {
      exit(source, env...);
      (tell<Logger::Action<D>>(env), ...);
      if constexpr (!EXT_IS_SAME(Action, Core::NoAction))
        callOrReset<Action, S>(source, event);
      enter(rebuild<Edge, S>(event), env...);
      if constexpr (isAnonymous && EXT_IS_SAME(S, Target)) {
        return Fired::Again;
      } else {
        complete<Target>(env...);
        return Fired::Done;
      }
    }
  }

  // The data first: a move of the node that throws on them leaves the
  // source as it was.
  [[no_unique_address]] NodeData<D> data_{};
  [[no_unique_address]] States states_;
};
} // namespace detail
} // namespace SM2
} // namespace ext
