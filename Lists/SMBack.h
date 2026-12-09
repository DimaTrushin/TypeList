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
using OnEntryW = TL::fast::At<Node, 0>;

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
using State = TL::fast::At<Node, 1>;

template<class Node>
struct State_t : Type_t<State<Node>> {};

template<class Node>
using OnExitW = TL::fast::At<Node, 2>;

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
  using isSame_t = Bool_t<EXT_IS_SAME(T, std::remove_cv_t<State<Node>>)>;
  template<class Node>
  static constexpr bool isSame = isSame_t<Node>::value;

  // template<class Node>
  // using isSimilar_t = areSimilar_t<T, State<Node>>;
  // template<class Node>
  // static constexpr bool isSimilar = isSimilar_t<Node>::value;

  template<class Node>
  using Contains_t = TL::fast::Contains_t<T, std::remove_cv_t<State<Node>>>;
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
using Source = TL::fast::At<Edge, 0>;

template<class Edge>
struct Source_t : Type_t<Source<Edge>> {};

template<class Edge>
using Event = TL::fast::At<Edge, 1>;

template<class Edge>
struct Event_t : Type_t<Event<Edge>> {};

template<class Edge>
using GuardW = TL::fast::At<Edge, 2>;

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
using ActionW = TL::fast::At<Edge, 3>;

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
    IfElse<areSame2<TL::fast::At<Edge, 4>, void>, Source<Edge>,
           TL::fast::At<Edge, 4>>;

template<class Edge>
struct Target_t : Type_t<Target<Edge>> {};

template<class Edge>
struct isInternal_t : areSame2_t<TL::fast::At<Edge, 4>, void> {};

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

template<class Edge>
struct changesState_t : Bool_t<!isLoop<Edge>> {};

template<class T>
struct Bind {
  template<class Edge>
  using isSourceSame_t =
      Bool_t<EXT_IS_SAME(T, std::remove_cv_t<Source<Edge>>)>;
  template<class Edge>
  static constexpr bool isSourceSame = isSourceSame_t<Edge>::value;

  // template<class Edge>
  // using isSourceSimilar_t = areSimilar_t<T, Source<Edge>>;
  // template<class Edge>
  // static constexpr bool isSourceSimilar = isSourceSimilar_t<Edge>::value;

  template<class Edge>
  using isTargetSame_t =
      Bool_t<EXT_IS_SAME(T, std::remove_cv_t<Target<Edge>>)>;
  template<class Edge>
  static constexpr bool isTargetSame = isTargetSame_t<Edge>::value;

  // template<class Edge>
  // using isTargetSimilar_t = areSimilar_t<T, Target<Edge>>;
  // template<class Edge>
  // static constexpr bool isTargetSimilar = isTargetSimilar_t<Edge>::value;

  template<class Edge>
  using isEventSame_t =
      Bool_t<EXT_IS_SAME(T, std::remove_cv_t<Event<Edge>>)>;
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
    : TL::fast::NoDuplicates_t<
          TL::fast::Map<StateOp::OnEntryType, StatesEnEx>> {};

template<class StatesEnEx>
using ExtractOnEntryTypes = typename ExtractOnEntryTypes_t<StatesEnEx>::type;

template<class WStatesEnEx>
struct ExtractOnEntryTypes_w
    : ExtractOnEntryTypes_t<typename WStatesEnEx::type> {};

template<class WStatesEnEx>
using ExtractOnEntryTypes_u = typename ExtractOnEntryTypes_w<WStatesEnEx>::type;

template<class StatesEnEx>
struct ExtractOnExitTypes_t
    : TL::fast::NoDuplicates_t<
          TL::fast::Map<StateOp::OnExitType, StatesEnEx>> {};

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
    : TL::fast::NoDuplicates_t<TL::fast::Map<EdgeOp::GuardType, Edges>> {};

template<class Edges>
using ExtractGuardTypes = typename ExtractGuardTypes_t<Edges>::type;

template<class WEdges>
struct ExtractGuardTypes_w : ExtractGuardTypes_t<typename WEdges::type> {};

template<class WEdges>
using ExtractGuardTypes_u = typename ExtractGuardTypes_w<WEdges>::type;

template<class Edges>
struct ExtractActionTypes_t
    : TL::fast::NoDuplicates_t<TL::fast::Map<EdgeOp::ActionType, Edges>> {};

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
  using Dependencies =
      TL::fast::Filter<Core::isNotStateRef_t, TL::fast::Diff<List, SEList>>;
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
// invoke
//--------------------------------------------------------------------------------

namespace detail {
template<class FromData>
struct InvokeImpl;

template<template<class...> class List, class... Deps>
struct InvokeImpl<List<Deps...>> {
  template<auto f, class Data, class... Vals>
  static decltype(auto) call(Data& data, Vals&... vals) {
    return Fun::auto_call<f>(vals..., Values::Get<Deps>(data)...);
  }

