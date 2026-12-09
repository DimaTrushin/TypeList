#include "Lists/SM2/Table.h"

#include <gtest/gtest.h>

#include <type_traits>

using ext::SM2::event;
using ext::SM2::init;
using ext::SM2::parallel;
using ext::SM2::region;
using ext::SM2::state;
using ext::SM2::Table;
using ext::SM2::transition;

namespace Core = ext::SM2::Core;
namespace Row = ext::SM2::Row;
namespace TL = ext::TL;
namespace Values = ext::Values;

namespace {

template<int n>
struct S {
  int value = 0;
};

template<int n>
struct E {};

using S1 = S<1>;
using S2 = S<2>;
using S3 = S<3>;
using E1 = E<1>;
using E2 = E<2>;

template<class St>
bool pass(St&) {
  return true;
}

template<class From, class To>
void act(From&, To&) {
}

template<class St>
void stay(St&) {
}

template<class St>
void enter(St&) {
}

template<class St>
void leave(St&) {
}

S1 makeS1() {
  return S1{1};
}

S2 makeS2() {
  return S2{2};
}

S2 otherS2() {
  return S2{3};
}

S3 makeS3() {
  return S3{3};
}

template<auto f>
using W = Values::Value_t<decltype(f), f>;

using NoGuard = Core::NoGuard;
using NoAction = Core::NoAction;
using Core::NoFactory;
using Pass1 = W<&pass<S1>>;
using Act12 = W<&act<S1, S2>>;
using Stay1 = W<&stay<S1>>;

template<class Src, class Ev, class G, class A, class Tgt, class Fy = NoFactory>
using Edge = Row::Edge<Src, Ev, G, A, Tgt, Fy>;

template<class T, class Expected>
constexpr bool hasEdges = std::is_same_v<typename Table<T>::Edges, Expected>;

template<class T, class Expected>
constexpr bool hasStates = std::is_same_v<typename Table<T>::States, Expected>;

template<class T, class Expected>
constexpr bool hasEvents = std::is_same_v<typename Table<T>::Events, Expected>;

template<class T, class Expected>
constexpr bool hasInitialStates =
    std::is_same_v<typename Table<T>::InitialStates, Expected>;

template<class T, class Expected>
constexpr bool hasFinalStates =
    std::is_same_v<typename Table<T>::FinalStates, Expected>;

template<class T, class Expected>
constexpr bool hasOnEntries =
    std::is_same_v<typename Table<T>::OnEntries, Expected>;

template<class T, class Expected>
constexpr bool hasOnExits =
    std::is_same_v<typename Table<T>::OnExits, Expected>;

template<int form>
struct EvTable {
  constexpr auto operator()() const noexcept {
    if constexpr (form == 0)
      return transition(*state<S1> + event<E1>[pass<S1>] / act<S1, S2> ==
                        state<S2>);
    else if constexpr (form == 1)
      return transition(*state<S1> + event<E1>[pass<S1>] == state<S2>);
    else if constexpr (form == 2)
      return transition(*state<S1> + event<E1> / act<S1, S2> == state<S2>);
    else if constexpr (form == 3)
      return transition(*state<S1> + event<E1> == state<S2>);
    else if constexpr (form == 4)
      return transition(state<S2> <= *state<S1> + event<E1>);
    else if constexpr (form == 5)
      return transition(state<S2> <= *state<S1> + event<E1>[pass<S1>]);
    else if constexpr (form == 6)
      return transition(state<S2> <=
                        *state<S1> + event<E1>[pass<S1>] / act<S1, S2>);
    else
      return transition(state<S2> <= *state<S1> + event<E1> / act<S1, S2>);
  }
};

template<class T>
constexpr bool isS1ToS2 =
    hasStates<T, TL::List<S1, S2>> && hasInitialStates<T, TL::List<S1>> &&
    hasFinalStates<T, TL::List<>> && hasOnEntries<T, TL::List<>> &&
    hasOnExits<T, TL::List<>>;

TEST(SM2Table, EventTransitionForms) {
  static_assert(hasEdges<EvTable<0>, TL::List<Edge<S1, E1, Pass1, Act12, S2>>>);
  static_assert(
      hasEdges<EvTable<1>, TL::List<Edge<S1, E1, Pass1, NoAction, S2>>>);
  static_assert(
      hasEdges<EvTable<2>, TL::List<Edge<S1, E1, NoGuard, Act12, S2>>>);
  static_assert(
      hasEdges<EvTable<3>, TL::List<Edge<S1, E1, NoGuard, NoAction, S2>>>);
  static_assert(
      std::is_same_v<Table<EvTable<4>>::Edges, Table<EvTable<3>>::Edges>);
  static_assert(
      std::is_same_v<Table<EvTable<5>>::Edges, Table<EvTable<1>>::Edges>);
  static_assert(
      std::is_same_v<Table<EvTable<6>>::Edges, Table<EvTable<0>>::Edges>);
  static_assert(
      std::is_same_v<Table<EvTable<7>>::Edges, Table<EvTable<2>>::Edges>);
  static_assert(isS1ToS2<EvTable<0>> && isS1ToS2<EvTable<5>>);
  static_assert(hasEvents<EvTable<0>, TL::List<E1>>);
}

template<int form>
struct AnonTable {
  constexpr auto operator()() const noexcept {
    if constexpr (form == 0)
      return transition((*state<S1>)[pass<S1>] / act<S1, S2> == state<S2>);
    else if constexpr (form == 1)
      return transition((*state<S1>)[pass<S1>] == state<S2>);
    else if constexpr (form == 2)
      return transition(*state<S1> / act<S1, S2> == state<S2>);
    else if constexpr (form == 3)
      return transition(*state<S1> == state<S2>);
    else if constexpr (form == 4)
      return transition(state<S2> <= *state<S1>);
    else if constexpr (form == 5)
      return transition(state<S2> <= (*state<S1>)[pass<S1>]);
    else if constexpr (form == 6)
      return transition(state<S2> <= (*state<S1>)[pass<S1>] / act<S1, S2>);
    else
      return transition(state<S2> <= *state<S1> / act<S1, S2>);
  }
};

TEST(SM2Table, AnonymousTransitionForms) {
  static_assert(
      hasEdges<AnonTable<0>, TL::List<Edge<S1, void, Pass1, Act12, S2>>>);
  static_assert(
      hasEdges<AnonTable<1>, TL::List<Edge<S1, void, Pass1, NoAction, S2>>>);
  static_assert(
      hasEdges<AnonTable<2>, TL::List<Edge<S1, void, NoGuard, Act12, S2>>>);
  static_assert(
      hasEdges<AnonTable<3>, TL::List<Edge<S1, void, NoGuard, NoAction, S2>>>);
  static_assert(
      std::is_same_v<Table<AnonTable<4>>::Edges, Table<AnonTable<3>>::Edges>);
  static_assert(
      std::is_same_v<Table<AnonTable<5>>::Edges, Table<AnonTable<1>>::Edges>);
  static_assert(
      std::is_same_v<Table<AnonTable<6>>::Edges, Table<AnonTable<0>>::Edges>);
  static_assert(
      std::is_same_v<Table<AnonTable<7>>::Edges, Table<AnonTable<2>>::Edges>);
  static_assert(isS1ToS2<AnonTable<0>> && isS1ToS2<AnonTable<4>>);
  static_assert(hasEvents<AnonTable<0>, TL::List<>>);
}

template<int form>
struct InternalTable {
  constexpr auto operator()() const noexcept {
    if constexpr (form == 0)
      return transition(*state<S1> + event<E1>[pass<S1>] / stay<S1>,
                        state<S1> <<= enter<S1>, state<S1> >>= leave<S1>);
    else
      return transition(*state<S1> + event<E1> / stay<S1>,
                        state<S1> <<= enter<S1>, state<S1> >>= leave<S1>);
  }
};

TEST(SM2Table, InternalTransitionForms) {
  static_assert(
      hasEdges<InternalTable<0>, TL::List<Edge<S1, E1, Pass1, Stay1, void>>>);
  static_assert(
      hasEdges<InternalTable<1>, TL::List<Edge<S1, E1, NoGuard, Stay1, void>>>);
  static_assert(hasStates<InternalTable<0>, TL::List<S1>>);
  static_assert(hasInitialStates<InternalTable<0>, TL::List<S1>>);
  static_assert(hasEvents<InternalTable<0>, TL::List<E1>>);
  static_assert(hasOnEntries<InternalTable<0>,
                             TL::List<Row::OnEntry<S1, W<&enter<S1>>>>>);
  static_assert(
      hasOnExits<InternalTable<0>, TL::List<Row::OnExit<S1, W<&leave<S1>>>>>);
}

template<int form>
struct EntryExitTable {
  constexpr auto operator()() const noexcept {
    constexpr auto en = enter<S2>;
    constexpr auto ex = leave<S2>;
    constexpr auto e1 = *state<S1> + event<E1> == state<S2>;
    constexpr auto e2 = state<S2> + event<E2> == state<S3>;
    if constexpr (form == 0)
      return transition(e1, e2, state<S2> <<= en, state<S2> >>= ex);
    else if constexpr (form == 1)
      return transition(e1, e2, en >>= state<S2>, ex <<= state<S2>);
    else if constexpr (form == 2)
      return transition(e1, e2, en >>= state<S2> >>= ex);
    else if constexpr (form == 3)
      return transition(e1, e2, ex <<= state<S2> <<= en);
    else if constexpr (form == 4)
      return transition(e1, e2, (state<S2> <<= en) >>= ex);
    else if constexpr (form == 5)
      return transition(e1, e2, (state<S2> >>= ex) <<= en);
    else if constexpr (form == 6)
      return transition(e1, e2, (en >>= state<S2>) >>= ex);
    else if constexpr (form == 7)
      return transition(e1, e2, (ex <<= state<S2>) <<= en);
    else
      return transition(e1, e2, state<S2> <<= en, en >>= state<S2>,
                        state<S2> >>= ex, ex <<= state<S2>);
  }
};

template<class T>
constexpr bool hasS2EntryExit =
    hasOnEntries<T, TL::List<Row::OnEntry<S2, W<&enter<S2>>>>> &&
    hasOnExits<T, TL::List<Row::OnExit<S2, W<&leave<S2>>>>> &&
    hasStates<T, TL::List<S2, S1, S3>> && hasEvents<T, TL::List<E1, E2>> &&
    std::is_same_v<typename Table<T>::template OnEntriesOf<S2>,
                   typename Table<T>::OnEntries> &&
    std::is_same_v<typename Table<T>::template OnExitsOf<S1>, TL::List<>>;

TEST(SM2Table, EntryExitForms) {
  static_assert(hasS2EntryExit<EntryExitTable<0>>);
  static_assert(hasS2EntryExit<EntryExitTable<1>>);
  static_assert(hasS2EntryExit<EntryExitTable<2>>);
  static_assert(hasS2EntryExit<EntryExitTable<3>>);
  static_assert(hasS2EntryExit<EntryExitTable<4>>);
  static_assert(hasS2EntryExit<EntryExitTable<5>>);
  static_assert(hasS2EntryExit<EntryExitTable<6>>);
  static_assert(hasS2EntryExit<EntryExitTable<7>>);
  static_assert(hasS2EntryExit<EntryExitTable<8>>);
}

struct MarkerTable {
  constexpr auto operator()() const noexcept {
    return transition(state<S2> + event<E1> == state<S1>,
                      state<S1> + event<E1> == !state<S3>, *state<S2>,
                      !state<S1>);
  }
};

TEST(SM2Table, StandaloneInitialAndFinalEntries) {
  static_assert(hasStates<MarkerTable, TL::List<S2, S1, S3>>);
  static_assert(hasInitialStates<MarkerTable, TL::List<S2>>);
  static_assert(hasFinalStates<MarkerTable, TL::List<S1, S3>>);
  static_assert(
      hasEdges<MarkerTable, TL::List<Edge<S2, E1, NoGuard, NoAction, S1>,
                                     Edge<S1, E1, NoGuard, NoAction, S3>>>);
}

struct MergedTable {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<S1> + event<E1> == state<S2>, state<S2> + event<E2> == state<S1>,
        state<S1> + event<E1> == !state<S2>, state<S2> <= state<S1> + event<E1>,
        state<S1> + event<E1> == state<S2>(makeS2),
        state<S1> + event<E1> == state<S2>(otherS2));
  }
};

