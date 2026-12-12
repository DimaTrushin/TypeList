#pragma once

#include "Layout.h"
#include "Node.h"
#include "Object.h"

#include <cstddef>
#include <type_traits>
#include <utility>

namespace ext {
namespace SM2 {
namespace detail {
//------------------------------------------------------------------------------
// Region table entries
//------------------------------------------------------------------------------

template<class Row>
using isRegionRow_t = Bool_t<!EXT_IS_SAME(typename Row::Description, void)>;

template<class Row>
using isInitRow_t = Bool_t<EXT_IS_SAME(typename Row::Description, void) &&
                           !EXT_IS_SAME(typename Row::Init, void)>;

template<class T, int i, class Entry>
struct RegionPack {
  using Description = void;
  using Init = void;
  using Unsupported = Entry;
};

template<class T, int i, class R>
struct RegionPack<T, i, DSL::Region<R, Core::NoInit>> {
  using Description = R;
  using Init = void;
  using Unsupported = void;
};

template<class T, int i, class R, class F>
struct RegionPack<T, i, DSL::Region<R, F>> {
  using Description = R;
  using Init = Row::Init<Values::Value_t<
      F, Values::GetAs<i, DSL::Region<R, F>>(entriesOf<T>).init>>;
  using Unsupported = void;
};

template<class T, int i, class F>
struct RegionPack<T, i, DSL::Init<F>> {
  using Description = void;
  using Init = Row::Init<
      Values::Value_t<F, Values::GetAs<i, DSL::Init<F>>(entriesOf<T>).init>>;
  using Unsupported = void;
};

template<class P>
using DescriptionOfRegion = typename P::Description;

template<class P>
using InitOfRegion = typename P::Init;

template<class T, class Indices, class... Entries>
struct RegionListsAt;

template<class T, template<class U, U...> class List, int... is,
         class... Entries>
struct RegionListsAt<T, List<int, is...>, Entries...> {
  using Packs = TL::List<RegionPack<T, is, Entries>...>;
  using Regions = TL::fast::Filter<isRegionRow_t, Packs>;
  using Inits =
      TL::fast::Map<InitOfRegion, TL::fast::Filter<isInitRow_t, Packs>>;
  using Unsupported =
      Present<typename RegionPack<T, is, Entries>::Unsupported...>;
};

template<class T, class Result>
struct RegionLists;

template<class T, class... Entries>
struct RegionLists<T, DSL::Regions<Entries...>>
    : RegionListsAt<T, EL::fast::MakeList0<int, sizeof...(Entries)>,
                    Entries...> {};
//------------------------------------------------------------------------------
// Region-table checks (DESIGN §4.3)
//------------------------------------------------------------------------------

template<class T>
struct CheckOneRegion_t {
  static constexpr bool hasRegion = False<T>;
  static_assert(hasRegion,
                "A region table MUST have at least one region<R>!");
  using type = TL::List<>;
};

template<class Entry>
struct CheckRegionEntry_t {
  static constexpr bool isSupported = False<Entry>;
  static_assert(isSupported,
                "A region table MUST hold only region<R>, region<R>(init_r) "
                "and at most one init(f)!");
  using type = TL::List<>;
};

template<class R>
struct CheckRegionIsDescription_t {
  static constexpr bool isMachine = False<R>;
  static_assert(isMachine,
                "Every region of a region table MUST be a State Machine "
                "(SM2::StateMachine<...> or a class derived from it)!");
  using type = TL::List<>;
};

template<class Use>
struct CheckMutableEventParam_t {
  static constexpr bool isConst = False<Use>;
  static_assert(isConst,
                "A guard or action of a region of a region table MUST NOT "
                "take the event as E&: every region gets it as const E&!");
  using type = TL::List<>;
};

template<class P>
struct CheckRegionInit_t {
  static constexpr bool isValid = False<P>;
  static_assert(isValid,
                "The initializer of a region MUST take only the data of the "
                "region table (by type) and return the explicit values of the "
                "region!");
  using type = TL::List<>;
};

template<class Param, class Events>
constexpr bool isMutableEventParam =
    std::is_lvalue_reference_v<Param> &&
    !std::is_const_v<std::remove_reference_t<Param>> &&
    TL::fast::Contains<Events, std::remove_cvref_t<Param>>;

template<class Use, class Events, class Params = ParamsOfUse<Use>>
constexpr bool hasMutableEventParam = false;

template<class Use, class Events, template<class...> class List, class... Ps>
constexpr bool hasMutableEventParam<Use, Events, List<Ps...>> =
    (isMutableEventParam<Ps, Events> || ...);

template<class R>
struct TransitionFunctionUses_t {
  using TableT = typename TableOf_t<typename R::MachineSpec>::type;
  using Lists = Table<TableT>;
  using Edges = typename Lists::Edges;
  using type =
      TL::fast::Merge<TL::fast::Map<OnEntryUse, typename Lists::OnEntries>,
                      TL::fast::Map<OnExitUse, typename Lists::OnExits>,
                      TL::fast::Map<GuardUse, Edges>,
                      TL::fast::Map<ActionUse, Edges>>;
};

template<class R, bool check =
                      isDescription<R> && LevelOf<R>::isValid &&
                      !LevelOf<R>::isRegionTable>
struct MutableEventUsesOf_t : Type_t<TL::List<>> {};

template<class R>
struct MutableEventUsesOf_t<R, true> {
  using Spec = LevelOf<R>;
  using Events = typename Spec::Events;
  template<class Use>
  using takes_t = Bool_t<hasMutableEventParam<Use, Events>>;
  using type =
      TL::fast::Filter<takes_t, typename TransitionFunctionUses_t<R>::type>;
};

template<class R>
using MutableEventUsesOf = typename MutableEventUsesOf_t<R>::type;

template<class R, class In>
struct RegionDesc {
  using Description = R;
  using Init = In;
};

template<class DataTypes, class ContextTypes, class Desc>
struct RegionInitChecks_t;

template<class DataTypes, class ContextTypes, class R>
struct RegionInitChecks_t<DataTypes, ContextTypes, RegionDesc<R, void>>
    : Type_t<typename ExplicitValueChecks<
          ValueSite::Factory, RegionDesc<R, void>, LevelOf<R>,
          TL::List<>>::type> {};

template<class DataTypes, class ContextTypes, class R, class In>
struct RegionInitChecks_t<DataTypes, ContextTypes, RegionDesc<R, In>> {
  using F = typename In::Function::value_type;
  using Params = TL::fast::Map<std::remove_cvref_t, Fun::ArgsOf<F>>;
  using Results =
      typename InitResultTypes_t<std::remove_cvref_t<Fun::ReturnOf<F>>>::type;
  using Spec = LevelOf<R>;
  using Allowed = TL::fast::Merge2<DataTypes, ContextTypes>;
  template<class Param>
  using isForeign_t = Bool_t<!TL::fast::Contains<Allowed, Param>>;
  using type = TL::fast::Merge2<
      DeferEach<CheckRegionInit_t, TL::fast::Filter<isForeign_t, Params>>,
      typename ExplicitValueChecks<ValueSite::Factory, RegionDesc<R, In>, Spec,
                                   Results>::type>;
};

template<class P>
using AsRegionDesc =
    RegionDesc<typename P::Description, typename P::Init>;

template<class T, class... Options>
struct RegionTableChecks {
  using Lists = RegionLists<T, typename Table<T>::Result>;
  using RegionPacks = typename Lists::Regions;
  using RegionTypes = TL::fast::Map<DescriptionOfRegion, RegionPacks>;
  using Data = DataChecks<T, Options...>;
  using Descs = TL::fast::Map<AsRegionDesc, RegionPacks>;

