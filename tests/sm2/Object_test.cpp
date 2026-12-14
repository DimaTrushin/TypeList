#include "Lists/SM2/Object.h"

#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using ext::SM2::Create;
using ext::SM2::event;
using ext::SM2::init;
using ext::SM2::state;
using ext::SM2::transition;

namespace {

template<class Table, class... Options>
using Description = ext::SM2::StateMachine<Table, Options...>;

template<class Table, class... Options>
using Machine = ext::SM2::Object<Description<Table, Options...>>;

using Log = std::vector<std::string>;

Log g_log;

void note(std::string entry) {
  g_log.push_back(std::move(entry));
}

Log take() {
  Log out;
  out.swap(g_log);
  return out;
}

// A started object's destructor runs on_exit after take(). That line
// belongs to the test that owned the object.
struct ClearLogAtTestStart : testing::EmptyTestEventListener {
  void OnTestStart(const testing::TestInfo&) override {
    g_log.clear();
  }
};

struct InstallClearLogAtTestStart {
  InstallClearLogAtTestStart() {
    testing::UnitTest::GetInstance()->listeners().Append(
        new ClearLogAtTestStart);
  }
};

InstallClearLogAtTestStart installClearLogAtTestStart;

template<int n>
struct S {
  static constexpr const char* prefix = "S";
  static constexpr int id = n;
  int value = 0;
};

template<int n>
struct E {
  int payload = 0;
};

using S1 = S<1>;
using S2 = S<2>;
using S3 = S<3>;
using E1 = E<1>;
using E2 = E<2>;
using E3 = E<3>;

template<class St>
std::string name() {
  return St::prefix + std::to_string(St::id);
}

template<class St>
void enter(St&) {
  note("enter " + name<St>());
}

template<class St>
void leave(St&) {
  note("exit " + name<St>());
}

template<class St>
void enter_v(St& s) {
  note("enter " + name<St>() + "=" + std::to_string(s.value));
}

template<class St>
void count(St& s) {
  ++s.value;
  note("count " + name<St>() + "=" + std::to_string(s.value));
}

template<class St>
bool fail(St&) {
  note("fail " + name<St>());
  return false;
}

struct Counter {
  int n = 0;
};

struct Sink {
  Log* out = nullptr;
};
//------------------------------------------------------------------------------
// Create: the explicit values of the data
//------------------------------------------------------------------------------

bool data_guard(S1&, const Counter& c, Sink s) {
  s.out->push_back("guard " + std::to_string(c.n));
  return true;
}

void data_exit(Counter& c, S1&, Sink s) {
  s.out->push_back("exit " + std::to_string(++c.n));
}

void data_action(Sink s, Counter& c) {
  s.out->push_back("action " + std::to_string(++c.n));
}

void data_entry(S2&, Sink s, Counter& c) {
  s.out->push_back("entry " + std::to_string(++c.n));
}

struct DataTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[data_guard] / data_action ==
                          state<S2>,
                      state<S1> >>= data_exit, state<S2> <<= data_entry,
                      state<S2> + event<E1> == state<S1>);
  }
};

TEST(SM2Create, ArgumentsAreDataByTypeInAnyOrder) {
  Log out;
  auto sm = Create<Description<DataTable>>(Sink{&out}, Counter{10});
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(out, (Log{"guard 10", "exit 11", "action 12", "entry 13",
                      "guard 13", "exit 14", "action 15", "entry 16"}));
}

TEST(SM2Data, ObjectReadsOwnData) {
  Log out;
  auto sm = Create<Description<DataTable>>(Sink{&out}, Counter{10});
  EXPECT_EQ(sm.data<Counter>().n, 10);
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(sm.data<Counter>().n, 13);
  const auto& view = sm;
  EXPECT_EQ(view.data<Counter>().n, 13);
}

TEST(SM2Create, DataNotPassedAreValueInitialized) {
  Log out;
  auto sm = Create<Description<DataTable>>(Sink{&out});
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(out, (Log{"guard 0", "exit 1", "action 2", "entry 3"}));
}

TEST(SM2Create, LvalueArgumentIsCopied) {
  Log out;
  const Sink sink{&out};
  Counter counter{4};
  auto sm = Create<Description<DataTable>>(sink, counter);
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(counter.n, 4);
  EXPECT_EQ(out.front(), "guard 4");
}

