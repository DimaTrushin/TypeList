#include "Lists/SM2/Object.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using ext::SM2::event;
using ext::SM2::state;
using ext::SM2::transition;

namespace {

template<class Table, class... Options>
using Machine = ext::SM2::Object<ext::SM2::StateMachine<Table, Options...>>;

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
using S4 = S<4>;
using E1 = E<1>;
using E2 = E<2>;
using E3 = E<3>;
using E4 = E<4>;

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
void leave_v(St& s) {
  note("exit " + name<St>() + "=" + std::to_string(s.value));
}

template<class St>
void act(St&) {
  note("action " + name<St>());
}

template<class St>
void count(St& s) {
  ++s.value;
  note("count " + name<St>() + "=" + std::to_string(s.value));
}

template<class St, int tag = 0>
std::string tagged(const char* what) {
  return what + (" " + name<St>()) +
         (tag == 0 ? std::string() : "#" + std::to_string(tag));
}

template<class St, int tag = 0>
bool pass(St&) {
  note(tagged<St, tag>("pass"));
  return true;
}

template<class St, int tag = 0>
bool fail(St&) {
  note(tagged<St, tag>("fail"));
  return false;
}

struct Counter {
  int n = 0;
};
//------------------------------------------------------------------------------
// Edges
//------------------------------------------------------------------------------

struct FirstMatchTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[fail<S1>] == state<S2>,
                      state<S1> + event<E1>[pass<S1, 1>] == state<S3>,
                      state<S1> + event<E1>[pass<S1, 2>] == state<S4>,
                      state<S1> + event<E2>[fail<S1, 3>] == state<S3>,
                      state<S1> + event<E2> == state<S2>);
  }
};

TEST(SM2Flat, FirstPassingEdgeInTableOrderWins) {
  Machine<FirstMatchTable> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<S3>());
  EXPECT_EQ(take(), (Log{"fail S1", "pass S1#1"}));

  // An unguarded last edge is the "else" branch.
  sm.start();
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{"fail S1#3"}));
}

struct InternalCountTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / count<S1>,
                      state<S1> + event<E2>[fail<S1>] / count<S1>,
                      state<S1> <<= enter<S1>, state<S1> >>= leave<S1>);
  }
};

TEST(SM2Flat, InternalEdgeSkipsEntryAndExit) {
  Machine<InternalCountTable> sm;
  sm.start();
  EXPECT_EQ(take(), (Log{"enter S1"}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_FALSE(sm.process(E2{}));
  EXPECT_TRUE(sm.isAt<S1>());
  EXPECT_EQ(take(), (Log{"count S1=1", "count S1=2", "fail S1"}));
}

struct SelfLoopTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / count<S1> == state<S1>,
                      state<S1> + event<E2> / count<S1>,
                      state<S1> <<= enter_v<S1>, state<S1> >>= leave_v<S1>);
  }
};

// An external self-loop destroys its state and builds a new one.
TEST(SM2Flat, ExternalSelfLoopRebuildsState) {
  Machine<SelfLoopTable> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_EQ(take(), (Log{"enter S1=0", "count S1=1", "exit S1=1", "count S1=2",
                         "enter S1=0", "count S1=1"}));
}

struct PayloadTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[scale] / show == state<S2>,
                      state<S2> + event<E2> / show_const);
  }

  static bool scale(E1& e) {
    note("guard " + std::to_string(e.payload));
    e.payload *= 10;
    return true;
  }

  static void show(const S1&, E1 e) {
    note("action " + std::to_string(e.payload));
  }

  static void show_const(const E2& e, S2&) {
    note("internal " + std::to_string(e.payload));
  }
};

// The functions get the event given to process() as an lvalue.
TEST(SM2Flat, EventReachesGuardAndAction) {
  Machine<PayloadTable> sm;
  sm.start();
  E1 e{4};
  EXPECT_TRUE(sm.process(e));
  EXPECT_EQ(e.payload, 40);
  const E2 constant{7};
  EXPECT_TRUE(sm.process(constant));
  EXPECT_TRUE(sm.process(E2{8}));
  EXPECT_EQ(take(), (Log{"guard 4", "action 40", "internal 7", "internal 8"}));
}
//------------------------------------------------------------------------------
// Anonymous edges
//------------------------------------------------------------------------------

struct ChainTable {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<S1> + event<E1> == state<S2>, state<S2> == state<S3>,
        state<S3> / act<S3> == state<S4>, state<S1> >>= leave<S1>,
        enter<S2> >>= state<S2> >>= leave<S2>,
        enter<S3> >>= state<S3> >>= leave<S3>, state<S4> <<= enter<S4>);
  }
};

