#pragma once

#include "CascadeCall.h"
#include "Lists.h"
#include "SMCore.h"
#include "SMLogger.h"
#include "Signature.h"
#include "Tuple.h"

#include <cassert>
#include <variant>

namespace ext {
namespace SM {
//--------------------------------------------------------------------------------
// Aliases
//--------------------------------------------------------------------------------

using Logic::areSame2;
using Logic::areSame2_t;

using Logic::areSame;
using Logic::areSame_t;

using Logic::IfElse;
using Logic::IfElse_t;
using Logic::IfElse_u;
using Logic::IfElse_v;
using Logic::IfElse_w;

using Logic::Imply;
using Logic::Imply_t;
using Logic::Imply_u;
using Logic::Imply_w;

using Logic::And;
using Logic::And_t;
using Logic::And_u;
using Logic::And_w;

using Logic::Or;
using Logic::Or_t;
using Logic::Or_u;
using Logic::Or_w;

using Logic::False;

using Values::Bool_t;
using Values::Int_t;
using Values::Type_t;
using Values::Value_t;

using Logic::areEqualValues;
using Logic::areEqualValues_t;
using Logic::areEqualValues_u;
using Logic::areEqualValues_w;

namespace Back {
//--------------------------------------------------------------------------------
// areSimilar
//--------------------------------------------------------------------------------

// template<class T, class U>
// struct areSimilar_t
//     : areSame2_t<std::remove_cvref_t<T>, std::remove_cvref_t<U>> {};

// template<class T, class U>
// constexpr bool areSimilar = areSimilar_t<T, U>::value;

// template<class WT, class WU>
// struct areSimilar_w : areSimilar_t<typename WT::type, typename WU::type> {};

// template<class WT, class WU>
// constexpr bool areSimilar_u = areSimilar_w<WT, WU>::value;
//--------------------------------------------------------------------------------
// ContainsSimilar
//--------------------------------------------------------------------------------

// namespace detail {
// template<class TList, class T, bool isCorrect = TL::isList<TList>>
// struct ContainsSimilarImpl {
//   static_assert(TL::isList<TList>,
//                 "The first argument of ConainsSimilar MUST be a type list!");
// };

// template<class TList, class T>
// struct ContainsSimilarImpl<TList, T, true> {
//   template<class V>
//   struct Bind {
//     template<class U>
//     struct isSimilarToV : areSimilar_t<V, U> {};
//   };
//   using value_type = bool;
//   static constexpr value_type value =
//       TL::ifExists<Bind<T>::template isSimilarToV, TList>;
// };
// } // namespace detail

// template<class TList, class T>
// struct ContainsSimilar_t : detail::ContainsSimilarImpl<TList, T> {};

// template<class TList, class T>
// constexpr bool ContainsSimilar = ContainsSimilar_t<TList, T>::value;

// template<class WList, class WT>
// struct ContainsSimilar_w
//     : ContainsSimilar_t<typename WList::type, typename WT::type> {};

// template<class WList, class WT>
// constexpr bool ContainsSimilar_u = ContainsSimilar_w<WList, WT>::value;
//--------------------------------------------------------------------------------
// Access EnExList Node:
// OnEntry, State, OnExit
//--------------------------------------------------------------------------------

namespace StateOp {
template<class Node>
using OnEntryW = TL::At<Node, 0>;

template<class Node>
struct OnEntryW_t : Type_t<OnEntryW<Node>> {};

template<class WNode>
struct OnEntryW_w : OnEntryW_t<typename WNode::type> {};

template<class WNode>
using OnEntryW_u = typename OnEntryW_w<WNode>::type;

template<class Node>
using OnEntryType = typename OnEntryW<Node>::value_type;

template<class Node>
struct OnEntryType_t : Type_t<OnEntryType<Node>> {};

template<class Node>
constexpr auto OnEntry = OnEntryW<Node>::value;

template<class Node>
struct OnEntry_t : OnEntryW<Node> {};

template<class Node>
using State = TL::At<Node, 1>;

template<class Node>
struct State_t : Type_t<State<Node>> {};

template<class Node>
using OnExitW = TL::At<Node, 2>;

template<class Node>
struct OnExitW_t : Type_t<OnExitW<Node>> {};

template<class WNode>
struct OnExitW_w : OnExitW_t<typename WNode::type> {};

template<class WNode>
using OnExitW_u = typename OnExitW_w<WNode>::type;

template<class Node>
using OnExitType = typename OnExitW<Node>::value_type;

template<class Node>
struct OnExitType_t : Type_t<OnExitType<Node>> {};

template<class Node>
constexpr auto OnExit = OnExitW<Node>::value;

template<class Node>
struct OnExit_t : OnExitW<Node> {};

template<class T>
struct Bind {

  template<class Node>
  using isSame_t = Logic::areSame2_t<T, std::remove_cv_t<State<Node>>>;
  template<class Node>
  static constexpr bool isSame = isSame_t<Node>::value;

  // template<class Node>
  // using isSimilar_t = areSimilar_t<T, State<Node>>;
  // template<class Node>
  // static constexpr bool isSimilar = isSimilar_t<Node>::value;

  template<class Node>
  using Contains_t = TL::Contains_t<T, std::remove_cv_t<State<Node>>>;
  template<class Node>
  static constexpr bool Contains = Contains_t<Node>::value;

  // template<class Node>
  // using ContainsSimilar_t = Back::ContainsSimilar_t<T, State<Node>>;
  // template<class Node>
  // static constexpr bool ContainsSimilar = ContainsSimilar_t<Node>::value;
};
} // namespace StateOp
//--------------------------------------------------------------------------------
// Access Edge Node:
// Source, Event, Guard, Action, Target
//--------------------------------------------------------------------------------

namespace EdgeOp {
template<class Edge>
using Source = TL::At<Edge, 0>;

template<class Edge>
struct Source_t : Type_t<Source<Edge>> {};

template<class Edge>
using Event = TL::At<Edge, 1>;

template<class Edge>
struct Event_t : Type_t<Event<Edge>> {};

template<class Edge>
using GuardW = TL::At<Edge, 2>;

template<class Edge>
struct GuardW_t : Type_t<GuardW<Edge>> {};

template<class Edge>
using GuardType = typename GuardW<Edge>::value_type;

template<class Edge>
struct GuardType_t : Type_t<GuardType<Edge>> {};

template<class Edge>
constexpr auto Guard = GuardW<Edge>::value;

template<class Edge>
struct Guard_t : GuardW<Edge> {};

template<class Edge>
using ActionW = TL::At<Edge, 3>;

template<class Edge>
struct ActionW_t : Type_t<ActionW<Edge>> {};

template<class Edge>
using ActionType = typename ActionW<Edge>::value_type;

template<class Edge>
struct ActionType_t : Type_t<ActionType<Edge>> {};

template<class Edge>
constexpr auto Action = ActionW<Edge>::value;

template<class Edge>
struct Action_t : ActionW<Edge> {};

template<class Edge>
using Target =
    IfElse<areSame2<TL::At<Edge, 4>, void>, Source<Edge>, TL::At<Edge, 4>>;

template<class Edge>
struct Target_t : Type_t<Target<Edge>> {};

template<class Edge>
struct isInternal_t : areSame2_t<TL::At<Edge, 4>, void> {};

template<class Edge>
constexpr bool isInternal = isInternal_t<Edge>::value;

template<class Edge>
constexpr bool isAnonymous = areSame2<Event<Edge>, void>;

template<class Edge>
struct isAnonymous_t : Bool_t<isAnonymous<Edge>> {};

template<class Edge>
struct isLoop_t : areSame2_t<Source<Edge>, Target<Edge>> {};

template<class Edge>
constexpr bool isLoop = isLoop_t<Edge>::value;

template<class T>
struct Bind {
  template<class Edge>
  using isSourceSame_t = Logic::areSame2_t<T, std::remove_cv_t<Source<Edge>>>;
  template<class Edge>
  static constexpr bool isSourceSame = isSourceSame_t<Edge>::value;

