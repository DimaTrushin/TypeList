#pragma once

#include "Lists.h"
#include "SMFront.h"
#include "Tuple.h"

#include "Print.h"

namespace ext {
namespace SM {
//--------------------------------------------------------------------------------
// Aliases
//--------------------------------------------------------------------------------
using Values::Tuple;
//--------------------------------------------------------------------------------
// transition
//--------------------------------------------------------------------------------

template<class... Data>
constexpr Tuple<Data...> transition(Data... data) noexcept {
  using T = Tuple<Data...>;
  return T(data...);
}
namespace Convert {
//--------------------------------------------------------------------------------
// Aliases
//--------------------------------------------------------------------------------
using Values::Tuple;

using Logic::False;

using Values::Bool_t;
using Values::Value_t;

using Values::Apply;
using Values::Apply_t;

using Values::Filter;
using Values::Filter_t;
//--------------------------------------------------------------------------------
// Transformation of values to types
//--------------------------------------------------------------------------------

namespace detail {
template<class S, auto st>
struct PackStateInTypeImpl {
  static_assert(False<S>,
                "The argument of PackStateInType MUST be a state from DSL: "
                "State, StateExit, StateEnter, StateEnterExit!");
};

template<class F, class S, DSL::State<F, S> st>
struct PackStateInTypeImpl<DSL::State<F, S>, st> {
  using type = TL::List<Core::NoAction, F, S, Core::NoAction>;
  using value_type = type;
  static constexpr value_type value = type{};
};

template<class F, class S, class Ex, DSL::StateExit<F, S, Ex> st>
struct PackStateInTypeImpl<DSL::StateExit<F, S, Ex>, st> {
  using type = TL::List<Core::NoAction, F, S, Value_t<Ex, st.on_exit>>;
  using value_type = type;
  static constexpr value_type value = type{};
};

template<class F, class S, class En, DSL::StateEnter<F, S, En> st>
struct PackStateInTypeImpl<DSL::StateEnter<F, S, En>, st> {
  using type = TL::List<Value_t<En, st.on_enter>, F, S, Core::NoAction>;
  using value_type = type;
  static constexpr value_type value = type{};
};

template<class F, class S, class En, class Ex,
         DSL::StateEnterExit<F, S, En, Ex> st>
struct PackStateInTypeImpl<DSL::StateEnterExit<F, S, En, Ex>, st> {
  using type =
      TL::List<Value_t<En, st.on_enter>, F, S, Value_t<Ex, st.on_exit>>;
  using value_type = type;
  static constexpr value_type value = type{};
};
} // namespace detail

template<auto st>
struct PackStateInType_t
    : detail::PackStateInTypeImpl<std::remove_cv_t<decltype(st)>, st> {};

template<auto st>
using PackStateInType = typename PackStateInType_t<st>::type;

namespace detail {
template<class E, auto edge>
struct PackEdgeInTypeImpl {
  static_assert(False<E>,
                "The argument of PackInType MUST be and Edge or InternalEdge!");
};

template<class F, class S, class E, class G, class A, class D, class S1,
         DSL::Edge<F, S, E, G, A, D, S1> edge>
struct PackEdgeInTypeImpl<DSL::Edge<F, S, E, G, A, D, S1>, edge> {
  using type =
      TL::List<F, S, E, Value_t<G, edge.guard>, Value_t<A, edge.action>, D, S1>;
  using value_type = type;
  static constexpr value_type value = type{};
};

template<class F, class S, class E, class G, class A,
         DSL::InternalEdge<F, S, E, G, A> edge>
struct PackEdgeInTypeImpl<DSL::InternalEdge<F, S, E, G, A>, edge> {
  using type = TL::List<F, S, E, Value_t<G, edge.guard>,
                        Value_t<A, edge.action>, void, void>;
  using value_type = type;
  static constexpr value_type value = type{};
};
} // namespace detail

template<auto edge>
struct PackEdgeInType_t
    : detail::PackEdgeInTypeImpl<std::remove_cv_t<decltype(edge)>, edge> {};

template<auto edge>
using PackEdgeInType = typename PackEdgeInType_t<edge>::type;
//--------------------------------------------------------------------------------
// ExtractTransitionData
//--------------------------------------------------------------------------------

// TO DO
// maybe it should be moved to Front-to-Back section
template<class Table>
struct ExtractTransitionData_t {
  static constexpr auto data = Table{}();