TEST(SM2FlatAnonymous, ChainRunsAfterEventTransition) {
  Machine<ChainTable> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<S4>());
  EXPECT_EQ(take(), (Log{"exit S1", "enter S2", "exit S2", "enter S3",
                         "exit S3", "action S3", "enter S4"}));
}

struct StartChainTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> == state<S2>, state<S2>[fail<S2>] == state<S3>,
                      state<S2> + event<E1> == state<S3>,
                      enter<S1> >>= state<S1> >>= leave<S1>,
                      state<S2> <<= enter<S2>);
  }
};

TEST(SM2FlatAnonymous, ChainRunsAfterStartAndStopsAtFalseGuard) {
  Machine<StartChainTable> sm;
  sm.start();
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{"enter S1", "exit S1", "enter S2", "fail S2"}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<S3>());
}

struct Mode {
  int branch = 0;
};

void choose(E1& e, Mode& m) {
  m.branch = e.payload;
}

template<int b>
bool branch_is(const Mode& m) {
  note("branch " + std::to_string(b) + "?");
  return m.branch == b;
}

struct BranchTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / choose == state<S2>,
                      state<S2>[branch_is<1>] == state<S3>,
                      state<S2>[branch_is<2>] == state<S4>,
                      state<S3> + event<E2> == state<S1>,
                      state<S4> + event<E2> == state<S1>);
  }
};

TEST(SM2FlatAnonymous, GuardsSelectBranch) {
  Machine<BranchTable> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E1{1}));
  EXPECT_TRUE(sm.isAt<S3>());
  EXPECT_EQ(take(), (Log{"branch 1?"}));
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.process(E1{2}));
  EXPECT_TRUE(sm.isAt<S4>());
  EXPECT_EQ(take(), (Log{"branch 1?", "branch 2?"}));
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.process(E1{3}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{"branch 1?", "branch 2?"}));
}

struct ElseBranchTable {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<S1> + event<E1> / choose == state<S2>,
        state<S2>[branch_is<1>] == state<S3>, state<S2> == state<S4>,
        state<S3> + event<E2> == state<S1>, state<S4> + event<E2> == state<S1>);
  }
};

TEST(SM2FlatAnonymous, UnguardedLastEdgeIsElseBranch) {
  Machine<ElseBranchTable> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E1{1}));
  EXPECT_TRUE(sm.isAt<S3>());
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.process(E1{5}));
  EXPECT_TRUE(sm.isAt<S4>());
  EXPECT_EQ(take(), (Log{"branch 1?", "branch 1?"}));
}

void bump(Counter& c) {
  ++c.n;
}

bool ready(const Counter& c) {
  return c.n >= 2;
}

struct InternalThenAnonymousTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / bump,
                      state<S1>[ready] == state<S2>);
  }
};

// The anonymous edges run right after an entry, not after an internal edge.
TEST(SM2FlatAnonymous, NotTriedAfterInternalEdge) {
  Machine<InternalThenAnonymousTable> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<S1>());
  // A new entry into S1 runs them.
  sm.start();
  EXPECT_TRUE(sm.isAt<S2>());
}

template<int tag>
bool ready_noted(const Counter& c) {
  note("ready#" + std::to_string(tag) + "? " + std::to_string(c.n));
  return c.n >= 2;
}

struct ReentryTable {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<S1> + event<E1> / bump, state<S1> + event<E2> == state<S1>,
        state<S2> + event<E3> == state<S3>,
        state<S1>[ready_noted<1>] == state<S2>, state<S3> == state<S4>,
        state<S4>[ready_noted<4>] == state<S1>);
  }
};

// After an external edge (a self-loop too) the anonymous edges of the
// entered state run, and the chain goes on while each step enters a state.
TEST(SM2FlatAnonymous, RunAfterEveryEntryOnly) {
  Machine<ReentryTable> sm;
  sm.start();
  EXPECT_EQ(take(), (Log{"ready#1? 0"}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{}));
  EXPECT_TRUE(sm.isAt<S1>());
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{"ready#1? 2"}));

  // S2 -E3-> S3 -> S4 [ready] -> S1 [ready] -> S2
  EXPECT_TRUE(sm.process(E3{}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{"ready#4? 2", "ready#1? 2"}));
}

bool below_two(const Counter& c) {
  note("below two? " + std::to_string(c.n));
  return c.n < 2;
}

void bump_noted(Counter& c) {
  ++c.n;
  note("bump " + std::to_string(c.n));
}

struct AnonymousInternalTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S1>,
                      state<S1>[below_two] / bump_noted,
                      state<S1>[pass<S1>] == state<S2>);
  }
};