  // template<class Edge>
  // using isSourceSimilar_t = areSimilar_t<T, Source<Edge>>;
  // template<class Edge>
  // static constexpr bool isSourceSimilar = isSourceSimilar_t<Edge>::value;

  template<class Edge>
  using isTargetSame_t = Logic::areSame2_t<T, std::remove_cv_t<Target<Edge>>>;
  template<class Edge>
  static constexpr bool isTargetSame = isTargetSame_t<Edge>::value;

  // template<class Edge>
  // using isTargetSimilar_t = areSimilar_t<T, Target<Edge>>;
  // template<class Edge>
  // static constexpr bool isTargetSimilar = isTargetSimilar_t<Edge>::value;

  template<class Edge>
  using isEventSame_t = Logic::areSame2_t<T, std::remove_cv_t<Event<Edge>>>;
  template<class Edge>
  static constexpr bool isEventSame = isEventSame_t<Edge>::value;

  // template<class Edge>
  // using isEventSimilar_t = areSimilar_t<T, Source<Edge>>;
  // template<class Edge>
  // static constexpr bool isEventSimilar = isEventSimilar_t<Edge>::value;
};
} // namespace EdgeOp
//--------------------------------------------------------------------------------
// isEnEx, isEnExList
//--------------------------------------------------------------------------------

namespace detail {
template<class EnExList>
struct isEnExImpl {
  using IsList = TL::fast::isList_t<EnExList>;
  using IsCorrectSize = areEqualValues_w<TL::fast::Size_t<EnExList>, Int_t<3>>;
  using IsOnEntryCorrect =
      And_w<Values::isValue_t<StateOp::OnEntryW<EnExList>>,
            Fun::hasUniqueCallSignature_w<StateOp::OnEntryType_t<EnExList>>>;
  using IsOnExitCorrect =
      And_w<Values::isValue_t<StateOp::OnExitW<EnExList>>,
            Fun::hasUniqueCallSignature_w<StateOp::OnExitType_t<EnExList>>>;
  using IsCorrect =
      And_w<IsList, IsCorrectSize, IsOnEntryCorrect, IsOnExitCorrect>;
  using value_type = bool;
  static constexpr value_type value = IsCorrect::value;
};
} // namespace detail

template<class EnExList>
struct isEnEx_t : detail::isEnExImpl<std::remove_cv_t<EnExList>> {};

template<class EnExList>
constexpr bool isEnEx = isEnEx_t<EnExList>::value;

template<class WEnExList>
struct isEnEx_w : isEnEx_t<typename WEnExList::type> {};

template<class WEnExList>
constexpr bool isEnEx_u = isEnEx_w<WEnExList>::value;

template<class TList>
struct isEnExList_t : TL::ifAll_t<isEnEx_t, TList> {};

template<class TList>
constexpr bool isEnExList = isEnExList_t<TList>::value;

template<class WList>
struct isEnExList_w : isEnExList_t<typename WList::type> {};

template<class WList>
constexpr bool isEnExList_u = isEnExList_w<WList>::value;
//--------------------------------------------------------------------------------
// isEdge, isEdgeList
//--------------------------------------------------------------------------------

namespace detail {
template<class Edge>
struct isEdgeImpl {
  using IsList = TL::fast::isList_t<Edge>;
  using IsCorrectSize = areEqualValues_w<TL::fast::Size_t<Edge>, Int_t<5>>;
  using IsGuardCorrect =
      And_w<Values::isValue_t<EdgeOp::GuardW<Edge>>,
            Fun::hasUniqueCallSignature_w<EdgeOp::GuardType_t<Edge>>>;
  using IsActionCorrect =
      And_w<Values::isValue_t<EdgeOp::ActionW<Edge>>,
            Fun::hasUniqueCallSignature_w<EdgeOp::ActionType_t<Edge>>>;
  using IsCorrect =
      And_w<IsList, IsCorrectSize, IsGuardCorrect, IsActionCorrect>;
  using value_type = bool;
  static constexpr value_type value = IsCorrect::value;
};
} // namespace detail

template<class Edge>
struct isEdge_t : detail::isEdgeImpl<std::remove_cv_t<Edge>> {};

template<class Edge>
constexpr bool isEdge = isEdge_t<Edge>::value;

template<class WEdge>
struct isEdge_w : isEdge_t<typename WEdge::type> {};

template<class WEdge>
constexpr bool isEdge_u = isEdge_w<WEdge>::value;

template<class TList>
struct isEdgeList_t : And_w<TL::isList_t<TList>, TL::ifAll_t<isEdge_t, TList>> {
};

template<class TList>
constexpr bool isEdgeList = isEdgeList_t<TList>::value;

template<class WList>
struct isEdgeList_w : isEdgeList_t<typename WList::type> {};

template<class WList>
constexpr bool isEdgeList_u = isEdgeList_w<WList>::value;
//--------------------------------------------------------------------------------
// ExtractStates
//--------------------------------------------------------------------------------

namespace detail {
template<class Edges, class StatesEnEx,
         bool isCorrect = (isEdgeList<Edges> && isEnExList<StatesEnEx>)>
struct ExtractStatesImpl {
  static_assert(isEdgeList<Edges>,
                "The first argument of ExtractStates MUST be an edge list!");
  static_assert(isEnExList<StatesEnEx>,
                "The second argument of ExtractStates MUST be a list of states "
                "with entry/exit actions!");
};

template<class Edges, class StatesEnEx>
struct ExtractStatesImpl<Edges, StatesEnEx, true> {
  using States = TL::fast::Map<StateOp::State, StatesEnEx>;
  using Sources = TL::fast::Map<EdgeOp::Source, Edges>;
  using Targets = TL::fast::Map<EdgeOp::Target, Edges>;
  using type = TL::fast::NoDuplicates<TL::fast::Map<
      std::remove_cvref_t, TL::fast::Merge<States, Sources, Targets>>>;
};
} // namespace detail

template<class Edges, class StatesEnEx>
struct ExtractStates_t
    : detail::ExtractStatesImpl<std::remove_cv_t<Edges>,
                                std::remove_cv_t<StatesEnEx>> {};

template<class Edges, class StatesEnEx>
using ExtractStates = typename ExtractStates_t<Edges, StatesEnEx>::type;

template<class WEdges, class WStatesEnEx>
struct ExtractStates_w
    : ExtractStates_t<typename WEdges::type, typename WStatesEnEx::type> {};

template<class WEdges, class WStatesEnEx>
using ExtractStates_u = typename ExtractStates_w<WEdges, WStatesEnEx>::type;
//--------------------------------------------------------------------------------
// ExtractEvents
//--------------------------------------------------------------------------------

namespace detail {
template<class Edges, bool isCorrect = isEdgeList<Edges>>
struct ExtractEventsImpl {
  static_assert(isEdgeList<Edges>,
                "The argument of ExtractEvents MUST be an edge list!");
};

template<class Edges>
struct ExtractEventsImpl<Edges, true> {
  using type = TL::fast::NoDuplicates<TL::fast::Map<
      std::remove_cvref_t, TL::fast::Map<EdgeOp::template Event, Edges>>>;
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
// EdgesFrom,
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class State, bool isCorrect = isEdgeList<TList>>
struct EdgesFromImpl {
  static_assert(isEdgeList<TList>,
                "The first argument of EdgesFrom MUST be an edge list!");
};

template<class TList, class State>
struct EdgesFromImpl<TList, State, true> {
  using type =
      TL::fast::Filter<EdgeOp::Bind<State>::template isSourceSame_t, TList>;
};
} // namespace detail

template<class TList, class State>
struct EdgesFrom_t : detail::EdgesFromImpl<std::remove_cv_t<TList>,
                                           std::remove_cvref_t<State>> {};

template<class TList, class State>
using EdgesFrom = typename EdgesFrom_t<TList, State>::type;

template<class WList, class WState>
struct EdgesFrom_w : EdgesFrom_t<typename WList::type, typename WState::type> {
};

template<class WList, class WState>
using EdgesFrom_u = typename EdgesFrom_w<WList, WState>::type;
//--------------------------------------------------------------------------------
// EdgesBy
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class Event, bool isCorrect = isEdgeList<TList>>
struct EdgesByImpl {
  static_assert(isEdgeList<TList>,
                "The first argument of EdgesBy MUST be an edge list!");
};

template<class TList, class Event>
struct EdgesByImpl<TList, Event, true> {
  using type =
      TL::fast::Filter<EdgeOp::Bind<Event>::template isEventSame_t, TList>;
};
} // namespace detail

template<class TList, class Event>
struct EdgesBy_t
    : detail::EdgesByImpl<std::remove_cv_t<TList>, std::remove_cvref_t<Event>> {
};

template<class TList, class Event>
using EdgesBy = typename EdgesBy_t<TList, Event>::type;

template<class WList, class WEvent>
struct EdgesBy_w : EdgesBy_t<typename WList::type, typename WEvent::type> {};

template<class WList, class WEvent>
using EdgesBy_u = typename EdgesBy_w<WList, WEvent>::type;
//--------------------------------------------------------------------------------
// EdgesFromBy
//--------------------------------------------------------------------------------

template<class TList, class State, class Event>
struct EdgesFromBy_t : EdgesBy_t<EdgesFrom<TList, State>, Event> {};

template<class TList, class State, class Event>
using EdgesFromBy = typename EdgesFromBy_t<TList, State, Event>::type;

template<class WList, class WState, class WEvent>
struct EdgesFromBy_w
    : EdgesFromBy_t<typename WList::type, typename WState::type,
                    typename WEvent::type> {};

template<class WList, class WState, class WEvent>
using EdgesFromBy_u = typename EdgesFromBy_w<WList, WState, WEvent>::type;
//--------------------------------------------------------------------------------
// ExtractReachable
//--------------------------------------------------------------------------------

namespace detail {
template<class Edges, class States, class Current,
         class Visited = TL::fast::EmptyLike<Edges>,
         bool isCorrect =
             (isEdgeList<Edges> && TL::fast::isList<States> &&
              TL::fast::isList<Current> && TL::fast::isList<Visited>)>
struct ExtractReachableImpl;
} // namespace detail

template<class Edges, class States, class Initial>
struct ExtractReachable_t
    : detail::ExtractReachableImpl<std::remove_cv_t<Edges>,
                                   std::remove_cv_t<States>,
                                   std::remove_cv_t<Initial>> {};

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
      isEdgeList<Edges>,
      "The first argument of ExtractReachable MUST be a list of edges!");
  static_assert(
      TL::fast::isList<States>,
      "The second argument of ExtractReachable MUST be a list of states!");
  static_assert(
      TL::fast::isList<Current>,
      "The third argument of ExtractReachable MUST be a list of states!");
};

template<class Edges, class States, class Current, class Visited>
struct ExtractReachableImpl<Edges, States, Current, Visited, true> {

