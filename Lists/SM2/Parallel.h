#pragma once

#include "Layout.h"
#include "Node.h"
#include "Object.h"

#include <cstddef>
#include <exception>
#include <tuple>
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

// Table lists a region table's init(f) as empty. The data checks read it here.
template<class T>
  requires(Table<T>::isRegionTable && !Table<T>::hasRejected)
struct TableInitRows<T>
    : Type_t<typename RegionLists<T, typename Table<T>::Result>::Inits> {};

// States and events of the regions: roleIn and Level share these.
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

template<class T>
  requires(Table<T>::isRegionTable && !Table<T>::hasRejected)
struct RegionTypeSets {
  using Packs = typename RegionLists<T, typename Table<T>::Result>::Regions;
  using Regions = TL::fast::Map<DescriptionOfRegion, Packs>;
  using States = typename RegionStates_t<TL::List<>, Regions>::type;
  using Events = typename RegionEvents_t<TL::List<>, Regions>::type;
};

// Table<T>::States/Events are empty for a region table; the roles are those
// of the regions, so the same roleIn path works for init(f) and Data<>.
template<class T, class P>
  requires(Table<T>::isRegionTable && !Table<T>::hasRejected)
constexpr TableRole roleIn<T, P> =
    TL::fast::Contains<typename RegionTypeSets<T>::States, P>
        ? (TL::fast::Contains<typename RegionTypeSets<T>::Events, P>
               ? TableRole::StateAndEvent
               : TableRole::State)
        : (TL::fast::Contains<typename RegionTypeSets<T>::Events, P>
               ? TableRole::Event
               : TableRole::None);
//------------------------------------------------------------------------------
// Region-table checks (DESIGN §4.3)
//------------------------------------------------------------------------------

template<class T>
struct CheckOneRegion_t {
  static constexpr bool hasRegion = False<T>;
  static_assert(hasRegion, "A region table MUST have at least one region<R>!");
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
                "The initializer of a region MUST take only the data and the "
                "context of the region table (by type), MUST NOT take Post, "
                "and MUST return the explicit values of the region!");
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
                      TL::fast::Map<ActionUse, Edges>,
                      typename FactoryUses_t<TableT>::type>;
};

template<class R, bool check = isDescription<R> && LevelOf<R>::isValid &&
                               !LevelOf<R>::isRegionTable>
struct MutableEventUsesOf_t : Type_t<TL::List<>> {};

template<class R>
struct MutableEventUsesOf_t<R, true> {
  using Spec = LevelOf<R>;
  using Events = typename Spec::Events;
  template<class Use>
  using takes_t = Bool_t<hasMutableEventParam<Use, Events>>;
  using Own =
      TL::fast::Filter<takes_t, typename TransitionFunctionUses_t<R>::type>;
  template<class Child>
  using NestedUsesOf = typename MutableEventUsesOf_t<Child>::type;
  using Nested =
      TL::fast::Join<TL::fast::Map<NestedUsesOf, typename Spec::Composites>>;
  using type = TL::fast::Merge2<Own, Nested>;
};

template<class R>
using MutableEventUsesOf = typename MutableEventUsesOf_t<R>::type;

template<class R, class In>
struct RegionDesc {
  using Description = R;
  using Init = In;
};

template<class T, class DataTypes, class ContextTypes, class Desc>
struct RegionInitChecks_t;

template<class T, class DataTypes, class ContextTypes, class R>
struct RegionInitChecks_t<T, DataTypes, ContextTypes, RegionDesc<R, void>>
    : Type_t<
          typename ExplicitValueChecks<ValueSite::Factory, RegionDesc<R, void>,
                                       LevelOf<R>, TL::List<>>::type> {};

template<class T, class DataTypes, class ContextTypes, class R, class In>
struct RegionInitChecks_t<T, DataTypes, ContextTypes, RegionDesc<R, In>> {
  using Use = InitUse<In>;
  using F = typename In::Function::value_type;
  using Params = TL::fast::Map<std::remove_cvref_t, Fun::ArgsOf<F>>;
  using Results =
      typename InitResultTypes_t<std::remove_cvref_t<Fun::ReturnOf<F>>>::type;
  using Spec = LevelOf<R>;
  using Allowed = TL::fast::Merge2<DataTypes, ContextTypes>;
  template<class Param>
  using isForeign_t = Bool_t<!TL::fast::Contains<Allowed, Param>>;
  using type = TL::fast::Merge<
      typename ParamChecks_t<T, Use>::type,
      DeferEach<CheckRegionInit_t, TL::fast::Filter<isForeign_t, Params>>,
      typename ExplicitValueChecks<ValueSite::Factory, RegionDesc<R, In>, Spec,
                                   Results>::type>;
};

