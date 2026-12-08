#pragma once

#include "Lists.h"
#include "SMFront.h"
#include "Tuple.h"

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
                "State, StateExit, StateEntry, StateEntryExit!");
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

template<class F, class S, class En, DSL::StateEntry<F, S, En> st>
struct PackStateInTypeImpl<DSL::StateEntry<F, S, En>, st> {
  using type = TL::List<Value_t<En, st.on_entry>, F, S, Core::NoAction>;
  using value_type = type;
  static constexpr value_type value = type{};
};

template<class F, class S, class En, class Ex,
         DSL::StateEntryExit<F, S, En, Ex> st>
struct PackStateInTypeImpl<DSL::StateEntryExit<F, S, En, Ex>, st> {
  using type =
      TL::List<Value_t<En, st.on_entry>, F, S, Value_t<Ex, st.on_exit>>;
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

template<class Table>
struct ExtractTransitionData_t {
  static constexpr auto data = Table{}();

  template<auto x>
  struct IsState : DSL::isAnyState_t<std::remove_cv_t<decltype(x)>> {};

  template<auto x>
  struct IsEdge : DSL::isAnyEdge_t<std::remove_cv_t<decltype(x)>> {};

  static constexpr auto s_data = Filter<IsState, data>;
  static constexpr auto e_data = Filter<IsEdge, data>;
  using TFullList = TL::RemoveCVRec<std::remove_cv_t<decltype(data)>>;
  using TSList = TL::RemoveCVRec<std::remove_cv_t<decltype(s_data)>>;
  using TEList = TL::RemoveCVRec<std::remove_cv_t<decltype(e_data)>>;
  using TSEList = TL::fast::Merge2<TSList, TEList>;
  using TUnList = TL::fast::Diff<TFullList, TSEList>;

  static_assert(TL::fast::isEmpty<TUnList>,
                "Unsupported entry of transition table!");

  using EnExList = TL::fast::NoDuplicates<TL::fast::ConvertToList<
      TL::RemoveCVRec<Apply_t<PackStateInType_t, s_data>>>>;
  using EdgeList = TL::fast::NoDuplicates<TL::fast::ConvertToList<
      TL::RemoveCVRec<Apply_t<PackEdgeInType_t, e_data>>>>;
  using type = TL::List<EnExList, EdgeList>;
};

template<class Table>
using ExtractTransitionData = typename ExtractTransitionData_t<Table>::type;
//--------------------------------------------------------------------------------
// Access Transition Data: StateList, EdgeList
//--------------------------------------------------------------------------------

template<class Data>
using EnExList = TL::fast::At<Data, 0>;

template<class Data>
using EdgeList = TL::fast::At<Data, 1>;
//--------------------------------------------------------------------------------
// ExtractStates
//--------------------------------------------------------------------------------

namespace detail {
// TO DO
// implement propper checks
template<class Data, bool isCorrect = TL::fast::isList<Data>>
struct ExtractStatesImpl {
  static_assert(
      TL::fast::isList<Data>,
      "The argument of ExtractStates MUST be a list of transition data!");
};

template<class Data>
struct ExtractStatesImpl<Data, true> {
  using StList = EnExList<Data>;
  using EdgeList = EdgeList<Data>;
  using StStates =
      TL::fast::NoDuplicates<TL::fast::Map<DSL::StateOp::State, StList>>;
  using EdgeSources =
      TL::fast::NoDuplicates<TL::fast::Map<DSL::EdgeOp::Source, EdgeList>>;
  using EdgeTargets =
      TL::fast::NoDuplicates<TL::fast::Map<DSL::EdgeOp::Target, EdgeList>>;
  using type = TL::fast::NoDuplicates<
      TL::fast::Map<std::remove_cvref_t,
                    TL::fast::Merge<StStates, EdgeSources, EdgeTargets>>>;
};
} // namespace detail

template<class TList>
struct ExtractStates_t : detail::ExtractStatesImpl<std::remove_cv_t<TList>> {};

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
template<class TList, bool isCorrect = TL::fast::isList<TList>>
struct ExtractInitialStatesImpl {
  static_assert(TL::fast::isList<TList>,
                "The argument of ExtractInitialStates MUST "
                "be a list of transition data!");
};

template<class TList>
struct ExtractInitialStatesImpl<TList, true> {
  using StList = EnExList<TList>;
  using EdgeList = EdgeList<TList>;

  using InitStList = TL::fast::NoDuplicates<TL::fast::Map<
      DSL::StateOp::State,
      TL::fast::Filter<DSL::StateOp::Bind<Core::Initial>::template is_t,
                       StList>>>;

