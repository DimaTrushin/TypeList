#pragma once

#include "Checks.h"
#include "Logger.h"
#include "Variant.h"

#include <cassert>
#include <cstddef>
#include <type_traits>
#include <utility>

namespace ext {
namespace SM2 {
template<class T, class... Options>
struct StateMachine;

namespace detail {
template<class D>
class Node;
//------------------------------------------------------------------------------
// The types in the variant of a level: Storage
//------------------------------------------------------------------------------

template<class S>
struct Stored_t : Type_t<S> {};

template<class S>
  requires isDescription<S>
struct Stored_t<S> : Type_t<Node<S>> {};

template<class T>
struct StateOf_t : Type_t<T> {};

template<class D>
struct StateOf_t<Node<D>> : Type_t<D> {};

// The variant of a level with the composite states Composites holds
// Stored<S> for its state S: the node of a composite state, else S; StateOf
// maps it back. A level without composite states maps nothing, so that it
// instantiates nothing.
template<class Composites>
struct Storage {
  template<class S>
  using Stored = typename Stored_t<S>::type;

  template<class T>
  using StateOf = typename StateOf_t<T>::type;

  template<class States>
  using StoredList = TL::fast::Map<Stored, States>;
};

template<>
struct Storage<TL::List<>> {
  template<class S>
  using Stored = S;

  template<class T>
  using StateOf = T;

  template<class States>
  using StoredList = States;
};
//------------------------------------------------------------------------------
// The edges of a level by their indices: EdgeIndices, EdgeTable
//------------------------------------------------------------------------------

template<int... edges>
struct EdgeIndices {};

template<class Edges>
struct EdgeTable;

template<template<class...> class List, class... Es>
struct EdgeTable<List<Es...>> {
  using Indexer = builtin::PackIndexer<Es...>;

  template<int i>
  using At = typename Indexer::template at<i>;

  // The edges of the event E; void gives the anonymous edges.
  template<class E>
  using On = typename Logic::detail::Kept<Logic::detail::MaskOf<EXT_IS_SAME(
      typename Es::Event, E)...>::value>::template Apply<EdgeIndices>;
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
// once per event, not once per source. Sources are the stored types.
template<class Table, class States, class Storage, class Edges>
struct EventEdges;

template<class Table, class States, class Storage, int... is>
struct EventEdges<Table, States, Storage, EdgeIndices<is...>> {
  template<int i>
  using SourceAt =
      typename Storage::template Stored<typename Table::template At<i>::Source>;

  using Sources = TL::fast::NoDuplicates<TL::List<SourceAt<is>...>>;

  static constexpr auto groups = groupedEdges<sizeof...(is), States::count + 1>(
      {is..., -1}, {int(States::template indexOf<SourceAt<is>>)..., 0});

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

  template<class T>
  using From = FromIndex<States::template indexOf<T>>;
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

// The only maker of a StateRef.
struct RefAccess {
  template<class D>
  static StateRef<D> make(const Node<D>* node) noexcept {
    return StateRef<D>(node);
  }
};

// The state in a notice of the state that a level holds: a composite state
// as its StateRef.
template<class S>
const S& noticed(const S& state) noexcept {
  return state;
}

template<class D>
StateRef<D> noticed(const Node<D>& node) noexcept {
  return RefAccess::make(&node);
}

// The value of type P among the values of the call, else the datum P; a
// StateRef<C> is made of the node of C.
template<class P, class Data>
constexpr P& valueOf(Data& data) noexcept {
  return static_cast<Datum<P>&>(data).value;
}

template<class P, class Data, class D, class... Vs>
constexpr decltype(auto) valueOf(Data& data, Node<D>& node,
                                 Vs&... values) noexcept;

template<class P, class Data, class V, class... Vs>
constexpr decltype(auto) valueOf(Data& data, V& value, Vs&... values) noexcept {
  if constexpr (EXT_IS_SAME(P, std::remove_cv_t<V>))
    return (value);
  else
    return valueOf<P>(data, values...);
}

template<class P, class Data, class D, class... Vs>
constexpr decltype(auto) valueOf(Data& data, Node<D>& node,
                                 Vs&... values) noexcept {
  if constexpr (EXT_IS_SAME(P, StateRef<D>))
    return RefAccess::make(&node);
  else
    return valueOf<P>(data, values...);
}

// An argument of type P in an unevaluated call: an lvalue, a prvalue for a
// StateRef, which cannot be copied.
template<class P>
struct Probe {
  static P& get() noexcept;
};

template<class D>
struct Probe<StateRef<D>> {
  static StateRef<D> get() noexcept;
};

// Calls the function Fn, a Values::Value_t, with the values of its
// parameters picked by type.
template<class Fn, class Params = Fun::ArgsOf<typename Fn::value_type>>
struct Call;

template<class Fn, template<class...> class List, class... Ps>
struct Call<Fn, List<Ps...>> {
  static constexpr bool isNothrow =
      noexcept(Fn::value(Probe<std::remove_cvref_t<Ps>>::get()...));

  template<class Data, class... Vs>
  static constexpr decltype(auto) call(Data& data,
                                       Vs&... values) noexcept(isNothrow) {
    return Fn::value(valueOf<std::remove_cvref_t<Ps>>(data, values...)...);
  }
};

template<class Fn>
constexpr bool isNothrowCall = Call<Fn>::isNothrow;

template<class Factory>
using FactoryResult =
    std::remove_cv_t<Fun::ReturnOf<typename Factory::value_type>>;

// Calls the factory with the source, if given, the event and the data.
template<class Factory, class Data, class E>
struct MakeByFactory {
  using Result = FactoryResult<Factory>;
  using Params = Fun::ArgsOf<typename Factory::value_type>;