// The first enabled anonymous edge fires; an internal one ends the chain.
TEST(SM2FlatAnonymous, InternalEdgeEndsChain) {
  Machine<AnonymousInternalTable> sm;
  sm.start();
  EXPECT_TRUE(sm.isAt<S1>());
  EXPECT_EQ(take(), (Log{"below two? 0", "bump 1"}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"below two? 1", "bump 2"}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{"below two? 2", "pass S1"}));
}

struct GuardedAnonymousLoopTable {
  constexpr auto operator()() const noexcept {
    return transition((*state<S1>)[below_two] / bump_noted == state<S1>,
                      state<S1> == state<S2>, state<S1> <<= enter<S1>,
                      state<S1> >>= leave<S1>);
  }
};

// A guarded anonymous self-loop exits and enters its state again and is
// tried again until its guard fails.
TEST(SM2FlatAnonymous, GuardedSelfLoopRepeatsUntilGuardFails) {
  Machine<GuardedAnonymousLoopTable> sm;
  sm.start();
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{"enter S1", "below two? 0", "exit S1", "bump 1",
                         "enter S1", "below two? 1", "exit S1", "bump 2",
                         "enter S1", "below two? 2", "exit S1"}));
}
//------------------------------------------------------------------------------
// Lifecycle: final states, start, reset, status
//------------------------------------------------------------------------------

struct FinalTable {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<S1> + event<E1> == !state<S2>,
        state<S1> + event<E2> == state<S3>, state<S3> + event<E1> == state<S1>,
        state<S1> <<= enter<S1>, enter<S2> >>= state<S2> >>= leave<S2>);
  }
};

TEST(SM2FlatLifecycle, FinalStateCompletesAndRejectsEvents) {
  Machine<FinalTable> sm;
  sm.start();
  take();
  EXPECT_FALSE(sm.isComplete());
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_TRUE(sm.isComplete());
  EXPECT_TRUE(sm.isStarted());
  EXPECT_FALSE(sm.process(E1{}));
  EXPECT_FALSE(sm.process(E2{}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{"enter S2"}));

  // start() leaves the final state.
  sm.start();
  EXPECT_FALSE(sm.isComplete());
  EXPECT_EQ(take(), (Log{"exit S2", "enter S1"}));
}

struct AnonymousFinalTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> == !state<S2>);
  }
};

TEST(SM2FlatLifecycle, AnonymousEdgeToFinalStateOnStart) {
  Machine<AnonymousFinalTable> sm;
  sm.start();
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_TRUE(sm.isComplete());
}

struct RestartTable {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<S1> + event<E1> == state<S2>, state<S1> + event<E2> / count<S1>,
        state<S2> + event<E1> == state<S3>,
        enter_v<S1> >>= state<S1> >>= leave_v<S1>,
        enter<S2> >>= state<S2> >>= leave<S2>, state<S3> <<= enter<S3>);
  }
};

TEST(SM2FlatLifecycle, StartAgainExitsCurrentAndEntersFreshInitial) {
  Machine<RestartTable> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E2{}));
  sm.start();
  EXPECT_TRUE(sm.isAt<S1>());
  EXPECT_EQ(take(),
            (Log{"enter S1=0", "count S1=1", "exit S1=1", "enter S1=0"}));
  EXPECT_TRUE(sm.process(E1{}));
  sm.start();
  EXPECT_EQ(take(), (Log{"exit S1=0", "enter S2", "exit S2", "enter S1=0"}));
}

TEST(SM2FlatLifecycle, ResetExitsCurrentStateAndStops) {
  Machine<RestartTable> sm;
  sm.start();
  sm.process(E1{});
  take();
  sm.reset();
  EXPECT_EQ(take(), (Log{"exit S2"}));
  EXPECT_FALSE(sm.isStarted());
  EXPECT_FALSE(sm.isAt<S2>());
  EXPECT_FALSE(sm.process(E1{}));
  sm.reset();
  EXPECT_EQ(take(), (Log{}));
  sm.start();
  EXPECT_TRUE(sm.isAt<S1>());
}

void enter_counted(Counter& c, S2&) {
  note("enter S2 " + std::to_string(++c.n));
}

void leave_counted(const S2&, Counter& c) {
  note("exit S2 " + std::to_string(++c.n));
}

struct CountedEntryExitTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> <<= enter_counted, state<S2> >>= leave_counted);
  }
};

// on_entry and on_exit get only their state and the data, so they also run
// on reset() and when a started object is destroyed.
TEST(SM2FlatLifecycle, EntryExitWithDataRunOnEdgesAndReset) {
  {
    Machine<CountedEntryExitTable> sm;
    sm.start();
    EXPECT_TRUE(sm.process(E1{}));
    sm.reset();
    sm.start();
    EXPECT_TRUE(sm.process(E1{}));
  }
  EXPECT_EQ(take(),
            (Log{"enter S2 1", "exit S2 2", "enter S2 3", "exit S2 4"}));
}