  template<class Desc>
  using InitChecksOf = typename RegionInitChecks_t<typename Data::DataTypes,
                                                   typename Data::ContextTypes,
                                                   Desc>::type;

  using FormChecks = TL::fast::Merge<
      DeferUnless<!Table<T>::hasRejected, CheckNoRejected_t<T>>,
      DeferUnless<TL::fast::Size<RegionPacks> >= 1, CheckOneRegion_t<T>>,
      DeferUnless<TL::fast::Size<typename Lists::Inits> <= 1,
                  CheckOneInit_t<typename Lists::Inits>>,
      DeferEach<CheckRegionEntry_t, typename Lists::Unsupported>>;

  template<class R>
  using isNotDescription_t = Bool_t<!isDescription<R>>;

  template<class R>
  using isDescriptionRegion_t = Bool_t<isDescription<R>>;

  using RegionFormChecks = TL::fast::Merge2<
      DeferEach<CheckRegionIsDescription_t,
                TL::fast::Filter<isNotDescription_t, RegionTypes>>,
      DeferEach<CheckValidChildren_t,
                TL::fast::Filter<
                    isInvalidChild_t,
                    TL::fast::Filter<isDescriptionRegion_t, RegionTypes>>>>;

  using MutableEventChecks =
      DeferEach<CheckMutableEventParam_t,
                TL::fast::Join<TL::fast::Map<MutableEventUsesOf, RegionTypes>>>;