  template<class T>
  struct FindNewNeighbours_t {
    using EdgesFromT = EdgesFrom<Edges, T>;
    using NeighboursOfT =
        TL::fast::NoDuplicates<TL::fast::Map<EdgeOp::Target, EdgesFromT>>;
    using NewNeighboursOfT = TL::fast::Diff<NeighboursOfT, Visited>;
    using type = NewNeighboursOfT;
  };

  template<class T>
  using FindNewNeighbours = typename FindNewNeighbours_t<T>::type;

  using Next = TL::fast::NoDuplicates<
      TL::fast::Join<TL::fast::Map<FindNewNeighbours, Current>>>;
  using NVisited = TL::fast::NoDuplicates<TL::fast::Merge2<Current, Visited>>;

  using type = Logic::IfElse_u<
      TL::fast::isEmpty<Next>, Type_t<NVisited>,
      ExtractReachableImpl<Edges, States, Next, NVisited, true>>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// IdleState, IdleEnEx
//--------------------------------------------------------------------------------

struct IdleState {};

using IdleEnEx = TL::List<Core::NoAction, IdleState, Core::NoAction>;
//--------------------------------------------------------------------------------
// ExtractOnEntryTypes, ExtractOnExitTypes
//--------------------------------------------------------------------------------

template<class StatesEnEx>
struct ExtractOnEntryTypes_t
    : TL::fast::NoDuplicates_t<TL::Map<StateOp::OnEntryType, StatesEnEx>> {};

template<class StatesEnEx>
using ExtractOnEntryTypes = typename ExtractOnEntryTypes_t<StatesEnEx>::type;

template<class WStatesEnEx>
struct ExtractOnEntryTypes_w
    : ExtractOnEntryTypes_t<typename WStatesEnEx::type> {};

template<class WStatesEnEx>
using ExtractOnEntryTypes_u = typename ExtractOnEntryTypes_w<WStatesEnEx>::type;

template<class StatesEnEx>
struct ExtractOnExitTypes_t
    : TL::fast::NoDuplicates_t<TL::Map<StateOp::OnExitType, StatesEnEx>> {};

template<class StatesEnEx>
using ExtractOnExitTypes = typename ExtractOnExitTypes_t<StatesEnEx>::type;

template<class WStatesEnEx>
struct ExtractOnExitTypes_w : ExtractOnExitTypes_t<typename WStatesEnEx::type> {
};

template<class WStatesEnEx>
using ExtractOnExitTypes_u = typename ExtractOnExitTypes_w<WStatesEnEx>::type;
//--------------------------------------------------------------------------------
// ExtractGuardTypes, ExtractActionTypes
//--------------------------------------------------------------------------------

template<class Edges>
struct ExtractGuardTypes_t
    : TL::fast::NoDuplicates_t<TL::Map<EdgeOp::GuardType, Edges>> {};

template<class Edges>
using ExtractGuardTypes = typename ExtractGuardTypes_t<Edges>::type;

template<class WEdges>
struct ExtractGuardTypes_w : ExtractGuardTypes_t<typename WEdges::type> {};

template<class WEdges>
using ExtractGuardTypes_u = typename ExtractGuardTypes_w<WEdges>::type;

template<class Edges>
struct ExtractActionTypes_t
    : TL::fast::NoDuplicates_t<TL::Map<EdgeOp::ActionType, Edges>> {};

template<class Edges>
using ExtractActionTypes = typename ExtractActionTypes_t<Edges>::type;

template<class WEdges>
struct ExtractActionTypes_w : ExtractActionTypes_t<typename WEdges::type> {};

template<class WEdges>
using ExtractActionTypes_u = typename ExtractActionTypes_w<WEdges>::type;
//--------------------------------------------------------------------------------
// ExtractGuardArgs, ExtractActionArgs, ExtractOnEntryArgs, ExtractOnExitArgs
//--------------------------------------------------------------------------------

namespace detail {
template<class FList>
struct ExtractArgs_t : TL::fast::NoDuplicates_t<
                           TL::fast::Join<TL::fast::Map<Fun::ArgsOf, FList>>> {
};

template<class FList>
using ExtractArgs = typename ExtractArgs_t<FList>::type;
} // namespace detail

template<class Edges>
struct ExtractGuardArgs_t
    : detail::ExtractArgs_t<ExtractGuardTypes<std::remove_cv_t<Edges>>> {};

template<class Edges>
using ExtractGuardArgs = typename ExtractGuardArgs_t<Edges>::type;

template<class WEdges>
struct ExtractGuardArgs_w : ExtractGuardArgs_t<typename WEdges::type> {};

template<class WEdges>
using ExtractGuardArgs_u = typename ExtractGuardArgs_w<WEdges>::type;

template<class Edges>
struct ExtractActionArgs_t
    : detail::ExtractArgs_t<ExtractActionTypes<std::remove_cv_t<Edges>>> {};

template<class Edges>
using ExtractActionArgs = typename ExtractActionArgs_t<Edges>::type;

template<class WEdges>
struct ExtractActionArgs_w : ExtractActionArgs_t<typename WEdges::type> {};

template<class WEdges>
using ExtractActionArgs_u = typename ExtractActionArgs_w<WEdges>::type;

template<class Edges>
struct ExtractOnEntryArgs_t
    : detail::ExtractArgs_t<ExtractOnEntryTypes<std::remove_cv_t<Edges>>> {};

template<class Edges>
using ExtractOnEntryArgs = typename ExtractOnEntryArgs_t<Edges>::type;

template<class WEdges>
struct ExtractOnEntryArgs_w : ExtractOnEntryArgs_t<typename WEdges::type> {};

template<class WEdges>
using ExtractOnEntryArgs_u = typename ExtractOnEntryArgs_w<WEdges>::type;

template<class Edges>
struct ExtractOnExitArgs_t
    : detail::ExtractArgs_t<ExtractOnExitTypes<std::remove_cv_t<Edges>>> {};

template<class Edges>
using ExtractOnExitArgs = typename ExtractOnExitArgs_t<Edges>::type;

template<class WEdges>
struct ExtractOnExitArgs_w : ExtractOnExitArgs_t<typename WEdges::type> {};

template<class WEdges>
using ExtractOnExitArgs_u = typename ExtractOnExitArgs_w<WEdges>::type;
//--------------------------------------------------------------------------------
// ExtractAllArgs
//--------------------------------------------------------------------------------

template<class Edges, class StatesEnEx>
struct ExtractAllArgs_t {
  using GuardTypeList = ExtractGuardTypes<Edges>;
  using ActionTypeList = ExtractActionTypes<Edges>;
  using OnEntryTypeList = ExtractOnEntryTypes<StatesEnEx>;
  using OnExitTypeList = ExtractOnExitTypes<StatesEnEx>;
  using FList = TL::fast::Merge<GuardTypeList, ActionTypeList, OnEntryTypeList,
                                OnExitTypeList>;
  using type = detail::ExtractArgs<FList>;
};

template<class Edges, class StatesEnEx>
using ExtractAllArgs = typename ExtractAllArgs_t<Edges, StatesEnEx>::type;

template<class WEdges, class WStatesEnEx>
struct ExtractAllArgs_w
    : ExtractAllArgs_t<typename WEdges::type, typename WStatesEnEx::type> {};

template<class WEdges, class WStatesEnEx>
using ExtractAllArgs_u = typename ExtractAllArgs_w<WEdges, WStatesEnEx>::type;
//--------------------------------------------------------------------------------
// ExtractArgRefs
//--------------------------------------------------------------------------------

namespace detail {
template<class TList>
struct MakeNonConstLRef_t {
  using NoCVRefList = TL::fast::Map<std::remove_cvref_t, TList>;
  using RefList = TL::fast::Map<std::add_lvalue_reference_t, NoCVRefList>;
  using type = TL::fast::NoDuplicates<RefList>;
};

template<class TList>
using MakeNonConstLRef = typename MakeNonConstLRef_t<TList>::type;
} // namespace detail

template<class Edges, class StatesEnEx>
struct ExtractAllArgRefs_t
    : detail::MakeNonConstLRef_t<ExtractAllArgs<std::remove_cv_t<Edges>,
                                                std::remove_cv_t<StatesEnEx>>> {
};

template<class Edges, class StatesEnEx>
using ExtractAllArgRefs = typename ExtractAllArgRefs_t<Edges, StatesEnEx>::type;

template<class WEdges, class WStatesEnEx>
struct ExtractAllArgRefs_w
    : ExtractAllArgRefs_t<typename WEdges::type, typename WStatesEnEx::type> {};

template<class WEdges, class WStatesEnEx>
using ExtractAllArgRefs_u =
    typename ExtractAllArgRefs_w<WEdges, WStatesEnEx>::type;
//--------------------------------------------------------------------------------
// ExtractDependencies
//--------------------------------------------------------------------------------

namespace detail {

template<class Edges, class EnExList,
         bool isCorrect =
             (TL::fast::isList<Edges> && TL::fast::isList<EnExList>)>
struct ExtractDependenciesImpl {};

template<class Edges, class EnExList>
struct ExtractDependenciesImpl<Edges, EnExList, true> {
  using Args = ExtractAllArgs<Edges, EnExList>;
  using List = TL::fast::NoDuplicates<TL::fast::Map<std::remove_cvref_t, Args>>;
  using States = ExtractStates<Edges, EnExList>;
  using Events = ExtractEvents<Edges>;
  using SEList = TL::fast::Merge2<States, Events>;
  using Dependencies = TL::fast::Diff<List, SEList>;
  using type = TL::fast::Convert<Dependencies, Values::Tuple>;
};
} // namespace detail

template<class Edges, class EnExList>
struct ExtractDependencies_t
    : detail::ExtractDependenciesImpl<std::remove_cv_t<Edges>,
                                      std::remove_cv_t<EnExList>> {};

template<class Edges, class EnExList>
using ExtractDependencies =
    typename ExtractDependencies_t<Edges, EnExList>::type;

template<class WEdges, class WEnExList>
struct ExtractDependencies_w
    : ExtractDependencies_t<typename WEdges::type, typename WEnExList::type> {};

template<class WEdges, class WEnExList>
using ExtractDependencies_u =
    typename ExtractDependencies_w<WEdges, WEnExList>::type;
//--------------------------------------------------------------------------------
// RemoveSimilarTo, RemoveSimilarFrom
//--------------------------------------------------------------------------------

// template<class ArgList, class State>
// struct RemoveSimilarTo_t {
//   template<class T>
//   using IsSimilarToState = areSimilar_t<T, State>;
//   using type = TL::EraseAllIf<IsSimilarToState, ArgList>;
// };

// template<class ArgList, class State>
// using RemoveSimilarTo = typename RemoveSimilarTo_t<ArgList, State>::type;

// template<class WArgList, class WState>
// struct RemoveSimilarTo_w
//     : RemoveSimilarTo_t<typename WArgList::type, typename WState::type> {};

// template<class WArgList, class WState>
// using RemoveSimilarTo_u = typename RemoveSimilarTo_w<WArgList, WState>::type;

// template<class ArgList, class SList>
// struct RemoveSimilarFrom_t {
//   template<class T>
//   using ContainsSimilar = ContainsSimilar_t<SList, T>;
//   using type = TL::EraseAllIf<ContainsSimilar, ArgList>;
// };

// template<class ArgList, class SList>
// using RemoveSimilarFrom = typename RemoveSimilarFrom_t<ArgList, SList>::type;

// template<class WArgList, class WSList>
// struct RemoveSimilarFrom_w
//     : RemoveSimilarFrom_t<typename WArgList::type, typename WSList::type> {};

// template<class WArgList, class WSList>
// using RemoveSimilarFrom_u =
//     typename RemoveSimilarFrom_w<WArgList, WSList>::type;
//--------------------------------------------------------------------------------
// Force Transition
//--------------------------------------------------------------------------------

namespace detail {
template<class AState, class Source, class Target, class EnExList, class Log>
struct ForceTransitionImpl;
} // namespace detail

template<class AState, class Source, class Target, class EnExList, class Log>
constexpr auto ForceTransition = detail::ForceTransitionImpl<
    std::remove_cv_t<AState>, std::remove_cv_t<Source>,
    std::remove_cv_t<Target>, std::remove_cv_t<EnExList>,
    std::remove_cv_t<Log>>::value;

template<class AState, class Source, class Target, class EnExList>
using ForceTransitionDepList = typename detail::ForceTransitionImpl<
    std::remove_cv_t<AState>, std::remove_cv_t<Source>,
    std::remove_cv_t<Target>, std::remove_cv_t<EnExList>,
    std::remove_cv_t<Logger::Silent>>::DepList;

namespace detail {
template<class AState, class Source, class Target, class SourceNode,
         class TargetNode, class ArgList, class Log>
struct ForceTransitionUnPack {
  static_assert(False<AState>, "Internal Error of EdgeTransition!");
};

template<class AState, class Source, class Target, class SourceNode,
         class TargetNode, class... Args, template<class...> class List,
         class Log>
struct ForceTransitionUnPack<AState, Source, Target, SourceNode, TargetNode,
                             List<Args&...>, Log> {
  static_assert(areSame2<Source, std::remove_cvref_t<Source>>,
                "Not normalized Source!");
  static_assert(areSame2<Target, std::remove_cvref_t<Target>>,
                "Not normalized Target!");
  static constexpr auto on_exit = StateOp::OnExit<SourceNode>;
  static constexpr auto on_entry = StateOp::OnEntry<TargetNode>;

  using BLog = Log::Base;
  using NLog = Log::Next;

  static void exit_source(Source& source, Args&... args) {
    NLog() << "Exiting: " << Values::type_t<Source> << " Params: ";
    BLog().template printCommaSplit<Args&...>() << '\n';
    Fun::auto_call<on_exit>(source, args...);
  }

  static void enter_target(Target& target, Args&... args) {
    NLog() << "Entering: " << Values::type_t<Target> << " Params: ";
    BLog().template printCommaSplit<Args&...>() << '\n';
    Fun::auto_call<on_entry>(target, args...);
  }

  static bool exec(AState& current, Target& target, Args&... args) {
    assert(std::get_if<Source>(&current));
    Source& source = *std::get_if<Source>(&current);
    Log() << "Force: " << Values::type_t<Source> << " -> "
          << Values::type_t<Target> << '\n';
    exit_source(source, args...);
    enter_target(target, args...);
    // Assigning to the existing state keeps it in place if the move throws.
    if constexpr (areSame2<Source, Target> && std::is_move_assignable_v<Target>)
      source = std::move(target);
    else
      current.template emplace<Target>(std::move(target));
    return true;
  }
};

template<class AState, class Source, class Target, class EnExList, class Log>
struct ForceTransitionImpl {
  static_assert(areSame2<Source, std::remove_cvref_t<Source>>,
                "Not normalized Source!");
  static_assert(areSame2<Target, std::remove_cvref_t<Target>>,
                "Not normalized Target!");
  using SourceNode = TL::fast::Front<
      TL::fast::Filter<StateOp::Bind<Source>::template isSame_t, EnExList>>;
  using TargetNode = TL::fast::Front<
      TL::fast::Filter<StateOp::Bind<Target>::template isSame_t, EnExList>>;