TEST(SM2FlatLifecycle, StatusBeforeStartAndWhileRunning) {
  Machine<RestartTable> sm;
  EXPECT_FALSE(sm.isStarted());
  EXPECT_FALSE(sm.isComplete());
  EXPECT_FALSE(sm.isAt<S1>());
  EXPECT_EQ(sm.stateIf<S1>(), nullptr);
  EXPECT_FALSE(sm.process(E1{}));
  sm.start();
  EXPECT_TRUE(sm.isStarted());
  EXPECT_FALSE(sm.isComplete());
  EXPECT_TRUE(sm.isAt<S1>());
  ASSERT_NE(sm.stateIf<S1>(), nullptr);
  EXPECT_EQ(sm.stateIf<S1>()->value, 0);
  EXPECT_EQ(std::as_const(sm).stateIf<S2>(), nullptr);
  take();
}

TEST(SM2FlatLifecycle, EventWithoutEdgeFromCurrentStateIsRejected) {
  Machine<RestartTable> sm;
  sm.start();
  sm.process(E1{});
  take();
  EXPECT_FALSE(sm.process(E2{}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{}));
}

struct PingTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> + event<E1> == state<S1>,
                      enter<S1> >>= state<S1> >>= leave<S1>,
                      enter<S2> >>= state<S2> >>= leave<S2>);
  }
};

TEST(SM2FlatLifecycle, DestructorExitsLikeReset) {
  {
    Machine<PingTable> sm;
    sm.start();
    EXPECT_EQ(take(), (Log{"enter S1"}));
  }
  EXPECT_EQ(take(), (Log{"exit S1"}));
}

TEST(SM2FlatLifecycle, CopyAndMoveCallNoOnExit) {
  Machine<PingTable> sm;
  sm.start();
  Machine<PingTable> copied = sm;
  Machine<PingTable> moved = static_cast<Machine<PingTable>&&>(copied);
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(moved.process(E1{}));
  take();
  sm = moved;
  EXPECT_TRUE(sm.isAt<S2>());
  moved = static_cast<Machine<PingTable>&&>(sm);
  EXPECT_TRUE(moved.isAt<S2>());
  EXPECT_EQ(take(), (Log{}));
}
//------------------------------------------------------------------------------
// Exceptions
//------------------------------------------------------------------------------

bool throwing_guard(S1&) {
  note("guard throws");
  throw std::runtime_error("guard");
}

void throwing_action(S1&) {
  note("action throws");
  throw std::runtime_error("action");
}

void throwing_entry(S3&) {
  note("entry throws");
  throw std::runtime_error("entry");
}

struct Bomb {
  Bomb() {
    note("construct throws");
    throw std::runtime_error("construct");
  }
};

struct ThrowTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[throwing_guard] == state<S2>,
                      state<S1> + event<E2> / throwing_action == state<S2>,
                      state<S1> + event<E3> == state<S3>,
                      state<S1> + event<E4> == state<Bomb>,
                      state<S1> >>= leave<S1>, state<S3> <<= throwing_entry);
  }
};

TEST(SM2FlatExceptions, GuardThrowKeepsSource) {
  {
    Machine<ThrowTable> sm;
    sm.start();
    EXPECT_THROW(sm.process(E1{}), std::runtime_error);
    EXPECT_TRUE(sm.isAt<S1>());
    EXPECT_EQ(take(), (Log{"guard throws"}));
  }
  EXPECT_EQ(take(), (Log{"exit S1"}));
}

// The source has exited: a throwing action, target constructor or on_entry
// leaves the machine Idle, without a second exit of the source.
TEST(SM2FlatExceptions, ActionTargetOrEntryThrowGoesIdle) {
  for (auto process : {+[](Machine<ThrowTable>& sm) { sm.process(E2{}); },
                       +[](Machine<ThrowTable>& sm) { sm.process(E3{}); },
                       +[](Machine<ThrowTable>& sm) { sm.process(E4{}); }}) {
    {
      Machine<ThrowTable> sm;
      sm.start();
      EXPECT_THROW(process(sm), std::runtime_error);
      EXPECT_FALSE(sm.isStarted());
      EXPECT_EQ(take().size(), 2u);
      EXPECT_FALSE(sm.process(E1{}));
    }
    EXPECT_EQ(take(), (Log{}));
  }
}

bool g_exit_throws = false;

struct Exiting {
  ~Exiting() {
    note("destroy");
  }
};

void exit_maybe_throwing(Exiting&) {
  note("exit");
  if (g_exit_throws)
    throw std::runtime_error("exit");
}