  using InitSourceList = TL::fast::NoDuplicates<TL::fast::Map<
      DSL::EdgeOp::Source,
      TL::fast::Filter<DSL::EdgeOp::Bind<Core::Initial>::template isSource_t,
                       EdgeList>>>;
  using InitTargetList = TL::fast::NoDuplicates<TL::fast::Map<
      DSL::EdgeOp::Target,
      TL::fast::Filter<DSL::EdgeOp::Bind<Core::Initial>::template isTarget_t,
                       EdgeList>>>;

  using type = TL::fast::NoDuplicates<
      TL::fast::Merge<InitStList, InitSourceList, InitTargetList>>;
};
} // namespace detail

template<class TList>
struct ExtractInitialStates_t
    : detail::ExtractInitialStatesImpl<std::remove_cv_t<TList>> {};

template<class TList>
using ExtractInitialStates = typename ExtractInitialStates_t<TList>::type;

template<class WList>
struct ExtractInitialStates_w : ExtractInitialStates_t<typename WList::type> {};

template<class WList>
using ExtractInitialStates_u = typename ExtractInitialStates_w<WList>::type;
//--------------------------------------------------------------------------------
// ExtractFinalStates
//--------------------------------------------------------------------------------

namespace detail {

template<class Data, bool isCorrect = TL::fast::isList<Data>>
struct ExtractFinalStatesImpl {
  static_assert(TL::fast::isList<Data>,
                "The argument of ExtractFinalStates MUST be a list of edges!");
};

template<class Data>
struct ExtractFinalStatesImpl<Data, true> {
  using StList = EnExList<Data>;
  using EdgeList = EdgeList<Data>;

  using FinStList = TL::fast::NoDuplicates<
      TL::fast::Map<
          DSL::StateOp::State,
          TL::fast::Filter<DSL::StateOp::Bind<Core::Final>::template is_t,
                           StList>>>;
  using FinSourceList = TL::fast::NoDuplicates<TL::fast::Map<
      DSL::EdgeOp::Source,
      TL::fast::Filter<DSL::EdgeOp::Bind<Core::Final>::template isSource_t,
                       EdgeList>>>;
  using FinTargetList = TL::fast::NoDuplicates<TL::fast::Map<
      DSL::EdgeOp::Target,
      TL::fast::Filter<DSL::EdgeOp::Bind<Core::Final>::template isTarget_t,
                       EdgeList>>>;
  using type = TL::fast::NoDuplicates<
      TL::fast::Merge<FinStList, FinSourceList, FinTargetList>>;
};
} // namespace detail

template<class Data>
struct ExtractFinalStates_t
    : detail::ExtractFinalStatesImpl<std::remove_cv_t<Data>> {};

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
template<class Edges, bool isCorrect = TL::fast::isList<Edges>>
struct ExtractEventsImpl {
  static_assert(TL::fast::isList<Edges>,
                "The argument of ExtractEvents MUST be a list of edges!");
};

template<class Edges>
struct ExtractEventsImpl<Edges, true> {
  using type = TL::fast::EraseAll<
      TL::fast::NoDuplicates<TL::fast::Map<
          std::remove_cvref_t, TL::fast::Map<DSL::EdgeOp::Event, Edges>>>,
      void>;
};
} // namespace detail
template<class Edges>
struct ExtractEvents_t : detail::ExtractEventsImpl<std::remove_cv_t<Edges>> {};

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
struct TrimEdge_t : TL::fast::Slice_t<Edge, EL::List<int, 0, 2, 3, 4, 5>> {};
template<class Edge>
using TrimEdge = typename TrimEdge_t<Edge>::type;

template<class Edges, bool isCorrect = TL::fast::isList<Edges>>
struct TrimEdgesImpl {
  static_assert(TL::fast::isList<Edges>,
                "The argument of TrimEdges MUST be a list of edges!");
};

template<class Edges>
struct TrimEdgesImpl<Edges, true> {
  using type = TL::fast::Map<TrimEdge, Edges>;
};
} // namespace detail

template<class Edges>
struct TrimEdges_t : detail::TrimEdgesImpl<std::remove_cv_t<Edges>> {};

template<class Edges>
using TrimEdges = typename TrimEdges_t<Edges>::type;

template<class WEdges>
struct TrimEdges_w : TrimEdges_t<typename WEdges::type> {};

template<class WEdges>
using TrimEdges_u = typename TrimEdges_w<WEdges>::type;
//--------------------------------------------------------------------------------
// ExtractEntryExit
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class States,
         bool isCorrect = TL::fast::isList<TList> && TL::fast::isList<States>>
struct ExtractEntryExitImpl {};