  using ExitArgs = Fun::ArgsOf<StateOp::OnExitType<SourceNode>>;
  using EntryArgs = Fun::ArgsOf<StateOp::OnEntryType<TargetNode>>;
  using Args = TL::fast::NoDuplicates<TL::fast::Merge2<ExitArgs, EntryArgs>>;

  using Refs = MakeNonConstLRef<Args>;
  using RefsNoStates = TL::fast::Diff<Refs, TL::List<Source&, Target&>>;
  using DepList = TL::fast::Map<std::remove_cvref_t, RefsNoStates>;

  static constexpr auto value =
      ForceTransitionUnPack<AState, Source, Target, SourceNode, TargetNode,
                            RefsNoStates, Log>::exec;
  using value_type = Values::TypeOf<value>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Edge Transition
//--------------------------------------------------------------------------------

namespace detail {
template<class AState, class Edge, class ArgList, class SourceExit,
         class TargetEntry, class Log>
struct EdgeTransitionImpl;
} // namespace detail

template<class AState, class Edge, class ArgList, class SourceExit,
         class TargetEntry, class Log>
struct EdgeTransition_t
    : detail::EdgeTransitionImpl<
          std::remove_cv_t<AState>, std::remove_cv_t<Edge>,
          std::remove_cv_t<ArgList>, std::remove_cv_t<SourceExit>,
          std::remove_cv_t<TargetEntry>, std::remove_cv_t<Log>> {};

template<class AState, class Edge, class ArgList, class SourceExit,
         class TargetEntry, class Log>
constexpr auto EdgeTransition =
    EdgeTransition_t<std::remove_cv_t<AState>, std::remove_cv_t<Edge>,
                     std::remove_cv_t<ArgList>, std::remove_cv_t<SourceExit>,
                     std::remove_cv_t<TargetEntry>,
                     std::remove_cv_t<Log>>::value;

namespace detail {
template<class AState, class Edge, class ArgList, class SourceExit,
         class TargetEntry, class Log>
struct EdgeTransitionUnPack {
  static_assert(False<AState>, "Internall Error of EdgeTransition!");
};

template<class AState, class Edge, class... Args, template<class...> class List,
         class SourceExit, class TargetEntry, class Log>
struct EdgeTransitionUnPack<AState, Edge, List<Args&...>, SourceExit,
                            TargetEntry, Log> {
  using Source = EdgeOp::Source<Edge>;
  using Target = EdgeOp::Target<Edge>;
  using Event = EdgeOp::Event<Edge>;
  static_assert(areSame2<Source, std::remove_cvref_t<Source>>,
                "Not normalized Source!");
  static_assert(areSame2<Target, std::remove_cvref_t<Target>>,
                "Not normalized Target!");
  static_assert(areSame2<Event, std::remove_cvref_t<Event>>,
                "Not normalized Event!");
  using GuardType = EdgeOp::GuardType<Edge>;
  static constexpr auto guard = EdgeOp::Guard<Edge>;
  using ActionType = EdgeOp::ActionType<Edge>;
  static constexpr auto action = EdgeOp::Action<Edge>;

  static constexpr auto on_exit = SourceExit::value;
  static constexpr auto on_entry = TargetEntry::value;
  static constexpr bool isInternal = EdgeOp::isInternal<Edge>;
  static constexpr bool isLoop = EdgeOp::isLoop<Edge>;

  using BLog = Log::Base;
  using NLog = Log::Next;

  template<template<class...> class TList1, class... Args1>
  static void printList(TList1<Args1...>) {
    BLog() << "[";
    BLog().template printCommaSplit<Args1...>();
    BLog() << "]";
  }

  static bool check_guard(Source& source, Args&... args) {
    bool res = Fun::auto_call<guard>(source, args...);
    NLog() << "guard(" << Values::type_t<Source&>;
    if constexpr (sizeof...(Args) != 0) {
      BLog() << ", ";
      BLog().template printCommaSplit<Args&...>();
    }
    BLog() << ") -> " << res << '\n';
    return res;
  }

  static void exit_source(Source& source, Args&... args) {
    NLog() << "Exiting: " << Values::type_t<Source> << " Params: ";
    BLog().template printCommaSplit<Args&...>() << '\n';
    Fun::auto_call<on_exit>(source, args...);
  }

  static void do_action(Source& source, Target& target, Args&... args) {
    NLog() << "action: " << Values::type_t<Source> << " -> "
           << Values::type_t<Target> << " Params: ";
    if constexpr (sizeof...(Args) != 0) {
      BLog().template printCommaSplit<Args&...>();
    }
    BLog() << "\n";
    Fun::auto_call<action>(source, target, args...);
  }

  static void do_inter_action(Source& source, Args&... args) {
    NLog() << "action: " << Values::type_t<Source> << " -> "
           << Values::type_t<Source> << " Params: ";
    if constexpr (sizeof...(Args) != 0) {
      BLog().template printCommaSplit<Args&...>();
    }
    BLog() << "\n";
    Fun::auto_call<action>(source, args...);
  }

  static void enter_target(Target& target, Args&... args) {
    NLog() << "Entering: " << Values::type_t<Target> << " Params: ";
    BLog().template printCommaSplit<Args&...>() << '\n';
    Fun::auto_call<on_entry>(target, args...);
  }

  static bool exec(AState& current, Args&... args) {
    assert(std::get_if<Source>(&current));
    Source& source = *std::get_if<Source>(&current);
    Log() << "Try: " << Values::type_t<Source> << " -> "
          << Values::type_t<Target> << '\n';
    if (!check_guard(source, args...))
      return false;
    if constexpr (isLoop && !isInternal) {
      // TO DO
      // need to allow same type arguments, but make a policy for them
      exit_source(source, args...);
      do_inter_action(source, args...);
      enter_target(source, args...);
    } else if constexpr (isInternal) {
      do_inter_action(source, args...);
    } else {
      Target target{};
      exit_source(source, args...);
      do_action(source, target, args...);
      enter_target(target, args...);
      current.template emplace<Target>(std::move(target));
    }
    return true;
  }
};

template<class AState, class Edge, class ArgList, class SourceExit,
         class TargetEntry, class Log>
struct EdgeTransitionImpl {
  static constexpr auto value =
      EdgeTransitionUnPack<AState, Edge, ArgList, SourceExit, TargetEntry,
                           Log>::exec;
  using value_type = Values::TypeOf<value>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Transition from State
//--------------------------------------------------------------------------------

namespace detail {
template<class AState, class Source, class Event, class Edges,
         class AStatesEnEx, class Log, class EventArg = Event>
struct TransitionFromImpl;
} // namespace detail

template<class AState, class Source, class Event, class Edges, class StatesEnEx,
         class Log, class EventArg = Event>
constexpr auto TransitionFrom = detail::TransitionFromImpl<
    std::remove_cv_t<AState>, std::remove_cv_t<Source>, std::remove_cv_t<Event>,
    std::remove_cv_t<Edges>, std::remove_cv_t<StatesEnEx>,
    std::remove_cv_t<Log>, EventArg>::value;

template<class AState, class Source, class Event, class Edges, class StatesEnEx>
using TransitionFromDepList = typename detail::TransitionFromImpl<
    std::remove_cv_t<AState>, std::remove_cv_t<Source>, std::remove_cv_t<Event>,
    std::remove_cv_t<Edges>, std::remove_cv_t<StatesEnEx>,
    std::remove_cv_t<Logger::Silent>>::DepList;

namespace detail {
template<class AState, class Source, class ArgList, class EdgesOut,
         class EnExList, class Log>
struct TransitionFromUnPack {
  static_assert(False<AState>, "Internal error of TransitionFrom!");
};

template<class AState, class Source, template<class...> class TList,
         class... Args, class EdgesOut, class EnExList, class Log>
struct TransitionFromUnPack<AState, Source, TList<Args&...>, EdgesOut, EnExList,
                            Log> {
  using NLog = Log::Next;
  using BLog = Log::Base;

  using ArgList = TList<Args&...>;

  using EdgeSourceEnExList =
      TL::fast::Filter<StateOp::Bind<Source>::template isSame_t, EnExList>;
  using SourceExit = StateOp::OnExitW<TL::fast::Front<EdgeSourceEnExList>>;

  template<class Edge>
  using EdgeTargetEnExList =
      TL::fast::Filter<StateOp::Bind<EdgeOp::Target<Edge>>::template isSame_t,
                       EnExList>;
  template<class Edge>
  using TargetEntry =
      StateOp::OnEntryW<TL::fast::Front<EdgeTargetEnExList<Edge>>>;
  template<class Edge>
  using EdgeTransitionT = EdgeTransition_t<AState, Edge, ArgList, SourceExit,
                                           TargetEntry<Edge>, NLog>;

  using FListT = TL::fast::Map<EdgeTransitionT, EdgesOut>;
  using FList = AL::fast::FromTList<FListT>;
  using TargetList = TL::fast::Map<EdgeOp::template Target, EdgesOut>;

  template<template<class...> class TList1, class... Args1>
  static void printList(TList1<Args1...>) {
    BLog() << "[";
    BLog().template printCommaSplit<Args1...>();
    BLog() << "]";
  }

  static bool exec(AState& current, Args&... args) {
    Log() << "Transition(" << TL::fast::Size<TargetList> << "): "
          << Values::type_t<Source> << " -> ";
    printList(TargetList{});
    BLog() << '\n';
    return Fun::cascade_call<FList>(current, args...) != -1;
  }
};

template<class EventArg, class Refs>
struct PushFrontEventRef_t
    : TL::fast::PushFront1_t<
          EventArg&,
          TL::fast::EraseAll<Refs, std::remove_const_t<EventArg>&>> {};

template<class AState, class Source, class Event, class Edges, class StatesEnEx,
         class Log, class EventArg>
struct TransitionFromImpl {
  static_assert(areSame2<Event, std::remove_cvref_t<Event>>,
                "Not normalized Event!");
  static_assert(areSame2<Event, std::remove_const_t<EventArg>>,
                "The event argument MUST be the event or a const event!");
  using EdgesOut = EdgesFromBy<Edges, Source, Event>;
  using States = TL::fast::NoDuplicates<TL::fast::PushFront1<
      Source, ExtractStates<EdgesOut, TL::fast::EmptyLike<EdgesOut>>>>;
  using EnExFromList =
      TL::fast::Filter<StateOp::Bind<States>::template Contains_t, StatesEnEx>;