void noted_action(Exiting&) {
  note("action");
}

struct ExitThrowTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Exiting> + event<E1> / noted_action == state<S2>,
                      state<Exiting> >>= exit_maybe_throwing);
  }
};

// A throwing on_exit destroys its state and leaves the machine Idle, in a
// transition, in reset() and in the reset of start().
TEST(SM2FlatExceptions, ExitThrowGoesIdle) {
  using ExitThrow = Machine<ExitThrowTable>;
  ExitThrow sm;
  g_exit_throws = true;
  for (auto run :
       {+[](ExitThrow& m) { m.process(E1{}); },
        +[](ExitThrow& m) { m.reset(); }, +[](ExitThrow& m) { m.start(); }}) {
    sm.start();
    EXPECT_TRUE(sm.isAt<Exiting>());
    EXPECT_THROW(run(sm), std::runtime_error);
    EXPECT_FALSE(sm.isStarted());
    EXPECT_EQ(take(), (Log{"exit", "destroy"}));
  }
  g_exit_throws = false;
}

// Destroyed after the state, so the log shows whether the exit idled it.
struct ExitOrder : ext::SM2::Logger::Tag {
  ~ExitOrder() {
    note("logger");
  }
};

// A throwing on_exit is swallowed. The state is destroyed during that
// exit, and a later process still runs.
TEST(SM2FlatExceptions, DestructorSwallowsThrowingOnExit) {
  {
    ext::SM2::Object<ext::SM2::StateMachine<ExitThrowTable>, ExitOrder>
        sm;
    sm.start();
    take();
    g_exit_throws = true;
  }
  g_exit_throws = false;
  EXPECT_EQ(take(), (Log{"exit", "destroy", "logger"}));

  Machine<ExitThrowTable> again;
  again.start();
  EXPECT_TRUE(again.process(E1{}));
  EXPECT_TRUE(again.isAt<S2>());
  EXPECT_EQ(take(), (Log{"exit", "action", "destroy"}));
}

struct EntryThrowOnStartTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S3> + event<E1> == state<S1>,
                      state<S3> <<= throwing_entry);
  }
};

TEST(SM2FlatExceptions, EntryThrowOnStartLeavesMachineIdle) {
  Machine<EntryThrowOnStartTable> sm;
  EXPECT_THROW(sm.start(), std::runtime_error);
  EXPECT_FALSE(sm.isStarted());
  take();
}

struct InternalThrowTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / throwing_action,
                      state<S1> + event<E2> == state<S2>,
                      state<S1> >>= leave<S1>);
  }
};

// An internal edge does not leave its state: a throwing action keeps the
// machine there.
TEST(SM2FlatExceptions, InternalActionThrowKeepsState) {
  {
    Machine<InternalThrowTable> sm;
    sm.start();
    EXPECT_THROW(sm.process(E1{}), std::runtime_error);
    EXPECT_TRUE(sm.isAt<S1>());
    EXPECT_TRUE(sm.process(E2{}));
    EXPECT_TRUE(sm.isAt<S2>());
  }
  EXPECT_EQ(take(), (Log{"action throws", "exit S1"}));
}

bool always(const Counter&) {
  return true;
}

struct AnonymousInternalThrowTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S2> + event<E1> == state<S1>,
                      state<S1>[always] / throwing_action,
                      state<S1> >>= leave<S1>);
  }
};

TEST(SM2FlatExceptions, AnonymousInternalActionThrowKeepsState) {
  {
    Machine<AnonymousInternalThrowTable> sm;
    sm.start();
    EXPECT_THROW(sm.process(E1{}), std::runtime_error);
    EXPECT_TRUE(sm.isAt<S1>());
    EXPECT_EQ(take(), (Log{"action throws"}));
  }
  EXPECT_EQ(take(), (Log{"exit S1"}));
}

bool g_copy_throws = false;

template<int n>
struct ThrowingCopy {
  ThrowingCopy() = default;
  ThrowingCopy(const ThrowingCopy&) {
    if (g_copy_throws)
      throw std::runtime_error("copy");
  }
  ThrowingCopy(ThrowingCopy&&) noexcept = default;
};

using CopiedData = ThrowingCopy<0>;
using CopiedEvent = ThrowingCopy<1>;
using CopiedState = ThrowingCopy<2>;

void act_on_data_copy(S1&, CopiedData) noexcept {
}

void act_on_event_copy(CopiedEvent) noexcept {
}

void enter_with_data_copy(S3&, CopiedData) noexcept {
}

void enter_state_copy(CopiedState) noexcept {
}