struct Port {
  explicit Port(int n) : number(n) {
  }
  int number;
};

void use_port(Port& p) {
  note("port " + std::to_string(p.number++));
}

struct PortTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_port == state<S2>,
                      state<S2> + event<E1> == state<S1>);
  }
};

TEST(SM2Create, DataWithoutDefaultConstructorFromArguments) {
  auto sm = Create<Description<PortTable>>(Port{80});
  sm.start();
  g_log.clear();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"port 80", "port 81"}));
}

// The default constructor of an object exists iff Create() is valid.
static_assert(std::is_default_constructible_v<Machine<DataTable>>);
static_assert(!std::is_default_constructible_v<Machine<PortTable>>);

TEST(SM2Create, DefaultConstructorIsCreateWithoutArguments) {
  Machine<DataTable> sm;
  EXPECT_FALSE(sm.isStarted());
}

Port open_port(int number, const std::string& host) {
  note("open " + host + ":" + std::to_string(number));
  return Port{number};
}

struct InitPortTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_port == state<S2>,
                      state<S2> + event<E1> == state<S1>, init(open_port));
  }
};

// With init(f) the arguments of Create are the arguments of f, by type.
TEST(SM2Create, InitGetsTheArgumentsByType) {
  const std::string host = "local";
  auto sm = Create<Description<InitPortTable>>(host, 8080);
  EXPECT_EQ(take(), (Log{"open local:8080"}));
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"port 8080"}));
}

static_assert(!std::is_default_constructible_v<Machine<InitPortTable>>);

void bump(int& n) {
  ++n;
}

int count_calls(int& calls) {
  return ++calls;
}

struct InitRefTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / bump == state<S2>,
                      init(count_calls));
  }
};

// A parameter of init(f) by lvalue reference gets the argument itself.
TEST(SM2Create, InitTakesLvalueByReference) {
  int calls = 4;
  [[maybe_unused]] auto sm = Create<Description<InitRefTable>>(calls);
  EXPECT_EQ(calls, 5);
}

struct Pinned {
  explicit Pinned(int n) : id(n) {
    note("acquire " + std::to_string(id));
  }
  Pinned(const Pinned&) = delete;
  Pinned& operator=(const Pinned&) = delete;
  ~Pinned() {
    note("release " + std::to_string(id));
  }
  int id;
};

Pinned acquire(int id) {
  return Pinned{id};
}

void use_pinned(const Pinned& p) {
  note("use " + std::to_string(p.id));
}

struct PinnedTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_pinned == state<S2>,
                      init(acquire));
  }
};

// Data that can be neither copied nor moved are built in place by init(f).
TEST(SM2Create, NonMovableDataBuiltInPlaceByInit) {
  static_assert(!std::is_move_constructible_v<Machine<PinnedTable>>);
  {
    auto sm = Create<Description<PinnedTable>>(3);
    sm.start();
    EXPECT_TRUE(sm.process(E1{}));
  }
  EXPECT_EQ(take(), (Log{"acquire 3", "use 3", "release 3"}));
}

ext::SM2::InitData<Counter, Sink> counter_and_sink(Log& out, int n) {
  return ext::SM2::InitData<Counter, Sink>{Counter{n}, Sink{&out}};
}

struct InitDataTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[data_guard] / data_action ==
                          state<S2>,
                      init(counter_and_sink));
  }
};

// init(f) returns several data as SM2::InitData; the others are T{}.
TEST(SM2Create, InitReturnsSeveralData) {
  Log out;
  auto sm = Create<Description<InitDataTable>>(out, 20);
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(out, (Log{"guard 20", "action 21"}));
}

Counter no_arguments() {
  note("init");
  return Counter{7};
}

void show_counter(const Counter& c) {
  note("counter " + std::to_string(c.n));
}

struct InitNoArgumentsTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / show_counter == state<S2>,
                      init(no_arguments));
  }
};

TEST(SM2Create, DefaultConstructorCallsInit) {
  Machine<InitNoArgumentsTable> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"init", "counter 7"}));
}
//------------------------------------------------------------------------------
// The calls of an object
//------------------------------------------------------------------------------

struct RestartTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / count<S1>,
                      state<S1> + event<E2> == state<S2>,
                      state<S2> + event<E1> == !state<S3>,
                      state<S1> >>= leave<S1>, state<S2> <<= enter<S2>);
  }
};