  using Args = ExtractAllArgs<EdgesOut, EnExFromList>;
  using Refs = MakeNonConstLRef<Args>;
  using RefsNoStates = TL::fast::Diff<Refs, MakeNonConstLRef<States>>;
  static constexpr bool isAnonymous = areSame2<Event, void>;

  using ArgList = IfElse_u<isAnonymous, Type_t<RefsNoStates>,
                           PushFrontEventRef_t<EventArg, RefsNoStates>>;
  using DepList =
      TL::fast::EraseAll<TL::fast::Map<std::remove_cvref_t, RefsNoStates>,
                         Event>;

  static constexpr auto value =
      TransitionFromUnPack<AState, Source, ArgList, EdgesOut, EnExFromList,
                           Log>::exec;
  using value_type = Values::TypeOf<value>;
};
} // namespace detail
//--------------------------------------------------------------------------------
// isDAG
//--------------------------------------------------------------------------------

namespace detail {

template<class Edges, class S, class Visited = TL::fast::EmptyLike<Edges>>
struct hasNoCycleFrom_t {
  static constexpr bool isSVisited = TL::fast::Contains<Visited, S>;

  template<class S1, class Visited1>
  struct hasNoCycleFromNonVis_t {
    using EdgesFromS = EdgesFrom<Edges, S1>;
    using Visited2 = TL::fast::Append<Visited1, S1>;
    template<class Edge>
    using hasNoCycleAfter_t =
        hasNoCycleFrom_t<Edges, EdgeOp::Target<Edge>, Visited2>;
    using value_type = bool;
    static constexpr value_type value =
        TL::fast::ifAll<hasNoCycleAfter_t, EdgesFromS>;
  };