struct ByValueTable {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<S1> + event<E1> / act_on_data_copy == state<S2>,
        state<S1> + event<CopiedEvent> / act_on_event_copy == state<S2>,
        state<S1> + event<E2> == state<S3>,
        state<S1> + event<E3> == state<CopiedState>, state<S1> >>= leave<S1>,
        state<S3> <<= enter_with_data_copy,
        state<CopiedState> <<= enter_state_copy);
  }
};

// A noexcept action or on_entry that takes a parameter by value throws where
// the parameter is copied: the machine goes to Idle as with any throwing
// action or on_entry.
TEST(SM2FlatExceptions, ThrowingCopyOfByValueParameterGoesIdle) {
  using ByValue = Machine<ByValueTable>;
  for (auto run : {+[](ByValue& sm) { sm.process(E1{}); },
                   +[](ByValue& sm) { sm.process(CopiedEvent{}); },
                   +[](ByValue& sm) { sm.process(E2{}); },
                   +[](ByValue& sm) { sm.process(E3{}); }}) {
    {
      ByValue sm;
      sm.start();
      g_copy_throws = true;
      EXPECT_THROW(run(sm), std::runtime_error);
      g_copy_throws = false;
      EXPECT_FALSE(sm.isStarted());
      EXPECT_EQ(take(), (Log{"exit S1"}));
    }
    EXPECT_EQ(take(), (Log{}));
  }
}

struct ChainThrowTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> == state<S3>, state<S2> >>= leave<S2>,
                      state<S3> <<= throwing_entry);
  }
};

TEST(SM2FlatExceptions, ThrowInAnonymousChainGoesIdle) {
  {
    Machine<ChainThrowTable> sm;
    sm.start();
    EXPECT_THROW(sm.process(E1{}), std::runtime_error);
    EXPECT_FALSE(sm.isStarted());
  }
  EXPECT_EQ(take(), (Log{"exit S2", "entry throws"}));
}
//------------------------------------------------------------------------------
// Order of calls
//------------------------------------------------------------------------------

// A state that notes its default construction, its move and its destruction.
template<int n>
struct L {
  static constexpr const char* prefix = "L";
  static constexpr int id = n;
  int value = 0;

  L() {
    note("construct " + name<L>());
  }
  explicit L(int v) : value(v) {
  }
  L(L&& other) noexcept : value(other.value) {
    note("move " + name<L>());
  }
  ~L() {
    note("destroy " + name<L>());
  }
};

using L1 = L<1>;
using L2 = L<2>;

struct OrderTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<L1> + event<E1>[pass<L1>] / act<L1> == state<L2>,
                      state<L1> + event<E2>[fail<L1>] / act<L1> == state<L2>,
                      state<L1> >>= leave<L1>, state<L2> <<= enter<L2>);
  }
};

// The source is destroyed before the target is built.
TEST(SM2FlatOrder, GuardExitActionSourceTargetEntry) {
  {
    Machine<OrderTable> sm;
    sm.start();
    EXPECT_EQ(take(), (Log{"construct L1"}));
    EXPECT_TRUE(sm.process(E1{}));
    EXPECT_TRUE(sm.isAt<L2>());
    EXPECT_EQ(take(), (Log{"pass L1", "exit L1", "action L1", "destroy L1",
                           "construct L2", "enter L2"}));
  }
  EXPECT_EQ(take(), (Log{"destroy L2"}));
}

TEST(SM2FlatOrder, FalseGuardMakesNoCalls) {
  {
    Machine<OrderTable> sm;
    sm.start();
    take();
    EXPECT_FALSE(sm.process(E2{}));
    EXPECT_TRUE(sm.isAt<L1>());
    EXPECT_EQ(take(), (Log{"fail L1"}));
  }
  // Still in L1, so destruction runs its on_exit and then destroys it.
  EXPECT_EQ(take(), (Log{"exit L1", "destroy L1"}));
}

L2 carry(const L1& from, E1& e) {
  note("make L2");
  return L2{from.value + e.payload};
}

L2 from_event(const E2& e) {
  note("make L2");
  return L2{e.payload};
}

struct FactoryOrderTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<L1> + event<E1> / act<L1> == state<L2>(carry),
                      state<L1> + event<E2> / act<L1> == state<L2>(from_event),
                      state<L1> >>= leave<L1>, state<L2> <<= enter_v<L2>);
  }
};

// A factory that takes the source builds the target in a temporary while the
// source lives; another factory builds it in place after the source is
// destroyed.
TEST(SM2FlatOrder, FactoryOfTarget) {
  {
    Machine<FactoryOrderTable> sm;
    sm.start();
    EXPECT_TRUE(sm.process(E1{7}));
    EXPECT_EQ(take(),
              (Log{"construct L1", "exit L1", "action L1", "make L2",
                   "destroy L1", "move L2", "destroy L2", "enter L2=7"}));
  }
  EXPECT_EQ(take(), (Log{"destroy L2"}));
  {
    Machine<FactoryOrderTable> sm;
    sm.start();
    EXPECT_TRUE(sm.process(E2{5}));
    EXPECT_EQ(take(), (Log{"construct L1", "exit L1", "action L1", "destroy L1",
                           "make L2", "enter L2=5"}));
  }
  EXPECT_EQ(take(), (Log{"destroy L2"}));
}