  using InitChecks = TL::fast::Join<TL::fast::Map<InitChecksOf, Descs>>;

  using type =
      TL::fast::Merge<FormChecks, typename OptionChecks<Options...>::type,
                      RegionFormChecks, MutableEventChecks, InitChecks,
                      typename Data::type>;
};
} // namespace detail
//------------------------------------------------------------------------------
// Checks and Level of a region table
//------------------------------------------------------------------------------

template<class T, class... Options>
  requires(Table<T>::isRegionTable)
struct Checks<T, Options...> {
  using DataChecks = detail::DataChecks<T, Options...>;
  using Chain = typename detail::RegionTableChecks<T, Options...>::type;
  static_assert(TL::isList<typename detail::ReportFirstCheck<Chain>::type>);
  static constexpr CheckResult result =
      TL::fast::isEmpty<Chain> ? CheckResult::Passed : CheckResult::Failed;
  using DataTypes = typename DataChecks::DataTypes;
};

namespace detail {
template<class Own, class Regions>
struct RegionEvents_t : Type_t<Own> {};

template<class Own, template<class...> class List, class R, class... Rs>
struct RegionEvents_t<Own, List<R, Rs...>>
    : Type_t<TL::fast::NoDuplicates<TL::fast::Merge<
          Own, typename LevelOf<R>::Events, typename LevelOf<Rs>::Events...>>> {
};

template<class Own, class Regions>
struct RegionStates_t : Type_t<Own> {};

template<class Own, template<class...> class List, class R, class... Rs>
struct RegionStates_t<Own, List<R, Rs...>>
    : Type_t<TL::fast::NoDuplicates<TL::fast::Merge<
          Own, typename LevelOf<R>::States, typename LevelOf<Rs>::States...>>> {
};

template<class Regions>
struct RegionFinals_t : Type_t<TL::List<>> {};

template<template<class...> class List>
struct RegionFinals_t<List<>> : Type_t<TL::List<>> {};

template<template<class...> class List, class... Rs>
struct RegionFinals_t<List<Rs...>>
    : Type_t<IfElse<(!TL::fast::isEmpty<typename LevelOf<Rs>::FinalStates> &&
                     ...),
                    TL::List<void>, TL::List<>>> {};

template<class R>
struct isSameRegion {
  template<class X>
  using type = Bool_t<EXT_IS_SAME(X, R)>;
};

template<class T, class... Options>
  requires(Table<T>::isRegionTable)
struct Level<StateMachine<T, Options...>> {
  using Checked = Checks<T, Options...>;
  static constexpr bool isValid = Checked::result == CheckResult::Passed;
  static constexpr bool isRegionTable = true;
  using Lists = RegionLists<T, typename Table<T>::Result>;
  using RegionPacks = IfElse<isValid, typename Lists::Regions, TL::List<>>;
  using Regions = TL::fast::Map<DescriptionOfRegion, RegionPacks>;
  using RegionInits = TL::fast::Map<InitOfRegion, RegionPacks>;
  using States =
      typename IfElse<isValid, RegionStates_t<TL::List<>, Regions>,
                      Type_t<TL::List<>>>::type;
  // Regions as composites: WantedNotices and inert children walk them.
  using Composites = IfElse<isValid, Regions, TL::List<>>;
  using Edges = TL::List<>;
  using Events =
      typename IfElse<isValid, RegionEvents_t<TL::List<>, Regions>,
                      Type_t<TL::List<>>>::type;
  using FinalStates =
      typename IfElse<isValid, RegionFinals_t<Regions>, Type_t<TL::List<>>>::type;
  using OnExits = TL::List<>;
  using DataTypes = IfElse<isValid, typename Checked::DataTypes, TL::List<>>;
  using ContextTypes =
      IfElse<isValid, typename Checked::DataChecks::ContextTypes, TL::List<>>;
  using Initial = void;
  using Init =
      FrontOr<IfElse<isValid, typename Lists::Inits, TL::List<>>, void>;