  using value_type = bool;
  static constexpr value_type value =
      IfElse_v<isSVisited, Bool_t<false>, hasNoCycleFromNonVis_t<S, Visited>>;
};

template<class Edges, class S>
constexpr bool hasNoCycleFrom =
    hasNoCycleFrom_t<std::remove_cv_t<Edges>, std::remove_cv_t<S>>::value;

template<class Edges, bool isCorrect = isEdgeList<Edges>>
struct isDAGImpl {
  static_assert(isEdgeList<Edges>,
                "The argument of isDAG MUST be a list of edges!");
};

template<class Edges>
struct isDAGImpl<Edges, true> {
  using States = ExtractStates<Edges, TL::fast::EmptyLike<Edges>>;
  template<class S>
  using hasNoCycleFromT = hasNoCycleFrom_t<Edges, S>;

  using value_type = bool;
  static constexpr value_type value = TL::fast::ifAll<hasNoCycleFromT, States>;
};
} // namespace detail

template<class Edges>
struct isDAG_t : detail::isDAGImpl<std::remove_cv_t<Edges>> {};

template<class Edges>
constexpr bool isDAG = isDAG_t<Edges>::value;

template<class WEdges>
struct isDAG_w : isDAG_t<typename WEdges::type> {};

template<class WEdges>
constexpr bool isDAG_u = isDAG_w<WEdges>::value;
//--------------------------------------------------------------------------------
// CheckNoDeadEdges
//--------------------------------------------------------------------------------

namespace detail {
template<class Edge>
using SourceEvent = TL::List<EdgeOp::Source<Edge>, EdgeOp::Event<Edge>>;

template<class Edge>
struct isUnguarded_t : areSame2_t<EdgeOp::GuardW<Edge>, Core::NoGuard> {};

template<class Source, class Event, class EdgesAt>
struct CheckNoDeadEdgesAt_t {
  static_assert(
      TL::fast::CountIf<isUnguarded_t, TL::fast::PopBack<EdgesAt>> == 0,
      "Among the edges with the same source and event (or the anonymous "
      "edges of a source) only the last one MAY be without a guard: the "
      "edges after it are never tried!");
  using type = TL::List<Source, Event>;
};

template<class Edges, bool isCorrect = isEdgeList<Edges>>
struct CheckNoDeadEdgesImpl {
  static_assert(isEdgeList<Edges>,
                "The argument of CheckNoDeadEdges MUST be a list of edges!");
};

template<class Edges>
struct CheckNoDeadEdgesImpl<Edges, true> {
  using Keys = TL::fast::NoDuplicates<TL::fast::Map<SourceEvent, Edges>>;