  template<auto x>
  struct IsState : DSL::isAnyState_t<std::remove_cv_t<decltype(x)>> {};

  template<auto x>
  struct IsEdge : DSL::isAnyEdge_t<std::remove_cv_t<decltype(x)>> {};

  static constexpr auto s_data = Filter<IsState, data>;
  static constexpr auto e_data = Filter<IsEdge, data>;
  using StateList =
      TL::ConvertToList<TL::RemoveCVRec<Apply_t<PackStateInType_t, s_data>>>;
  using EdgeList =
      TL::ConvertToList<TL::RemoveCVRec<Apply_t<PackEdgeInType_t, e_data>>>;
  using type = TL::List<StateList, EdgeList>;
};

template<class Table>
using ExtractTransitionData = typename ExtractTransitionData_t<Table>::type;
//--------------------------------------------------------------------------------
// Access Transition Data: StateList, EdgeList
//--------------------------------------------------------------------------------

template<class Data>
using StateList = TL::At<Data, 0>;

template<class Data>
using EdgeList = TL::At<Data, 1>;

template<class TList, bool isCorrect = TL::isList<TList>>
struct ExtractStatesImpl {
  static_assert(
      TL::isList<TList>,
      "The argument of ExtractStates MUST be a list of transition data!");
};
//--------------------------------------------------------------------------------
// ExtractStates
//--------------------------------------------------------------------------------

namespace detail {
// TO DO
// implement propper checks
template<class Data, bool isCorrect = TL::isList<Data>>
struct ExtractStatesImpl {
  static_assert(
      TL::isList<Data>,
      "The argument of ExtractStates MUST be a list of transition data!");
};

template<class Data>
struct ExtractStatesImpl<Data, true> {
  using StList = StateList<Data>;
  using EdgeList = EdgeList<Data>;
  using StStates = TL::NoDuplicates<TL::Map<DSL::StateOp::State, StList>>;
  using EdgeSources = TL::NoDuplicates<TL::Map<DSL::EdgeOp::Source, EdgeList>>;
  using EdgeTargets =
      TL::EraseAll<TL::NoDuplicates<TL::Map<DSL::EdgeOp::Target, EdgeList>>,
                   void>;
  using type = TL::NoDuplicates<TL::Merge<StStates, EdgeSources, EdgeTargets>>;
};
} // namespace detail

template<class TList>
struct ExtractStates_t : detail::ExtractStatesImpl<TList> {};

template<class TList>
using ExtractStates = typename ExtractStates_t<TList>::type;

template<class WList>
struct ExtractStates_w : ExtractStates_t<typename WList::type> {};

template<class WList>
using ExtractStates_u = typename ExtractStates_w<WList>::type;
//--------------------------------------------------------------------------------
// ExtractInitialStates
//--------------------------------------------------------------------------------

namespace detail {
// TO DO
// implement propper checks
template<class TList, bool isCorrect = TL::isList<TList>>
struct ExtractInitialStatesImpl {
  static_assert(TL::isList<TList>, "The argument of ExtractInitialStates MUST "
                                   "be a list of transition data!");
};

template<class TList>
struct ExtractInitialStatesImpl<TList, true> {
  using StList = StateList<TList>;
  using EdgeList = EdgeList<TList>;

  using InitStList = TL::NoDuplicates<TL::Map<
      DSL::StateOp::State,
      TL::Filter<DSL::StateOp::Bind<Core::Initial>::template is_t, StList>>>;

  using InitSourceList = TL::NoDuplicates<
      TL::Map<DSL::EdgeOp::Source,
              TL::Filter<DSL::EdgeOp::Bind<Core::Initial>::template isSource_t,
                         EdgeList>>>;
  using InitTargetList = TL::NoDuplicates<
      TL::Map<DSL::EdgeOp::Target,
              TL::Filter<DSL::EdgeOp::Bind<Core::Initial>::template isTarget_t,
                         EdgeList>>>;