  template<auto f, class... Vals>
  static constexpr bool isNothrowCall =
      Fun::isNothrowAutoCall<f, Vals&..., Deps&...>;
};

// The types of the internal data (with the element types DataList) that the
// parameters of f name.
template<auto f, class DataList>
using DataTakenBy = TL::fast::Intersect2<
    TL::fast::Map<std::remove_cvref_t, Fun::ArgsOf<decltype(f)>>, DataList>;
} // namespace detail

// Calls f with those of vals and of the internal data (the Tuple data with
// the element types DataList) that its parameters name by type.
template<auto f, class DataList, class Data, class... Vals>
decltype(auto) invoke(Data& data, Vals&... vals) {
  using Impl = detail::InvokeImpl<detail::DataTakenBy<f, DataList>>;
  return Impl::template call<f>(data, vals...);
}

// Whether invoke<f, DataList>(data, vals...) throws nothing.
template<auto f, class DataList, class... Vals>
struct isNothrowInvoke_t
    : Bool_t<detail::InvokeImpl<detail::DataTakenBy<f, DataList>>::
                 template isNothrowCall<f, Vals...>> {};
//--------------------------------------------------------------------------------
// Transitions
//--------------------------------------------------------------------------------

enum class Fired { No, Done, Reentered };

enum class MayThrow { No, Yes };

namespace detail {
// Puts the machine in Idle unless done() is called: the source has been
// left, so the state after a throwing action or on_entry is Idle.
template<class AState, MayThrow mayThrow>
class IdleOnThrow {
public:
  explicit IdleOnThrow(AState& current) noexcept : current_(current) {
  }
  IdleOnThrow(const IdleOnThrow&) = delete;
  IdleOnThrow& operator=(const IdleOnThrow&) = delete;
  ~IdleOnThrow() {
    if (!isDone_)
      current_.template emplace<IdleState>();
  }

  void done() noexcept {
    isDone_ = true;
  }

private:
  AState& current_;
  bool isDone_ = false;
};

template<class AState>
class IdleOnThrow<AState, MayThrow::No> {
public:
  explicit IdleOnThrow(AState&) noexcept {
  }
  IdleOnThrow(const IdleOnThrow&) = delete;
  IdleOnThrow& operator=(const IdleOnThrow&) = delete;

  void done() noexcept {
  }
};

template<class Steps, class EdgesOut>
struct FireFirst;

template<class Steps, template<class...> class List, class... EdgesOut>
struct FireFirst<Steps, List<EdgesOut...>> {
  template<class AState, class Data, class... Event>
  static Fired exec(AState& current, Data& data, Event&... event) {
    Fired fired = Fired::No;
    static_cast<void>(
        (((fired = Steps::template fire<EdgesOut>(current, data, event...)) !=
          Fired::No) ||
         ...));
    return fired;
  }
};
} // namespace detail

template<class Spec, class Log>
struct Transitions {
  using AState = Spec::AState;
  using Edges = Spec::Edges;
  using EnExListExt = Spec::EnExListExt;
  using Data = Spec::Data;
  using DataList = TL::fast::Convert<Data, TL::List>;

  using NodeStates = TL::fast::Map<StateOp::State, EnExListExt>;