  template<class Key>
  struct Bind {
    template<class Edge>
    using isAt_t = areSame2_t<Key, SourceEvent<Edge>>;
  };

  template<class Key>
  using CheckAt = typename CheckNoDeadEdgesAt_t<
      TL::fast::Front<Key>, TL::fast::Back<Key>,
      TL::fast::Filter<Bind<Key>::template isAt_t, Edges>>::type;

  using type = TL::fast::Map<CheckAt, Keys>;
};
} // namespace detail

// Fails inside CheckNoDeadEdgesAt_t, which names the source and the event.
template<class Edges>
struct CheckNoDeadEdges_t
    : detail::CheckNoDeadEdgesImpl<std::remove_cv_t<Edges>> {};

template<class Edges>
using CheckNoDeadEdges = typename CheckNoDeadEdges_t<Edges>::type;
//--------------------------------------------------------------------------------
// CheckEntryExitParams, DropInvalidEntryExit
//--------------------------------------------------------------------------------

enum class EntryExitKind { OnEntry, OnExit };

namespace detail {
template<class St, class Param, class States, class Events>
struct EntryExitParam {
  using P = std::remove_cvref_t<Param>;
  static constexpr bool isEvent = TL::fast::Contains<Events, P>;
  static constexpr bool isOtherState =
      !areSame2<St, P> && TL::fast::Contains<States, P>;
  static constexpr bool isValid = !isEvent && !isOtherState;
};

template<class St, class States, class Events>
struct EntryExitParamsOf {
  template<class Param>
  using isValid_t =
      Bool_t<EntryExitParam<St, Param, States, Events>::isValid>;