  using type =
      TL::NoDuplicates<TL::Merge<InitStList, InitSourceList, InitTargetList>>;
};
} // namespace detail

template<class TList>
struct ExtractInitialStates_t : detail::ExtractInitialStatesImpl<TList> {};

template<class TList>
using ExtractInitialStates = typename ExtractInitialStates_t<TList>::type;

template<class WList>
struct ExtractInitialStates_w : ExtractInitialStates_t<typename WList::type> {};

template<class WList>
using ExtractInitialStates_u = typename ExtractInitialStates_w<WList>::type;
//--------------------------------------------------------------------------------
// ExtractReachable
//--------------------------------------------------------------------------------

namespace detail {
// TO DO
// implement propper checks
template<class Edges, class States, class Current,
         class Visited = TL::EmptyLike<Edges>,
         bool isCorrect = TL::isList<Edges>&& TL::isList<States>&&
             TL::isList<Current>&& TL::isList<Visited>>
struct ExtractReachableImpl;
} // namespace detail

template<class Edges, class States, class Initial>
struct ExtractReachable_t
    : detail::ExtractReachableImpl<Edges, States, Initial> {};

template<class Edges, class States, class Initial>
using ExtractReachable =
    typename ExtractReachable_t<Edges, States, Initial>::type;

template<class WEdges, class WStates, class WInitial>
struct ExtractReachable_w
    : ExtractReachable_t<typename WEdges::type, typename WStates::type,
                         typename WInitial::type> {};

template<class WEdges, class WStates, class WInitial>
using ExtractReachable_u =
    typename ExtractReachable_w<WEdges, WStates, WInitial>::type;

namespace detail {

template<class Edges, class States, class Current, class Visited,
         bool isCorrect>
struct ExtractReachableImpl {
  static_assert(
      TL::isList<Edges>,
      "The first argument of ExtractReachable MUST be a list of edges!");
  static_assert(
      TL::isList<States>,
      "The second argument of ExtractReachable MUST be a list of states!");
  static_assert(
      TL::isList<Current>,
      "The third argument of ExtractReachable MUST be a list of states!");
};

template<class Edges, class States, class Current, class Visited>
struct ExtractReachableImpl<Edges, States, Current, Visited, true> {

  template<class T>
  struct FindNewNeighbours_t {
    using EdgesFromT =
        TL::Filter<DSL::StateOp::Bind<T>::template isSame_t, Edges>;
    using NeighboursOfT =
        TL::NoDuplicates<TL::Map<DSL::EdgeOp::Target, EdgesFromT>>;
    using NewNeighboursOfT = TL::Diff<NeighboursOfT, Visited>;
    using type = NewNeighboursOfT;
  };
  template<class T>
  using FindNewNeighbours = typename FindNewNeighbours_t<T>::type;

  using Next = TL::NoDuplicates<TL::Join<TL::Map<FindNewNeighbours, Current>>>;
  using NVisited = TL::NoDuplicates<TL::Merge2<Current, Visited>>;

  using type = Logic::IfElse_u<
      TL::isEmpty<Next>, Values::Type_t<NVisited>,
      ExtractReachableImpl<Edges, States, Next, NVisited, true>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// ExtractFinalStates
//--------------------------------------------------------------------------------

namespace detail {

template<class Data, bool isCorrect = TL::isList<Data>>
struct ExtractFinalStatesImpl {
  static_assert(TL::isList<Data>,
                "The argument of ExtractFinalStates MUST be a list of edges!");
};

template<class Data>
struct ExtractFinalStatesImpl<Data, true> {
  using StList = StateList<Data>;
  using EdgeList = EdgeList<Data>;