L1 next(const L1& from) {
  note("make L1");
  return L1{from.value + 1};
}

struct SelfLoopFactoryTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<L1> + event<E1> == state<L1>(next),
                      state<L1> <<= enter_v<L1>, state<L1> >>= leave_v<L1>);
  }
};

// An external self-loop builds the new state from the old one by a factory.
TEST(SM2FlatOrder, ExternalSelfLoopMakesStateFromOldOne) {
  {
    Machine<SelfLoopFactoryTable> sm;
    sm.start();
    EXPECT_TRUE(sm.process(E1{}));
    EXPECT_TRUE(sm.process(E1{}));
    EXPECT_EQ(take(), (Log{"construct L1", "enter L1=0", "exit L1=0", "make L1",
                           "destroy L1", "move L1", "destroy L1", "enter L1=1",
                           "exit L1=1", "make L1", "destroy L1", "move L1",
                           "destroy L1", "enter L1=2"}));
  }
  EXPECT_EQ(take(), (Log{"exit L1=2", "destroy L1"}));
}
//------------------------------------------------------------------------------
// Factories
//------------------------------------------------------------------------------

S1 marker_s1() {
  return S1{1};
}

S1 standalone_s1() {
  return S1{2};
}

S2 standalone_s2() {
  return S2{20};
}

S2 edge_s2() {
  return S2{30};
}

struct PriorityTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>(marker_s1) + event<E1> == state<S2>,
                      state<S1> + event<E2> == state<S2>(edge_s2),
                      state<S2> + event<E1> == state<S3>,
                      state<S2> + event<E2> == state<S1>,
                      state<S1>(standalone_s1), state<S2>(standalone_s2),
                      state<S1> <<= enter_v<S1>, state<S2> <<= enter_v<S2>,
                      state<S3> <<= enter_v<S3>);
  }
};

// The factory of an edge or of the initial marker comes first, then the
// factory of the state in an entry of its own, then T{}.
TEST(SM2FlatFactories, EdgeOrMarkerThenStandaloneThenDefault) {
  Machine<PriorityTable> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"enter S1=1", "enter S2=20", "enter S1=2",
                         "enter S2=30", "enter S3=0"}));
}

S2 hand_over(const S1& from, E1& e, Counter& c) {
  ++c.n;
  return S2{from.value + e.payload + 100 * c.n};
}

S3 settle(const S2& from, const Counter& c) {
  return S3{from.value + c.n};
}

S1 restart(E2& e) {
  return S1{e.payload};
}

struct FactoryValuesTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>(hand_over),
                      state<S2> == state<S3>(settle),
                      state<S3> + event<E2> == state<S1>(restart),
                      state<S2> <<= enter_v<S2>, state<S3> <<= enter_v<S3>,
                      state<S1> <<= enter_v<S1>);
  }
};

// A factory takes the source, the event and the data by type, also on an
// anonymous edge.
TEST(SM2FlatFactories, FactoryTakesSourceEventAndData) {
  Machine<FactoryValuesTable> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E1{5}));
  EXPECT_TRUE(sm.process(E2{4}));
  EXPECT_TRUE(sm.process(E1{1}));
  EXPECT_TRUE(sm.isAt<S3>());
  EXPECT_EQ(take(), (Log{"enter S1=0", "enter S2=105", "enter S3=106",
                         "enter S1=4", "enter S2=205", "enter S3=207"}));
}

bool g_make_throws = false;

void make_or_throw(const char* what) {
  note(what);
  if (g_make_throws)
    throw std::runtime_error("make");
}

L1 make_l1() {
  make_or_throw("make L1");
  return L1{1};
}

L2 make_l2(const E1&) {
  make_or_throw("make L2");
  return L2{1};
}

L2 make_l2_from(const L1& from) {
  make_or_throw("make L2");
  return L2{from.value};
}

struct FactoryThrowTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<L1>(make_l1) + event<E1> == state<L2>(make_l2),
                      state<L1> + event<E2> == state<L2>(make_l2_from),
                      state<L1> >>= leave<L1>);
  }
};