  template<class S>
  using OnEntryOf = void;

  template<class S>
  using OnExitOf = void;

  template<class Edge>
  using FactoryOfEdge = Core::NoFactory;

  using StartFactory = Core::NoFactory;

  static constexpr int regionCount = int(TL::fast::Size<Regions>);

  template<int i>
  using RegionAt = typename TL::fast::At<Regions, i>;

  template<class R>
  static constexpr int countOf =
      TL::fast::CountIf<isSameRegion<R>::template type, Regions>;
};

template<class D, class Log, class Regions>
struct NothrowRegionsEnter_t : Bool_t<true> {};

template<class D, class Log, template<class...> class List, class... Rs>
struct NothrowRegionsEnter_t<D, Log, List<Rs...>>
    : Bool_t<(isNothrowEnterInitial<Rs, Log> && ...)> {};

template<class D, class Log, class Regions>
struct NothrowRegionsExit_t : Bool_t<true> {};

template<class D, class Log, template<class...> class List, class... Rs>
struct NothrowRegionsExit_t<D, Log, List<Rs...>>
    : Bool_t<(isNothrowExitCurrent<Rs, Log> && ...)> {};

// Region table: start/reset of its regions (not void Initial / leaf exits).
template<class D, class Log>
  requires(LevelOf<D>::isRegionTable)
constexpr bool isNothrowEnterInitial<D, Log, typename LevelOf<D>::Edges> =
    NothrowRegionsEnter_t<D, Log, typename LevelOf<D>::Regions>::value;

template<class D, class Log>
  requires(LevelOf<D>::isRegionTable)
constexpr bool isNothrowExitCurrent<D, Log, typename LevelOf<D>::States> =
    NothrowRegionsExit_t<D, Log, typename LevelOf<D>::Regions>::value;
//------------------------------------------------------------------------------
// Node of a region table
//------------------------------------------------------------------------------

template<class D>
class Node<D, true> {
  template<class, bool>
  friend class Node;

  using Spec = LevelOf<D>;
  using RegionTypes = typename Spec::Regions;
  using RegionInitList = typename Spec::RegionInits;

  template<class Regions, class Inits>
  struct ProductOf;

  template<template<class...> class List, class... Rs,
           template<class...> class Inits, class... Ins>
  struct ProductOf<List<Rs...>, Inits<Ins...>> {
    using type = SortedProduct<Node<Rs>...>;
  };

  using Regions = typename ProductOf<RegionTypes, RegionInitList>::type;

  template<int i>
  using Region = typename Spec::template RegionAt<i>;

  template<int i>
  using RegionInit = typename TL::fast::At<RegionInitList, i>;

public:
  Node() = default;

  Node() noexcept(noexcept(Node(FromValues{})))
    requires(!EXT_IS_SAME(typename Spec::Init, void))
      : Node(FromValues{}) {
  }

  template<class... Args>
  explicit Node(FromValues tag, Args&&... args)
      : data_(tag, explicitValues<typename Spec::Init>(
                       static_cast<Args&&>(args)...)),
        regions_(buildRegions(data_)) {
  }

  template<class R, class Result>
  Node(FromResult<R>, Result&& result)
      : data_(FromValues{},
              explicitValuesIn<typename Spec::Init, R>(
                  static_cast<Result&&>(result))),
        regions_(buildRegions(data_)) {
  }

  template<class... Env>
  void start(Env... env) {
    if constexpr (Spec::isValid)
      startRegions(std::make_index_sequence<Spec::regionCount>{}, env...);
  }