TEST(SM2Table, RowsDifferingInMarksAreOneEdge) {
  using Plain = Edge<S1, E1, NoGuard, NoAction, S2>;
  using Back = Edge<S2, E2, NoGuard, NoAction, S1>;
  using Made = Edge<S1, E1, NoGuard, NoAction, S2, W<&makeS2>>;
  using Other = Edge<S1, E1, NoGuard, NoAction, S2, W<&otherS2>>;
  static_assert(hasEdges<MergedTable, TL::List<Plain, Back, Made, Other>>);
  static_assert(hasInitialStates<MergedTable, TL::List<S1>>);
  static_assert(hasFinalStates<MergedTable, TL::List<S2>>);
}

struct FactoryTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>(makeS1) + event<E1> == state<S2>(makeS2),
                      state<S2> + event<E1> == state<S3>,
                      state<S3>(makeS3) + event<E2> == state<S1>,
                      state<S2>(otherS2), !state<S3>);
  }
};

TEST(SM2Table, Factories) {
  using Lists = Table<FactoryTable>;
  static_assert(
      std::is_same_v<Lists::MarkerFactories,
                     TL::List<Row::Mention<S1, Core::Initial, W<&makeS1>,
                                           Row::Place::Source>>>);
  static_assert(
      std::is_same_v<Lists::StateFactories,
                     TL::List<Row::Mention<S2, Core::Regular, W<&otherS2>,
                                           Row::Place::Entry>>>);
  static_assert(
      std::is_same_v<Lists::SourceFactories,
                     TL::List<Row::Mention<S3, Core::Regular, W<&makeS3>,
                                           Row::Place::Source>>>);
  static_assert(
      std::is_same_v<TL::fast::Front<Lists::Edges>,
                     Edge<S1, E1, NoGuard, NoAction, S2, W<&makeS2>>>);
  static_assert(std::is_same_v<Lists::States, TL::List<S2, S3, S1>>);
  static_assert(std::is_same_v<Lists::InitialStates, TL::List<S1>>);
  static_assert(std::is_same_v<Lists::FinalStates, TL::List<S3>>);
}