template<class P>
using AsRegionDesc = RegionDesc<typename P::Description, typename P::Init>;

template<class T, class... Options>
struct RegionTableChecks {
  using Lists = RegionLists<T, typename Table<T>::Result>;
  using RegionPacks = typename Lists::Regions;
  using RegionTypes = TL::fast::Map<DescriptionOfRegion, RegionPacks>;
  using Data = DataChecks<T, Options...>;
  using Descs = TL::fast::Map<AsRegionDesc, RegionPacks>;

  template<class Desc>
  using InitChecksOf =
      typename RegionInitChecks_t<T, typename Data::DataTypes,
                                  typename Data::ContextTypes, Desc>::type;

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

  // init(f) of P: the same filters as a transition table (roleIn sees the
  // regions), before the initializers of the regions (§4.3).
  using TableInitUses = TL::fast::Map<InitUse, typename Lists::Inits>;

  template<class Use>
  using hasFaultyInitParam_t = Bool_t<hasFaultyParam<T, Use>>;

  template<class Use>
  using InitParamChecksOf = typename ParamChecks_t<T, Use>::type;

  using TableInitParamChecks = TL::fast::Join<
      TL::fast::Map<InitParamChecksOf,
                    TL::fast::Filter<hasFaultyInitParam_t, TableInitUses>>>;

  template<class Use>
  using isNotData_t = Bool_t<EXT_IS_SAME(ResultOfUse<Use>, void) ||
                             roleIn<T, std::remove_cvref_t<ResultOfUse<Use>>> !=
                                 TableRole::None>;

  template<class Use>
  using hasInvalidInitData_t =
      Bool_t<hasInvalidInitData<T, std::remove_cvref_t<ResultOfUse<Use>>>>;

  using TableInitChecks = TL::fast::Merge<
      TableInitParamChecks,
      DeferEach<CheckInitResult_t,
                TL::fast::Filter<isNotData_t, TableInitUses>>,
      DeferEach<CheckInitData_t,
                TL::fast::Filter<hasInvalidInitData_t, TableInitUses>>>;

  using Supplied =
      TL::fast::Merge2<typename Data::DataTypes, typename Data::ContextTypes>;
  using RegionContext =
      typename IfElse<TL::fast::isEmpty<RegionFormChecks>,
                      ChildContextChecks_t<Supplied, RegionTypes>,
                      Type_t<TL::List<>>>::type;