  template<class FW>
  static constexpr bool areValid =
      TL::fast::ifAll<isValid_t, Fun::ArgsOf<typename FW::value_type>>;
};

template<EntryExitKind kind, class St, class Param, class States,
         class Events>
struct CheckEntryExitParamAt_t {
  using Info = EntryExitParam<St, Param, States, Events>;
  using P = Info::P;
  static constexpr bool isOnEntry = kind == EntryExitKind::OnEntry;
  static constexpr bool isEvent = Info::isEvent;
  static constexpr bool isOtherState = Info::isOtherState;
  static_assert(!(isOnEntry && isEvent),
                "on_entry MUST NOT take an event: it gets only its own state "
                "and internal data!");
  static_assert(!(!isOnEntry && isEvent),
                "on_exit MUST NOT take an event: it gets only its own state "
                "and internal data!");
  static_assert(!(isOnEntry && isOtherState),
                "on_entry MUST NOT take another state: it gets only its own "
                "state and internal data!");
  static_assert(!(!isOnEntry && isOtherState),
                "on_exit MUST NOT take another state: it gets only its own "
                "state and internal data!");
  using type = P;
};

template<class EnExList, class States, class Events>
struct CheckEntryExitParamsImpl {
  template<EntryExitKind kind, class St>
  struct At {
    template<class Param>
    using Check = typename CheckEntryExitParamAt_t<kind, St, Param, States,
                                                   Events>::type;
  };

  template<class Node>
  using CheckNode = TL::fast::Merge2<
      TL::fast::Map<At<EntryExitKind::OnEntry, StateOp::State<Node>>::
                        template Check,
                    Fun::ArgsOf<StateOp::OnEntryType<Node>>>,
      TL::fast::Map<At<EntryExitKind::OnExit, StateOp::State<Node>>::
                        template Check,
                    Fun::ArgsOf<StateOp::OnExitType<Node>>>>;

  using type = TL::fast::Map<CheckNode, EnExList>;
};

template<class EnExList, class States, class Events>
struct DropInvalidEntryExitImpl {
  template<class Node>
  using ParamsOf = EntryExitParamsOf<StateOp::State<Node>, States, Events>;

  template<class Node>
  using ValidNode = TL::List<
      IfElse<ParamsOf<Node>::template areValid<StateOp::OnEntryW<Node>>,
             StateOp::OnEntryW<Node>, Core::NoAction>,
      StateOp::State<Node>,
      IfElse<ParamsOf<Node>::template areValid<StateOp::OnExitW<Node>>,
             StateOp::OnExitW<Node>, Core::NoAction>>;

  using type = TL::fast::Map<ValidNode, EnExList>;
};
} // namespace detail

// Fails inside CheckEntryExitParamAt_t, which names the state and the type.
template<class EnExList, class States, class Events>
using CheckEntryExitParams =
    typename detail::CheckEntryExitParamsImpl<EnExList, States, Events>::type;

// Replaces the entry/exit actions rejected by CheckEntryExitParams with
// Core::NoAction, so that a rejected action adds no further errors.
template<class EnExList, class States, class Events>
using DropInvalidEntryExit =
    typename detail::DropInvalidEntryExitImpl<EnExList, States, Events>::type;
//--------------------------------------------------------------------------------
// hasNoOutEdges
//--------------------------------------------------------------------------------

namespace detail {
template<class Edges, class F, bool isCorrect = isEdgeList<Edges>>
struct hasNoOutEdgesImpl {
  static_assert(isEdgeList<Edges>,
                "The first argument of hasNoOutEdges MUST be a list of edges!");
};

template<class Edges, class F>
struct hasNoOutEdgesImpl<Edges, F, true>
    : Bool_t<TL::fast::isEmpty<EdgesFrom<Edges, F>>> {};
} // namespace detail

template<class Edges, class F>
struct hasNoOutEdges_t
    : detail::hasNoOutEdgesImpl<std::remove_cv_t<Edges>, std::remove_cv_t<F>> {
};

template<class Edges, class F>
constexpr bool hasNoOutEdges = hasNoOutEdges_t<Edges, F>::value;

template<class WEdges, class WF>
struct hasNoOutEdges_w
    : hasNoOutEdges_t<typename WEdges::type, typename WF::type> {};

template<class WEdges, class WF>
constexpr bool hasNoOutEdges_u = hasNoOutEdges_w<WEdges, WF>::value;
//--------------------------------------------------------------------------------
// areFinalValid
//--------------------------------------------------------------------------------

namespace detail {
template<class Edges, class FList, bool isCorrect = isEdgeList<Edges>>
struct areFinalValidImpl {
  static_assert(isEdgeList<Edges>,
                "The first argument of areFinalValid MUST be a list of edges!");
};

template<class Edges, class FList>
struct areFinalValidImpl<Edges, FList, true> {
  template<class T>
  using hasNoOutEdges = hasNoOutEdges_t<Edges, T>;
  using value_type = bool;
  static constexpr value_type value = TL::fast::ifAll<hasNoOutEdges, FList>;
};
} // namespace detail

template<class Edges, class FList>
struct areFinalValid_t : detail::areFinalValidImpl<std::remove_cv_t<Edges>,
                                                   std::remove_cv_t<FList>> {};

template<class Edges, class FList>
constexpr bool areFinalValid = areFinalValid_t<Edges, FList>::value;

template<class WEdges, class WFList>
struct areFinalValid_w
    : areFinalValid_t<typename WEdges::type, typename WFList::type> {};

template<class WEdges, class WFList>
constexpr bool areFinalValid_u = areFinalValid_w<WEdges, WFList>::value;
} // namespace Back
} // namespace SM
} // namespace ext