struct Above {
  int limit;
  constexpr bool operator()(const S1& s) const noexcept {
    return s.value > limit;
  }
};

struct Add {
  int amount;
  constexpr void operator()(S2& s) const noexcept {
    s.value += amount;
  }
};

struct ConstantsTable {
  constexpr auto operator()() const noexcept {
    return transition((*state<S1>)[Above{5}] == state<S2>,
                      state<S1>[Above{7}] == state<S2>, Add{10} >>= state<S2>);
  }
};

TEST(SM2Table, FunctionObjectsWithConstants) {
  using Edges = Table<ConstantsTable>::Edges;
  using Above5 = TL::fast::Front<Edges>::Guard;
  static_assert(Above5::value.limit == 5);
  static_assert(TL::fast::Size<Edges> == 2);
  using OnEntry = TL::fast::Front<Table<ConstantsTable>::OnEntries>;
  static_assert(OnEntry::Action::value.amount == 10);
  S2 s{1};
  OnEntry::Action::value(s);
  EXPECT_EQ(s.value, 11);
}

struct NotATable {
  int operator()() const noexcept {
    return 0;
  }
};

struct WithUnsupported {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> + event<E2>);
  }
};

TEST(SM2Table, NotATableAndUnsupportedEntries) {
  static_assert(!Table<NotATable>::isTable);
  static_assert(!Table<int>::isTable);
  static_assert(std::is_same_v<Table<NotATable>::States, TL::List<>>);
  static_assert(std::is_same_v<Table<int>::Edges, TL::List<>>);
  static_assert(Table<WithUnsupported>::isTable);
  using Unsupported = Table<WithUnsupported>::Unsupported;
  static_assert(TL::fast::Size<Unsupported> == 1);
  static_assert(hasStates<WithUnsupported, TL::List<S1, S2>>);
}