using Restart = Machine<RestartTable>;

static_assert(Restart::acceptsEvent<E1>);
static_assert(Restart::acceptsEvent<const E1&>);
static_assert(Restart::acceptsEvent<E2&&>);
static_assert(!Restart::acceptsEvent<E3>);
static_assert(!Restart::acceptsEvent<int>);
static_assert(!Restart::acceptsEvent<S1>);
static_assert(Restart::isValidState<S1>);
static_assert(Restart::isValidState<const S3&>);
static_assert(!Restart::isValidState<E1>);

// A parent forwards to a child only the events of the child's table.
template<class Child, class Event>
bool forward(Child& child, Event&& event) {
  if constexpr (Child::template acceptsEvent<Event>)
    return child.process(std::forward<Event>(event));
  else
    return false;
}

TEST(SM2Object, AcceptsSelectsEventsToForward) {
  Restart child;
  child.start();
  g_log.clear();
  EXPECT_FALSE(forward(child, E3{}));
  EXPECT_FALSE(forward(child, 42));
  EXPECT_TRUE(forward(child, E1{}));
  const E2 e2{};
  EXPECT_TRUE(forward(child, e2));
  EXPECT_TRUE(child.isAt<S2>());
  EXPECT_EQ(take(), (Log{"count S1=1", "exit S1", "enter S2"}));
}

TEST(SM2Object, RunningIsStartedAndNotComplete) {
  Restart sm;
  EXPECT_FALSE(sm.isRunning());
  sm.start();
  EXPECT_TRUE(sm.isRunning());
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isComplete());
  EXPECT_TRUE(sm.isStarted());
  EXPECT_FALSE(sm.isRunning());
  take();
}

TEST(SM2Object, StateIfGivesCurrentState) {
  Restart sm;
  EXPECT_EQ(sm.stateIf<S1>(), nullptr);
  sm.start();
  sm.stateIf<S1>()->value = 5;
  const Restart& view = sm;
  ASSERT_NE(view.stateIf<const S1&>(), nullptr);
  EXPECT_EQ(view.stateIf<S1>()->value, 5);
  EXPECT_EQ(view.stateIf<S2>(), nullptr);
  take();
}

// The flag of a running call takes the tail padding of the node.
static_assert(sizeof(Restart) ==
              sizeof(ext::SM2::detail::Node<Description<RestartTable>>));

#ifndef NDEBUG
// The call of the object from a function of its own table.
void (*g_hook)() = nullptr;

void run_hook() {
  g_hook();
}

struct HookTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / run_hook == state<S2>);
  }
};

using Hooked = Machine<HookTable>;

Hooked* g_hooked = nullptr;

TEST(SM2ObjectDeathTest, FunctionOfTableCallingItsMachineAsserts) {
  Hooked sm;
  g_hooked = &sm;
  g_hook = +[] { g_hooked->reset(); };
  sm.start();
  EXPECT_DEATH(sm.process(E1{}), "MUST NOT start, process or reset");
}

// A copy of an object made in a call of it is not in a call.
TEST(SM2Object, CopyMadeInCallIsNotInCall) {
  Hooked sm;
  g_hooked = &sm;
  g_hook = +[] {
    Hooked copy = *g_hooked;
    copy.reset();
    note("copy reset");
  };
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"copy reset"}));
}

struct Named {
  std::string name = "named";
};

// Named makes the copy of the variant a call, which copies the bytes of S1.
struct HookNamedTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / run_hook == state<S2>,
                      state<S2> + event<E2> == state<Named>);
  }
};

using HookedNamed = Machine<HookNamedTable>;

static_assert(sizeof(HookedNamed) ==
              sizeof(ext::SM2::detail::Node<Description<HookNamedTable>>));

HookedNamed* g_named = nullptr;

// The flag of the target, in the tail padding of the node, stays.
TEST(SM2Object, CopyIntoObjectKeepsItsFlag) {
  HookedNamed sm;
  g_named = &sm;
  g_hook = +[] {
    HookedNamed copy;
    copy.start();
    copy = *g_named;
    copy.reset();
    note("copy reset");
  };
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"copy reset"}));
}
#endif
//------------------------------------------------------------------------------
// Data
//------------------------------------------------------------------------------