  template<class State>
  using NodeOf =
      TL::fast::At<EnExListExt, TL::fast::IndexOfFirst<NodeStates, State>>;

  template<class State>
  static void enter(State& state, Data& data) {
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(Logger::Enter<State>{state});
    invoke<StateOp::OnEntry<NodeOf<State>>, DataList>(data, state);
  }

  template<class State>
  static void exit(State& state, Data& data) {
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(Logger::Exit<State>{state});
    invoke<StateOp::OnExit<NodeOf<State>>, DataList>(data, state);
  }

  template<class Event>
  using SourcesOf = TL::fast::NoDuplicates<
      TL::fast::Map<EdgeOp::Source, EdgesBy<Edges, Event>>>;

  template<class State>
  static constexpr bool isNothrowEntry =
      isNothrowInvoke_t<StateOp::OnEntry<NodeOf<State>>, DataList,
                        State>::value;

  template<class Node>
  struct isNothrowExit_t : isNothrowInvoke_t<StateOp::OnExit<Node>, DataList,
                                             StateOp::State<Node>> {};

  using areNothrowExits_t = TL::fast::ifAll_t<isNothrowExit_t, EnExListExt>;

  template<bool isNothrow>
  using IdleOnThrow =
      detail::IdleOnThrow<AState, isNothrow ? MayThrow::No : MayThrow::Yes>;

  // Fired::Reentered: a self-loop entered Source again and the caller runs
  // its anonymous edges.
  template<class Edge, class... Event>
  static Fired fire(AState& current, Data& data, Event&... event) {
    using Source = EdgeOp::Source<Edge>;
    using Target = EdgeOp::Target<Edge>;
    static constexpr auto guard = EdgeOp::Guard<Edge>;
    static constexpr auto action = EdgeOp::Action<Edge>;
    assert(std::get_if<Source>(&current));
    Source& source = *std::get_if<Source>(&current);
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(Logger::Try<Source, EdgeOp::Event<Edge>, Target>{});
    const bool isEnabled = invoke<guard, DataList>(data, source, event...);
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(isEnabled ? Logger::Guard::Passed
                                    : Logger::Guard::Rejected);
    if (!isEnabled)
      return Fired::No;
    if constexpr (EdgeOp::isInternal<Edge>) {
      if constexpr (Logger::isOn<Log>)
        Logger::notify<Log>(Logger::Action{});
      invoke<action, DataList>(data, source, event...);
      return Fired::Done;
    } else {
      Target target{};
      exit(source, data);
      if constexpr (Logger::isOn<Log>)
        Logger::notify<Log>(Logger::Action{});
      using isNothrowAction = IfElse<
          EdgeOp::isLoop<Edge>,
          isNothrowInvoke_t<action, DataList, From<Source>, To<Target>,
                            Event...>,
          isNothrowInvoke_t<action, DataList, Source, Target, Event...>>;
      IdleOnThrow<isNothrowAction::value && isNothrowEntry<Target>>
          idleOnThrow(current);
      if constexpr (EdgeOp::isLoop<Edge>) {
        From<Source> from{source};
        To<Target> to{target};
        invoke<action, DataList>(data, from, to, event...);
      } else {
        invoke<action, DataList>(data, source, target, event...);
      }
      enter(target, data);
      idleOnThrow.done();
      current.template emplace<Target>(std::move(target));
      if constexpr (EdgeOp::isLoop<Edge>) {
        return Fired::Reentered;
      } else {
        complete<Target>(current, data);
        return Fired::Done;
      }
    }
  }

  // Tries the edges from Source triggered by the event in table order.
  template<class Source, class Event>
  static bool process(AState& current, Data& data, Event& event) {
    using EdgesOut = EdgesFromBy<Edges, Source, std::remove_const_t<Event>>;
    const Fired fired =
        detail::FireFirst<Transitions, EdgesOut>::exec(current, data, event);
    if (fired == Fired::Reentered)
      complete<Source>(current, data);
    return fired != Fired::No;
  }