int openDevice() {
  return 3;
}

struct InitTable {
  constexpr auto operator()() const noexcept {
    return transition(init(openDevice), *state<S1> + event<E1> == state<S2>,
                      region<S2>());
  }
};

struct RegionTable {
  constexpr auto operator()() const noexcept {
    return parallel(init(openDevice), region<S1>(), region<S2>(makeS2));
  }
};

TEST(SM2Table, InitAndRegionEntries) {
  using Lists = Table<InitTable>;
  static_assert(Lists::isTable && !Lists::isRegionTable);
  static_assert(
      std::is_same_v<Lists::Inits, TL::List<Row::Init<W<&openDevice>>>>);
  static_assert(TL::fast::Size<Lists::Unsupported> == 1);
  static_assert(hasStates<InitTable, TL::List<S1, S2>>);

  using Regions = Table<RegionTable>;
  static_assert(Regions::isRegionTable && !Regions::isTable);
  static_assert(!Regions::hasRejected);
  static_assert(std::is_same_v<Regions::Edges, TL::List<>>);
  static_assert(std::is_same_v<Regions::Inits, TL::List<>>);
}

struct EmptyTable {
  constexpr auto operator()() const noexcept {
    return transition();
  }
};

TEST(SM2Table, EmptyTable) {
  static_assert(Table<EmptyTable>::isTable);
  static_assert(std::is_same_v<Table<EmptyTable>::States, TL::List<>>);
  static_assert(std::is_same_v<Table<EmptyTable>::Edges, TL::List<>>);
}

} // namespace