  template<class... Env>
  void reset(Env... env) {
    resetRegions(std::make_index_sequence<Spec::regionCount>{}, env...);
  }

  template<NodeRole role = NodeRole::Outermost, class E, class... Env>
  bool process(E&& event, Env... env) {
    using Event = std::remove_cvref_t<E>;
    (tell<Logger::Process<D, Event>>(env, event), ...);
    if constexpr (!Spec::isValid) {
      return false;
    } else {
      const Event& view = event;
      return stepRegions(view, std::make_index_sequence<Spec::regionCount>{},
                         env...);
    }
  }

  template<class S>
  bool isAt() const noexcept {
    return isAtRegions<S>(std::make_index_sequence<Spec::regionCount>{});
  }

  template<class S>
  auto stateIf() noexcept {
    return findState<S, 0>();
  }

  template<class S>
  auto stateIf() const noexcept {
    return findState<S, 0>();
  }

  template<class T>
  const T& data() const noexcept {
    return static_cast<const Datum<T>&>(data_).value;
  }

  bool isComplete() const noexcept {
    return isCompleteRegions(std::make_index_sequence<Spec::regionCount>{});
  }

  bool isStarted() const noexcept {
    if constexpr (Spec::regionCount == 0)
      return false;
    else
      return regions_.template at<0>().isStarted();
  }

  // As a composite of a parent: start/reset the regions.
  template<class... Env>
  void enterInitial(Env... env) {
    start(env...);
  }

  template<class... Env>
  void exitCurrent(Env... env) {
    reset(env...);
  }

  template<class... Env>
  void closeIdleChildren(Env... env) {
    if constexpr (Spec::isValid)
      closeRegionChildren(std::make_index_sequence<Spec::regionCount>{},
                          env...);
  }

  // Object/StateRef gate the index and type; here i and R are valid.
  template<int i>
  auto& region() noexcept {
    return regions_.template at<i>();
  }

  template<int i>
  const auto& region() const noexcept {
    return regions_.template at<i>();
  }

  template<class R>
  Node<R>& region() noexcept {
    return regions_.template at<TL::fast::IndexOfFirst<RegionTypes, R>>();
  }

  template<class R>
  const Node<R>& region() const noexcept {
    return regions_.template at<TL::fast::IndexOfFirst<RegionTypes, R>>();
  }

private:
  template<std::size_t... is, class... Env>
  void closeRegionChildren(std::index_sequence<is...>, Env... env) {
    (closeOneRegion<int(is)>(env...), ...);
  }

  template<int i, class... Env>
  void closeOneRegion(Env... env) {
    if constexpr ((isLoggedBy<Region<i>, typename Env::Log> || ...))
      regions_.template at<i>().closeIdleChildren(
          inRegion(env, i)...);
    else
      regions_.template at<i>().closeIdleChildren();
  }

  Regions buildRegions(NodeData<D>& data) {
    return buildRegionsAt(data, std::make_index_sequence<Spec::regionCount>{});
  }

  template<std::size_t... is>
  Regions buildRegionsAt(NodeData<D>& data, std::index_sequence<is...>) {
    return productFromDecl(makeRegion<int(is)>(data)...);
  }

  template<int i>
  Node<Region<i>> makeRegion(NodeData<D>& data) {
    using R = Region<i>;
    using In = RegionInit<i>;
    if constexpr (EXT_IS_SAME(In, void)) {
      return Node<R>(FromValues{});
    } else {
      return makeRegionByInit<R, In>(data, typename Spec::DataTypes{});
    }
  }

  template<class R, class In, template<class...> class List, class... Ds>
  Node<R> makeRegionByInit(NodeData<D>& data, List<Ds...>) {
    using Call = InitCall<typename In::Function, Ds&...>;
    Call call{Values::ForwardAsTuple(static_cast<Datum<Ds>&>(data).value...)};
    using Result = typename Call::Result;
    if constexpr (isInitData<Result>) {
      auto result = call();
      return Node<R>(FromResult<Result>{}, static_cast<Result&&>(result));
    } else {
      return Node<R>(FromResult<Result>{}, MadeBy<Result, Call>{call});
    }
  }

