#pragma once

#include "Front.h"

#include <type_traits>

namespace ext {
namespace SM2 {
//------------------------------------------------------------------------------
// Rows of a table: Edge, Mention, OnEntry, OnExit, Init
//------------------------------------------------------------------------------
// The functions of the rows are Values::Value_t<F, f>; a state and an event
// are the types without cv and reference.

namespace Row {
template<class Src, class Ev, class G, class A, class Tgt, class Fy>
struct Edge {
  using Source = Src;
  using Event = Ev;
  using Guard = G;
  using Action = A;
  // void for an internal edge.
  using Target = Tgt;
  // The factory of the target, Core::NoFactory if there is none.
  using Factory = Fy;
};

enum class Place { Entry, Source, Target };

// A state of the table with a mark or a factory, at its place.
template<class S, class M, class Fy, Place where>
struct Mention {
  using State = S;
  using Mark = M;
  using Factory = Fy;
  static constexpr Place place = where;
};

template<class S, class A>
struct OnEntry {
  using State = S;
  using Action = A;
};

template<class S, class A>
struct OnExit {
  using State = S;
  using Action = A;
};

template<class F>
struct Init {
  using Function = F;
};
} // namespace Row
//------------------------------------------------------------------------------
// The rows of each entry: Pack
//------------------------------------------------------------------------------

namespace detail {
using Logic::IfElse;

using Values::Bool_t;
using Values::Type_t;
using Values::Value_t;

template<class T>
constexpr auto entriesOf = T{}();

// Values::Get deduces its base among all the bases of the Tuple at every
// call; the type of the entry is known, so the base is named.
template<class T, int i, class Entry>
constexpr const Entry& entryOf =
    static_cast<const Values::detail::Node<i, Entry>&>(entriesOf<T>).data;

template<class S>
using StateOf = std::remove_cvref_t<S>;

template<class St>
using StateOfNode = StateOf<typename St::StateType>;

template<class Fy, Fy factory>
using FactoryOf = IfElse<EXT_IS_SAME(Fy, Core::NoFactory), Core::NoFactory,
                         Value_t<Fy, factory>>;

template<Row::Place place, class St, auto factory>
struct MarkedMention_t;

template<Row::Place place, class S, class M, class Fy, auto factory>
struct MarkedMention_t<place, DSL::State<S, M, Fy>, factory>
    : Type_t<Row::Mention<StateOf<S>, M, FactoryOf<Fy, factory>, place>> {};

// Only the states with a mark or a factory are mentioned.
template<Row::Place place, class St, auto factory>
using MentionOf =
    typename IfElse<EXT_IS_SAME(St, DSL::State<typename St::StateType,
                                               Core::Regular, Core::NoFactory>),
                    Type_t<void>, MarkedMention_t<place, St, factory>>::type;

// The rows of one entry, void where the entry has none: a fixed set of rows
// lets the lists of all entries be single pack expansions.
struct NoRows {
  using Edge = void;
  using State = void;
  using Source = void;
  using Target = void;
  using StateMention = void;
  using SourceMention = void;
  using TargetMention = void;
  using OnEntry = void;
  using OnExit = void;
  using Init = void;
  using Unsupported = void;
};

template<class T, int i, class Entry>
struct Pack : NoRows {
  using Unsupported = Entry;
};

template<class St, auto factory>
struct StateRows : NoRows {
  using State = StateOfNode<St>;
  using StateMention = MentionOf<Row::Place::Entry, St, factory>;
};

template<class T, int i, class S, class M, class Fy>
struct Pack<T, i, DSL::State<S, M, Fy>>
    : StateRows<DSL::State<S, M, Fy>,
                entryOf<T, i, DSL::State<S, M, Fy>>.factory> {};

template<class T, int i, class St, class En>
struct Pack<T, i, DSL::StateEntry<St, En>>
    : StateRows<St, entryOf<T, i, DSL::StateEntry<St, En>>.state.factory> {
  static constexpr const auto& entry = entryOf<T, i, DSL::StateEntry<St, En>>;
  using OnEntry = Row::OnEntry<StateOfNode<St>, Value_t<En, entry.on_entry>>;
};

template<class T, int i, class St, class Ex>
struct Pack<T, i, DSL::StateExit<St, Ex>>
    : StateRows<St, entryOf<T, i, DSL::StateExit<St, Ex>>.state.factory> {
  static constexpr const auto& entry = entryOf<T, i, DSL::StateExit<St, Ex>>;
  using OnExit = Row::OnExit<StateOfNode<St>, Value_t<Ex, entry.on_exit>>;
};

template<class T, int i, class St, class En, class Ex>
struct Pack<T, i, DSL::StateEntryExit<St, En, Ex>>
    : StateRows<St,
                entryOf<T, i, DSL::StateEntryExit<St, En, Ex>>.state.factory> {
  static constexpr const auto& entry =
      entryOf<T, i, DSL::StateEntryExit<St, En, Ex>>;
  using OnEntry = Row::OnEntry<StateOfNode<St>, Value_t<En, entry.on_entry>>;
  using OnExit = Row::OnExit<StateOfNode<St>, Value_t<Ex, entry.on_exit>>;
};

template<class T, int i, class F>
struct Pack<T, i, DSL::Init<F>> : NoRows {
  using Init = Row::Init<Value_t<F, entryOf<T, i, DSL::Init<F>>.init>>;
};

template<class T, int i, class Src, class E, class G, class A>
struct Pack<T, i, DSL::InternalEdge<Src, E, G, A>> : NoRows {
  static constexpr const auto& edge =
      entryOf<T, i, DSL::InternalEdge<Src, E, G, A>>;
  using Edge = Row::Edge<StateOfNode<Src>, StateOf<E>, Value_t<G, edge.guard>,
                         Value_t<A, edge.action>, void, Core::NoFactory>;
  using Source = StateOfNode<Src>;
  using SourceMention = MentionOf<Row::Place::Source, Src, edge.source.factory>;
};

template<class T, int i, class Src, class E, class G, class A, class Tgt>
struct Pack<T, i, DSL::Edge<Src, E, G, A, Tgt>> : NoRows {
  static constexpr const auto& edge =
      entryOf<T, i, DSL::Edge<Src, E, G, A, Tgt>>;
  using Edge =
      Row::Edge<StateOfNode<Src>, StateOf<E>, Value_t<G, edge.guard>,
                Value_t<A, edge.action>, StateOfNode<Tgt>,
                FactoryOf<decltype(edge.target.factory), edge.target.factory>>;
  using Source = StateOfNode<Src>;
  using Target = StateOfNode<Tgt>;
  using SourceMention = MentionOf<Row::Place::Source, Src, edge.source.factory>;
  using TargetMention = MentionOf<Row::Place::Target, Tgt, edge.target.factory>;
};
//------------------------------------------------------------------------------
// The rows of all entries: Rows
//------------------------------------------------------------------------------

template<class... Rs>
using Present = TL::fast::EraseAll<TL::List<Rs...>, void>;

template<class T, class Indices, class... Entries>
struct RowsAt;

template<class T, template<class U, U...> class List, int... is,
         class... Entries>
struct RowsAt<T, List<int, is...>, Entries...> {
  using Edges = Present<typename Pack<T, is, Entries>::Edge...>;
  // The states of the state entries, then the sources, then the targets.
  using States = Present<typename Pack<T, is, Entries>::State...,
                         typename Pack<T, is, Entries>::Source...,
                         typename Pack<T, is, Entries>::Target...>;
  using Mentions = Present<typename Pack<T, is, Entries>::StateMention...,
                           typename Pack<T, is, Entries>::SourceMention...,
                           typename Pack<T, is, Entries>::TargetMention...>;
  using OnEntries = Present<typename Pack<T, is, Entries>::OnEntry...>;
  using OnExits = Present<typename Pack<T, is, Entries>::OnExit...>;
  using Inits = Present<typename Pack<T, is, Entries>::Init...>;
  using Unsupported = Present<typename Pack<T, is, Entries>::Unsupported...>;
};

template<class T, class Result>
struct Rows;

template<class T, class... Entries>
struct Rows<T, Values::Tuple<Entries...>>
    : RowsAt<T, EL::fast::MakeList0<int, sizeof...(Entries)>, Entries...> {};

struct NoTable {
  using Edges = TL::List<>;
  using States = TL::List<>;
  using Mentions = TL::List<>;
  using OnEntries = TL::List<>;
  using OnExits = TL::List<>;
  using Inits = TL::List<>;
  using Unsupported = TL::List<>;
};
//------------------------------------------------------------------------------
// Predicates and maps of the rows
//------------------------------------------------------------------------------

template<class R>
using StateOfRow = typename R::State;

template<class Edge>
using EventOfEdge = typename Edge::Event;

template<class Mention>
using isInitial_t = Bool_t<EXT_IS_SAME(typename Mention::Mark, Core::Initial)>;

template<class Mention>
using isFinal_t = Bool_t<EXT_IS_SAME(typename Mention::Mark, Core::Final)>;

template<class Mention, Row::Place place>
constexpr bool isFactoryAt =
    Mention::place == place &&
    !EXT_IS_SAME(typename Mention::Factory, Core::NoFactory);

template<class Mention>
using isMarkerFactory_t = Bool_t<isInitial_t<Mention>::value &&
                                 (isFactoryAt<Mention, Row::Place::Entry> ||
                                  isFactoryAt<Mention, Row::Place::Source>)>;

template<class Mention>
using isStateFactory_t = Bool_t<!isInitial_t<Mention>::value &&
                                isFactoryAt<Mention, Row::Place::Entry>>;

template<class Mention>
using isSourceFactory_t = Bool_t<!isInitial_t<Mention>::value &&
                                 isFactoryAt<Mention, Row::Place::Source>>;

template<class S>
struct isRowOf {
  template<class R>
  using type = Bool_t<EXT_IS_SAME(typename R::State, S)>;
};
} // namespace detail
//------------------------------------------------------------------------------
// Table
//------------------------------------------------------------------------------

// The lists of the table T, a class whose operator()() returns the entries
// made by transition(...). The lists are empty if T is not such a table (a
// region table included) or holds a part rejected by a check of the DSL: the
// checks of the table report it.
template<class T>
struct Table {
  using Result =
      typename detail::IfElse<Fun::isNullaryCallable<T>, std::invoke_result<T>,
                              detail::Type_t<void>>::type;
  static constexpr bool isTable = Values::isTuple<Result>;
  static constexpr bool isRegionTable = DSL::isRegions<Result>;
  static constexpr bool hasRejected = DSL::hasRejected<Result>;
  using AllRows = detail::IfElse<isTable && !hasRejected,
                                 detail::Rows<T, Result>, detail::NoTable>;
  // The states with a mark or a factory, with their places.
  using Mentions = typename AllRows::Mentions;

