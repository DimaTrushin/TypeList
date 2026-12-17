#pragma once

#include "Checks.h"
#include "Logger.h"
#include "Queue.h"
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
template<class D, bool isRegionTable = LevelOf<D>::isRegionTable>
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

// Without composite states a level maps nothing: it instantiates nothing.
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

  // void gives the anonymous edges.
  template<class E>
  using On = typename Logic::detail::Kept<Logic::detail::MaskOf<EXT_IS_SAME(
      typename Es::Event, E)...>::value>::template Apply<EdgeIndices>;
};

// The edges of group g are at [begins[g], begins[g + 1]).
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

// Computed once per event, not once per source.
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

// No function takes it.
struct NoEvent {};

// An aggregate: a datum that can be neither copied nor moved is built in
// place, where a constructor would move it.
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

template<class S>
const S& noticed(const S& state) noexcept {
  return state;
}

template<class D>
StateRef<D> noticed(const Node<D>& node) noexcept {
  return RefAccess::make(&node);
}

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

// A prvalue for a StateRef, which cannot be copied.
template<class P>
struct Probe {
  static P& get() noexcept;
};

template<class D>
struct Probe<StateRef<D>> {
  static StateRef<D> get() noexcept;
};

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

template<class T>
struct ContextRef {
  T& value;
};

template<class... Ts>
struct UserContext : ContextRef<Ts>... {
  explicit UserContext(Ts&... values) noexcept : ContextRef<Ts>{values}... {
  }

  template<class T>
  T& get() noexcept {
    return static_cast<ContextRef<T>&>(*this).value;
  }
};

template<class T>
constexpr bool isUserContext = false;

template<class... Ts>
constexpr bool isUserContext<UserContext<Ts...>> = true;

template<class... Env>
constexpr bool hasUserContext =
    (isUserContext<std::remove_cvref_t<Env>> || ...);

template<class Notice, class... Ts, class... Fields>
void tell(UserContext<Ts...>, const Fields&...) noexcept {
}

// The queue is not a notice. The fold still names every Env element.
template<class Notice, class Q, class... Fields>
void tell(LocalAccess<Q>, const Fields&...) noexcept {
}

template<class Notice, class... Fields>
void tell(SegmentAccess, const Fields&...) noexcept {
}

template<class... Ts, class... Rest>
UserContext<Ts...>& userContext(UserContext<Ts...>& ctx, Rest&...) noexcept {
  return ctx;
}

template<class First, class... Rest>
auto& userContext(First&, Rest&... rest) noexcept {
  return userContext(rest...);
}

template<class Factory, class Data, class E, class... Ts>
struct MakeWithContext {
  using Result = FactoryResult<Factory>;
  using Params = Fun::ArgsOf<typename Factory::value_type>;

  Data& data;
  E& event;
  UserContext<Ts...>& ctx;