  using type =
      TL::fast::Merge<FormChecks, typename OptionChecks<Options...>::type,
                      RegionFormChecks, TableInitChecks, MutableEventChecks,
                      InitChecks, typename Data::type, RegionContext>;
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
template<class Regions>
struct RegionFinals_t : Type_t<TL::List<>> {};

template<template<class...> class List>
struct RegionFinals_t<List<>> : Type_t<TL::List<>> {};

template<template<class...> class List, class... Rs>
struct RegionFinals_t<List<Rs...>>
    : Type_t<
          IfElse<(!TL::fast::isEmpty<typename LevelOf<Rs>::FinalStates> && ...),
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
  using States = typename IfElse<isValid, RegionStates_t<TL::List<>, Regions>,
                                 Type_t<TL::List<>>>::type;
  // Regions as composites: WantedNotices and inert children walk them.
  using Composites = IfElse<isValid, Regions, TL::List<>>;
  using Edges = TL::List<>;
  using Events = typename IfElse<isValid, RegionEvents_t<TL::List<>, Regions>,
                                 Type_t<TL::List<>>>::type;
  using FinalStates = typename IfElse<isValid, RegionFinals_t<Regions>,
                                      Type_t<TL::List<>>>::type;
  using OnExits = TL::List<>;
  using DataTypes = IfElse<isValid, typename Checked::DataTypes, TL::List<>>;
  using ContextTypes =
      IfElse<isValid, typename Checked::DataChecks::ContextTypes, TL::List<>>;
  // I.5 adds Local of a region table; I.1 keeps none.
  using LocalTypes = TL::List<>;
  using Initial = void;
  using Init =
      FrontOr<IfElse<isValid, typename Lists::Inits, TL::List<>>, void>;
  static constexpr int queueCapacity = 0;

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

// reset() of a region also sends Reset and Force, which exitCurrent does not.
template<class R, class Log, class States = typename LevelOf<R>::States>
struct NothrowResetForces_t : Bool_t<true> {};

template<class R, class Log, template<class...> class List, class... States>
struct NothrowResetForces_t<R, Log, List<States...>>
    : Bool_t<(isNothrowNotice<Log, Logger::Force<R, States, Logger::Idle>> &&
              ...)> {};

template<class R, class Log, bool isTable = LevelOf<R>::isRegionTable>
struct NothrowFullReset_t;

template<class Log, class Regions>
struct NothrowRegionsFullReset_t : Bool_t<true> {};

template<class Log, template<class...> class List, class... Rs>
struct NothrowRegionsFullReset_t<Log, List<Rs...>>
    : Bool_t<(NothrowFullReset_t<Rs, Log>::value && ...)> {};

template<class R, class Log, bool isTable>
struct NothrowFullReset_t : Bool_t<isNothrowExitCurrent<R, Log> &&
                                   isNothrowNotice<Log, Logger::Reset<R>> &&
                                   NothrowResetForces_t<R, Log>::value> {};

template<class R, class Log>
struct NothrowFullReset_t<R, Log, true>
    : NothrowRegionsFullReset_t<Log, typename LevelOf<R>::Regions> {};

template<class R, class Log>
constexpr bool isNothrowRegionCleanup =
    isNothrowCloseIdleChildren<R, Log> && NothrowFullReset_t<R, Log>::value;

template<class D, class Log, template<class...> class List, class... Rs>
  requires(LevelOf<D>::isRegionTable)
struct NothrowCloseIdle_t<D, Log, List<Rs...>>
    : Bool_t<(isNothrowRegionCleanup<Rs, Log> && ...)> {};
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
  // The same construction as Create: region initializers run when a
  // parent enters the table, including a table with no init().
  Node() noexcept(noexcept(Node(FromValues{}))) : Node(FromValues{}) {
  }

  template<class... Args>
  explicit Node(FromValues tag, Args&&... args)
      : data_(tag, explicitValues<typename Spec::Init>(
                       static_cast<Args&&>(args)...)),
        regions_(buildRegions(data_)) {
  }

  template<class R, class Result>
  Node(FromResult<R>, Result&& result)
      : data_(FromValues{}, explicitValuesIn<typename Spec::Init, R>(
                                static_cast<Result&&>(result))),
        regions_(buildRegions(data_)) {
  }

  template<class... Ts>
  explicit Node(FromContext, UserContext<Ts...> ctx)
      : data_(FromValues{},
              explicitValues<typename Spec::Init>(ctx.template get<Ts>()...)),
        regions_(buildRegions(data_, ctx)) {
  }

  template<class R, class... Ts, class Result>
  Node(FromContext, UserContext<Ts...> ctx, FromResult<R>, Result&& result)
      : data_(FromValues{}, explicitValuesIn<typename Spec::Init>(
                                ctx, static_cast<Result&&>(result))),
        regions_(buildRegions(data_, ctx)) {
  }

  template<class... Env>
  void start(Env... env) {
    if constexpr (Spec::isValid)
      startWithReset(std::make_index_sequence<Spec::regionCount>{}, env...);
  }

  template<class... Env>
  void reset(Env... env) {
    resetRegions(std::make_index_sequence<Spec::regionCount>{}, env...);
  }