struct Resource {
  int id = 7;
};

// The listed data may hold types that no function uses.
TEST(SM2Data, ExplicitDataListMayHoldUnusedTypes) {
  Log out;
  auto sm =
      Create<Description<DataTable, ext::SM2::Data<Sink, Resource, Counter>>>(
          Counter{3}, Sink{&out}, Resource{});
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(out.front(), "guard 3");
}

struct Threshold {
  int value = 0;
};

struct Reading : Threshold {};

bool above_threshold(const Threshold& t) {
  note("threshold " + std::to_string(t.value));
  return t.value > 0;
}

struct ThresholdTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<Reading>[above_threshold] ==
                      state<S2>);
  }
};

TEST(SM2Data, ListedBaseOfEventIsData) {
  auto sm = Create<Description<ThresholdTable, ext::SM2::Data<Threshold>>>(
      Threshold{2});
  sm.start();
  g_log.clear();
  EXPECT_TRUE(sm.process(Reading{{-5}}));
  EXPECT_EQ(take(), (Log{"threshold 2"}));
}

bool ref_guard(const E1& e, const S1& s) {
  note("guard " + std::to_string(e.payload + s.value));
  return true;
}

bool value_guard(S1 s, E2 e) {
  note("guard " + std::to_string(e.payload + s.value));
  return true;
}

void by_value_action(E1 e, Counter c, S1 s) {
  c.n += 100;
  s.value += 100;
  note("value action " + std::to_string(e.payload));
}

S2 next_of(const S1& from, Counter& c) {
  ++c.n;
  return S2{from.value + 1};
}

void const_entry(const Counter& c, const S2& s) {
  note("entry " + std::to_string(c.n) + " " + std::to_string(s.value));
}

S1 two() {
  return S1{2};
}

struct VariantsTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>(two) + event<E1>[ref_guard] / by_value_action,
                      state<S1> + event<E2>[value_guard] == state<S2>(next_of),
                      state<S2> <<= const_entry);
  }
};

// Parameter order does not matter; S, S&, const S& are all fed; by-value
// parameters get copies.
TEST(SM2Data, ParameterOrderAndQualifiersAreFree) {
  auto sm = Create<Description<VariantsTable>>(Counter{5});
  sm.start();
  EXPECT_TRUE(sm.process(E1{1}));
  EXPECT_TRUE(sm.process(E2{1}));
  EXPECT_EQ(take(), (Log{"guard 3", "value action 1", "guard 3", "entry 6 3"}));
}

TEST(SM2Data, ConstEventsAreAccepted) {
  auto sm = Create<Description<VariantsTable>>(Counter{5});
  sm.start();
  const E1 e1{1};
  EXPECT_TRUE(sm.process(e1));
  EXPECT_TRUE(sm.process(std::move(e1)));
  const E2 e2{1};
  EXPECT_TRUE(sm.process(e2));
  EXPECT_EQ(take(), (Log{"guard 3", "value action 1", "guard 3",
                         "value action 1", "guard 3", "entry 6 3"}));
}

constexpr auto positive_payload = [](const E1& e) {
  note("lambda " + std::to_string(e.payload));
  return e.payload > 0;
};

struct LambdaTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[positive_payload] == state<S2>);
  }
};

TEST(SM2Data, CaptureLessLambdaAsGuard) {
  Machine<LambdaTable> sm;
  sm.start();
  EXPECT_FALSE(sm.process(E1{0}));
  EXPECT_TRUE(sm.process(E1{1}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{"lambda 0", "lambda 1"}));
}

struct FreshStateTable {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<S1> + event<E1> == state<S2>, state<S2> + event<E1> == state<S1>,
        state<S1> + event<E2> / count<S1>, state<S2> + event<E2> / count<S2>);
  }
};

TEST(SM2Data, StateKeepsDataUntilLeftAndIsFreshOnEntry) {
  Machine<FreshStateTable> sm;
  sm.start();
  sm.process(E2{});
  sm.process(E2{});
  sm.process(E1{});
  sm.process(E2{});
  sm.process(E1{});
  sm.process(E2{});
  EXPECT_EQ(take(),
            (Log{"count S1=1", "count S1=2", "count S2=1", "count S1=1"}));
}