template<class EnExList, class States>
struct ExtractEntryExitImpl<EnExList, States, true> {
  template<class Node>
  using IsOnEntryNonTrivial =
      Logic::Not_w<DSL::StateOp::isOnEntryTrivial_t<Node>>;
  template<class St>
  using OnEntryList = TL::fast::NoDuplicates<TL::fast::Map<
      DSL::StateOp::OnEntryW,
      TL::fast::Filter<
          IsOnEntryNonTrivial,
          TL::fast::Filter<DSL::StateOp::Bind<St>::template isSame_t,
                           EnExList>>>>;
  // using Empty = TL::EmptyLike<EnExList>;
  // using LNoAction = TL::MakeLike<Empty, Core::NoAction>;
  using OnEntryActions = TL::fast::Map<OnEntryList, States>;

  template<class St>
  using IsOnExitNonTrivial = Logic::Not_w<DSL::StateOp::isOnExitTrivial_t<St>>;
  template<class St>
  using OnExitList = TL::fast::NoDuplicates<TL::fast::Map<
      DSL::StateOp::OnExitW,
      TL::fast::Filter<
          IsOnExitNonTrivial,
          TL::fast::Filter<DSL::StateOp::Bind<St>::template isSame_t,
                           EnExList>>>>;
  using OnExitActions = TL::fast::Map<OnExitList, States>;

  template<class List>
  using AddTrivialAction =
      Logic::IfElse_u<TL::fast::isEmpty<List>, Values::Type_t<Core::NoAction>,
                      TL::fast::Front_t<List>>;
  using OnEntryActionList = TL::fast::Map<AddTrivialAction, OnEntryActions>;
  using OnExitActionList = TL::fast::Map<AddTrivialAction, OnExitActions>;
  using type = TL::fast::Map<
      TL::fast::Join,
      TL::fast::ZipSame<TL::fast::ZipSame<OnEntryActionList, States>,
                        TL::fast::Map<TL::List, OnExitActionList>>>;
};
} // namespace detail

template<class TList, class States>
struct ExtractEntryExit_t
    : detail::ExtractEntryExitImpl<std::remove_cv_t<TList>,
                                   std::remove_cv_t<States>> {};

template<class TList, class States>
using ExtractEntryExit = typename ExtractEntryExit_t<TList, States>::type;

template<class WList, class WStates>
struct ExtractEntryExit_w
    : ExtractEntryExit_t<typename WList::type, typename WStates::type> {};

template<class WList, class WStates>
using ExtractEntryExit_u = typename ExtractEntryExit_w<WList, WStates>::type;
//--------------------------------------------------------------------------------
// CheckEntryExit
//--------------------------------------------------------------------------------

namespace detail {
template<class OnEntryActions, class OnExitActions>
struct EntryExitCount {
  static constexpr bool isOneOnEntry = TL::fast::Size<OnEntryActions> <= 1;
  static constexpr bool isOneOnExit = TL::fast::Size<OnExitActions> <= 1;
  static constexpr bool isValid = isOneOnEntry && isOneOnExit;
};

template<class St, class OnEntryActions, class OnExitActions>
struct CheckEntryExitAt_t : EntryExitCount<OnEntryActions, OnExitActions> {
  using Base = EntryExitCount<OnEntryActions, OnExitActions>;
  static_assert(Base::isOneOnEntry,
                "A state MUST have at most one on_entry action!");
  static_assert(!Base::isOneOnEntry || Base::isOneOnExit,
                "A state MUST have at most one on_exit action!");
  using type = St;
};

template<class EnExList, class States>
struct EntryExitChecksImpl {
  using Lists = ExtractEntryExitImpl<EnExList, States>;
  template<class St>
  using OnEntryList = typename Lists::template OnEntryList<St>;
  template<class St>
  using OnExitList = typename Lists::template OnExitList<St>;

  template<class St>
  using isInvalid_t =
      Bool_t<!EntryExitCount<OnEntryList<St>, OnExitList<St>>::isValid>;
  template<class St>
  using Deferred = Values::Type_t<
      CheckEntryExitAt_t<St, OnEntryList<St>, OnExitList<St>>>;
  using type = TL::fast::Map<Deferred, TL::fast::Filter<isInvalid_t, States>>;
};
} // namespace detail

// The checks of the states with two on_entry or two on_exit actions, for
// Back::ReportFirstCheck; CheckEntryExitAt_t names the state.
template<class TList, class States>
struct EntryExitChecks_t
    : detail::EntryExitChecksImpl<std::remove_cv_t<TList>,
                                  std::remove_cv_t<States>> {};

template<class TList, class States>
using EntryExitChecks = typename EntryExitChecks_t<TList, States>::type;
} // namespace Convert
} // namespace SM
} // namespace ext