  // Outermost only: a throw that leaves a region Idle is rolled back here.
  // An inner table has no pad; the parent's pad calls closeIdleChildren.
  template<NodeRole role = NodeRole::Outermost, class E, class... Env>
  bool process(E&& event, Env... env) {
    using Event = std::remove_cvref_t<E>;
    using Log = LogOf<Env...>;
    (tell<Logger::Process<D, Event>>(env, event), ...);
    if constexpr (!Spec::isValid) {
      return false;
    } else if constexpr (!hasCleanupAfterThrow<role, D, Event, Log>) {
      const Event& view = event;
      return stepRegions(view, std::make_index_sequence<Spec::regionCount>{},
                         env...);
    } else if constexpr (isNothrowCloseIdleChildren<D, Log>) {
      CloseOnThrow<Env...> guard(*this, env...);
      const Event& view = event;
      const bool isStepped = stepRegions(
          view, std::make_index_sequence<Spec::regionCount>{}, env...);
      guard.dismiss();
      return isStepped;
    } else {
      try {
        const Event& view = event;
        return stepRegions(view, std::make_index_sequence<Spec::regionCount>{},
                           env...);
      } catch (...) {
        closeIdleChildren(env...);
        throw;
      }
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

  // All regions are started, or the table is Idle (decision 31).
  bool isStarted() const noexcept {
    if constexpr (Spec::regionCount == 0)
      return false;
    else
      return regionsAreStarted(std::make_index_sequence<Spec::regionCount>{});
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

  // Children first. A region left Idle rolls the others back in reverse,
  // the same rollback as a throwing start (decisions 31, 81).
  template<class... Env>
  void closeIdleChildren(Env... env) {
    if constexpr (Spec::isValid && Spec::regionCount > 0) {
      closeRegionChildren(std::make_index_sequence<Spec::regionCount>{},
                          env...);
      if (hasIdleRegion(std::make_index_sequence<Spec::regionCount>{}))
        reset(env...);
    }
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

  // Full table reset on throw: a guard that leaves its region started must
  // still be cleared (decision 31), so the undo is not a "how many returned"
  // count.
  template<class... Env>
  class UndoStartOnThrow {
  public:
    UndoStartOnThrow(Node& node, Env... env) noexcept
        : node_(&node), env_{env...} {
    }
    UndoStartOnThrow(const UndoStartOnThrow&) = delete;
    UndoStartOnThrow& operator=(const UndoStartOnThrow&) = delete;
    ~UndoStartOnThrow() {
      if (node_)
        node_->resetRegions(std::make_index_sequence<Spec::regionCount>{},
                            static_cast<Env&>(env_)...);
    }

    void dismiss() noexcept {
      node_ = nullptr;
    }

  private:
    struct Envs : Env... {};

    Node* node_;
    [[no_unique_address]] Envs env_;
  };

  template<std::size_t... is>
  bool regionsAreStarted(std::index_sequence<is...>) const noexcept {
    return (regions_.template at<int(is)>().isStarted() && ...);
  }

  template<std::size_t... is>
  bool hasIdleRegion(std::index_sequence<is...>) const noexcept {
    return (!regions_.template at<int(is)>().isStarted() || ...);
  }

  template<std::size_t... is, class... Env>
  void closeRegionChildren(std::index_sequence<is...>, Env... env) {
    (closeOneRegion<int(is)>(env...), ...);
  }

  template<int i, class... Env>
  void closeOneRegion(Env... env) {
    if constexpr (!hasUserContext<Env...> && !childNeedsContext<Region<i>>) {
      if constexpr ((isLoggedBy<Region<i>, typename Env::Log> || ...))
        regions_.template at<i>().closeIdleChildren(inRegion(env, i)...);
      else
        regions_.template at<i>().closeIdleChildren();
    } else {
      closeRegion<i>(env...);
    }
  }

  template<int i, class... Env>
  void closeRegion(Env... env) {
    auto& node = regions_.template at<i>();
    if constexpr (childNeedsContext<Region<i>>) {
      auto ctx = contextFor<Region<i>>(data_, env...);
      if constexpr (hasLogging<Env...>)
        node.closeIdleChildren(inRegion(loggingOf(env...), i), ctx);
      else
        node.closeIdleChildren(ctx);
    } else if constexpr (hasLogging<Env...>) {
      node.closeIdleChildren(inRegion(loggingOf(env...), i));
    } else {
      node.closeIdleChildren();
    }
  }

  Regions buildRegions(NodeData<D>& data) {
    if constexpr (Spec::regionCount == 0)
      return Regions{};
    else
      return buildRegionsFrom<0>(data, std::tuple<>{});
  }

  template<class... Ts>
  Regions buildRegions(NodeData<D>& data, UserContext<Ts...>& ctx) {
    if constexpr (Spec::regionCount == 0)
      return Regions{};
    else
      return buildRegionsFrom<0>(data, ctx, std::tuple<>{});
  }

  template<class Tuple, std::size_t... is>
  static Regions productFromTuple(Tuple&& tuple, std::index_sequence<is...>) {
    return productFromDecl(std::get<int(is)>(static_cast<Tuple&&>(tuple))...);
  }

  template<std::size_t i, class Tuple>
  Regions buildRegionsFrom(NodeData<D>& data, Tuple&& built) {
    if constexpr (i >= Spec::regionCount)
      return productFromTuple(
          static_cast<Tuple&&>(built),
          std::make_index_sequence<
              std::tuple_size_v<std::remove_reference_t<Tuple>>>{});
    else {
      auto node = makeRegion<i>(data);
      return buildRegionsFrom<i + 1>(
          data, std::tuple_cat(static_cast<Tuple&&>(built),
                               std::make_tuple(std::move(node))));
    }
  }

  template<std::size_t i, class Tuple, class... Ts>
  Regions buildRegionsFrom(NodeData<D>& data, UserContext<Ts...>& ctx,
                           Tuple&& built) {
    if constexpr (i >= Spec::regionCount)
      return productFromTuple(
          static_cast<Tuple&&>(built),
          std::make_index_sequence<
              std::tuple_size_v<std::remove_reference_t<Tuple>>>{});
    else {
      auto node = makeRegion<i>(data, ctx);
      return buildRegionsFrom<i + 1>(
          data, ctx,
          std::tuple_cat(static_cast<Tuple&&>(built),
                         std::make_tuple(std::move(node))));
    }
  }

  template<int i>
  Node<Region<i>> makeRegion(NodeData<D>& data) {
    using R = Region<i>;
    using In = RegionInit<i>;
    if constexpr (!childNeedsContext<R>) {
      if constexpr (EXT_IS_SAME(In, void))
        return Node<R>(FromValues{});
      else
        return makeRegionByInit<R, In>(data, typename Spec::DataTypes{});
    } else if constexpr (isCoveredBy<typename LevelOf<R>::ContextTypes,
                                     typename Spec::DataTypes>) {
      auto ctx = contextFor<R>(data);
      return makeRegionIn<i>(data, ctx);
    } else if constexpr (EXT_IS_SAME(In, void)) {
      return Node<R>(FromValues{});
    } else {
      return makeRegionByInit<R, In>(data, typename Spec::DataTypes{});
    }
  }

  template<int i, class... Ts>
  Node<Region<i>> makeRegion(NodeData<D>& data, UserContext<Ts...>& ctx) {
    using R = Region<i>;
    using In = RegionInit<i>;
    if constexpr (!childNeedsContext<R>) {
      if constexpr (EXT_IS_SAME(In, void))
        return Node<R>(FromValues{});
      else
        return makeRegionByInit<R, In>(data, typename Spec::DataTypes{});
    } else {
      auto regionCtx = contextFor<R>(data, ctx);
      return makeRegionIn<i>(data, regionCtx);
    }
  }

  template<int i, class... Ts>
  Node<Region<i>> makeRegionIn(NodeData<D>& data, UserContext<Ts...>& ctx) {
    using R = Region<i>;
    using In = RegionInit<i>;
    if constexpr (EXT_IS_SAME(In, void)) {
      if constexpr (EXT_IS_SAME(typename LevelOf<R>::Init, void))
        return Node<R>(FromValues{});
      else
        return Node<R>(FromContext{}, ctx);
    } else {
      return makeRegionByInit<R, In>(data, ctx, typename Spec::DataTypes{});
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

  template<class R, class In, class... Cs, template<class...> class List,
           class... Ds>
  Node<R> makeRegionByInit(NodeData<D>& data, UserContext<Cs...>& ctx,
                           List<Ds...>) {
    using Call = InitCall<typename In::Function, Ds&..., Cs&...>;
    Call call{Values::ForwardAsTuple(static_cast<Datum<Ds>&>(data).value...,
                                     ctx.template get<Cs>()...)};
    using Result = typename Call::Result;
    if constexpr (isInitData<Result>) {
      auto result = call();
      if constexpr (EXT_IS_SAME(typename LevelOf<R>::Init, void))
        return Node<R>(FromResult<Result>{}, static_cast<Result&&>(result));
      else
        return Node<R>(FromContext{}, ctx, FromResult<Result>{},
                       static_cast<Result&&>(result));
    } else if constexpr (EXT_IS_SAME(typename LevelOf<R>::Init, void)) {
      return Node<R>(FromResult<Result>{}, MadeBy<Result, Call>{call});
    } else {
      return Node<R>(FromContext{}, ctx, FromResult<Result>{},
                     MadeBy<Result, Call>{call});
    }
  }

  // Decision 77: start = reset + enter. Decision 31: after a throw the
  // table is Idle (reset every region, including one left started by a
  // throwing guard).
  template<std::size_t... is, class... Env>
  void startWithReset(std::index_sequence<is...>, Env... env) {
    resetRegions(std::make_index_sequence<Spec::regionCount>{}, env...);
    using Log = LogOf<Env...>;
    constexpr bool startsAreNothrow =
        NothrowRegionsEnter_t<D, Log, RegionTypes>::value;
    constexpr bool resetsAreNothrow =
        NothrowRegionsFullReset_t<Log, RegionTypes>::value;
    if constexpr (!areExceptionsOn || startsAreNothrow) {
      (startRegion<int(is)>(env...), ...);
    } else if constexpr (resetsAreNothrow) {
      UndoStartOnThrow<Env...> guard(*this, env...);
      (startRegion<int(is)>(env...), ...);
      guard.dismiss();
    } else {
      try {
        (startRegion<int(is)>(env...), ...);
      } catch (...) {
        resetRegions(std::make_index_sequence<Spec::regionCount>{}, env...);
        throw;
      }
    }
  }

  template<int i, class... Env>
  void startRegion(Env... env) {
    if constexpr (!hasUserContext<Env...> && !childNeedsContext<Region<i>>) {
      if constexpr ((isLoggedBy<Region<i>, typename Env::Log> || ...))
        regions_.template at<i>().start(inRegion(env, i)...);
      else
        regions_.template at<i>().start();
    } else {
      callRegion<i>(env...);
    }
  }

  template<int i, class... Env>
  void callRegion(Env... env) {
    auto& node = regions_.template at<i>();
    if constexpr (childNeedsContext<Region<i>>) {
      auto ctx = contextFor<Region<i>>(data_, env...);
      if constexpr (hasLogging<Env...>)
        node.start(inRegion(loggingOf(env...), i), ctx);
      else
        node.start(ctx);
    } else if constexpr (hasLogging<Env...>) {
      node.start(inRegion(loggingOf(env...), i));
    } else {
      node.start();
    }
  }

  template<int i, class... Env>
  void resetRegion(Env... env) {
    if constexpr (!hasUserContext<Env...> && !childNeedsContext<Region<i>>) {
      if constexpr ((isLoggedBy<Region<i>, typename Env::Log> || ...))
        regions_.template at<i>().reset(inRegion(env, i)...);
      else
        regions_.template at<i>().reset();
    } else {
      resetOne<i>(env...);
    }
  }

  template<int i, class... Env>
  void resetOne(Env... env) {
    auto& node = regions_.template at<i>();
    if constexpr (childNeedsContext<Region<i>>) {
      auto ctx = contextFor<Region<i>>(data_, env...);
      if constexpr (hasLogging<Env...>)
        node.reset(inRegion(loggingOf(env...), i), ctx);
      else
        node.reset(ctx);
    } else if constexpr (hasLogging<Env...>) {
      node.reset(inRegion(loggingOf(env...), i));
    } else {
      node.reset();
    }
  }

  // A pack that is not last is not deduced, so failure leads Env.
  // With exceptions off the try is not instantiated.
  template<int i, class... Env>
  void resetRegionKeepingFailure(std::exception_ptr& failure, Env... env) {
    if constexpr (!areExceptionsOn) {
      resetRegion<i>(env...);
      static_cast<void>(failure);
    } else {
      try {
        resetRegion<i>(env...);
      } catch (...) {
        if (!failure)
          failure = std::current_exception();
      }
    }
  }

  template<std::size_t... is, class... Env>
  void resetRegions(std::index_sequence<is...>, Env... env) {
    if constexpr (!areExceptionsOn) {
      (resetRegion<int(sizeof...(is) - 1 - is)>(env...), ...);
    } else {
      std::exception_ptr failure;
      (resetRegionKeepingFailure<int(sizeof...(is) - 1 - is)>(failure, env...),
       ...);
      if (failure)
        std::rethrow_exception(failure);
    }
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
      if constexpr (!hasUserContext<Env...> && !childNeedsContext<R>) {
        if constexpr ((isLoggedBy<R, typename Env::Log> || ...))
          return node.template process<NodeRole::Inner>(event,
                                                        inRegion(env, i)...);
        else
          return node.template process<NodeRole::Inner>(event);
      } else if constexpr (childNeedsContext<R>) {
        auto ctx = contextFor<R>(data_, env...);
        if constexpr (hasLogging<Env...>)
          return node.template process<NodeRole::Inner>(
              event, inRegion(loggingOf(env...), i), ctx);
        else
          return node.template process<NodeRole::Inner>(event, ctx);
      } else if constexpr (hasLogging<Env...>) {
        return node.template process<NodeRole::Inner>(
            event, inRegion(loggingOf(env...), i));
      } else {
        return node.template process<NodeRole::Inner>(event);
      }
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

  // A region's simple state is const: mutable S* is only a state of
  // this level, and a region table has none (decision 80, §3.3).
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