  // Runs the anonymous edges of State; called right after an entry into it.
  template<class State>
  static void complete(AState& current, Data& data) {
    using EdgesOut = EdgesFromBy<Edges, State, void>;
    while (detail::FireFirst<Transitions, EdgesOut>::exec(current, data) ==
           Fired::Reentered) {
    }
  }

  template<class Source, class Target>
  static void force(AState& current, Data& data, Target& target) {
    assert(std::get_if<Source>(&current));
    Source& source = *std::get_if<Source>(&current);
    if constexpr (Logger::isOn<Log>)
      Logger::notify<Log>(Logger::Force<Source, Target>{});
    exit(source, data);
    IdleOnThrow<isNothrowEntry<Target>> idleOnThrow(current);
    enter(target, data);
    idleOnThrow.done();
    current.template emplace<Target>(std::move(target));
  }
};
//--------------------------------------------------------------------------------
// StateOnCycle
//--------------------------------------------------------------------------------

namespace detail {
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

template<class Edges, class States, bool isCorrect = isEdgeList<Edges>>
struct StateOnCycleImpl {
  static_assert(isEdgeList<Edges>,
                "The first argument of StateOnCycle MUST be a list of edges!");
};

template<template<class...> class List, class States>
struct StateOnCycleImpl<List<>, States, true> : Type_t<TL::List<>> {};

template<template<class...> class List, class... Edges, class States>
struct StateOnCycleImpl<List<Edges...>, States, true> {
  template<class Edge>
  static constexpr int sourceOf =
      TL::fast::IndexOfFirst<States, std::remove_cvref_t<EdgeOp::Source<Edge>>>;
  template<class Edge>
  static constexpr int targetOf =
      TL::fast::IndexOfFirst<States, std::remove_cvref_t<EdgeOp::Target<Edge>>>;
  static constexpr int sources[] = {sourceOf<Edges>...};
  static constexpr int targets[] = {targetOf<Edges>...};

  using type = typename StateAt<
      States,
      stateOnCycle<TL::fast::Size<States>>(sources, targets)>::type;
};
} // namespace detail

// A state on a cycle of Edges as a list of one state, or an empty list if
// there is no cycle. States MUST contain the sources and targets of Edges.
template<class Edges, class States>
struct StateOnCycle_t
    : detail::StateOnCycleImpl<std::remove_cv_t<Edges>,
                               std::remove_cv_t<States>> {};

template<class Edges, class States>
using StateOnCycle = typename StateOnCycle_t<Edges, States>::type;
//--------------------------------------------------------------------------------
// ReportFirstCheck
//--------------------------------------------------------------------------------

// Deferred is a list of Type_t<Check> of the failed checks. Only the first
// Check is instantiated, so that several mistakes give one error.
template<class Deferred>
struct ReportFirstCheck : Type_t<TL::List<>> {};

template<template<class...> class List, class First, class... Rest>
struct ReportFirstCheck<List<First, Rest...>>
    : Type_t<TL::List<typename First::type::type>> {};
//--------------------------------------------------------------------------------
// DeadEdgeChecks
//--------------------------------------------------------------------------------

namespace detail {
template<class Edge>
using SourceEvent = TL::List<EdgeOp::Source<Edge>, EdgeOp::Event<Edge>>;

template<class Edge>
struct isUnguarded_t
    : Bool_t<EXT_IS_SAME(EdgeOp::GuardW<Edge>, Core::NoGuard)> {};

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

template<class Edges, bool isCorrect = isEdgeList<Edges>>
struct DeadEdgeChecksImpl {
  static_assert(isEdgeList<Edges>,
                "The argument of DeadEdgeChecks MUST be a list of edges!");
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

