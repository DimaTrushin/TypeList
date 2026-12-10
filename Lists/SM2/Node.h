#pragma once

#include "Checks.h"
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

template<class Machine>
struct Level;

// A machine that fails a check is inert: no states, edges or data, so that
// its use adds no error to the one of the check.
template<class T, class... Options>
struct Level<StateMachine<T, Options...>> {
  using Checked = Checks<T, Options...>;
  static constexpr bool isValid = Checked::result == CheckResult::Passed;
  using Lists = Table<T>;
  using Fs = IfElse<hasFactoriesIn<isValid, T>, Factories<T>, NoFactories>;
  using States = IfElse<isValid, typename Lists::States, TL::List<>>;
  using Edges = IfElse<isValid, typename Lists::Edges, TL::List<>>;
  using FinalStates = IfElse<isValid, typename Lists::FinalStates, TL::List<>>;
  using OnExits = IfElse<isValid, typename Lists::OnExits, TL::List<>>;
  using DataTypes = IfElse<isValid, typename Checked::DataTypes, TL::List<>>;
  using Initial = TL::fast::Front<TL::fast::Append<
      IfElse<isValid, typename Lists::InitialStates, TL::List<>>, void>>;

  template<class S>
  using OnEntryOf = TL::fast::Front<
      TL::fast::Append<typename Lists::template OnEntriesOf<S>, void>>;

  template<class S>
  using OnExitOf = TL::fast::Front<
      TL::fast::Append<typename Lists::template OnExitsOf<S>, void>>;

  // The factory of the edge, else of its target in an entry of its own.
  template<class Edge>
  using FactoryOfEdge = typename Fs::template FactoryOfEdge<Edge>;