  template<std::size_t... is, class... Env>
  void startRegions(std::index_sequence<is...>, Env... env) {
    int started = 0;
    try {
      (startOne<int(is)>(started, env...), ...);
    } catch (...) {
      undoStart(started, env...);
      throw;
    }
  }

  template<int i, class... Env>
  void startOne(int& started, Env... env) {
    if constexpr ((isLoggedBy<Region<i>, typename Env::Log> || ...))
      regions_.template at<i>().start(
          inRegion(env, i)...);
    else
      regions_.template at<i>().start();
    ++started;
  }

  template<class... Env>
  void undoStart(int started, Env... env) {
    undoStartAt<Spec::regionCount>(started, env...);
  }

  template<int i, class... Env>
  void undoStartAt(int started, Env... env) {
    if constexpr (i > 0) {
      if (started >= i)
        resetRegion<i - 1>(env...);
      undoStartAt<i - 1>(started, env...);
    }
  }

  template<int i, class... Env>
  void resetRegion(Env... env) {
    if constexpr ((isLoggedBy<Region<i>, typename Env::Log> || ...))
      regions_.template at<i>().reset(
          inRegion(env, i)...);
    else
      regions_.template at<i>().reset();
  }

  template<std::size_t... is, class... Env>
  void resetRegions(std::index_sequence<is...>, Env... env) {
    (resetRegion<int(sizeof...(is) - 1 - is)>(env...), ...);
  }

  template<class E, std::size_t... is, class... Env>
  bool stepRegions(const E& event, std::index_sequence<is...>, Env... env) {
    bool isStepped = false;
    ((isStepped = stepRegion<int(is)>(event, env...) || isStepped), ...);
    return isStepped;
  }

  template<int i, class E, class... Env>
  bool stepRegion(const E& event, Env... env) {
    using R = Region<i>;
    if constexpr (!TL::fast::Contains<typename LevelOf<R>::Events, E>) {
      return false;
    } else {
      auto& node = regions_.template at<i>();
      if (node.isComplete())
        return false;
      if constexpr ((isLoggedBy<R, typename Env::Log> || ...))
        return node.template process<NodeRole::Inner>(
            event, inRegion(env, i)...);
      else
        return node.template process<NodeRole::Inner>(event);
    }
  }

  template<int i, class S>
  bool isAtRegion() const noexcept {
    using R = Region<i>;
    if constexpr (TL::fast::Contains<typename LevelOf<R>::States, S>)
      return regions_.template at<i>().template isAt<S>();
    else
      return false;
  }

  template<class S, std::size_t... is>
  bool isAtRegions(std::index_sequence<is...>) const noexcept {
    return (isAtRegion<int(is), S>() || ...);
  }

  template<class S, int i>
  auto findState() {
    if constexpr (i >= Spec::regionCount) {
      if constexpr (isDescription<S>)
        return RefAccess::make(static_cast<const Node<S>*>(nullptr));
      else
        return static_cast<S*>(nullptr);
    } else if constexpr (TL::fast::Contains<typename LevelOf<Region<i>>::States,
                                            S>) {
      if (regions_.template at<i>().template isAt<S>())
        return stateViewIf<S>(regions_.template at<i>());
      return findState<S, i + 1>();
    } else {
      return findState<S, i + 1>();
    }
  }

  template<class S, int i>
  auto findState() const {
    if constexpr (i >= Spec::regionCount) {
      if constexpr (isDescription<S>)
        return RefAccess::make(static_cast<const Node<S>*>(nullptr));
      else
        return static_cast<const S*>(nullptr);
    } else if constexpr (TL::fast::Contains<typename LevelOf<Region<i>>::States,
                                            S>) {
      if (regions_.template at<i>().template isAt<S>())
        return stateViewIf<S>(regions_.template at<i>());
      return findState<S, i + 1>();
    } else {
      return findState<S, i + 1>();
    }
  }

  template<std::size_t... is>
  bool isCompleteRegions(std::index_sequence<is...>) const noexcept {
    return (regions_.template at<int(is)>().isComplete() && ...);
  }

  [[no_unique_address]] NodeData<D> data_{};
  [[no_unique_address]] Regions regions_{};
};

} // namespace detail
} // namespace SM2
} // namespace ext