struct Raw {
  static constexpr const char* prefix = "Raw";
  static constexpr int id = 0;
  int value;
};

struct Locked {
  Locked() = default;
  Locked(Locked&&) = default;
  Locked& operator=(Locked&&) = delete;
};

struct LockedTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<Locked>,
                      state<Locked> + event<E1> == state<Raw>,
                      state<Raw> <<= enter_v<Raw>);
  }
};

// States are built in place, so they need not be move-assignable; a state
// entered by an edge is value-initialized like one entered by start().
TEST(SM2Data, StatesAreValueInitializedAndNeedNotBeAssignable) {
  Machine<LockedTable> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<Locked>());
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<Raw>());
  EXPECT_EQ(take(), (Log{"enter Raw0=0"}));
}
//------------------------------------------------------------------------------
// Edges
//------------------------------------------------------------------------------

struct MarkedDuplicateTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[fail<S1>] == state<S2>,
                      state<S1> + event<E1>[fail<S1>] == !state<S2>,
                      state<S1> + event<E2> == state<S2>);
  }
};

TEST(SM2Edges, RowsDifferingInMarkersAreOneEdge) {
  Machine<MarkedDuplicateTable> sm;
  sm.start();
  EXPECT_FALSE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"fail S1"}));
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.isComplete());
}
//------------------------------------------------------------------------------
// Copy, move, assignment
//------------------------------------------------------------------------------

struct PingTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> + event<E1> == state<S1>,
                      state<S1> <<= enter<S1>, state<S1> >>= leave<S1>,
                      state<S2> <<= enter<S2>, state<S2> >>= leave<S2>);
  }
};

using Ping = Machine<PingTable>;

TEST(SM2Copy, CopyIsIndependentDestructionExitsEach) {
  {
    Ping a;
    a.start();
    take();
    Ping b(a);
    const Ping c = std::as_const(a);
    EXPECT_TRUE(b.isAt<S1>());
    EXPECT_TRUE(c.isAt<S1>());
    EXPECT_TRUE(b.process(E1{}));
    EXPECT_TRUE(a.isAt<S1>());
    EXPECT_EQ(take(), (Log{"exit S1", "enter S2"}));
  }
  // Destruction order: c (S1), b (S2), a (S1).
  EXPECT_EQ(take(), (Log{"exit S1", "exit S2", "exit S1"}));
}

TEST(SM2Copy, MoveLeavesSourceIdle) {
  {
    Ping a;
    a.start();
    take();
    Ping b(std::move(a));
    EXPECT_FALSE(a.isStarted());
    EXPECT_TRUE(b.isAt<S1>());
    EXPECT_EQ(take(), (Log{}));
  }
  EXPECT_EQ(take(), (Log{"exit S1"}));
}

TEST(SM2Copy, AssignmentCallsNoOnExit) {
  Ping a;
  Ping b;
  a.start();
  b.start();
  b.process(E1{});
  take();
  b = a;
  EXPECT_TRUE(b.isAt<S1>());
  EXPECT_EQ(take(), (Log{}));

  b.process(E1{});
  take();
  b = std::move(a);
  EXPECT_TRUE(b.isAt<S1>());
  EXPECT_FALSE(a.isStarted());
  EXPECT_EQ(take(), (Log{}));

  Ping& alias = b;
  b = alias;
  EXPECT_TRUE(b.isAt<S1>());
  EXPECT_EQ(take(), (Log{}));

  b = std::move(alias);
  EXPECT_TRUE(b.isAt<S1>());
  EXPECT_EQ(take(), (Log{}));
}

struct MoveOnlyState {
  std::unique_ptr<int> p;
};

struct MoveOnlyData {
  std::unique_ptr<int> p;
};

void show_data(const MoveOnlyData& d) {
  note(d.p ? "data " + std::to_string(*d.p) : "no data");
}

struct MoveOnlyStateTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<MoveOnlyState>);
  }
};

struct MoveOnlyDataTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / show_data == state<S2>,
                      state<S2> + event<E1> == state<S1>);
  }
};