  using type = TL::List<Type_t<
      CheckNoDeadEdgesAt_t<TL::fast::Front<Key>, TL::fast::Back<Key>,
                           TL::fast::Filter<isAt_t, Edges>>>>;
};

template<class Edges>
struct DeadKeyCheck<Edges, -1> : Type_t<TL::List<>> {};

template<template<class...> class List, class... Edges>
struct DeadEdgeChecksImpl<List<Edges...>, true> {
  using Keys = TL::List<SourceEvent<Edges>...>;
  // Inert last elements: an array can not be empty.
  static constexpr int keys[] = {
      TL::fast::IndexOfFirst<Keys, SourceEvent<Edges>>..., -1};
  static constexpr EdgeGuard guards[] = {
      (isUnguarded_t<Edges>::value ? EdgeGuard::Absent
                                   : EdgeGuard::Present)...,
      EdgeGuard::Present};

  using type = typename DeadKeyCheck<List<Edges...>,
                                     firstDeadKey(keys, guards)>::type;
};
} // namespace detail

// The check of the first (source, event) pair with dead edges, for
// ReportFirstCheck; CheckNoDeadEdgesAt_t names the source and the event.
template<class Edges>
struct DeadEdgeChecks_t : detail::DeadEdgeChecksImpl<std::remove_cv_t<Edges>> {
};

template<class Edges>
using DeadEdgeChecks = typename DeadEdgeChecks_t<Edges>::type;
//--------------------------------------------------------------------------------
// EntryExitParamChecks, EdgeParamChecks
//--------------------------------------------------------------------------------

enum class EntryExitKind { OnEntry, OnExit };

enum class EdgeFunctionKind { Guard, Action };

// The first reason why a parameter of a user function is rejected.
enum class ParamFault {
  None,
  Event,
  OtherState,
  StateRef,
  MisplacedRef,
  OtherStateRef,
  SelfLoopState,
  // An unguarded anonymous self-loop is already rejected by the front end:
  // no message.
  RejectedLoop,
  ForeignState,
  ForeignEvent,
  Repeated,
  RvalueRef
};

namespace detail {
template<class P, class Params>
constexpr int decayedCount = 0;

template<class P, template<class...> class List, class... Params>
constexpr int decayedCount<P, List<Params...>> =
    (0 + ... + int(EXT_IS_SAME(P, std::remove_cvref_t<Params>)));

// The faults that any parameter of a user function may have.
template<class Param, class Params>
constexpr ParamFault commonFault =
    decayedCount<std::remove_cvref_t<Param>, Params> > 1
        ? ParamFault::Repeated
        : (std::is_rvalue_reference_v<Param> ? ParamFault::RvalueRef
                                             : ParamFault::None);

template<ParamFault fault>
struct CheckCommonParam_t {
  static constexpr bool isRepeated = fault == ParamFault::Repeated;
  static constexpr bool isRvalueRef = fault == ParamFault::RvalueRef;
  static_assert(!isRepeated,
                "A guard, action, on_entry or on_exit MUST NOT take two "
                "parameters of the same type!");
  static_assert(!isRvalueRef,
                "A guard, action, on_entry or on_exit MUST NOT take an rvalue "
                "reference: take T&, const T& or T!");
};

enum class TableRole { None, State, Event, StateAndEvent };

// The faults take the role instead of the lists: every variable whose
// template arguments hold the lists costs time in proportion to the table.
template<class States, class Events, class P>
struct TableRoleOf_t
    : Value_t<TableRole,
              TL::fast::Contains_t<States, P>::value
                  ? (TL::fast::Contains_t<Events, P>::value
                         ? TableRole::StateAndEvent
                         : TableRole::State)
                  : (TL::fast::Contains_t<Events, P>::value
                         ? TableRole::Event
                         : TableRole::None)> {};

template<TableRole role>
constexpr bool isStateRole =
    role == TableRole::State || role == TableRole::StateAndEvent;

template<TableRole role>
constexpr bool isEventRole =
    role == TableRole::Event || role == TableRole::StateAndEvent;

// ParamOf<Function, Param, Params, role>::fault is the fault of Param among
// the parameters Params of Function, given the role of Param.
template<template<class, class, class, TableRole> class ParamOf,
         class Function, class Param, class Params, class States,
         class Events>
using ParamFaultOf = ParamOf<
    Function, Param, Params,
    TableRoleOf_t<States, Events, std::remove_cvref_t<Param>>::value>;

template<template<class, class, class, TableRole> class ParamOf,
         class Function, class States, class Events, class Params>
struct hasRejectedParamImpl;

template<template<class, class, class, TableRole> class ParamOf,
         class Function, class States, class Events,
         template<class...> class List, class... Params>
struct hasRejectedParamImpl<ParamOf, Function, States, Events,
                            List<Params...>>
    : Bool_t<(... || (ParamFaultOf<ParamOf, Function, Params,
                                   List<Params...>, States, Events>::fault !=
                      ParamFault::None))> {};

// Whether a parameter of F is rejected, without the checks: the checks of
// every parameter of a large valid table cost much more.
template<template<class, class, class, TableRole> class ParamOf,
         class Function, class F, class States, class Events>
using hasRejectedParam_t =
    hasRejectedParamImpl<ParamOf, Function, States, Events, Fun::ArgsOf<F>>;

// The deferred checks of the rejected parameters of F, in their order.
template<template<class, class, class, TableRole> class ParamOf,
         class Function, class States, class Events,
         template<class, ParamFault> class CheckAt, class F>
struct ParamChecksOf {
  using Params = Fun::ArgsOf<F>;
  template<class Param>
  using FaultOf =
      ParamFaultOf<ParamOf, Function, Param, Params, States, Events>;
  template<class Param>
  using isRejected_t = Bool_t<FaultOf<Param>::fault != ParamFault::None>;
  template<class Param>
  using Deferred = Type_t<CheckAt<Param, FaultOf<Param>::fault>>;
  using type =
      TL::fast::Map<Deferred, TL::fast::Filter<isRejected_t, Params>>;
};

template<class St, class Param, class Params, TableRole role>
struct EntryExitParam {
  using P = std::remove_cvref_t<Param>;
  static constexpr bool isOtherState =
      !EXT_IS_SAME(St, P) && isStateRole<role>;
  static constexpr ParamFault fault =
      isEventRole<role>     ? ParamFault::Event
      : isOtherState        ? ParamFault::OtherState
      : Core::isStateRef<P> ? ParamFault::StateRef
                            : commonFault<Param, Params>;
};

template<EntryExitKind kind, class St, class Param, ParamFault fault>
struct CheckEntryExitParamAt_t : CheckCommonParam_t<fault> {
  static constexpr bool isOnEntry = kind == EntryExitKind::OnEntry;
  static constexpr bool isEvent = fault == ParamFault::Event;
  static constexpr bool isOtherState = fault == ParamFault::OtherState;
  static constexpr bool isStateRef = fault == ParamFault::StateRef;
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
  static_assert(!(isOnEntry && isStateRef),
                "on_entry MUST NOT take From<S> or To<S>: it gets only its "
                "own state and internal data!");
  static_assert(!(!isOnEntry && isStateRef),
                "on_exit MUST NOT take From<S> or To<S>: it gets only its "
                "own state and internal data!");
  using type = std::remove_cvref_t<Param>;
};

template<class EnExList, class States, class Events>
struct EntryExitParamChecksImpl {
  template<EntryExitKind kind, class St>
  struct At {
    template<class Param, ParamFault fault>
    using CheckAt = CheckEntryExitParamAt_t<kind, St, Param, fault>;
    template<class F>
    using ChecksOf = typename ParamChecksOf<EntryExitParam, St, States,
                                            Events, CheckAt, F>::type;
  };