  template<template<class> class P>
  using StatesWith = TL::fast::NoDuplicates<
      TL::fast::Map<detail::StateOfRow, TL::fast::Filter<P, Mentions>>>;

  // Identical rows are one edge: rows that differ only in the marks of
  // their states are identical.
  using Edges = TL::fast::NoDuplicates<typename AllRows::Edges>;
  // The states of the state entries, then the sources, then the targets.
  using States = TL::fast::NoDuplicates<typename AllRows::States>;
  using InitialStates = StatesWith<detail::isInitial_t>;
  using FinalStates = StatesWith<detail::isFinal_t>;
  using Events = TL::fast::EraseAll<
      TL::fast::NoDuplicates<TL::fast::Map<detail::EventOfEdge, Edges>>, void>;
  using OnEntries = TL::fast::NoDuplicates<typename AllRows::OnEntries>;
  using OnExits = TL::fast::NoDuplicates<typename AllRows::OnExits>;

  template<class S>
  using OnEntriesOf =
      TL::fast::Filter<detail::isRowOf<S>::template type, OnEntries>;

  template<class S>
  using OnExitsOf =
      TL::fast::Filter<detail::isRowOf<S>::template type, OnExits>;

  // The Mentions of the factories on the initial marker: *state<S>(make).
  using MarkerFactories = TL::fast::Filter<detail::isMarkerFactory_t, Mentions>;
  // The Mentions of the factories in entries of their own: state<S>(make).
  using StateFactories = TL::fast::Filter<detail::isStateFactory_t, Mentions>;
  // The Mentions of the factories on the sources of edges without the
  // initial marker: a check of the table rejects them.
  using SourceFactories = TL::fast::Filter<detail::isSourceFactory_t, Mentions>;
  // The initializers init(f) of the data: a check allows at most one.
  using Inits = typename AllRows::Inits;
  // The entries that are not an edge, a state or init(f): a check of the
  // table rejects them.
  using Unsupported = typename AllRows::Unsupported;
};
} // namespace SM2
} // namespace ext