  Data& data;
  E& event;

  template<class... Source>
  Result operator()(Source&... source) const noexcept(isNothrowCall<Factory>) {
    return Call<Factory>::call(data, source..., event);
  }
};
//------------------------------------------------------------------------------
// isStateComplete
//------------------------------------------------------------------------------

template<class S>
constexpr bool isStateComplete(const S&) noexcept {
  return true;
}

template<class C>
bool isStateComplete(const Node<C>& node) noexcept {
  return node.isComplete();
}
//------------------------------------------------------------------------------
// The result of an edge: Fired
//------------------------------------------------------------------------------

// The result of an edge. Again: an anonymous self-loop entered its state
// again, so the completion tries the anonymous edges of the state again. An
// internal edge enters nothing: after it the completion stops.
enum class Fired { No, Done, Again };

//------------------------------------------------------------------------------
// The data of a node: Default, InitCall, datumOf, NodeData
//------------------------------------------------------------------------------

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

  Result operator()() const
      noexcept(noexcept(call(Fun::ArgsOf<typename Fn::value_type>{}))) {
    return call(Fun::ArgsOf<typename Fn::value_type>{});
  }

private:
  template<template<class...> class List, class... Ps>
  Result call(List<Ps...>) const noexcept(noexcept(Fn::value(argOf<Ps>()...))) {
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

// The call of init(f) with Args..., with the moves into its parameters;
// true without init(f).
template<class Init, class... Args>
constexpr bool isNothrowInit = noexcept(
    std::declval<const InitCall<typename Init::Function, Args...>&>()());

template<class... Args>
constexpr bool isNothrowInit<void, Args...> = true;

// The explicit values of the data: the arguments, or the call of init(f),
// made at once if it returns several data.
template<class Init, class... Args>
auto explicitValues(Args&&... args) noexcept(isNothrowInit<Init, Args...>) {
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

template<class Init, class... Ts, int... is>
auto explicitValuesIn(
    InitData<Ts...>& result,
    std::integer_sequence<int, is...>) noexcept(isNothrowInit<Init, Ts...>) {
  return explicitValues<Init>(
      static_cast<Ts&&>(Values::GetAs<is, Ts>(result))...);
}

// The call of init(f) with the explicit values in R.
template<class Init, class R>
constexpr bool isNothrowInitIn = isNothrowInit<Init, R>;

template<class Init, class... Ts>
constexpr bool isNothrowInitIn<Init, InitData<Ts...>> =
    isNothrowInit<Init, Ts...>;

// The explicit values in R, the result of the factory of a composite state
// in the parent: the elements of InitData, else R.
template<class Init, class R>
auto explicitValuesIn(R&& result) noexcept(isNothrowInitIn<Init, R>) {
  if constexpr (isInitData<R>)
    return explicitValuesIn<Init>(result,
                                  std::make_integer_sequence<int, R::size>{});
  else
    return explicitValues<Init>(static_cast<R&&>(result));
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

// The tag of the construction of the node of a composite state from R, the
// result of its factory in the parent.
template<class R>
struct FromResult {};

// The internal data of the machine D. Each datum is built in place from its
// explicit value or by T{}.
template<class D, class DataTypes = typename LevelOf<D>::DataTypes>
struct NodeData;

template<class D, template<class...> class List, class... Ts>
struct NodeData<D, List<Ts...>> : Datum<Ts>... {
  NodeData() = default;

  template<class Explicit>
  NodeData(FromValues, Explicit&& values) noexcept(
      (noexcept(Datum<Ts>{datumOf<Ts>(values)}) && ...))
      : Datum<Ts>{datumOf<Ts>(values)}... {
  }
};

// Which notices of the node of D, or of the nodes below it, the logger Log
// has hooks for, by kind.
template<class D, class Log, class States = typename LevelOf<D>::States,
         class Composites = typename LevelOf<D>::Composites,
         class Events = typename LevelOf<D>::Events,
         class Edges = typename LevelOf<D>::Edges>
struct WantedNotices;

// Whether the node of D gets the logging of Log: the logger has a hook for
// one of its notices or of the notices of a node below it.
template<class D, class Log>
constexpr bool isLoggedBy = WantedNotices<D, Log>::hasAny;

template<class D>
constexpr bool isLoggedBy<D, Logger::None> = false;

// Not spelled inside the specialization below: g++ substitutes the default
// arguments of WantedNotices there with its packs of the same names.
template<class D, class Log>
constexpr bool isExitLoggedBy = WantedNotices<D, Log>::hasExit;

template<class D, class Log, template<class...> class StateList,
         class... States, template<class...> class ChildList, class... Children,
         template<class...> class EventList, class... Events,
         template<class...> class EdgeList, class... Edges>
struct WantedNotices<D, Log, StateList<States...>, ChildList<Children...>,
                     EventList<Events...>, EdgeList<Edges...>> {
  template<class Notice>
  static constexpr bool has = Logger::hasHook<Log, Notice>;

  template<class Target>
  static constexpr bool hasForce =
      (has<Logger::Force<D, States, Target>> || ... ||
       has<Logger::Force<D, Logger::Idle, Target>>);
  // An exit of the node or of a node below it.
  static constexpr bool hasExit = (has<Logger::Exit<D, States>> || ...) ||
                                  (isExitLoggedBy<Children, Log> || ...);
  static constexpr bool hasStep =
      hasExit || (has<Logger::Enter<D, States>> || ...) ||
      has<Logger::Guard<D>> || has<Logger::Action<D>> ||
      (has<Logger::Try<D, typename Edges::Source, typename Edges::Event,
                       typename Edges::Target>> ||
       ...) ||
      (isLoggedBy<Children, Log> || ...);
  static constexpr bool hasAny =
      hasStep || has<Logger::Start<D>> || has<Logger::Reset<D>> ||
      hasForce<typename LevelOf<D>::Initial> || hasForce<Logger::Idle> ||
      (has<Logger::Process<D, Events>> || ...);
};
//------------------------------------------------------------------------------
// The steps of a child: isNothrowEnterInitial, isNothrowExitCurrent
//------------------------------------------------------------------------------

// The logger of Env..., void without one.
template<class... Env>
struct LogOf_t : Type_t<void> {};

template<class Log>
struct LogOf_t<Logging<Log>> : Type_t<Log> {};

template<class... Env>
using LogOf = typename LogOf_t<Env...>::type;

template<class Log, class Notice>
constexpr bool isNothrowNotice = Logger::isNothrowNotice<Log, Notice>;

template<class Notice>
constexpr bool isNothrowNotice<void, Notice> = true;

// The function of a row, if any.
template<class Row>
constexpr bool isNothrowRow = isNothrowCall<typename Row::Action>;

template<>
inline constexpr bool isNothrowRow<void> = true;

// The node of a composite state S from R, the result of its factory: the
// moves of the values, init(f) and each datum.
template<class S, class R>
constexpr bool isNothrowFromResult = true;

template<class S, class R>
  requires isDescription<S>
constexpr bool isNothrowFromResult<S, R> =
    std::is_nothrow_constructible_v<typename Stored_t<S>::type, FromResult<R>,
                                    R>;

template<class S, class Factory>
constexpr bool isNothrowBuild =
    isNothrowCall<Factory> && isNothrowFromResult<S, FactoryResult<Factory>>;

template<class S>
constexpr bool isNothrowBuild<S, Core::NoFactory> =
    std::is_nothrow_default_constructible_v<typename Stored_t<S>::type>;

// The exit of D: the on_exit of each state, of the states below it and the
// notices; exit visits only some of them.
template<class D, class Log, class States = typename LevelOf<D>::States>
constexpr bool isNothrowExitCurrent = true;

template<class S, class Log>
constexpr bool isNothrowChildExit = true;

template<class S, class Log>
  requires isDescription<S>
constexpr bool isNothrowChildExit<S, Log> = isNothrowExitCurrent<S, Log>;

template<class D, class S, class Log>
constexpr bool isNothrowStateExit =
    isNothrowNotice<Log, Logger::Exit<D, S>> &&
    isNothrowRow<typename LevelOf<D>::template OnExitOf<S>> &&
    isNothrowChildExit<S, Log>;

template<class D, class Log, template<class...> class List, class... States>
constexpr bool isNothrowExitCurrent<D, Log, List<States...>> =
    (isNothrowStateExit<D, States, Log> && ...);

// The start of D: the initial state, its entry and every anonymous edge of
// D, which the completion may fire.
template<class D, class Log, class Edges = typename LevelOf<D>::Edges>
constexpr bool isNothrowEnterInitial = true;

template<class S, class Log>
constexpr bool isNothrowChildEntry = true;

template<class S, class Log>
  requires isDescription<S>
constexpr bool isNothrowChildEntry<S, Log> = isNothrowEnterInitial<S, Log>;

template<class D, class S, class Log>
constexpr bool isNothrowStateEntry =
    isNothrowNotice<Log, Logger::Enter<D, S>> &&
    isNothrowRow<typename LevelOf<D>::template OnEntryOf<S>> &&
    isNothrowChildEntry<S, Log>;

template<class D, class Edge, class Log, class Target = typename Edge::Target>
constexpr bool isNothrowMove =
    isNothrowStateExit<D, typename Edge::Source, Log> &&
    isNothrowBuild<Target, typename LevelOf<D>::template FactoryOfEdge<Edge>> &&
    isNothrowStateEntry<D, Target, Log>;

template<class D, class Edge, class Log>
constexpr bool isNothrowMove<D, Edge, Log, void> = true;

template<class D, class Edge, class Log, class Event = typename Edge::Event>
constexpr bool isNothrowAnonymous = true;

template<class D, class Edge, class Log>
constexpr bool isNothrowAnonymous<D, Edge, Log, void> =
    isNothrowNotice<Log, Logger::Try<D, typename Edge::Source, void,
                                     typename Edge::Target>> &&
    isNothrowNotice<Log, Logger::Guard<D>> &&
    isNothrowNotice<Log, Logger::Action<D>> &&
    isNothrowCall<typename Edge::Guard> &&
    isNothrowCall<typename Edge::Action> && isNothrowMove<D, Edge, Log>;

template<class D, class Log, template<class...> class List, class... Edges>
constexpr bool isNothrowEnterInitial<D, Log, List<Edges...>> =
    isNothrowNotice<Log, Logger::Start<D>> &&
    isNothrowNotice<
        Log, Logger::Force<D, Logger::Idle, typename LevelOf<D>::Initial>> &&
    isNothrowBuild<typename LevelOf<D>::Initial,
                   typename LevelOf<D>::StartFactory> &&
    isNothrowStateEntry<D, typename LevelOf<D>::Initial, Log> &&
    (isNothrowAnonymous<D, Edges, Log> && ...);

// An internal edge that throws leaves the level in its state.
template<class D, class Edge, class Log, class Target = typename Edge::Target>
constexpr bool isNothrowFired =
    isNothrowNotice<Log, Logger::Action<D>> &&
    isNothrowCall<typename Edge::Action> && isNothrowMove<D, Edge, Log>;

template<class D, class Edge, class Log>
constexpr bool isNothrowFired<D, Edge, Log, void> = true;

template<class E, class C>
constexpr bool isAcceptedBy =
    TL::fast::Contains<typename LevelOf<C>::Events, E>;

template<class E, class... Edges>
constexpr bool hasTargetOn = ((EXT_IS_SAME(typename Edges::Event, E) &&
                               !EXT_IS_SAME(typename Edges::Target, void)) ||
                              ...);

// Whether a step of C on E cannot leave it Idle: a guard that throws leaves
// the state.
template<class C, class E, class Log, class Edges = typename LevelOf<C>::Edges,
         class Composites = typename LevelOf<C>::Composites>
constexpr bool isNothrowProcess = true;

template<class D, class E, class Log,
         class Composites = typename LevelOf<D>::Composites>
constexpr bool isNothrowChildSteps = true;

template<class D, class E, class Log, template<class...> class List,
         class... Children>
constexpr bool isNothrowChildSteps<D, E, Log, List<Children...>> =
    (isNothrowProcess<Children, E, Log> && ...);

template<class C, class E, class Log, template<class...> class EL,
         class... Edges, template<class...> class CL, class... Children>
constexpr bool isNothrowProcess<C, E, Log, EL<Edges...>, CL<Children...>> =
    ((!EXT_IS_SAME(typename Edges::Event, E) ||
      isNothrowFired<C, Edges, Log>) &&
     ...) &&
    isNothrowChildSteps<C, E, Log> &&
    (!(hasTargetOn<E, Edges...> || (isAcceptedBy<E, Children> || ...)) ||
     (isNothrowAnonymous<C, Edges, Log> && ...));

template<class E, class T>
constexpr bool isChildFirst = false;

template<class E, class C>
constexpr bool isChildFirst<E, Node<C>> = isAcceptedBy<E, C>;

template<class E, class On, class Storage, class Composites>
struct SourcesOn_t : Type_t<typename On::Sources> {};

template<class E, class On, class Storage, template<class...> class List,
         class... Cs>
  requires(sizeof...(Cs) != 0)
struct SourcesOn_t<E, On, Storage, List<Cs...>> {
  template<class C>
  using isAccepting_t = Bool_t<isAcceptedBy<E, C>>;
  using Accepting = TL::fast::Filter<isAccepting_t, TL::List<Cs...>>;
  using type = TL::fast::NoDuplicates<TL::fast::Merge2<
      typename On::Sources, typename Storage::template StoredList<Accepting>>>;
};

enum class ChildStep { Start, Exit, Process, Close };

template<ChildStep step, class C, class Log>
  requires(step == ChildStep::Start || step == ChildStep::Exit)
constexpr bool isNothrowStep = isNothrowEnterInitial<C, Log>;

template<class C, class Log>
constexpr bool isNothrowStep<ChildStep::Exit, C, Log> =
    isNothrowExitCurrent<C, Log>;

template<class D, ChildStep step, class S, class Log>
constexpr bool isNothrowCompensate =
    isNothrowRow<typename LevelOf<D>::template OnExitOf<S>> &&
    (step == ChildStep::Exit || isNothrowNotice<Log, Logger::Exit<D, S>>);

template<class D, class Log, class Composites = typename LevelOf<D>::Composites>
constexpr bool isNothrowCloseIdleChildren = true;

template<class D, class Log, template<class...> class List, class... Children>
constexpr bool isNothrowCloseIdleChildren<D, Log, List<Children...>> =
    ((isNothrowCompensate<D, ChildStep::Process, Children, Log> &&
      isNothrowCloseIdleChildren<Children, Log>) &&
     ...);

// Only the outermost process() cleans up after a throw.
enum class NodeRole { Outermost, Inner };

template<NodeRole role, class D, class E, class Log>
constexpr bool hasCleanupAfterThrow = mayThrow<isNothrowChildSteps<D, E, Log>>;

template<class D, class E, class Log>
constexpr bool hasCleanupAfterThrow<NodeRole::Inner, D, E, Log> = false;

// Whether leaving C calls an on_exit: of a state of C or below it.
template<class C, class Composites = typename LevelOf<C>::Composites>
constexpr bool hasExitChain = false;

template<class C, template<class...> class List, class... Children>
constexpr bool hasExitChain<C, List<Children...>> =
    !TL::fast::isEmpty<typename LevelOf<C>::OnExits> ||
    (hasExitChain<Children> || ...);

template<class C>
using hasExitChain_t = Bool_t<hasExitChain<C>>;
//------------------------------------------------------------------------------
// The level of a machine: Node
//------------------------------------------------------------------------------

// The level of the machine D: the variant of its states and its data. The
// transitions go in the order A1: guard, on_exit of the source, action,
// destruction of the source, construction of the target, on_entry of the
// target, completion.
//
// The calls take the logging of the tree as Env... env: one Logging, or
// nothing if the logger has no hook for a notice of the node, so that then
// nothing of the logging is passed, captured or instantiated. A notice is a
// fold over env, and is built only if the logger has a hook for it.
//
// A composite state C is held as Node<C>, the child. The parent calls its
// on_entry, then starts the child; it exits the child, then calls its
// on_exit. A child step that throws after the on_entry of C closes it by
// its on_exit, then C is destroyed and the level is Idle.
template<class D>
class Node {
  template<class>
  friend class Node;

  using Spec = LevelOf<D>;
  using Storage = detail::Storage<typename Spec::Composites>;

  template<class S>
  using Stored = typename Storage::template Stored<S>;

  template<class T>
  using StateOf = typename Storage::template StateOf<T>;

  template<class Env>
  using Wanted = WantedNotices<D, typename Env::Log>;

  struct StateList {
    using type = typename Storage::template StoredList<typename Spec::States>;
  };

  // The states whose exit calls an on_exit.
  template<class Composites>
  struct ExitStates_t
      : Type_t<typename Storage::template StoredList<TL::fast::NoDuplicates<
            TL::fast::Merge2<TL::fast::Map<StateOfRow, typename Spec::OnExits>,
                             TL::fast::Filter<hasExitChain_t, Composites>>>>> {
  };

  template<template<class...> class List>
  struct ExitStates_t<List<>>
      : Type_t<TL::fast::Map<StateOfRow, typename Spec::OnExits>> {};

  using States = Variant<StateList>;
  using Table = EdgeTable<typename Spec::Edges>;
  using ExitStates = typename ExitStates_t<typename Spec::Composites>::type;
  static constexpr bool hasExits = !TL::fast::isEmpty<ExitStates>;

  template<int i>
  using EdgeAt = typename Table::template At<i>;

  template<class E>
  using EdgesOn =
      EventEdges<Table, States, Storage, typename Table::template On<E>>;

public:
  // The destruction, the copy and the move call no on_exit: destroying a
  // machine leaves no state.
  Node() = default;

  // The data that init(f) makes without explicit values. Idle.
  Node() noexcept(noexcept(Node(FromValues{})))
    requires(!EXT_IS_SAME(typename Spec::Init, void))
      : Node(FromValues{}) {
  }

  // The data from the explicit values: the arguments of init(f), else each
  // argument the datum of its type; the other data T{}. Idle.
  template<class... Args>
  explicit Node(FromValues tag, Args&&... args) noexcept(noexcept(NodeData<D>(
      tag, explicitValues<typename Spec::Init>(static_cast<Args&&>(args)...))))
      : data_(tag, explicitValues<typename Spec::Init>(
                       static_cast<Args&&>(args)...)) {
  }

  // The data from the explicit values in result, which converts to R. Idle.
  template<class R, class Result>
  Node(FromResult<R>, Result&& result) noexcept(noexcept(NodeData<D>(
      FromValues{},
      explicitValuesIn<typename Spec::Init, R>(static_cast<Result&&>(result)))))
      : data_(FromValues{}, explicitValuesIn<typename Spec::Init, R>(
                                static_cast<Result&&>(result))) {
  }

  // Resets, then enters the initial state.
  template<class... Env>
  void start(Env... env) {
    if constexpr (Spec::isValid) {
      (notifyForce<Logger::Start<D>, typename Spec::Initial>(env), ...);
      clear(env...);
      enterFirst(env...);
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
  template<NodeRole role = NodeRole::Outermost, class E, class... Env>
  bool process(E&& event, Env... env) {
    using Event = std::remove_cvref_t<E>;
    using Log = LogOf<Env...>;
    (tell<Logger::Process<D, Event>>(env, event), ...);
    if constexpr (!hasCleanupAfterThrow<role, D, Event, Log>) {
      return step(event, env...);
    } else if constexpr (isNothrowCloseIdleChildren<D, Log>) {
      CloseOnThrow<Env...> guard(*this, env...);
      const bool isStepped = step(event, env...);
      guard.dismiss();
      return isStepped;
    } else {
      try {
        return step(event, env...);
      } catch (...) {
        closeIdleChildren(env...);
        throw;
      }
    }
  }

  // S MUST be a state of the level.
  template<class S>
  bool isAt() const noexcept {
    return states_.template holds<Stored<S>>();
  }

  // The node of a composite state S.
  template<class S>
  Stored<S>* stateIf() noexcept {
    return isAt<S>() ? &states_.template get<Stored<S>>() : nullptr;
  }

  template<class S>
  const Stored<S>* stateIf() const noexcept {
    return isAt<S>() ? &states_.template get<Stored<S>>() : nullptr;
  }

  // T MUST be a datum of D.
  template<class T>
  const T& data() const noexcept {
    return static_cast<const Datum<T>&>(data_).value;
  }

  bool isComplete() const noexcept {
    return states_.template visitOrDefault<
        typename Storage::template StoredList<typename Spec::FinalStates>>(
        [](const auto& state) { return detail::isStateComplete(state); });
  }

  bool isStarted() const noexcept {
    return !states_.isIdle();
  }

private:
  // A guard that closes the composite state T unless dismissed: the step of
  // its child has thrown.
  template<ChildStep step, class T, class... Env>
  class ExitOnThrow {
  public:
    ExitOnThrow(Node& node, T& state, Env... env) noexcept
        : node_(&node), state_(state), env_{env...} {
    }
    ExitOnThrow(const ExitOnThrow&) = delete;
    ExitOnThrow& operator=(const ExitOnThrow&) = delete;
    ~ExitOnThrow() {
      if (node_) {
        node_->template closeAfterThrow<step>(state_,
                                              static_cast<Env&>(env_)...);
      }
    }

    void dismiss() noexcept {
      node_ = nullptr;
    }

  private:
    struct Envs : Env... {};

    Node* node_;
    T& state_;
    [[no_unique_address]] Envs env_;
  };

  template<class... Env>
  class CloseOnThrow {
  public:
    CloseOnThrow(Node& node, Env... env) noexcept : node_(&node), env_{env...} {
    }
    CloseOnThrow(const CloseOnThrow&) = delete;
    CloseOnThrow& operator=(const CloseOnThrow&) = delete;
    ~CloseOnThrow() {
      if (node_)
        node_->closeIdleChildren(static_cast<Env&>(env_)...);
    }

    void dismiss() noexcept {
      node_ = nullptr;
    }

  private:
    struct Envs : Env... {};

    Node* node_;
    [[no_unique_address]] Envs env_;
  };

  template<class... Env>
  void closeIdleChildren(Env... env) {
    using Composites = typename Spec::Composites;
    if constexpr (!TL::fast::isEmpty<Composites>) {
      states_.template visit<typename Storage::template StoredList<Composites>>(
          [this, env...](auto& state) { this->closeIdleChild(state, env...); });
    }
  }

  // T is closed even if closing its children throws.
  template<class T, class... Env>
  void closeIdleChild(T& state, Env... env) {
    if constexpr (isThrowFree<
                      isNothrowCloseIdleChildren<StateOf<T>, LogOf<Env...>>>) {
      runChild<ChildStep::Close>(state, env...);
    } else {
      try {
        runChild<ChildStep::Close>(state, env...);
      } catch (...) {
        closeAfterThrow<ChildStep::Process>(state, env...);
        throw;
      }
    }
    closeAfterThrow<ChildStep::Process>(state, env...);
  }

  // Calls Fn with the values; destroys T, the current state, and leaves
  // Idle if it throws.
  template<class Fn, class T, class... Vs>
  void callOrReset(Vs&... values) {
    ResetIfThrows<States, T, isNothrowCall<Fn>> resetOnThrow(states_);
    Call<Fn>::call(data_, values...);
    resetOnThrow.dismiss();
  }

  // Tells Notice; destroys T, the current state, and leaves Idle if the
  // hook throws.
  template<class Notice, class T, class Env, class... Fields>
  void tellOrReset(Env env, const Fields&... fields) {
    ResetIfThrows<States, T, isNothrowNotice<typename Env::Log, Notice>>
        resetOnThrow(states_);
    tell<Notice>(env, fields...);
    resetOnThrow.dismiss();
  }

  // The step of process() from the current state, with env if the logger
  // wants a notice of a step (an edge, an exit or an entry), else with
  // nothing.
  template<class E, class... Env>
  bool step(E& event, Env... env) {
    if constexpr ((Wanted<Env>::hasStep || ...))
      return stepFromCurrent(event, env...);
    else
      return stepFromCurrent(event);
  }

  // The edges and the sources are aliases here, not template arguments:
  // those would be in the mangled names.
  template<class E, class... Env>
  bool stepFromCurrent(E& event, Env... env) {
    using Event = std::remove_cv_t<E>;
    using On = EdgesOn<Event>;
    using Sources = typename SourcesOn_t<Event, On, Storage,
                                         typename Spec::Composites>::type;
    return states_.template visitOrDefault<Sources>(
        [this, &event, env...](auto& source) {
          using T = std::remove_reference_t<decltype(source)>;
          if constexpr (isChildFirst<Event, T>)
            return this->processChild(source, event, env...);
          else
            return this->fireFirst(typename On::template From<T>{}, source,
                                   event, env...) != Fired::No;
        });
  }

  // Notifies the call, then the move from the current state to Target
  // without an edge, if anything moves.
  template<class Call, class Target, class Env>
  void notifyForce(Env env) {
    tell<Call>(env);
    if constexpr (Wanted<Env>::template hasForce<Target>) {
      const bool isMoved =
          states_.template visit<typename StateList::type>([env](auto& state) {
            using S = StateOf<std::remove_reference_t<decltype(state)>>;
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

  // MUST be Idle. Enters the initial state; the parent of a new child calls
  // it, the child being Idle.
  template<class... Env>
  void enterInitial(Env... env) {
    (notifyForce<Logger::Start<D>, typename Spec::Initial>(env), ...);
    enterFirst(env...);
  }

  template<class... Env>
  void enterFirst(Env... env) {
    using Initial = typename Spec::Initial;
    enter(build<Initial, typename Spec::StartFactory>(), env...);
    fireCompletion<Initial>(env...);
  }

  // Calls the on_exit of the state T holds; for a composite state, after
  // the exit of its child. Destroys T and leaves Idle if that throws.
  template<class T, class... Env>
  void exit(T& state, Env... env) {
    using S = StateOf<T>;
    using OnExit = typename Spec::template OnExitOf<S>;
    if constexpr (EXT_IS_SAME(T, S)) {
      (tell<Logger::Exit<D, S>>(env, state), ...);
      if constexpr (!EXT_IS_SAME(OnExit, void))
        callOrReset<typename OnExit::Action, S>(state);
    } else {
      (tell<Logger::Exit<D, S>>(env, noticed(state)), ...);
      ResetIfThrows<States, T,
                    isNothrowExitCurrent<S, LogOf<Env...>> &&
                        isNothrowRow<OnExit>>
          resetOnThrow(states_);
      stepChild<ChildStep::Exit>(state, env...);
      if constexpr (!EXT_IS_SAME(OnExit, void))
        Call<typename OnExit::Action>::call(data_, state);
      resetOnThrow.dismiss();
    }
  }

  // Starts or exits the child of the composite state T; if that throws,
  // closes T and rethrows. Nothing is added if the step cannot throw or T
  // is exited and has no on_exit. A flag guard if the on_exit and its notice
  // cannot throw: a catch costs the clang inliner about 140 of its 225
  // units, so a function holding one stays out of line. The catch is only
  // for an on_exit or a notice that may throw: a guard would terminate.
  template<ChildStep step, class T, class... Env>
  void stepChild(T& state, Env... env) {
    using S = StateOf<T>;
    using OnExit = typename Spec::template OnExitOf<S>;
    if constexpr (isThrowFree<isNothrowStep<step, S, LogOf<Env...>>> ||
                  (step == ChildStep::Exit && EXT_IS_SAME(OnExit, void))) {
      runChild<step>(state, env...);
    } else if constexpr (isNothrowCompensate<D, step, S, LogOf<Env...>>) {
      ExitOnThrow<step, T, Env...> exitOnThrow(*this, state, env...);
      runChild<step>(state, env...);
      exitOnThrow.dismiss();
    } else {
      try {
        runChild<step>(state, env...);
      } catch (...) {
        closeAfterThrow<step>(state, env...);
        throw;
      }
    }
  }

  // After a step of the child of the composite state T has thrown: the
  // on_exit of T; at the exit, which destroys T itself, nothing else, else T
  // is destroyed and the level is Idle, also if the on_exit throws. A child
  // still in a state leaves T as it is.
  template<ChildStep step, class T, class... Env>
  void closeAfterThrow(T& state, Env... env) {
    if constexpr (step == ChildStep::Exit) {
      compensate<step>(state, env...);
    } else if (!state.isStarted()) {
      ResetOnThrow<States, T> resetAfterExit(states_);
      compensate<step>(state, env...);
    }
  }

  // The child gets the logging one level deeper if its logger has a hook
  // for a notice of it or below it.
  template<ChildStep step, class T, class... Env>
  static void runChild(T& child, Env... env) {
    if constexpr ((isLoggedBy<StateOf<T>, typename Env::Log> || ...))
      runOn<step>(child, deeper(env)...);
    else
      runOn<step>(child);
  }

  template<ChildStep step, class T, class... Env>
  static void runOn(T& child, Env... env) {
    if constexpr (step == ChildStep::Start)
      child.enterInitial(env...);
    else if constexpr (step == ChildStep::Exit)
      child.exitCurrent(env...);
    else
      child.closeIdleChildren(env...);
  }

  // At the exit, exit() has sent the notice before the exit of the child.
  template<ChildStep step, class T, class... Env>
  void compensate(T& state, Env... env) {
    using S = StateOf<T>;
    using OnExit = typename Spec::template OnExitOf<S>;
    if constexpr (step != ChildStep::Exit)
      (tell<Logger::Exit<D, S>>(env, RefAccess::make(&state)), ...);
    if constexpr (!EXT_IS_SAME(OnExit, void))
      Call<typename OnExit::Action>::call(data_, state);
  }

  template<class T, class E, class... Env>
  bool processChild(T& state, E& event, Env... env) {
    using On = EdgesOn<std::remove_cv_t<E>>;
    if (runChildOn(state, event, env...)) {
      fireCompletion<StateOf<T>>(env...);
      return true;
    }
    return fireFirst(typename On::template From<T>{}, state, event, env...) !=
           Fired::No;
  }

  template<class T, class E, class... Env>
  static bool runChildOn(T& child, E& event, Env... env) {
    if constexpr ((isLoggedBy<StateOf<T>, typename Env::Log> || ...))
      return child.template process<NodeRole::Inner>(event, deeper(env)...);
    else
      return child.template process<NodeRole::Inner>(event);
  }

  // The internal exit: the on_exit of the current state, which is destroyed
  // only if that throws. A parent that leaves a composite state calls it on
  // the child and then destroys the child with the state, so the current
  // state of the child lives until then. A logger with a hook for Exit is
  // told of every exit.
  template<class... Env>
  void exitCurrent(Env... env) {
    constexpr bool isLogged = (Wanted<Env>::hasExit || ...);
    if constexpr (hasExits || isLogged) {
      using Exited = IfElse<isLogged, typename StateList::type, ExitStates>;
      states_.template visit<Exited>(
          [this, env...](auto& state) { this->exit(state, env...); });
    }
  }

  // MUST be Idle. Builds S by the factory, S{} without one; a composite state
  // from the result of the factory, else as Create<S>() does. Stays Idle if
  // that throws.
  template<class S, class Factory>
  Stored<S>& build() {
    if constexpr (EXT_IS_SAME(Factory, Core::NoFactory)) {
      return states_.template emplace<Stored<S>>();
    } else {
      NoEvent none;
      MakeByFactory<Factory, NodeData<D>, NoEvent> make{data_, none};
      using Result = typename decltype(make)::Result;
      using Made = MadeBy<Result, decltype(make)>;
      if constexpr (isDescription<S>)
        return states_.template emplace<Stored<S>>(FromResult<Result>{},
                                                   Made{make});
      else
        return states_.template emplace<Stored<S>>(Made{make});
    }
  }

  // Destroys the source T and builds the target of the edge in its place; a
  // factory that takes the source is called before that. Idle if the factory
  // or the constructor throws.
  template<class Edge, class T, class E>
  auto& rebuild(E& event) {
    using Target = Stored<typename Edge::Target>;
    using Factory = typename Spec::template FactoryOfEdge<Edge>;
    if constexpr (EXT_IS_SAME(Factory, Core::NoFactory)) {
      return states_.template replace<T, Target>();
    } else {
      MakeByFactory<Factory, NodeData<D>, E> make{data_, event};
      using Result = typename decltype(make)::Result;
      if constexpr (isDescription<typename Edge::Target>)
        return rebuildBy<T, Target>(make, FromResult<Result>{});
      else
        return rebuildBy<T, Target>(make);
    }
  }

  // Target from tags... and the result of the factory, which is the state
  // itself without a tag.
  template<class T, class Target, class Make, class... Tags>
  Target& rebuildBy(Make& make, Tags... tags) {
    if constexpr (decayedCount<StateOf<T>, typename Make::Params> != 0)
      return states_.template replaceBy<T, Target>(make, tags...);
    else
      return states_.template replace<T, Target>(
          tags..., MadeBy<typename Make::Result, Make>{make});
  }

  // Calls the on_entry of the state T holds; for a composite state, then
  // starts its child. Destroys T and leaves Idle if that or the notice
  // throws, unless the child has thrown in its state.
  template<class T, class... Env>
  void enter(T& state, Env... env) {
    using S = StateOf<T>;
    using OnEntry = typename Spec::template OnEntryOf<S>;
    (tellOrReset<Logger::Enter<D, S>, T>(env, noticed(state)), ...);
    if constexpr (!EXT_IS_SAME(OnEntry, void))
      callOrReset<typename OnEntry::Action, T>(state);
    if constexpr (!EXT_IS_SAME(T, S))
      stepChild<ChildStep::Start>(state, env...);
  }

  // Fires the anonymous edges of S while S is final and they fire again.
  template<class S, class... Env>
  void fireCompletion(Env... env) {
    using T = Stored<S>;
    using Anonymous = typename EdgesOn<void>::template From<T>;
    if constexpr (!EXT_IS_SAME(Anonymous, EdgeIndices<>)) {
      NoEvent none;
      while (detail::isStateComplete(states_.template get<T>()) &&
             fireFirst(Anonymous{}, states_.template get<T>(), none, env...) ==
                 Fired::Again) {
      }
    }
  }

  template<int... is, class T, class E, class... Env>
  Fired fireFirst(EdgeIndices<is...>, T& source, E& event, Env... env) {
    Fired fired = Fired::No;
    static_cast<void>(
        (((fired = fire<is>(source, event, env...)) != Fired::No) || ...));
    return fired;
  }

  // A logger is told of the guard and the action of every edge, also of
  // those that have none.
  template<int i, class T, class E, class... Env>
  Fired fire(T& source, E& event, Env... env) {
    using S = StateOf<T>;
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
      (tellOrReset<Logger::Action<D>, T>(env), ...);
      if constexpr (!EXT_IS_SAME(Action, Core::NoAction))
        callOrReset<Action, T>(source, event);
      enter(rebuild<Edge, T>(event), env...);
      if constexpr (isAnonymous && EXT_IS_SAME(S, Target)) {
        return Fired::Again;
      } else {
        fireCompletion<Target>(env...);
        return Fired::Done;
      }
    }
  }

  // The data first: a move of the node that throws on them leaves the
  // source as it was.
  [[no_unique_address]] NodeData<D> data_{};
  [[no_unique_address]] States states_;
};

// The current state of the node if it is S, else nullptr; for a composite
// state S its StateRef, empty if S is not current.
template<class S, class N>
auto stateViewIf(N& node) noexcept {
  if constexpr (isDescription<S>)
    return RefAccess::make(node.template stateIf<S>());
  else
    return node.template stateIf<S>();
}
} // namespace detail
//------------------------------------------------------------------------------
// StateRef
//------------------------------------------------------------------------------

// The view of the composite state D that the functions of its parent get:
// queries only. The library makes it as a prvalue; it can be neither copied
// nor moved, so nothing of a node is kept through it. Empty only as the
// result of stateIf of a composite state that is not current.
template<class D>
class StateRef {
  using Spec = detail::LevelOf<D>;

public:
  StateRef(const StateRef&) = delete;
  StateRef& operator=(const StateRef&) = delete;

  explicit operator bool() const noexcept {
    return node_ != nullptr;
  }

  // MUST NOT be empty, as the queries below.
  template<class S>
  bool isAt() const noexcept {
    using State = std::remove_cvref_t<S>;
    static_assert(
        TL::isList<typename detail::ReportFirstCheck<
            detail::StateChecks<Spec, detail::StateQuery::IsAt, State>>::type>);
    assert(node_);
    if constexpr (detail::isStateOf<Spec, State>)
      return node_->template isAt<State>();
    else
      return false;
  }

  // The current state of D if it is S, else nullptr: a const S*, or the
  // StateRef of a composite state S.
  template<class S>
  auto stateIf() const noexcept {
    using State = std::remove_cvref_t<S>;
    static_assert(
        TL::isList<typename detail::ReportFirstCheck<detail::StateChecks<
            Spec, detail::StateQuery::StateIf, State>>::type>);
    assert(node_);
    if constexpr (detail::isStateOf<Spec, State>)
      return detail::stateViewIf<State>(*node_);
    else
      return static_cast<const State*>(nullptr);
  }

  template<class T>
  const T& data() const noexcept {
    static_assert(TL::isList<typename detail::ReportFirstCheck<
                      detail::DatumChecks<Spec, T>>::type>);
    assert(node_);
    return node_->template data<T>();
  }

  bool isComplete() const noexcept {
    assert(node_);
    return node_->isComplete();
  }

  bool isStarted() const noexcept {
    assert(node_);
    return node_->isStarted();
  }

private:
  friend struct detail::RefAccess;

  explicit StateRef(const detail::Node<D>* node) noexcept : node_(node) {
  }

  const detail::Node<D>* node_;
};
} // namespace SM2
} // namespace ext