  template<class Node>
  using hasRejected_t =
      Bool_t<hasRejectedParam_t<EntryExitParam, StateOp::State<Node>,
                                StateOp::OnEntryType<Node>, States,
                                Events>::value ||
             hasRejectedParam_t<EntryExitParam, StateOp::State<Node>,
                                StateOp::OnExitType<Node>, States,
                                Events>::value>;

  template<class Node>
  using DeferredOfNode = TL::fast::Merge2<
      typename At<EntryExitKind::OnEntry, StateOp::State<Node>>::
          template ChecksOf<StateOp::OnEntryType<Node>>,
      typename At<EntryExitKind::OnExit, StateOp::State<Node>>::
          template ChecksOf<StateOp::OnExitType<Node>>>;

  using type = TL::fast::Join<TL::fast::Map<
      DeferredOfNode, TL::fast::Filter<hasRejected_t, EnExList>>>;
};
} // namespace detail

// The checks of the wrong on_entry and on_exit parameters, in the order of
// the nodes, for ReportFirstCheck; CheckEntryExitParamAt_t names the state
// and the type.
template<class EnExList, class States, class Events>
using EntryExitParamChecks =
    typename detail::EntryExitParamChecksImpl<EnExList, States, Events>::type;

namespace detail {
// What the parameters of a guard or action depend on in its edge.
template<EdgeFunctionKind kind, class Edge>
struct EdgeFunction {
  using Source = EdgeOp::Source<Edge>;
  using Target = EdgeOp::Target<Edge>;
  using Event = std::remove_cvref_t<EdgeOp::Event<Edge>>;
  static constexpr bool isAction = kind == EdgeFunctionKind::Action;
  static constexpr bool isLoopAction =
      isAction && !EdgeOp::isInternal<Edge> && EdgeOp::isLoop<Edge>;
  static constexpr ParamFault loopFault =
      EdgeOp::isAnonymous<Edge> &&
              areSame2<EdgeOp::GuardW<Edge>, Core::NoGuard>
          ? ParamFault::RejectedLoop
          : ParamFault::SelfLoopState;
};

template<class Function, class Param, class Params, TableRole role>
struct EdgeParam {
  using P = std::remove_cvref_t<Param>;
  using Source = typename Function::Source;
  using Target = typename Function::Target;
  static constexpr ParamFault fault =
      Core::isStateRef<P> && !Function::isLoopAction
          ? ParamFault::MisplacedRef
      : Function::isLoopAction && Core::isStateRef<P> &&
              !EXT_IS_SAME(P, From<Source>) && !EXT_IS_SAME(P, To<Target>)
          ? ParamFault::OtherStateRef
      : Function::isLoopAction && EXT_IS_SAME(P, Source)
          ? Function::loopFault
      : isStateRole<role> && !EXT_IS_SAME(P, Source) &&
              !(Function::isAction && EXT_IS_SAME(P, Target))
          ? ParamFault::ForeignState
      : isEventRole<role> && !EXT_IS_SAME(P, typename Function::Event)
          ? ParamFault::ForeignEvent
          : commonFault<Param, Params>;
};

template<EdgeFunctionKind kind, class Edge, class Param, ParamFault fault>
struct CheckEdgeParamAt_t : CheckCommonParam_t<fault> {
  static constexpr bool isGuard = kind == EdgeFunctionKind::Guard;
  static constexpr bool isMisplacedRef = fault == ParamFault::MisplacedRef;
  static constexpr bool isOtherStateRef = fault == ParamFault::OtherStateRef;
  static constexpr bool isSelfLoopState = fault == ParamFault::SelfLoopState;
  static constexpr bool isForeignState = fault == ParamFault::ForeignState;
  static constexpr bool isForeignEvent = fault == ParamFault::ForeignEvent;
  static_assert(!isMisplacedRef,
                "From<S> and To<S> are only for the action of a self-loop: "
                "take S& in other guards and actions!");
  static_assert(!isOtherStateRef,
                "From<S> and To<S> in the action of a self-loop MUST name "
                "its state!");
  static_assert(!isSelfLoopState,
                "The action of a self-loop MUST take From<S>& (the old "
                "state) or To<S>& (the new one) instead of S&!");
  static_assert(!(isGuard && isForeignState),
                "A guard MUST NOT take a state other than the source of its "
                "edge (the target does not exist yet)!");
  static_assert(!(!isGuard && isForeignState),
                "An action MUST NOT take a state other than the source and "
                "the target of its edge!");
  static_assert(!isForeignEvent,
                "A guard or action MUST NOT take an event other than the "
                "event of its edge (an anonymous edge has none)!");
  using type = std::remove_cvref_t<Param>;
};

template<class Edges, class States, class Events>
struct EdgeParamChecksImpl {
  template<EdgeFunctionKind kind, class Edge>
  struct At {
    template<class Param, ParamFault fault>
    using CheckAt = CheckEdgeParamAt_t<kind, Edge, Param, fault>;
    template<class F>
    using ChecksOf =
        typename ParamChecksOf<EdgeParam, EdgeFunction<kind, Edge>, States,
                               Events, CheckAt, F>::type;
  };