  // The factory of the initial marker, else of the initial state in an entry
  // of its own.
  using StartFactory = typename Fs::StartFactory;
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
// The calls of the functions of a table: NoEvent, valueOf, Call
//------------------------------------------------------------------------------

// The event of an anonymous edge: no function takes it.
struct NoEvent {};

// The value of type P among the values of the call, else the datum P.
template<class P, class Data>
constexpr P& valueOf(Data& data) noexcept {
  return Values::Get<P>(data);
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

// Calls the factory Fy with the source, if given, the event and the data.
template<class Fy, class Data, class E>
struct Make {
  Data& data;
  E& event;

  template<class... Source>
  auto operator()(Source&... source) const noexcept(isNothrowCall<Fy>)
      -> std::remove_cv_t<Fun::ReturnOf<typename Fy::value_type>> {
    return Call<Fy>::call(data, source..., event);
  }
};
//------------------------------------------------------------------------------
// The guards of a variant against an exception: NoReset, ResetIfThrows
//------------------------------------------------------------------------------

// Stands for a reset on throw where the guarded call does not throw.
template<class V>
struct NoReset {
  explicit NoReset(V&) noexcept {
  }
  void dismiss() noexcept {
  }
};

template<class V, class From, bool isNothrow>
using ResetIfThrows = IfElse<isNothrow, NoReset<V>, ResetOnThrow<V, From>>;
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

template<class TupleList>
struct TupleOf_t;

template<template<class...> class List, class... Ts>
struct TupleOf_t<List<Ts...>> : Type_t<Values::Tuple<Ts...>> {};

// The internal data of the machine D.
template<class D>
struct NodeData
    : TupleOf_t<typename Level<typename D::MachineSpec>::DataTypes>::type {
  using Base = typename TupleOf_t<
      typename Level<typename D::MachineSpec>::DataTypes>::type;
  using Base::Base;
};

// The level of the machine D: the variant of its states and its data. The
// transitions go in the order A1: guard, on_exit of the source, action,
// destruction of the source, construction of the target, on_entry of the
// target, completion.
template<class D>
class Node {
  using Spec = Level<typename D::MachineSpec>;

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

  // Resets, then enters the initial state.
  void start() {
    if constexpr (Spec::isValid) {
      using Initial = typename Spec::Initial;
      reset();
      enter(build<Initial, typename Spec::StartFactory>());
      complete<Initial>();
    }
  }

  // Exits the current state, if any, and destroys it; Idle even if its
  // on_exit throws.
  void reset() {
    exitCurrent();
    states_.reset();
  }

  // Fires the first enabled edge of the event from the current state. The
  // functions get the event as the lvalue given.
  template<class E>
  bool process(E&& event) {
    using On = EdgesOn<std::remove_cvref_t<E>>;
    const auto fireFrom = [this, &event](auto& source) {
      using S = std::remove_reference_t<decltype(source)>;
      return this->fireFirst(typename On::template From<S>{}, source, event) !=
             Fired::No;
    };
    return states_.template visitOrDefault<typename On::Sources, bool>(
        fireFrom);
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
  // Calls the on_exit of S; destroys S and leaves Idle if it throws.
  template<class S>
  void exit(S& state) {
    using OnExit = typename Spec::template OnExitOf<S>;
    if constexpr (!EXT_IS_SAME(OnExit, void)) {
      using Action = typename OnExit::Action;
      ResetIfThrows<States, S, isNothrowCall<Action>> resetOnThrow(states_);
      Call<Action>::call(data_, state);
      resetOnThrow.dismiss();
    }
  }

  // The internal exit: the on_exit of the current state, which is destroyed
  // only if that throws. A parent that leaves a composite state calls it on
  // the child and then destroys the child with the state.
  void exitCurrent() {
    if constexpr (hasExits) {
      states_.template visit<ExitStates>(
          [this](auto& state) { this->exit(state); });
    }
  }

  // MUST be Idle. Builds S by the factory Fy, S{} without one; stays Idle if
  // that throws.
  template<class S, class Fy>
  S& build() {
    if constexpr (EXT_IS_SAME(Fy, Core::NoFactory)) {
      return states_.template emplace<S>();
    } else {
      NoEvent none;
      Make<Fy, NodeData<D>, NoEvent> make{data_, none};
      return states_.template emplace<S>(MadeBy<S, decltype(make)>{make});
    }
  }

  // Destroys the source S and builds the target of the edge in its place; a
  // factory that takes the source builds the target before that. Idle if the
  // factory or the constructor throws.
  template<class Edge, class S, class E>
  auto& rebuild(E& event) {
    using Target = typename Edge::Target;
    using Fy = typename Spec::template FactoryOfEdge<Edge>;
    if constexpr (EXT_IS_SAME(Fy, Core::NoFactory)) {
      return states_.template replace<S, Target>();
    } else {
      Make<Fy, NodeData<D>, E> make{data_, event};
      if constexpr (decayedCount<S, Fun::ArgsOf<typename Fy::value_type>> != 0)
        return states_.template replaceBy<S, Target>(make);
      else
        return states_.template replace<S, Target>(
            MadeBy<Target, decltype(make)>{make});
    }
  }

  // Calls the on_entry of S; destroys S and leaves Idle if it throws.
  template<class S>
  void enter(S& state) {
    using OnEntry = typename Spec::template OnEntryOf<S>;
    if constexpr (!EXT_IS_SAME(OnEntry, void)) {
      using Action = typename OnEntry::Action;
      ResetIfThrows<States, S, isNothrowCall<Action>> resetOnThrow(states_);
      Call<Action>::call(data_, state);
      resetOnThrow.dismiss();
    }
  }

  // Fires the anonymous edges of S while S is final and they fire again.
  template<class S>
  void complete() {
    using Anonymous = typename EdgesOn<void>::template From<S>;
    if constexpr (!EXT_IS_SAME(Anonymous, EdgeIndices<>)) {
      NoEvent none;
      while (NodeOps<S>::isFinal(states_.template get<S>()) &&
             fireFirst(Anonymous{}, states_.template get<S>(), none) ==
                 Fired::Again) {
      }
    }
  }

  template<int... is, class S, class E>
  Fired fireFirst(EdgeIndices<is...>, S& source, E& event) {
    Fired fired = Fired::No;
    static_cast<void>(
        (((fired = fire<is>(source, event)) != Fired::No) || ...));
    return fired;
  }

  template<int i, class S, class E>
  Fired fire(S& source, E& event) {
    using Edge = EdgeAt<i>;
    using Target = typename Edge::Target;
    using Action = typename Edge::Action;
    constexpr bool isAnonymous = EXT_IS_SAME(E, NoEvent);
    if constexpr (!EXT_IS_SAME(typename Edge::Guard, Core::NoGuard)) {
      if (!Call<typename Edge::Guard>::call(data_, source, event))
        return Fired::No;
    }
    if constexpr (EXT_IS_SAME(Target, void)) {
      Call<Action>::call(data_, source, event);
      return Fired::Done;
    } else {
      exit(source);
      if constexpr (!EXT_IS_SAME(Action, Core::NoAction)) {
        ResetIfThrows<States, S, isNothrowCall<Action>> resetOnThrow(states_);
        Call<Action>::call(data_, source, event);
        resetOnThrow.dismiss();
      }
      enter(rebuild<Edge, S>(event));
      if constexpr (isAnonymous && EXT_IS_SAME(S, Target)) {
        return Fired::Again;
      } else {
        complete<Target>();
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