// An object has copy operations only if its states and data are copyable;
// it is movable anyway.
TEST(SM2Copy, CopyOperationsNeedCopyableStatesAndData) {
  using StateMoveOnly = Machine<MoveOnlyStateTable>;
  using DataMoveOnly = Machine<MoveOnlyDataTable>;
  EXPECT_FALSE((std::is_copy_constructible_v<StateMoveOnly>));
  EXPECT_FALSE((std::is_copy_assignable_v<StateMoveOnly>));
  EXPECT_FALSE((std::is_copy_constructible_v<DataMoveOnly>));
  EXPECT_FALSE((std::is_copy_assignable_v<DataMoveOnly>));
  EXPECT_TRUE((std::is_copy_constructible_v<Ping>));
  EXPECT_TRUE((std::is_copy_assignable_v<Ping>));

  StateMoveOnly a;
  a.start();
  EXPECT_TRUE(a.process(E1{}));
  StateMoveOnly b(std::move(a));
  EXPECT_TRUE(b.isAt<MoveOnlyState>());
  a = std::move(b);
  EXPECT_TRUE(a.isAt<MoveOnlyState>());
  EXPECT_FALSE(b.isStarted());
}

// The data of a moved-from object are moved from.
TEST(SM2Copy, MovedFromObjectHasMovedFromData) {
  auto a = Create<Description<MoveOnlyDataTable>>(
      MoveOnlyData{std::make_unique<int>(9)});
  auto b = std::move(a);
  a.start();
  b.start();
  EXPECT_TRUE(a.process(E1{}));
  EXPECT_TRUE(b.process(E1{}));
  EXPECT_EQ(take(), (Log{"no data", "data 9"}));
}

// A move calls no on_exit, so it is noexcept if the states and the data
// are nothrow movable, whatever the on_exit.
TEST(SM2Copy, MoveIsNoexceptIfStatesAndDataAre) {
  EXPECT_TRUE(std::is_nothrow_move_constructible_v<Ping>);
  EXPECT_TRUE(std::is_nothrow_move_assignable_v<Ping>);
}

// An object is made by Create or by its default constructor only.
static_assert(!std::is_constructible_v<Ping, int>);
static_assert(!std::is_constructible_v<Machine<DataTable>, Counter>);
static_assert(!std::is_convertible_v<Counter, Machine<DataTable>>);
//------------------------------------------------------------------------------
// Exceptions of copy, move, assignment
//------------------------------------------------------------------------------

bool g_move_throws = false;

struct ThrowingMove {
  ThrowingMove() = default;
  ThrowingMove(const ThrowingMove&) = default;
  ThrowingMove(ThrowingMove&&) {
    if (g_move_throws)
      throw std::runtime_error("move");
  }
  ThrowingMove& operator=(const ThrowingMove&) = default;
  ThrowingMove& operator=(ThrowingMove&&) {
    if (g_move_throws)
      throw std::runtime_error("move");
    return *this;
  }
};

void use_throwing_move(ThrowingMove&) {
}

struct ThrowingMoveTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_throwing_move == state<S2>,
                      state<S1> >>= leave<S1>);
  }
};

// A throwing move of the data propagates and leaves the source as it was;
// the move assignment moves the data first, so the target keeps its state.
TEST(SM2Exceptions, ThrowingMoveOfDataPropagates) {
  using Target = Machine<ThrowingMoveTable>;
  EXPECT_FALSE(std::is_nothrow_move_constructible_v<Target>);
  EXPECT_FALSE(std::is_nothrow_move_assignable_v<Target>);
  {
    Target source;
    Target target;
    source.start();
    target.start();
    g_log.clear();
    g_move_throws = true;
    EXPECT_THROW(Target{std::move(source)}, std::runtime_error);
    EXPECT_TRUE(source.isAt<S1>());
    EXPECT_THROW(target = std::move(source), std::runtime_error);
    g_move_throws = false;
    EXPECT_TRUE(target.isAt<S1>());
    EXPECT_TRUE(source.isAt<S1>());
    EXPECT_EQ(take(), (Log{}));
  }
  // Both machines are still started. Destruction is their exit.
  EXPECT_EQ(take(), (Log{"exit S1", "exit S1"}));
}

Counter throwing_init() {
  throw std::runtime_error("init");
}

struct ThrowingInitTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / show_counter == state<S2>,
                      init(throwing_init));
  }
};

TEST(SM2Exceptions, ThrowingInitPropagatesFromCreate) {
  EXPECT_THROW(Create<Description<ThrowingInitTable>>(), std::runtime_error);
}
} // namespace