  template<class Edge>
  using hasRejected_t = Bool_t<
      hasRejectedParam_t<EdgeParam,
                         EdgeFunction<EdgeFunctionKind::Guard, Edge>,
                         EdgeOp::GuardType<Edge>, States, Events>::value ||
      hasRejectedParam_t<EdgeParam,
                         EdgeFunction<EdgeFunctionKind::Action, Edge>,
                         EdgeOp::ActionType<Edge>, States, Events>::value>;

  template<class Edge>
  using DeferredOfEdge = TL::fast::Merge2<
      typename At<EdgeFunctionKind::Guard, Edge>::template ChecksOf<
          EdgeOp::GuardType<Edge>>,
      typename At<EdgeFunctionKind::Action, Edge>::template ChecksOf<
          EdgeOp::ActionType<Edge>>>;

  using type = TL::fast::Join<TL::fast::Map<
      DeferredOfEdge, TL::fast::Filter<hasRejected_t, Edges>>>;
};
} // namespace detail

// The checks of the wrong guard and action parameters, in the order of the
// edges, for ReportFirstCheck; CheckEdgeParamAt_t names the edge, the type
// and the fault.
template<class Edges, class States, class Events>
using EdgeParamChecks =
    typename detail::EdgeParamChecksImpl<Edges, States, Events>::type;
//--------------------------------------------------------------------------------
// DataListedChecks
//--------------------------------------------------------------------------------

namespace detail {
template<class Function, class Param, class DataTypes>
struct CheckDataListedAt_t {
  static constexpr bool isListed = TL::fast::Contains<DataTypes, Param>;
  static_assert(isListed,
                "Every internal data type in the parameters of a guard, "
                "action, on_entry or on_exit MUST be in the SM::Data<...> "
                "list of the State Machine!");
  using type = TL::List<>;
};

template<class Edges, class EnExList, class DataTypes>
struct DataListedChecksImpl {
  using FWList = TL::fast::Merge<TL::fast::Map<EdgeOp::GuardW, Edges>,
                                 TL::fast::Map<EdgeOp::ActionW, Edges>,
                                 TL::fast::Map<StateOp::OnEntryW, EnExList>,
                                 TL::fast::Map<StateOp::OnExitW, EnExList>>;
  using StatesEvents = TL::fast::Merge2<ExtractStates<Edges, EnExList>,
                                        ExtractEvents<Edges>>;

  template<class FW>
  using UnlistedOf = TL::fast::Filter<
      Core::isNotStateRef_t,
      TL::fast::Diff<
          TL::fast::Diff<TL::fast::Map<std::remove_cvref_t,
                                       Fun::ArgsOf<typename FW::value_type>>,
                         StatesEvents>,
          DataTypes>>;

  template<class FW>
  using hasUnlisted_t = Bool_t<!TL::fast::isEmpty<UnlistedOf<FW>>>;

  template<class FW>
  using Deferred = Type_t<
      CheckDataListedAt_t<FW, TL::fast::Front<UnlistedOf<FW>>, DataTypes>>;

  using type =
      TL::fast::Map<Deferred, TL::fast::Filter<hasUnlisted_t, FWList>>;
};
} // namespace detail

// The checks of the guards, actions, on_entry and on_exit taking unlisted
// internal data, in this order, for ReportFirstCheck; CheckDataListedAt_t
// names the function and its first unlisted type.
template<class Edges, class EnExList, class DataTypes>
struct DataListedChecks_t
    : detail::DataListedChecksImpl<Edges, EnExList, DataTypes> {};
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
} // namespace Back
} // namespace SM
} // namespace ext