  template<class... Source>
  Result operator()(Source&... source) const noexcept(isNothrowCall<Factory>) {
    return Call<Factory>::call(data, source..., event,
                               ctx.template get<Ts>()...);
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

// Again: an anonymous self-loop entered its state, whose anonymous edges
// the completion tries again.
enum class Fired { No, Done, Again };

//------------------------------------------------------------------------------
// The data of a node: Default, InitCall, datumOf, NodeData
//------------------------------------------------------------------------------

template<class T>
struct Default {
  operator T() const noexcept(std::is_nothrow_default_constructible_v<T>) {
    return T{};
  }
};

// A parameter by value gets the value as it was passed.
template<class Fn, class... Args>
struct InitCall {
  using Result = std::remove_cv_t<Fun::ReturnOf<typename Fn::value_type>>;

  Values::Tuple<Args&&...> values;

  Result operator()() const
      noexcept(noexcept(call(Fun::ArgsOf<typename Fn::value_type>{}))) {
    return call(Fun::ArgsOf<typename Fn::value_type>{});
  }

private:
  template<class P>
  static constexpr int indexOfArg = Logic::detail::indexOfFirst(
      {EXT_IS_SAME(std::remove_cvref_t<P>, std::remove_cvref_t<Args>)...,
       false});

  // A defaulted node instantiates init() with no arguments. The call is
  // not made; indexing the empty pack must stay well-formed.
  template<class P>
  static constexpr bool hasArg =
      indexOfArg<P> >= 0 && indexOfArg<P> < int(sizeof...(Args));

  template<class... Ps>
  static constexpr bool isNothrowArgs() noexcept {
    if constexpr (!(hasArg<Ps> && ...))
      return false;
    else
      return noexcept(Fn::value(
          std::declval<const InitCall&>().template argOf<Ps>()...));
  }

  template<template<class...> class List, class... Ps>
  Result call(List<Ps...>) const noexcept(isNothrowArgs<Ps...>()) {
    return Fn::value(argOf<Ps>()...);
  }

  template<class P>
  decltype(auto) argOf() const noexcept {
    if constexpr (hasArg<P>) {
      constexpr int i = indexOfArg<P>;
      using Arg = typename builtin::PackIndexer<Args...>::template at<i>;
      if constexpr (std::is_lvalue_reference_v<P>)
        return Values::GetAs<i, Arg&&>(values);
      else
        return static_cast<Arg&&>(Values::GetAs<i, Arg&&>(values));
    }
  }
};

template<class R>
constexpr bool isInitData = false;

template<class... Rs>
constexpr bool isInitData<InitData<Rs...>> = true;

template<class Init, class... Args>
constexpr bool isNothrowInit = noexcept(
    std::declval<const InitCall<typename Init::Function, Args...>&>()());

template<class... Args>
constexpr bool isNothrowInit<void, Args...> = true;

// init(f) is called at once if it returns several data.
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

template<class Init, class R>
constexpr bool isNothrowInitIn = isNothrowInit<Init, R>;

template<class Init, class... Ts>
constexpr bool isNothrowInitIn<Init, InitData<Ts...>> =
    isNothrowInit<Init, Ts...>;

template<class Init, class R>
auto explicitValuesIn(R&& result) noexcept(isNothrowInitIn<Init, R>) {
  if constexpr (isInitData<R>)
    return explicitValuesIn<Init>(result,
                                  std::make_integer_sequence<int, R::size>{});
  else
    return explicitValues<Init>(static_cast<R&&>(result));
}

template<class Init, class... Cs, class... Ts, int... is>
auto explicitValuesIn(UserContext<Cs...>& ctx, InitData<Ts...>& result,
                      std::integer_sequence<int, is...>) {
  return explicitValues<Init>(
      static_cast<Ts&&>(Values::GetAs<is, Ts>(result))...,
      ctx.template get<Cs>()...);
}

template<class Init, class... Cs, class R>
auto explicitValuesIn(UserContext<Cs...>& ctx, R&& result) {
  if constexpr (isInitData<std::remove_cvref_t<R>>) {
    using Result = std::remove_cvref_t<R>;
    return explicitValuesIn<Init>(
        ctx, result, std::make_integer_sequence<int, Result::size>{});
  } else {
    return explicitValues<Init>(static_cast<R&&>(result),
                                ctx.template get<Cs>()...);
  }
}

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

template<class T, class Fn, class... Args>
constexpr auto datumOf(InitCall<Fn, Args...>& call) noexcept {
  using Call = InitCall<Fn, Args...>;
  if constexpr (EXT_IS_SAME(T, typename Call::Result))
    return MadeBy<T, Call>{call};
  else
    return Default<T>{};
}

struct FromValues {};

struct FromContext {};

template<class R>
struct FromResult {};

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

template<class Child>
constexpr bool childNeedsContext = false;

template<class Child>
  requires isDescription<Child>
constexpr bool childNeedsContext<Child> =
    !TL::fast::isEmpty<typename LevelOf<Child>::ContextTypes>;

template<class Needed, class Have>
constexpr bool isCoveredBy = false;

template<class... Ts, class Have>
constexpr bool isCoveredBy<TL::List<Ts...>, Have> =
    (TL::fast::Contains<Have, Ts> && ...);

template<class T, class D, class... Env>
T& supplyValue(NodeData<D>& data, Env&... env) {
  if constexpr (TL::fast::Contains<typename LevelOf<D>::DataTypes, T>)
    return static_cast<Datum<T>&>(data).value;
  else
    return userContext(env...).template get<T>();
}

template<class... Ts, class D, class... Env>
UserContext<Ts...> contextPack(TL::List<Ts...>*, NodeData<D>& data,
                               Env&... env) {
  return UserContext<Ts...>(supplyValue<Ts>(data, env...)...);
}

template<class Child, class D, class... Env>
auto contextFor(NodeData<D>& data, Env&... env) {
  using Types = typename LevelOf<Child>::ContextTypes;
  return contextPack(static_cast<Types*>(nullptr), data, env...);
}

template<class D, class Log, class States = typename LevelOf<D>::States,
         class Composites = typename LevelOf<D>::Composites,
         class Events = typename LevelOf<D>::Events,
         class Edges = typename LevelOf<D>::Edges>
struct WantedNotices;

// Also for a hook of a node below it.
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

template<class... Env>
struct LogOf_t : Type_t<void> {};

template<class Log, class... Rest>
struct LogOf_t<Logging<Log>, Rest...> : Type_t<Log> {};

template<class First, class... Rest>
  requires(!isLogging<std::remove_cvref_t<First>>)
struct LogOf_t<First, Rest...> : LogOf_t<Rest...> {};

template<class... Env>
using LogOf = typename LogOf_t<Env...>::type;

template<class Child, class... Env>
constexpr bool isChildLogged() noexcept {
  if constexpr (EXT_IS_SAME(LogOf<Env...>, void))
    return false;
  else
    return isLoggedBy<Child, LogOf<Env...>>;
}

template<class Log, class Notice>
constexpr bool isNothrowNotice = Logger::isNothrowNotice<Log, Notice>;

template<class Notice>
constexpr bool isNothrowNotice<void, Notice> = true;

template<class Row>
constexpr bool isNothrowRow = isNothrowCall<typename Row::Action>;

template<>
inline constexpr bool isNothrowRow<void> = true;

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

// Over all states: exitCurrent() visits only some of them.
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
  requires(!LevelOf<D>::isRegionTable)
constexpr bool isNothrowExitCurrent<D, Log, List<States...>> =
    (isNothrowStateExit<D, States, Log> && ...);

// reset() and start() also send Reset, Start and Force. exitCurrent does not.
template<class D, class Log, class Target,
         class States = typename LevelOf<D>::States>
struct NothrowForces_t : Bool_t<true> {};

template<class D, class Log, class Target, template<class...> class List,
         class... States>
struct NothrowForces_t<D, Log, Target, List<States...>>
    : Bool_t<(isNothrowNotice<Log, Logger::Force<D, States, Target>> && ...)> {
};

template<class D, class Log>
constexpr bool isNothrowResetNotices =
    isNothrowNotice<Log, Logger::Reset<D>> &&
    NothrowForces_t<D, Log, Logger::Idle>::value;

template<class D, class Log>
constexpr bool isNothrowStartNotices =
    isNothrowNotice<Log, Logger::Start<D>> &&
    isNothrowNotice<
        Log, Logger::Force<D, Logger::Idle, typename LevelOf<D>::Initial>> &&
    NothrowForces_t<D, Log, typename LevelOf<D>::Initial>::value;

// ~Object calls reset(). A region table resets each region, Reset and Force
// included; it does not send those notices for the table itself.
template<class D, class Log, bool isTable = LevelOf<D>::isRegionTable>
struct NothrowDestroyExit_t
    : Bool_t<isNothrowExitCurrent<D, Log> && isNothrowResetNotices<D, Log>> {};

template<class Log, class Regions>
struct NothrowRegionsDestroyExit_t : Bool_t<true> {};

template<class Log, template<class...> class List, class... Rs>
struct NothrowRegionsDestroyExit_t<Log, List<Rs...>>
    : Bool_t<(NothrowDestroyExit_t<Rs, Log>::value && ...)> {};

template<class D, class Log>
struct NothrowDestroyExit_t<D, Log, true>
    : NothrowRegionsDestroyExit_t<Log, typename LevelOf<D>::Regions> {};

template<class D, class Log>
constexpr bool isNothrowDestroyExit = NothrowDestroyExit_t<D, Log>::value;

// Every anonymous edge: the completion may fire it.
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
  requires(!LevelOf<D>::isRegionTable)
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
  using StoredAcceptingComposites = typename Storage::template StoredList<
      TL::fast::Filter<isAccepting_t, TL::List<Cs...>>>;
  using type = TL::fast::NoDuplicates<
      TL::fast::Merge2<typename On::Sources, StoredAcceptingComposites>>;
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

// The list case is the one used. Parallel.h specializes the struct for a
// region table, whose close resets regions and is not the compensate fold.
template<class D, class Log, class Composites = typename LevelOf<D>::Composites>
constexpr bool isNothrowCloseIdleChildren = true;

template<class D, class Log, class Children>
struct NothrowCloseIdle_t;

template<class D, class Log, template<class...> class List, class... Children>
struct NothrowCloseIdle_t<D, Log, List<Children...>>
    : Bool_t<((isNothrowCompensate<D, ChildStep::Process, Children, Log> &&
               isNothrowCloseIdleChildren<Children, Log>) &&
              ...)> {};

template<class D, class Log, template<class...> class List, class... Children>
constexpr bool isNothrowCloseIdleChildren<D, Log, List<Children...>> =
    NothrowCloseIdle_t<D, Log, List<Children...>>::value;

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

// The transitions go in the order A1: guard, on_exit of the source,
// action, destruction of the source, construction of the target,
// on_entry of the target, completion.
//
// Env... env is one Logging, or nothing if the logger has no hook for a
// notice of the node: then nothing of the logging is instantiated.
//
// A child step that throws after the on_entry of the composite state C
// closes C by its on_exit; C is destroyed and the level is Idle.
template<class D>
class Node<D, false> {
  template<class, bool>
  friend class Node;

  using Spec = LevelOf<D>;
  using Storage = detail::Storage<typename Spec::Composites>;

  template<class S>
  using Stored = typename Storage::template Stored<S>;

  template<class T>
  using StateOf = typename Storage::template StateOf<T>;

  template<class Env>
  struct NoticeOf {
    static constexpr bool hasStep = false;
    static constexpr bool hasExit = false;
    template<class Target>
    static constexpr bool hasForce = false;
  };

  template<class Log>
  struct NoticeOf<Logging<Log>> {
    static constexpr bool hasStep = WantedNotices<D, Log>::hasStep;
    static constexpr bool hasExit = WantedNotices<D, Log>::hasExit;
    template<class Target>
    static constexpr bool hasForce =
        WantedNotices<D, Log>::template hasForce<Target>;
  };

  struct StateList {
    using type = typename Storage::template StoredList<typename Spec::States>;
  };

  template<class Composites>
  struct ExitStates_t {
    using StatesWithExit = TL::fast::NoDuplicates<
        TL::fast::Merge2<TL::fast::Map<StateOfRow, typename Spec::OnExits>,
                         TL::fast::Filter<hasExitChain_t, Composites>>>;
    using type = typename Storage::template StoredList<StatesWithExit>;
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
  // Idle after the construction. The destruction, the copy and the move
  // call no on_exit: destroying a machine leaves no state.
  Node() = default;

  Node() noexcept(noexcept(Node(FromValues{})))
    requires(!std::is_same_v<typename Spec::Init, void>)
      : Node(FromValues{}) {
  }

  template<class... Args>
  explicit Node(FromValues tag, Args&&... args) noexcept(noexcept(NodeData<D>(
      tag, explicitValues<typename Spec::Init>(static_cast<Args&&>(args)...))))
      : data_(tag, explicitValues<typename Spec::Init>(
                       static_cast<Args&&>(args)...)) {
  }

  template<class R, class Result>
  Node(FromResult<R>, Result&& result) noexcept(noexcept(NodeData<D>(
      FromValues{},
      explicitValuesIn<typename Spec::Init, R>(static_cast<Result&&>(result)))))
      : data_(FromValues{}, explicitValuesIn<typename Spec::Init, R>(
                                static_cast<Result&&>(result))) {
  }

  template<class... Ts>
  explicit Node(FromContext, UserContext<Ts...> ctx)
      : data_(FromValues{},
              explicitValues<typename Spec::Init>(ctx.template get<Ts>()...)) {
  }

  template<class R, class... Ts, class Result>
  Node(FromContext, UserContext<Ts...> ctx, FromResult<R>, Result&& result)
      : data_(FromValues{}, explicitValuesIn<typename Spec::Init>(
                                ctx, static_cast<Result&&>(result))) {
  }

  template<class... Env>
  void start(Env... env) {
    if constexpr (Spec::isValid) {
      if constexpr (!areExceptionsOn ||
                    isNothrowStartNotices<D, LogOf<Env...>>)
        (notifyForce<Logger::Start<D>, typename Spec::Initial>(env), ...);
      else
        noteStart(env...);
      clear(env...);
      enterFirst(env...);
    }
  }

  // Idle even if an on_exit throws.
  template<class... Env>
  void reset(Env... env) {
    if constexpr (!areExceptionsOn ||
                  isNothrowResetNotices<D, LogOf<Env...>>)
      (notifyForce<Logger::Reset<D>, Logger::Idle>(env), ...);
    else
      noteReset(env...);
    clear(env...);
  }

  // The functions get the event as the lvalue given. The bool is about the
  // original event only; drain of Local does not change it (decision 17).
  template<NodeRole role = NodeRole::Outermost, class E, class... Env>
  bool process(E&& event, Env... env) {
    using Event = std::remove_cvref_t<E>;
    using Log = LogOf<Env...>;
    (tell<Logger::Process<D, Event>>(env, event), ...);
    if constexpr (!hasCleanupAfterThrow<role, D, Event, Log>) {
      const bool isStepped = step(event, env...);
      drainLocal(env...);
      return isStepped;
    } else if constexpr (isNothrowCloseIdleChildren<D, Log>) {
      CloseOnThrow<Env...> guard(*this, env...);
      const bool isStepped = step(event, env...);
      drainLocal(env...);
      guard.dismiss();
      return isStepped;
    } else {
      try {
        const bool isStepped = step(event, env...);
        drainLocal(env...);
        return isStepped;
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
    using StoredFinalStates =
        typename Storage::template StoredList<typename Spec::FinalStates>;
    return states_.template visitOrFalse<StoredFinalStates>(
        [](const auto& state) { return detail::isStateComplete(state); });
  }

  bool isStarted() const noexcept {
    return !states_.isIdle();
  }

private:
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
      using StoredComposites =
          typename Storage::template StoredList<Composites>;
      states_.template visit<StoredComposites>(
          [this, env...](auto& state) { this->closeIdleChild(state, env...); });
    }
  }

  // T is closed even if closing its children throws.
  template<class T, class... Env>
  void closeIdleChild(T& state, Env... env) {
    if constexpr (!areExceptionsOn ||
                  isNothrowCloseIdleChildren<StateOf<T>, LogOf<Env...>>) {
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

  template<class Fn, class T, class... Vs>
  void callOrReset(Vs&... values) {
    ResetIfThrows<States, T, isNothrowCall<Fn>> guard(states_);
    Call<Fn>::call(data_, values...);
    guard.dismiss();
  }

  template<class Fn, class... Ts, class... Vs>
  decltype(auto) callWith(UserContext<Ts...>& ctx, Vs&... values) {
    return Call<Fn>::call(data_, values..., ctx.template get<Ts>()...);
  }

  template<class Fn, class T, class... Ts, class... Vs>
  void callOrResetWith(UserContext<Ts...>& ctx, Vs&... values) {
    callOrReset<Fn, T>(values..., ctx.template get<Ts>()...);
  }

  template<class Fn, class... Env>
  static constexpr void requireLocalAccessIfPost() noexcept {
    static_assert(!takesPost<Fn> || hasQueueHandle<Env...>,
                  "Post needs a LocalAccess in this pack");
  }

  template<class Fn, class T, class S, class... Env>
  void callOrResetOn(S& state, Env... env) {
    requireLocalAccessIfPost<Fn, Env...>();
    if constexpr (!takesPost<Fn> || hasQueueHandle<Env...>) {
      if constexpr (takesPost<Fn> && hasQueueHandle<Env...>) {
        auto post = makePostFrom<Spec, PostParamOf<Fn>>(env...);
        if constexpr (hasUserContext<Env...>)
          callOrResetWith<Fn, T>(userContext(env...), state, post);
        else
          callOrReset<Fn, T>(state, post);
      } else if constexpr (hasUserContext<Env...>) {
        callOrResetWith<Fn, T>(userContext(env...), state);
      } else {
        callOrReset<Fn, T>(state);
      }
    }
  }

  template<class Fn, class S, class... Env>
  void callOn(S& state, Env... env) {
    requireLocalAccessIfPost<Fn, Env...>();
    if constexpr (!takesPost<Fn> || hasQueueHandle<Env...>) {
      if constexpr (takesPost<Fn> && hasQueueHandle<Env...>) {
        auto post = makePostFrom<Spec, PostParamOf<Fn>>(env...);
        if constexpr (hasUserContext<Env...>)
          callWith<Fn>(userContext(env...), state, post);
        else
          Call<Fn>::call(data_, state, post);
      } else if constexpr (hasUserContext<Env...>) {
        callWith<Fn>(userContext(env...), state);
      } else {
        Call<Fn>::call(data_, state);
      }
    }
  }

  template<class Fn, class S, class E, class... Env>
  decltype(auto) callOnEvent(S& source, E& event, Env... env) {
    requireLocalAccessIfPost<Fn, Env...>();
    if constexpr (!takesPost<Fn> || hasQueueHandle<Env...>) {
      if constexpr (takesPost<Fn> && hasQueueHandle<Env...>) {
        auto post = makePostFrom<Spec, PostParamOf<Fn>>(env...);
        if constexpr (hasUserContext<Env...>)
          return callWith<Fn>(userContext(env...), source, event, post);
        else
          return Call<Fn>::call(data_, source, event, post);
      } else if constexpr (hasUserContext<Env...>) {
        return callWith<Fn>(userContext(env...), source, event);
      } else {
        return Call<Fn>::call(data_, source, event);
      }
    }
  }

  template<class Fn, class T, class S, class E, class... Env>
  void callOrResetOnEvent(S& source, E& event, Env... env) {
    requireLocalAccessIfPost<Fn, Env...>();
    if constexpr (!takesPost<Fn> || hasQueueHandle<Env...>) {
      if constexpr (takesPost<Fn> && hasQueueHandle<Env...>) {
        auto post = makePostFrom<Spec, PostParamOf<Fn>>(env...);
        if constexpr (hasUserContext<Env...>)
          callOrResetWith<Fn, T>(userContext(env...), source, event, post);
        else
          callOrReset<Fn, T>(source, event, post);
      } else if constexpr (hasUserContext<Env...>) {
        callOrResetWith<Fn, T>(userContext(env...), source, event);
      } else {
        callOrReset<Fn, T>(source, event);
      }
    }
  }

  template<class Notice, class T, class Env, class... Fields>
  void tellOrReset(Env env, const Fields&... fields) {
    if constexpr (isLogging<std::remove_cvref_t<Env>>) {
      ResetIfThrows<States, T, isNothrowNotice<typename Env::Log, Notice>>
          guard(states_);
      tell<Notice>(env, fields...);
      guard.dismiss();
    }
  }

  template<class E, class... Env>
  bool step(E& event, Env... env) {
    // LocalAccess has to reach the action. Dropping every Env also
    // dropped Post, and valueOf then looked for it in the data.
    if constexpr (hasQueueHandle<Env...>)
      return stepFromCurrent(event, env...);
    else if constexpr (!hasUserContext<Env...>) {
      if constexpr ((NoticeOf<Env>::hasStep || ...))
        return stepFromCurrent(event, env...);
      else
        return stepFromCurrent(event);
    } else if constexpr ((NoticeOf<Env>::hasStep || ...)) {
      return stepFromCurrent(event, env...);
    } else {
      return stepFromCurrent(event, userContext(env...));
    }
  }

  // The edges and the sources are aliases here, not template arguments:
  // those would be in the mangled names.
  template<class E, class... Env>
  bool stepFromCurrent(E& event, Env... env) {
    using Event = std::remove_cv_t<E>;
    using On = EdgesOn<Event>;
    using Sources = typename SourcesOn_t<Event, On, Storage,
                                         typename Spec::Composites>::type;
    return states_.template visitOrFalse<Sources>(
        [this, &event, env...](auto& source) {
          using T = std::remove_reference_t<decltype(source)>;
          if constexpr (isChildFirst<Event, T>)
            return this->processChild(source, event, env...);
          else
            return this->fireFirst(typename On::template From<T>{}, source,
                                   event, env...) != Fired::No;
        });
  }

  template<class Call, class Target, class Env>
  void notifyForce(Env env) {
    tell<Call>(env);
    if constexpr (NoticeOf<Env>::template hasForce<Target>) {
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

  template<class... Env>
  void clear(Env... env) {
    exitCurrent(env...);
    states_.reset();
  }

  // MUST be Idle: the parent calls it on a new child.
  template<class... Env>
  void enterInitial(Env... env) {
    (notifyForce<Logger::Start<D>, typename Spec::Initial>(env), ...);
    enterFirst(env...);
  }

  template<class... Env>
  void enterFirst(Env... env) {
    using Initial = typename Spec::Initial;
    if constexpr (hasUserContext<Env...>)
      enter(
          buildWith<Initial, typename Spec::StartFactory>(userContext(env...)),
          env...);
    else
      enter(build<Initial, typename Spec::StartFactory>(), env...);
    fireCompletion<Initial>(env...);
    drainLocal(env...);
  }

  // Drain own Local after the ordinary step / start completion. Queued
  // events call step, not process, so they do not nest another drain.
  // An empty LocalTypes does not read the pack: this level has no ring.
  // A Member segment may still be here for a descendant.
  template<class... Env>
  void drainLocal(Env... env) {
    if constexpr (hasLocalQueue<Spec> && hasQueueHandle<Env...>) {
      auto& queue = levelQueue<Spec>(env...);
      while (!queue.empty()) {
        if (!isStarted()) {
          queue.clear();
          break;
        }
        queue.consume([this, env...](auto& queued) {
          using Event = std::remove_cvref_t<decltype(queued)>;
          (tell<Logger::Process<D, Event>>(env, queued), ...);
          this->step(queued, env...);
        });
      }
    }
  }

  // A throwing Start or Force still exits the current state (76, 77).
  template<class... Env>
  void noteStart(Env... env) {
    try {
      (notifyForce<Logger::Start<D>, typename Spec::Initial>(env), ...);
    } catch (...) {
      clear(env...);
      throw;
    }
  }

  // A throwing Reset or Force still exits and leaves Idle (76, 77).
  template<class... Env>
  void noteReset(Env... env) {
    try {
      (notifyForce<Logger::Reset<D>, Logger::Idle>(env), ...);
    } catch (...) {
      clear(env...);
      throw;
    }
  }

  template<class T, class... Env>
  void sendExit(T& state, Env... env) {
    using S = StateOf<T>;
    if constexpr (EXT_IS_SAME(T, S))
      (tell<Logger::Exit<D, S>>(env, state), ...);
    else
      (tell<Logger::Exit<D, S>>(env, noticed(state)), ...);
  }

  // The exit after the notice. Does not idle the level when on_exit returns:
  // a transition still has to destroy the source.
  template<class T, class... Env>
  void finishExit(T& state, Env... env) {
    using S = StateOf<T>;
    using OnExit = typename Spec::template OnExitOf<S>;
    if constexpr (EXT_IS_SAME(T, S)) {
      if constexpr (!EXT_IS_SAME(OnExit, void))
        callOrResetOn<typename OnExit::Action, S>(state, env...);
    } else {
      ResetIfThrows<States, T,
                    isNothrowExitCurrent<S, LogOf<Env...>> &&
                        isNothrowRow<OnExit>>
          guard(states_);
      stepChild<ChildStep::Exit>(state, env...);
      if constexpr (!EXT_IS_SAME(OnExit, void))
        callOn<typename OnExit::Action>(state, env...);
      guard.dismiss();
    }
  }

  // A throwing Exit still runs on_exit and leaves the level Idle (76, 77, 90).
  template<class T, class... Env>
  void noteExit(T& state, Env... env) {
    try {
      sendExit(state, env...);
    } catch (...) {
      finishExit(state, env...);
      if (states_.template holds<T>())
        states_.template reset<T>();
      throw;
    }
  }

  // Destroys T and leaves Idle if the on_exit throws.
  template<class T, class... Env>
  void exit(T& state, Env... env) {
    using S = StateOf<T>;
    if constexpr (!areExceptionsOn ||
                  isNothrowNotice<LogOf<Env...>, Logger::Exit<D, S>>)
      sendExit(state, env...);
    else
      noteExit(state, env...);
    finishExit(state, env...);
  }

  // A catch only for an on_exit or a notice that may throw: under a flag
  // guard it would terminate.
  template<ChildStep step, class T, class... Env>
  void stepChild(T& state, Env... env) {
    using S = StateOf<T>;
    using OnExit = typename Spec::template OnExitOf<S>;
    if constexpr (!areExceptionsOn ||
                  isNothrowStep<step, S, LogOf<Env...>> ||
                  (step == ChildStep::Exit && EXT_IS_SAME(OnExit, void))) {
      runChild<step>(state, env...);
    } else if constexpr (isNothrowCompensate<D, step, S, LogOf<Env...>>) {
      ExitOnThrow<step, T, Env...> guard(*this, state, env...);
      runChild<step>(state, env...);
      guard.dismiss();
    } else {
      try {
        runChild<step>(state, env...);
      } catch (...) {
        closeAfterThrow<step>(state, env...);
        throw;
      }
    }
  }

  // The exit destroys T itself; a child still in a state leaves T as it
  // is.
  template<ChildStep step, class T, class... Env>
  void closeAfterThrow(T& state, Env... env) {
    if constexpr (step == ChildStep::Exit) {
      compensate<step>(state, env...);
    } else if (!state.isStarted()) {
      ResetOnThrow<States, T> guard(states_);
      compensate<step>(state, env...);
    }
  }

  template<ChildStep step, class T, class... Env>
  void runChild(T& child, Env... env) {
    using Child = StateOf<T>;
    if constexpr (!hasUserContext<Env...> && !childNeedsContext<Child>) {
      if constexpr (isChildLogged<Child, Env...>()) {
        auto log = deeper(loggingOf(env...));
        if constexpr (hasSegmentAccess<Env...>)
          runOn<step, Child>(child, segmentOf(env...), log);
        else
          runOn<step, Child>(child, log);
      } else if constexpr (hasSegmentAccess<Env...>) {
        runOn<step, Child>(child, segmentOf(env...));
      } else {
        runOn<step, Child>(child);
      }
    } else {
      runChildSupplied<step>(child, env...);
    }
  }

  template<ChildStep step, class T, class... Env>
  void runChildSupplied(T& child, Env... env) {
    using Child = StateOf<T>;
    if constexpr (childNeedsContext<Child>) {
      auto ctx = contextFor<Child>(data_, env...);
      if constexpr (hasLogging<Env...>) {
        auto log = deeper(loggingOf(env...));
        if constexpr (hasSegmentAccess<Env...>)
          runOn<step, Child>(child, segmentOf(env...), log, ctx);
        else
          runOn<step, Child>(child, log, ctx);
      } else if constexpr (hasSegmentAccess<Env...>) {
        runOn<step, Child>(child, segmentOf(env...), ctx);
      } else {
        runOn<step, Child>(child, ctx);
      }
    } else if constexpr (hasLogging<Env...>) {
      auto log = deeper(loggingOf(env...));
      if constexpr (hasSegmentAccess<Env...>)
        runOn<step, Child>(child, segmentOf(env...), log);
      else
        runOn<step, Child>(child, log);
    } else if constexpr (hasSegmentAccess<Env...>) {
      runOn<step, Child>(child, segmentOf(env...));
    } else {
      runOn<step, Child>(child);
    }
  }

  template<class T, class E, class... Env>
  static bool processInner(T& child, E& event, Env&&... env) {
    return child.template process<NodeRole::Inner>(event,
                                                   std::forward<Env>(env)...);
  }

  // Member: the parent segment opens the child ring at Offset. Stack
  // drops any handle and builds a LocalQueue when the child posts.
  template<class Child, class T, class E, class... Env>
  bool runChildOnWithLevel(T& child, E& event, Env&&... env) {
    if constexpr (firstIsSegment<Env...>)
      return runChildOnSlab<Child>(child, event, env...);
    else
      return runChildOnFrame<Child>(child, event, env...);
  }

  template<class Child, class T, class E, class... Rest>
  bool runChildOnSlab(T& child, E& event, SegmentAccess& parent,
                      Rest&&... rest) {
    auto childLocal = openChild<D, Child>(parent);
    auto access = childLocal.access();
    return processInner(child, event, std::forward<Rest>(rest)..., access);
  }

  template<class Child, class T, class E, class... Env>
  bool runChildOnFrame(T& child, E& event, Env&&... env) {
    static_assert(!hasLocalAccess<std::remove_cvref_t<Env>...>,
                  "Descent does not carry a LocalAccess");
    using ChildLevel = LevelOf<Child>;
    if constexpr (hasLocalQueue<ChildLevel>) {
      LocalQueue<ChildLevel> local;
      auto access = local.access();
      return processInner(child, event, std::forward<Env>(env)..., access);
    } else {
      return processInner(child, event, std::forward<Env>(env)...);
    }
  }

  template<ChildStep step, class Child, class T, class... Env>
  void runOn(T& child, Env&... env) {
    if constexpr (firstIsSegment<Env...>)
      runOnSlab<step, Child>(child, env...);
    else
      runOnFrame<step, Child>(child, env...);
  }

  template<ChildStep step, class Child, class T, class... Rest>
  void runOnSlab(T& child, SegmentAccess& parent, Rest&... rest) {
    auto childLocal = openChild<D, Child>(parent);
    auto access = childLocal.access();
    dispatchChild<step>(child, rest..., access);
  }

  template<ChildStep step, class Child, class T, class... Env>
  void runOnFrame(T& child, Env&... env) {
    static_assert(!hasLocalAccess<std::remove_cvref_t<Env>...>,
                  "Descent does not carry a LocalAccess");
    using ChildLevel = LevelOf<Child>;
    if constexpr (hasLocalQueue<ChildLevel>) {
      LocalQueue<ChildLevel> local;
      auto access = local.access();
      dispatchChild<step>(child, env..., access);
    } else {
      dispatchChild<step>(child, env...);
    }
  }

  template<ChildStep step, class T, class... Env>
  static void dispatchChild(T& child, Env&... env) {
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
    if constexpr (!EXT_IS_SAME(OnExit, void)) {
      if constexpr (hasUserContext<Env...>)
        callWith<typename OnExit::Action>(userContext(env...), state);
      else
        Call<typename OnExit::Action>::call(data_, state);
    }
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
  bool runChildOn(T& child, E& event, Env... env) {
    using Child = StateOf<T>;
    if constexpr (!hasUserContext<Env...> && !childNeedsContext<Child>) {
      if constexpr (isChildLogged<Child, Env...>()) {
        auto log = deeper(loggingOf(env...));
        if constexpr (hasSegmentAccess<Env...>)
          return runChildOnWithLevel<Child>(child, event, segmentOf(env...),
                                            log);
        else
          return runChildOnWithLevel<Child>(child, event, log);
      } else if constexpr (hasSegmentAccess<Env...>) {
        return runChildOnWithLevel<Child>(child, event, segmentOf(env...));
      } else {
        return runChildOnWithLevel<Child>(child, event);
      }
    } else {
      return runChildOnSupplied(child, event, env...);
    }
  }

  template<class T, class E, class... Env>
  bool runChildOnSupplied(T& child, E& event, Env... env) {
    using Child = StateOf<T>;
    if constexpr (childNeedsContext<Child>) {
      auto ctx = contextFor<Child>(data_, env...);
      if constexpr (hasLogging<Env...>) {
        auto log = deeper(loggingOf(env...));
        if constexpr (hasSegmentAccess<Env...>)
          return runChildOnWithLevel<Child>(child, event, segmentOf(env...),
                                            log, ctx);
        else
          return runChildOnWithLevel<Child>(child, event, log, ctx);
      } else if constexpr (hasSegmentAccess<Env...>) {
        return runChildOnWithLevel<Child>(child, event, segmentOf(env...), ctx);
      } else {
        return runChildOnWithLevel<Child>(child, event, ctx);
      }
    } else if constexpr (hasLogging<Env...>) {
      auto log = deeper(loggingOf(env...));
      if constexpr (hasSegmentAccess<Env...>)
        return runChildOnWithLevel<Child>(child, event, segmentOf(env...), log);
      else
        return runChildOnWithLevel<Child>(child, event, log);
    } else if constexpr (hasSegmentAccess<Env...>) {
      return runChildOnWithLevel<Child>(child, event, segmentOf(env...));
    } else {
      return runChildOnWithLevel<Child>(child, event);
    }
  }

  // The current state is destroyed only if its on_exit throws: a parent
  // destroys the child with its state, so the state of the child lives
  // until then. A logger with a hook for Exit is told of every exit.
  template<class... Env>
  void exitCurrent(Env... env) {
    constexpr bool isLogged = (NoticeOf<Env>::hasExit || ...);
    if constexpr (hasExits || isLogged) {
      using Exited = IfElse<isLogged, typename StateList::type, ExitStates>;
      states_.template visit<Exited>(
          [this, env...](auto& state) { this->exit(state, env...); });
    }
  }

  // MUST be Idle; stays Idle if the factory or the constructor throws.
  template<class S, class... Args>
  Stored<S>& emplaceState(Args&&... args) {
    if constexpr (isDescription<S> && childNeedsContext<S>)
      return states_.template emplace<Stored<S>>(
          FromContext{}, contextFor<S>(data_), static_cast<Args&&>(args)...);
    else
      return states_.template emplace<Stored<S>>(static_cast<Args&&>(args)...);
  }

  template<class S, class... Cs, class... Args>
  Stored<S>& emplaceState(UserContext<Cs...>& ctx, Args&&... args) {
    if constexpr (isDescription<S> && childNeedsContext<S>)
      return states_.template emplace<Stored<S>>(FromContext{},
                                                 contextFor<S>(data_, ctx),
                                                 static_cast<Args&&>(args)...);
    else {
      static_cast<void>(ctx);
      return states_.template emplace<Stored<S>>(static_cast<Args&&>(args)...);
    }
  }

  template<class From, class S, class... Args>
  auto& replaceState(Args&&... args) {
    using Target = Stored<S>;
    if constexpr (isDescription<S> && childNeedsContext<S>)
      return states_.template replace<From, Target>(
          FromContext{}, contextFor<S>(data_), static_cast<Args&&>(args)...);
    else
      return states_.template replace<From, Target>(
          static_cast<Args&&>(args)...);
  }

  template<class From, class S, class... Cs, class... Args>
  auto& replaceState(UserContext<Cs...>& ctx, Args&&... args) {
    using Target = Stored<S>;
    if constexpr (isDescription<S> && childNeedsContext<S>)
      return states_.template replace<From, Target>(
          FromContext{}, contextFor<S>(data_, ctx),
          static_cast<Args&&>(args)...);
    else {
      static_cast<void>(ctx);
      return states_.template replace<From, Target>(
          static_cast<Args&&>(args)...);
    }
  }

  template<class Edge, class T, class Make, class... Tags>
  auto& rebuildEdge(Make& make, Tags... tags) {
    using S = typename Edge::Target;
    using Target = Stored<S>;
    if constexpr (isDescription<S> && childNeedsContext<S>)
      return rebuildBy<T, Target>(make, FromContext{}, contextFor<S>(data_),
                                  tags...);
    else
      return rebuildBy<T, Target>(make, tags...);
  }

  template<class Edge, class T, class... Cs, class Make, class... Tags>
  auto& rebuildEdge(UserContext<Cs...>& ctx, Make& make, Tags... tags) {
    using S = typename Edge::Target;
    using Target = Stored<S>;
    if constexpr (isDescription<S> && childNeedsContext<S>)
      return rebuildBy<T, Target>(make, FromContext{},
                                  contextFor<S>(data_, ctx), tags...);
    else {
      static_cast<void>(ctx);
      return rebuildBy<T, Target>(make, tags...);
    }
  }

  template<class S, class Factory>
  Stored<S>& build() {
    if constexpr (EXT_IS_SAME(Factory, Core::NoFactory)) {
      return emplaceState<S>();
    } else {
      NoEvent none;
      MakeByFactory<Factory, NodeData<D>, NoEvent> make{data_, none};
      using Result = typename decltype(make)::Result;
      using Made = MadeBy<Result, decltype(make)>;
      if constexpr (isDescription<S>)
        return emplaceState<S>(FromResult<Result>{}, Made{make});
      else
        return emplaceState<S>(Made{make});
    }
  }

  template<class S, class Factory, class... Ts>
  Stored<S>& buildWith(UserContext<Ts...>& ctx) {
    if constexpr (EXT_IS_SAME(Factory, Core::NoFactory)) {
      return emplaceState<S>(ctx);
    } else {
      NoEvent none;
      MakeWithContext<Factory, NodeData<D>, NoEvent, Ts...> make{data_, none,
                                                                 ctx};
      using Result = typename decltype(make)::Result;
      using Made = MadeBy<Result, decltype(make)>;
      if constexpr (isDescription<S>)
        return emplaceState<S>(ctx, FromResult<Result>{}, Made{make});
      else
        return emplaceState<S>(ctx, Made{make});
    }
  }

  // A factory that takes the source runs before its destruction. Idle if
  // the factory or the constructor throws.
  template<class Edge, class T, class E>
  auto& rebuild(E& event) {
    using Factory = typename Spec::template FactoryOfEdge<Edge>;
    if constexpr (EXT_IS_SAME(Factory, Core::NoFactory)) {
      return replaceState<T, typename Edge::Target>();
    } else {
      MakeByFactory<Factory, NodeData<D>, E> make{data_, event};
      using Result = typename decltype(make)::Result;
      if constexpr (isDescription<typename Edge::Target>)
        return rebuildEdge<Edge, T>(make, FromResult<Result>{});
      else
        return rebuildEdge<Edge, T>(make);
    }
  }

  template<class Edge, class T, class E, class... Ts>
  auto& rebuildWith(E& event, UserContext<Ts...>& ctx) {
    using Factory = typename Spec::template FactoryOfEdge<Edge>;
    if constexpr (EXT_IS_SAME(Factory, Core::NoFactory)) {
      static_cast<void>(event);
      return replaceState<T, typename Edge::Target>(ctx);
    } else {
      MakeWithContext<Factory, NodeData<D>, E, Ts...> make{data_, event, ctx};
      using Result = typename decltype(make)::Result;
      if constexpr (isDescription<typename Edge::Target>)
        return rebuildEdge<Edge, T>(ctx, make, FromResult<Result>{});
      else
        return rebuildEdge<Edge, T>(ctx, make);
    }
  }

  // Without a tag the result of the factory is the state itself.
  template<class T, class Target, class Make, class... Tags>
  Target& rebuildBy(Make& make, Tags... tags) {
    if constexpr (decayedCount<StateOf<T>, typename Make::Params> != 0)
      return states_.template replaceBy<T, Target>(make, tags...);
    else
      return states_.template replace<T, Target>(
          tags..., MadeBy<typename Make::Result, Make>{make});
  }

  // Destroys T and leaves Idle if the on_entry or the notice throws,
  // unless the child has thrown in its state.
  template<class T, class... Env>
  void enter(T& state, Env... env) {
    using S = StateOf<T>;
    using OnEntry = typename Spec::template OnEntryOf<S>;
    (tellOrReset<Logger::Enter<D, S>, T>(env, noticed(state)), ...);
    if constexpr (!EXT_IS_SAME(OnEntry, void))
      callOrResetOn<typename OnEntry::Action, T>(state, env...);
    if constexpr (!EXT_IS_SAME(T, S))
      stepChild<ChildStep::Start>(state, env...);
  }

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
          callOnEvent<typename Edge::Guard>(source, event, env...);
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
      callOnEvent<Action>(source, event, env...);
      return Fired::Done;
    } else {
      exit(source, env...);
      (tellOrReset<Logger::Action<D>, T>(env), ...);
      if constexpr (!EXT_IS_SAME(Action, Core::NoAction))
        callOrResetOnEvent<Action, T>(source, event, env...);
      if constexpr (hasUserContext<Env...>)
        enter(rebuildWith<Edge, T>(event, userContext(env...)), env...);
      else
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

// Queries only. A prvalue that can be neither copied nor moved, so
// nothing of a node is kept through it. Empty only as the result of
// stateIf of a composite state that is not current.
template<class D>
class StateRef {
  using Spec = detail::LevelOf<D>;

public:
  StateRef(const StateRef&) = delete;
  StateRef& operator=(const StateRef&) = delete;
  StateRef(StateRef&&) = delete;
  StateRef& operator=(StateRef&&) = delete;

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

  // A const S*, or the StateRef of a composite state S.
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

  // Region table only (Lists/SM2/Parallel.h).
  template<class R>
  auto region() const
    requires(Spec::isRegionTable)
  {
    static_assert(Spec::template countOf<R> == 1,
                  "The type of region<Region>() MUST be a region of the "
                  "region table exactly once: use region<index>() for a "
                  "repeated region!");
    assert(node_);
    if constexpr (Spec::template countOf<R> == 1)
      return detail::RefAccess::make(&node_->template region<R>());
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
    assert(node_);
    if constexpr (0 <= i && i < Spec::regionCount)
      return detail::RefAccess::make(&node_->template region<i>());
    else
      return detail::RefAccess::make(
          static_cast<const detail::Node<D>*>(nullptr));
  }

private:
  friend struct detail::RefAccess;

  explicit StateRef(const detail::Node<D>* node) noexcept : node_(node) {
  }

  const detail::Node<D>* node_;
};
} // namespace SM2
} // namespace ext