  using FinStList = TL::NoDuplicates<TL::Map<
      DSL::StateOp::State,
      TL::Filter<DSL::StateOp::Bind<Core::Final>::template is_t, StList>>>;
  using FinSourceList = TL::NoDuplicates<
      TL::Map<DSL::EdgeOp::Source,
              TL::Filter<DSL::EdgeOp::Bind<Core::Final>::template isSource_t,
                         EdgeList>>>;
  using FinTargetList = TL::NoDuplicates<
      TL::Map<DSL::EdgeOp::Target,
              TL::Filter<DSL::EdgeOp::Bind<Core::Final>::template isTarget_t,
                         EdgeList>>>;
  using type =
      TL::NoDuplicates<TL::Merge<FinStList, FinSourceList, FinTargetList>>;
};
} // namespace detail

template<class Data>
struct ExtractFinalStates_t : detail::ExtractFinalStatesImpl<Data> {};

template<class Data>
using ExtractFinalStates = typename ExtractFinalStates_t<Data>::type;

template<class WData>
struct ExtractFinalStates_w : ExtractFinalStates_t<typename WData::type> {};

template<class Data>
using ExtractFinalStates_u = typename ExtractFinalStates_w<Data>::type;
//--------------------------------------------------------------------------------
// ExtractEvents
//--------------------------------------------------------------------------------

namespace detail {
template<class Edges, bool isCorrect = TL::isList<Edges>>
struct ExtractEventsImpl {
  static_assert(TL::isList<Edges>,
                "The argument of ExtractEvents MUST be a list of edges!");
};

template<class Edges>
struct ExtractEventsImpl<Edges, true> {
  using type =
      TL::EraseAll<TL::NoDuplicates<TL::Map<DSL::EdgeOp::Event, Edges>>, void>;
};
} // namespace detail
template<class Edges>
struct ExtractEvents_t : detail::ExtractEventsImpl<Edges> {};

template<class Edges>
using ExtractEvents = typename ExtractEvents_t<Edges>::type;

template<class WEdges>
struct ExtractEvents_w : ExtractEvents_t<typename WEdges::type> {};

template<class WEdges>
using ExtractEvents_u = typename ExtractEvents_w<WEdges>::type;
//--------------------------------------------------------------------------------
// TrimEdges
//--------------------------------------------------------------------------------

namespace detail {
template<class Edge>
struct TrimEdge_t : TL::Slice_t<Edge, EL::List<int, 0, 2, 3, 4, 5>> {};
template<class Edge>
using TrimEdge = typename TrimEdge_t<Edge>::type;

template<class Edges, bool isCorrect = TL::isList<Edges>>
struct TrimEdgesImpl {
  static_assert(TL::isList<Edges>,
                "The argument of TrimEdges MUST be a list of edges!");
};

template<class Edges>
struct TrimEdgesImpl<Edges, true> {
  using type = TL::Map<TrimEdge, Edges>;
};
} // namespace detail

template<class Edges>
struct TrimEdges_t : detail::TrimEdgesImpl<Edges> {};

template<class Edges>
using TrimEdges = typename TrimEdges_t<Edges>::type;

template<class WEdges>
struct TrimEdges_w : TrimEdges_t<typename WEdges::type> {};

template<class WEdges>
using TrimEdges_u = typename TrimEdges_w<WEdges>::type;
//--------------------------------------------------------------------------------
// TransfromStates
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class States,
         bool isCorrect = TL::isList<TList>&& TL::isList<States>>
struct ExtractEnterExitImpl {};

template<class TList, class States>
struct ExtractEnterExitImpl<TList, States, true> {
  template<class St>
  using IsOnEnterNonTrivial =
      Logic::Not_w<DSL::StateOp::isOnEnterTrivial_t<St>>;

  template<class St>
  using OnEnterList = TL::NoDuplicates<
      TL::Map<DSL::StateOp::OnEnterW,
              TL::Filter<IsOnEnterNonTrivial,
                         TL::Filter<DSL::StateOp::Bind<St>::template isSame_t,
                                    TList>>>>;
  using OnEnterActions = TL::Map<OnEnterList, States>;

  template<class St>
  using IsOnExitNonTrivial = Logic::Not_w<DSL::StateOp::isOnExitTrivial_t<St>>;

  template<class St>
  using OnExitList = TL::NoDuplicates<
      TL::Map<DSL::StateOp::OnExitW,
              TL::Filter<IsOnExitNonTrivial,
                         TL::Filter<DSL::StateOp::Bind<St>::template isSame_t,
                                    TList>>>>;
  using OnExitActions = TL::Map<OnExitList, States>;

  template<class List>
  using AddTrivialAction =
      Logic::IfElse_u<TL::isEmpty<List>, TL::MakeLike_t<Core::NoAction, List>,
                      TL::Slice_t<List, EL::List<int, 0>>>;
  using OnEnterActionList = TL::Map<AddTrivialAction, OnEnterActions>;
  using OnExitActionList = TL::Map<AddTrivialAction, OnExitActions>;
  using type = TL::Map<TL::Join, TL::Zip<TL::Zip<OnEnterActionList, States>,
                                         TL::Map<TL::List, OnExitActionList>>>;
};
} // namespace detail

template<class TList, class States>
struct ExtractEnterExit_t : detail::ExtractEnterExitImpl<TList, States> {};

template<class TList, class States>
using ExtractEnterExit = typename ExtractEnterExit_t<TList, States>::type;

template<class WList, class WStates>
struct ExtractEnterExit_w
    : ExtractEnterExit_t<typename WList::type, typename WStates::type> {};

template<class WList, class WStates>
using TransfromStates_u = typename ExtractEnterExit_w<WList, WStates>::type;
} // namespace Convert
} // namespace SM
} // namespace ext