// A throwing factory leaves the machine Idle; the source is destroyed once.
TEST(SM2FlatFactories, ThrowingFactoryGoesIdle) {
  {
    Machine<FactoryThrowTable> sm;
    sm.start();
    g_make_throws = true;
    EXPECT_THROW(sm.process(E1{}), std::runtime_error);
    g_make_throws = false;
    EXPECT_FALSE(sm.isStarted());
    EXPECT_EQ(take(), (Log{"make L1", "exit L1", "destroy L1", "make L2"}));
  }
  {
    Machine<FactoryThrowTable> sm;
    sm.start();
    g_make_throws = true;
    EXPECT_THROW(sm.process(E2{}), std::runtime_error);
    g_make_throws = false;
    EXPECT_FALSE(sm.isStarted());
    EXPECT_EQ(take(), (Log{"make L1", "exit L1", "make L2", "destroy L1"}));
  }
  EXPECT_EQ(take(), (Log{}));
}

TEST(SM2FlatFactories, ThrowingStartFactoryStaysIdle) {
  {
    Machine<FactoryThrowTable> sm;
    g_make_throws = true;
    EXPECT_THROW(sm.start(), std::runtime_error);
    g_make_throws = false;
    EXPECT_FALSE(sm.isStarted());
    EXPECT_EQ(take(), (Log{"make L1"}));
  }
  EXPECT_EQ(take(), (Log{}));
}

bool passChain(const S2&) {
  return true;
}

struct NoticeEdgeTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> >>= leave<S1>, state<S2> <<= enter<S2>);
  }
};

using NoticeEdge = ext::SM2::StateMachine<NoticeEdgeTable>;

struct NoticeChainTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2>[passChain] == state<S3>,
                      state<S1> >>= leave<S1>, state<S2> >>= leave<S2>);
  }
};

using NoticeChain = ext::SM2::StateMachine<NoticeChainTable>;

struct TryOnEventThrows : ext::SM2::Logger::Tag {
  template<class Level, class Source, class Target>
  static void on(ext::SM2::Logger::Try<Level, Source, E1, Target>) {
    throw std::runtime_error("try");
  }
};

struct TryOnAnonymousThrows : ext::SM2::Logger::Tag {
  template<class Level, class Source, class Target>
  static void on(ext::SM2::Logger::Try<Level, Source, void, Target>) {
    throw std::runtime_error("try");
  }
};

struct GuardNoticeThrows : ext::SM2::Logger::Tag {
  template<class Level>
  static void on(ext::SM2::Logger::Guard<Level>) {
    throw std::runtime_error("guard");
  }
};

int g_guard_notices = 0;

struct GuardOnLaterEdgeThrows : ext::SM2::Logger::Tag {
  template<class Level>
  static void on(ext::SM2::Logger::Guard<Level>) {
    if (++g_guard_notices >= 2)
      throw std::runtime_error("guard");
  }
};

// Try and Guard are sent before the exit of their own edge. Nothing has
// been left yet, so the source stays.
TEST(SM2Logger, TryAndGuardNoticeBeforeExitKeepsSource) {
  {
    ext::SM2::Object<NoticeEdge, TryOnEventThrows> sm;
    sm.start();
    take();
    EXPECT_THROW(sm.process(E1{}), std::runtime_error);
    EXPECT_TRUE(sm.isAt<S1>());
    EXPECT_EQ(take(), (Log{}));
  }
  {
    ext::SM2::Object<NoticeEdge, GuardNoticeThrows> sm;
    sm.start();
    take();
    EXPECT_THROW(sm.process(E1{}), std::runtime_error);
    EXPECT_TRUE(sm.isAt<S1>());
    EXPECT_EQ(take(), (Log{}));
  }
}

// The event edge has left S1. Try and Guard of the completion edge run
// before that edge exits S2, so S2 stays and its on_exit does not run.
// Decision 90 guards Enter and Action, after the edge has changed the
// level; it does not idle a Try or Guard of the edge that is starting.
TEST(SM2Logger, TryAndGuardNoticeAfterLevelChangedKeepsSource) {
  {
    ext::SM2::Object<NoticeChain, TryOnAnonymousThrows> sm;
    sm.start();
    take();
    EXPECT_THROW(sm.process(E1{}), std::runtime_error);
    EXPECT_TRUE(sm.isStarted());
    EXPECT_TRUE(sm.isAt<S2>());
    EXPECT_EQ(take(), (Log{"exit S1"}));
  }
  g_guard_notices = 0;
  {
    ext::SM2::Object<NoticeChain, GuardOnLaterEdgeThrows> sm;
    sm.start();
    take();
    EXPECT_THROW(sm.process(E1{}), std::runtime_error);
    EXPECT_TRUE(sm.isStarted());
    EXPECT_TRUE(sm.isAt<S2>());
    EXPECT_EQ(take(), (Log{"exit S1"}));
  }
}
} // namespace
