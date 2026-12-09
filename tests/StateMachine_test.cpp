#include "Lists/SMCout.h"
#include "Lists/StateMachine.h"

#include <gtest/gtest.h>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using ext::SM::event;
using ext::SM::From;
using ext::SM::state;
using ext::SM::StateMachine;
using ext::SM::To;
using ext::SM::transition;

namespace TL = ext::TL;
namespace Logger = ext::SM::Logger;

namespace {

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

template<int n>
struct S {
  static constexpr const char* prefix = "S";
  static constexpr int id = n;
  int value = 0;
};

// The same as S, but logs its default construction.
template<int n>
struct L {
  static constexpr const char* prefix = "L";
  static constexpr int id = n;
  L() {
    note("construct L" + std::to_string(n));
  }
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
using L1 = L<1>;
using L2 = L<2>;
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

template<class From, class To>
void act(From&, To&) {
  note("action " + name<From>() + "->" + name<To>());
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

template<class St, int tag = 0>
void stay(St&) {
  note(tagged<St, tag>("stay"));
}

//------------------------------------------------------------------------------
// DSL forms
//------------------------------------------------------------------------------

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
      return transition(state<S2> <= *state<S1> + event<E1>[pass<S1>] /
                                         act<S1, S2>);
    else
      return transition(state<S2> <= *state<S1> + event<E1> / act<S1, S2>);
  }
};

template<int form>
Log runEvForm() {
  StateMachine<EvTable<form>> sm;
  sm.start();
  take();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.template isAt<S2>());
  return take();
}

TEST(StateMachineDsl, EventTransitionForms) {
  EXPECT_EQ(runEvForm<0>(), (Log{"pass S1", "action S1->S2"}));
  EXPECT_EQ(runEvForm<1>(), (Log{"pass S1"}));
  EXPECT_EQ(runEvForm<2>(), (Log{"action S1->S2"}));
  EXPECT_EQ(runEvForm<3>(), (Log{}));
  EXPECT_EQ(runEvForm<4>(), (Log{}));
  EXPECT_EQ(runEvForm<5>(), (Log{"pass S1"}));
  EXPECT_EQ(runEvForm<6>(), (Log{"pass S1", "action S1->S2"}));
  EXPECT_EQ(runEvForm<7>(), (Log{"action S1->S2"}));
}

// The unary * binds weaker than [], hence the parentheses.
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

template<int form>
Log runAnonForm() {
  StateMachine<AnonTable<form>> sm;
  EXPECT_TRUE(sm.start());
  EXPECT_TRUE(sm.template isAt<S2>());
  return take();
}

TEST(StateMachineDsl, AnonymousTransitionForms) {
  g_log.clear();
  EXPECT_EQ(runAnonForm<0>(), (Log{"pass S1", "action S1->S2"}));
  EXPECT_EQ(runAnonForm<1>(), (Log{"pass S1"}));
  EXPECT_EQ(runAnonForm<2>(), (Log{"action S1->S2"}));
  EXPECT_EQ(runAnonForm<3>(), (Log{}));
  EXPECT_EQ(runAnonForm<4>(), (Log{}));
  EXPECT_EQ(runAnonForm<5>(), (Log{"pass S1"}));
  EXPECT_EQ(runAnonForm<6>(), (Log{"pass S1", "action S1->S2"}));
  EXPECT_EQ(runAnonForm<7>(), (Log{"action S1->S2"}));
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

template<int form>
Log runInternalForm() {
  StateMachine<InternalTable<form>> sm;
  sm.start();
  take();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.template isAt<S1>());
  return take();
}

TEST(StateMachineDsl, InternalTransitionForms) {
  EXPECT_EQ(runInternalForm<0>(), (Log{"pass S1", "stay S1"}));
  EXPECT_EQ(runInternalForm<1>(), (Log{"stay S1"}));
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

template<int form>
Log runEntryExitForm() {
  StateMachine<EntryExitTable<form>> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.template isAt<S3>());
  return take();
}

TEST(StateMachineDsl, EntryExitForms) {
  g_log.clear();
  const Log expected{"enter S2", "exit S2"};
  EXPECT_EQ(runEntryExitForm<0>(), expected);
  EXPECT_EQ(runEntryExitForm<1>(), expected);
  EXPECT_EQ(runEntryExitForm<2>(), expected);
  EXPECT_EQ(runEntryExitForm<3>(), expected);
  EXPECT_EQ(runEntryExitForm<4>(), expected);
  EXPECT_EQ(runEntryExitForm<5>(), expected);
  EXPECT_EQ(runEntryExitForm<6>(), expected);
  EXPECT_EQ(runEntryExitForm<7>(), expected);
  // The same action repeated in several entries is used once.
  EXPECT_EQ(runEntryExitForm<8>(), expected);
}

struct MarkedStatesTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> <<= enter<S1>, !state<S3> <<= enter<S3>,
                      state<S1> + event<E1> == state<S2>,
                      state<S2> + event<E2> == state<S3>);
  }
};

TEST(StateMachineDsl, StandaloneInitialAndFinalEntries) {
  g_log.clear();
  StateMachine<MarkedStatesTable> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_FALSE(sm.isComplete());
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.isComplete());
  EXPECT_EQ(take(), (Log{"enter S1", "enter S3"}));
}

struct Above {
  int limit;

  bool operator()(const E1& e) const {
    note("above " + std::to_string(limit) + "?");
    return e.payload > limit;
  }
};

struct Add {
  constexpr explicit Add(int s) : step(s) {}

  int step;

  void operator()(S2& s) const {
    s.value += step;
    note("add " + std::to_string(step) + " S2=" + std::to_string(s.value));
  }
};

struct ParameterizedTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[Above{5}] / Add{10} == state<S2>,
                      state<S1> + event<E1>[Above{2}] / Add(20) == state<S2>,
                      state<S2> + event<E2> == state<S1>,
                      Add{1} >>= state<S2>);
  }
};

TEST(StateMachineDsl, FunctionObjectsWithConstants) {
  StateMachine<ParameterizedTable> sm;
  sm.start();
  g_log.clear();
  EXPECT_FALSE(sm.process(E1{1}));
  EXPECT_EQ(take(), (Log{"above 5?", "above 2?"}));
  EXPECT_TRUE(sm.process(E1{3}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(),
            (Log{"above 5?", "above 2?", "add 20 S2=20", "add 1 S2=21"}));
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.process(E1{6}));
  EXPECT_EQ(take(), (Log{"above 5?", "add 10 S2=10", "add 1 S2=11"}));
}

//------------------------------------------------------------------------------
// Order of calls
//------------------------------------------------------------------------------

struct OrderTable {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<L1> + event<E1>[pass<L1>] / act<L1, L2> == state<L2>,
        state<L1> + event<E2>[fail<L1>] / act<L1, L2> == state<L2>,
        state<L1> >>= leave<L1>, state<L2> <<= enter<L2>);
  }
};

TEST(StateMachineOrder, GuardTargetExitActionEntry) {
  StateMachine<OrderTable> sm;
  g_log.clear();
  sm.start();
  EXPECT_EQ(take(), (Log{"construct L1"}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<L2>());
  EXPECT_EQ(take(), (Log{"pass L1", "construct L2", "exit L1", "action L1->L2",
                         "enter L2"}));
}

TEST(StateMachineOrder, FalseGuardMakesNoCalls) {
  StateMachine<OrderTable> sm;
  sm.start();
  take();
  EXPECT_FALSE(sm.process(E2{}));
  EXPECT_TRUE(sm.isAt<L1>());
  EXPECT_EQ(take(), (Log{"fail L1"}));
}

struct FirstMatchTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[fail<S1>] == state<S2>,
                      state<S1> + event<E1>[pass<S1, 1>] == state<S3>,
                      state<S1> + event<E1>[pass<S1, 2>] == state<S4>,
                      state<S1> + event<E2>[fail<S1, 3>] == state<S3>,
                      state<S1> + event<E2> == state<S2>);
  }
};

TEST(StateMachineOrder, FirstPassingEdgeInTableOrderWins) {
  StateMachine<FirstMatchTable> sm;
  sm.start();
  g_log.clear();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<S3>());
  EXPECT_EQ(take(), (Log{"fail S1", "pass S1#1"}));

  // An unguarded last edge is the "else" branch.
  sm.start();
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{"fail S1#3"}));
}

struct MarkedDuplicateTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[fail<S1>] == state<S2>,
                      state<S1> + event<E1>[fail<S1>] == !state<S2>,
                      state<S1> + event<E2> == state<S2>);
  }
};

TEST(StateMachineOrder, RowsDifferingInMarkersAreOneEdge) {
  StateMachine<MarkedDuplicateTable> sm;
  sm.start();
  EXPECT_TRUE(sm.isAt<S1>());
  g_log.clear();
  EXPECT_FALSE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"fail S1"}));
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.isComplete());
}

struct InternalCountTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / count<S1>,
                      state<S1> + event<E2>[fail<S1>] / count<S1>,
                      state<S1> <<= enter<S1>, state<S1> >>= leave<S1>);
  }
};

TEST(StateMachineOrder, InternalTransitionSkipsEntryAndExit) {
  StateMachine<InternalCountTable> sm;
  sm.start();
  EXPECT_EQ(take(), (Log{"enter S1"}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_FALSE(sm.process(E2{}));
  EXPECT_TRUE(sm.isAt<S1>());
  EXPECT_EQ(take(), (Log{"count S1=1", "count S1=2", "fail S1"}));
}

void carry(From<L1>& from, To<L1>& to) {
  to->value = from->value + 1;
  note("carry " + std::to_string(from.get().value) + "->" +
       std::to_string((*to).value));
}

struct SelfLoopTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<L1> + event<E1> / carry == state<L1>,
                      state<L1> <<= enter_v<L1>, state<L1> >>= leave_v<L1>);
  }
};

// An external self-loop recreates the state: on_exit gets the old object,
// on_entry the new one, and the action both as From<S> and To<S>.
TEST(StateMachineOrder, ExternalSelfLoopRecreatesState) {
  static_assert(sizeof(From<L1>) == sizeof(L1*));
  static_assert(std::is_trivially_copyable_v<To<L1>>);
  StateMachine<SelfLoopTable> sm;
  g_log.clear();
  sm.start();
  EXPECT_EQ(take(), (Log{"construct L1", "enter L1=0"}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"construct L1", "exit L1=0", "carry 0->1",
                         "enter L1=1", "construct L1", "exit L1=1",
                         "carry 1->2", "enter L1=2"}));
}

bool source_is_fresh(const S1& from) {
  return from.value == 0;
}

void hand_over(S2& to, const S1& from, E1& e) {
  to.value = from.value + e.payload;
}

struct SourceTargetTable {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<S1> + event<E1>[source_is_fresh] / hand_over == state<S2>,
        state<S2> + event<E1> / act<S2, S1> == state<S1>,
        state<S2> <<= enter_v<S2>);
  }
};

// On an ordinary edge the action takes the source and the target as plain
// references, in any order.
TEST(StateMachineOrder, SourceAndTargetOnOrdinaryEdges) {
  StateMachine<SourceTargetTable> sm;
  sm.start();
  g_log.clear();
  EXPECT_TRUE(sm.process(E1{5}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"enter S2=5", "action S2->S1"}));
}

//------------------------------------------------------------------------------
// Anonymous transitions
//------------------------------------------------------------------------------

struct ChainTable {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<S1> + event<E1> == state<S2>, state<S2> == state<S3>,
        state<S3> / act<S3, S4> == state<S4>, state<S1> >>= leave<S1>,
        enter<S2> >>= state<S2> >>= leave<S2>,
        enter<S3> >>= state<S3> >>= leave<S3>, state<S4> <<= enter<S4>);
  }
};

TEST(StateMachineAnonymous, ChainRunsAfterEventTransition) {
  StateMachine<ChainTable> sm;
  sm.start();
  g_log.clear();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<S4>());
  EXPECT_EQ(take(), (Log{"exit S1", "enter S2", "exit S2", "enter S3",
                         "exit S3", "action S3->S4", "enter S4"}));
}

struct StartChainTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> == state<S2>, state<S2>[fail<S2>] == state<S3>,
                      state<S2> + event<E1> == state<S3>,
                      enter<S1> >>= state<S1> >>= leave<S1>,
                      state<S2> <<= enter<S2>);
  }
};

TEST(StateMachineAnonymous, ChainRunsAfterStartAndStopsAtFalseGuard) {
  StateMachine<StartChainTable> sm;
  g_log.clear();
  EXPECT_TRUE(sm.start());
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

TEST(StateMachineAnonymous, GuardsSelectBranch) {
  StateMachine<BranchTable> sm;
  sm.start();
  g_log.clear();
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
    return transition(*state<S1> + event<E1> / choose == state<S2>,
                      state<S2>[branch_is<1>] == state<S3>,
                      state<S2> == state<S4>,
                      state<S3> + event<E2> == state<S1>,
                      state<S4> + event<E2> == state<S1>);
  }
};

TEST(StateMachineAnonymous, UnguardedLastEdgeIsElseBranch) {
  StateMachine<ElseBranchTable> sm;
  sm.start();
  g_log.clear();
  EXPECT_TRUE(sm.process(E1{1}));
  EXPECT_TRUE(sm.isAt<S3>());
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.process(E1{5}));
  EXPECT_TRUE(sm.isAt<S4>());
  EXPECT_EQ(take(), (Log{"branch 1?", "branch 1?"}));
}

struct Counter {
  int n = 0;
};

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

// Anonymous edges run only right after an entry into a state, not after an
// internal transition.
TEST(StateMachineAnonymous, NotTriedAfterInternalTransition) {
  StateMachine<InternalThenAnonymousTable> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<S1>());
  // A new entry into S1 runs them.
  EXPECT_TRUE(sm.start());
  EXPECT_TRUE(sm.isAt<S2>());
}

template<int tag>
bool ready_noted(const Counter& c) {
  note("ready#" + std::to_string(tag) + "? " + std::to_string(c.n));
  return c.n >= 2;
}

struct ReentryTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / bump,
                      state<S1> + event<E2> == state<S1>,
                      state<S2> + event<E3> == state<S3>,
                      state<S1>[ready_noted<1>] == state<S2>,
                      state<S3> == state<S4>,
                      state<S4>[ready_noted<4>] == state<S1>);
  }
};

// After an external transition (also a self-loop) the anonymous edges of the
// entered state run, and the chain goes on while each step enters a state.
TEST(StateMachineAnonymous, RunAfterEveryEntryOnly) {
  StateMachine<ReentryTable> sm(Counter{0});
  g_log.clear();
  EXPECT_TRUE(sm.start());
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
TEST(StateMachineAnonymous, InternalEdgeEndsChain) {
  StateMachine<AnonymousInternalTable> sm;
  g_log.clear();
  EXPECT_TRUE(sm.start());
  EXPECT_TRUE(sm.isAt<S1>());
  EXPECT_EQ(take(), (Log{"below two? 0", "bump 1"}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"below two? 1", "bump 2"}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{"below two? 2", "pass S1"}));
}

struct UnguardedAnonymousInternalTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> + event<E1> == state<S1>,
                      state<S1> / count<S1>);
  }
};

TEST(StateMachineAnonymous, UnguardedInternalEdgeRunsOncePerEntry) {
  StateMachine<UnguardedAnonymousInternalTable> sm;
  g_log.clear();
  EXPECT_TRUE(sm.start());
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<S1>());
  EXPECT_EQ(take(), (Log{"count S1=1", "count S1=1"}));
}

struct GuardedAnonymousLoopTable {
  constexpr auto operator()() const noexcept {
    return transition((*state<S1>)[below_two] / bump_noted == state<S1>,
                      state<S1> == state<S2>,
                      state<S1> <<= enter<S1>, state<S1> >>= leave<S1>);
  }
};

// A guarded anonymous self-loop exits and enters its state again and is
// tried again until its guard fails.
TEST(StateMachineAnonymous, GuardedSelfLoopRepeatsUntilGuardFails) {
  StateMachine<GuardedAnonymousLoopTable> sm;
  g_log.clear();
  EXPECT_TRUE(sm.start());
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

TEST(StateMachineLifecycle, FinalStateCompletesAndRejectsEvents) {
  StateMachine<FinalTable> sm;
  sm.start();
  g_log.clear();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_TRUE(sm.isComplete());
  EXPECT_TRUE(sm.isStarted());
  EXPECT_FALSE(sm.isRunning());
  EXPECT_FALSE(sm.process(E1{}));
  EXPECT_FALSE(sm.process(E2{}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{"enter S2"}));

  // start() leaves the final state.
  EXPECT_TRUE(sm.start());
  EXPECT_TRUE(sm.isRunning());
  EXPECT_EQ(take(), (Log{"exit S2", "enter S1"}));
}

struct AnonymousFinalTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> == !state<S2>);
  }
};

TEST(StateMachineLifecycle, AnonymousTransitionToFinalStateOnStart) {
  StateMachine<AnonymousFinalTable> sm;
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

TEST(StateMachineLifecycle, StartAgainExitsCurrentAndEntersFreshInitial) {
  StateMachine<RestartTable> sm;
  g_log.clear();
  EXPECT_TRUE(sm.start());
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.start());
  EXPECT_TRUE(sm.isAt<S1>());
  EXPECT_EQ(take(),
            (Log{"enter S1=0", "count S1=1", "exit S1=1", "enter S1=0"}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.start());
  EXPECT_EQ(take(), (Log{"exit S1=0", "enter S2", "exit S2", "enter S1=0"}));
}

TEST(StateMachineLifecycle, StartAtGivenStateOrWithGivenObject) {
  StateMachine<RestartTable> sm;
  g_log.clear();
  EXPECT_TRUE(sm.start<S2>());
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_TRUE(sm.start(S1{7}));
  EXPECT_TRUE(sm.isAt<S1>());
  EXPECT_EQ(take(), (Log{"enter S2", "exit S2", "enter S1=7"}));
}

TEST(StateMachineLifecycle, StartWithStateLvalueCopiesIt) {
  StateMachine<RestartTable> sm;
  g_log.clear();
  S1 s{7};
  EXPECT_TRUE(sm.start(s));
  const S1 cs{8};
  EXPECT_TRUE(sm.start(cs));
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_EQ(s.value, 7);
  EXPECT_EQ(take(),
            (Log{"enter S1=7", "exit S1=7", "enter S1=8", "count S1=9"}));
}

TEST(StateMachineLifecycle, ResetExitsCurrentStateAndStops) {
  using Machine = StateMachine<RestartTable>;
  Machine sm;
  sm.start();
  sm.process(E1{});
  g_log.clear();
  sm.reset();
  EXPECT_EQ(take(), (Log{"exit S2"}));
  EXPECT_FALSE(sm.isStarted());
  EXPECT_FALSE(sm.isRunning());
  EXPECT_FALSE(sm.isAt<S2>());
  EXPECT_TRUE(sm.isAt<Machine::Idle>());
  EXPECT_FALSE(sm.process(E1{}));
  sm.reset();
  EXPECT_EQ(take(), (Log{}));
  EXPECT_TRUE(sm.start());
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

// on_entry / on_exit get only their state and internal data, so they also
// run on start(), reset() and destruction.
TEST(StateMachineLifecycle, EntryExitWithDataRunOnStartResetAndDestruction) {
  g_log.clear();
  {
    StateMachine<CountedEntryExitTable> sm(Counter{5});
    EXPECT_TRUE(sm.start<S2>());
    sm.reset();
    EXPECT_TRUE(sm.start());
    EXPECT_TRUE(sm.process(E1{}));
  }
  EXPECT_EQ(take(),
            (Log{"enter S2 6", "exit S2 7", "enter S2 8", "exit S2 9"}));
}

TEST(StateMachineLifecycle, StatusBeforeStartAndWhileRunning) {
  using Machine = StateMachine<RestartTable>;
  Machine sm;
  EXPECT_FALSE(sm.isStarted());
  EXPECT_FALSE(sm.isRunning());
  EXPECT_FALSE(sm.isComplete());
  EXPECT_FALSE(sm.isAt<S1>());
  EXPECT_TRUE(sm.isAt<Machine::Idle>());
  EXPECT_FALSE(sm.process(E1{}));
  sm.start();
  EXPECT_TRUE(sm.isStarted());
  EXPECT_TRUE(sm.isRunning());
  EXPECT_FALSE(sm.isComplete());
  EXPECT_TRUE(sm.isAt<S1>());
  EXPECT_FALSE(sm.isAt<Machine::Idle>());
}

TEST(StateMachineLifecycle, EventWithoutEdgeFromCurrentStateIsRejected) {
  StateMachine<RestartTable> sm;
  sm.start();
  sm.process(E1{});
  g_log.clear();
  EXPECT_FALSE(sm.process(E2{}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{}));
}

using Restart = StateMachine<RestartTable>;
static_assert(Restart::accepts<E1>);
static_assert(Restart::accepts<E2>);
static_assert(Restart::accepts<const E1&>);
static_assert(Restart::accepts<E2&&>);
static_assert(!Restart::accepts<E3>);
static_assert(!Restart::accepts<int>);
static_assert(!Restart::accepts<S1>);

// A parent forwards to a child only the events of the child's table.
template<class Child, class Event>
bool forward(Child& child, Event&& event) {
  if constexpr (Child::template accepts<Event>)
    return child.process(std::forward<Event>(event));
  else
    return false;
}

TEST(StateMachineLifecycle, AcceptsSelectsEventsToForward) {
  Restart child;
  child.start();
  g_log.clear();
  EXPECT_FALSE(forward(child, E3{}));
  EXPECT_FALSE(forward(child, 42));
  EXPECT_TRUE(forward(child, E2{}));
  const E1 e1{};
  EXPECT_TRUE(forward(child, e1));
  EXPECT_TRUE(child.isAt<S2>());
  EXPECT_EQ(take(), (Log{"count S1=1", "exit S1=1", "enter S2"}));
}

//------------------------------------------------------------------------------
// Event payload and data
//------------------------------------------------------------------------------

bool scale_payload(E1& e) {
  note("guard " + std::to_string(e.payload));
  e.payload *= 10;
  return true;
}

void show_payload(const S1&, E1 e, S2&) {
  note("action " + std::to_string(e.payload));
}

struct PayloadTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[scale_payload] / show_payload ==
                      state<S2>);
  }
};

// The guard gets the event as a mutable lvalue; the action sees the change.
TEST(StateMachineData, EventPayloadReachesGuardAndAction) {
  StateMachine<PayloadTable> sm;
  sm.start();
  g_log.clear();
  EXPECT_TRUE(sm.process(E1{42}));
  EXPECT_EQ(take(), (Log{"guard 42", "action 420"}));
}

// An lvalue event is passed by reference: the guard changes the caller's
// object.
TEST(StateMachineData, LvalueEventIsPassedByReference) {
  StateMachine<PayloadTable> sm;
  sm.start();
  g_log.clear();
  E1 e{4};
  EXPECT_TRUE(sm.process(e));
  EXPECT_EQ(e.payload, 40);
  EXPECT_EQ(take(), (Log{"guard 4", "action 40"}));
}

struct Sink {
  Log* out = nullptr;
};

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

TEST(StateMachineData, InternalDataIsSharedAndBuiltFromArguments) {
  using Machine = StateMachine<DataTable>;
  EXPECT_EQ((TL::Size<Machine::DepList>), 2);
  EXPECT_TRUE((TL::Contains<Machine::DepList, Counter>));
  EXPECT_TRUE((TL::Contains<Machine::DepList, Sink>));

  Log out;
  // Arguments are matched by type, in any order.
  Machine sm(Sink{&out}, Counter{10});
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(out, (Log{"guard 10", "exit 11", "action 12", "entry 13",
                      "guard 13", "exit 14", "action 15", "entry 16"}));
}

TEST(StateMachineData, MissingInternalDataIsValueInitialized) {
  Log out;
  StateMachine<DataTable> sm(Sink{&out});
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(out, (Log{"guard 0", "exit 1", "action 2", "entry 3"}));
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

TEST(StateMachineData, DataWithoutDefaultConstructorFromArguments) {
  StateMachine<PortTable> sm(Port{80});
  sm.start();
  g_log.clear();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"port 80", "port 81"}));
}

struct Resource {
  int id = 7;
};

// The explicit list fixes the data layout and may name types that no
// function uses.
TEST(StateMachineData, ExplicitDataListMayHoldUnusedTypes) {
  using Machine =
      StateMachine<DataTable, ext::SM::Data<Sink, Resource, Counter>>;
  static_assert(
      std::is_same_v<Machine::DepList, TL::List<Sink, Resource, Counter>>);
  Log out;
  Machine sm(Counter{3}, Sink{&out});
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

// Without the list a base class of an event is not deduced as data.
TEST(StateMachineData, ListedBaseOfEventIsData) {
  using Machine = StateMachine<ThresholdTable, ext::SM::Data<Threshold>>;
  static_assert(std::is_same_v<Machine::DepList, TL::List<Threshold>>);
  Machine sm(Threshold{2});
  sm.start();
  g_log.clear();
  EXPECT_TRUE(sm.process(Reading{{-5}}));
  EXPECT_EQ(take(), (Log{"threshold 2"}));
}

TEST(StateMachineData, DeducedDataIsTheDefault) {
  using Deduced = StateMachine<DataTable>::DepList;
  static_assert(std::is_same_v<
                StateMachine<DataTable, ext::SM::DeducedData>::DepList,
                Deduced>);
  static_assert(std::is_same_v<Deduced, TL::List<Counter, Sink>> ||
                std::is_same_v<Deduced, TL::List<Sink, Counter>>);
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

void ref_action(Counter& c, S2& to, const S1& from) {
  to.value = from.value + 1;
  ++c.n;
}

void const_entry(const Counter& c, const S2& s) {
  note("entry " + std::to_string(c.n) + " " + std::to_string(s.value));
}

struct VariantsTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[ref_guard] / by_value_action,
                      state<S1> + event<E2>[value_guard] / ref_action ==
                          state<S2>,
                      state<S2> <<= const_entry);
  }
};

// Parameter order does not matter; S, S&, const S& are all fed; by-value
// parameters get copies.
TEST(StateMachineData, ParameterOrderAndQualifiersAreFree) {
  StateMachine<VariantsTable> sm(Counter{5});
  sm.start(S1{2});
  g_log.clear();
  EXPECT_TRUE(sm.process(E1{1}));
  EXPECT_TRUE(sm.process(E2{1}));
  EXPECT_EQ(take(), (Log{"guard 3", "value action 1", "guard 3", "entry 6 3"}));
}

// Const events reach functions taking the event by const reference or by
// value.
TEST(StateMachineData, ConstEventsAreAccepted) {
  StateMachine<VariantsTable> sm(Counter{5});
  sm.start(S1{2});
  g_log.clear();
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

TEST(StateMachineData, CaptureLessLambdaAsGuard) {
  StateMachine<LambdaTable> sm;
  sm.start();
  g_log.clear();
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

TEST(StateMachineData, StateKeepsDataUntilLeftAndIsFreshOnEntry) {
  StateMachine<FreshStateTable> sm;
  sm.start();
  g_log.clear();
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

// States are emplaced, so they need not be move-assignable; a state entered
// by a transition is value-initialized like one entered by start().
TEST(StateMachineData, StatesAreValueInitializedAndNeedNotBeAssignable) {
  StateMachine<LockedTable> sm;
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<Locked>());
  EXPECT_TRUE(sm.start<Locked>());
  EXPECT_TRUE(sm.start<Locked>());
  g_log.clear();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<Raw>());
  EXPECT_EQ(take(), (Log{"enter Raw0=0"}));
}

//------------------------------------------------------------------------------
// Copy, move, destruction
//------------------------------------------------------------------------------

struct PingTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> + event<E1> == state<S1>,
                      enter<S1> >>= state<S1> >>= leave<S1>,
                      enter<S2> >>= state<S2> >>= leave<S2>);
  }
};

using Ping = StateMachine<PingTable>;

TEST(StateMachineCopy, DestructorExitsCurrentState) {
  {
    Ping sm;
  }
  EXPECT_EQ(take(), (Log{}));
  {
    Ping sm;
    sm.start();
    take();
  }
  EXPECT_EQ(take(), (Log{"exit S1"}));
}

TEST(StateMachineCopy, CopyIsIndependentAndExitsOnDestruction) {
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
  EXPECT_EQ(take(), (Log{"exit S1", "exit S2", "exit S1"}));
}

TEST(StateMachineCopy, MoveLeavesSourceIdle) {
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

// Assignment exits the old state of the target (with its old data).
TEST(StateMachineCopy, AssignmentExitsOldStateOfTarget) {
  Ping a;
  Ping b;
  a.start();
  b.start();
  b.process(E1{});
  take();
  b = a;
  EXPECT_TRUE(b.isAt<S1>());
  EXPECT_EQ(take(), (Log{"exit S2"}));

  b.process(E1{});
  take();
  b = std::move(a);
  EXPECT_TRUE(b.isAt<S1>());
  EXPECT_FALSE(a.isStarted());
  EXPECT_EQ(take(), (Log{"exit S2"}));

  Ping& alias = b;
  b = alias;
  EXPECT_TRUE(b.isAt<S1>());
  EXPECT_EQ(take(), (Log{"exit S1"}));

  b = std::move(alias);
  EXPECT_TRUE(b.isAt<S1>());
  EXPECT_EQ(take(), (Log{}));
}

TEST(StateMachineCopy, ConversionFromOtherLoggerKeepsState) {
  Ping quiet;
  quiet.start();
  StateMachine<PingTable, Logger::Cout> loud(quiet);
  EXPECT_TRUE(loud.isAt<S1>());
}

// A logger without hooks.
struct QuietLogger : Logger::Tag {};

TEST(StateMachineCopy, ConversionFromOtherLoggerKeepsStateAndData) {
  Log out;
  StateMachine<DataTable> sm(Sink{&out}, Counter{10});
  sm.start();
  StateMachine<DataTable, QuietLogger> copy(sm);
  EXPECT_TRUE(copy.isAt<S1>());
  EXPECT_TRUE(copy.process(E1{}));
  StateMachine<DataTable, QuietLogger> moved(std::move(sm));
  EXPECT_FALSE(sm.isStarted());
  EXPECT_TRUE(moved.process(E1{}));
  EXPECT_EQ(out, (Log{"guard 10", "exit 11", "action 12", "entry 13",
                      "guard 10", "exit 11", "action 12", "entry 13"}));
}

// The data listed in the order of the deduced data is the same data.
TEST(StateMachineCopy, ConversionBetweenEqualDataSpecs) {
  using Listed = StateMachine<DataTable, ext::SM::Data<Counter, Sink>>;
  static_assert(
      std::is_same_v<Listed::DepList, StateMachine<DataTable>::DepList>);
  Log out;
  StateMachine<DataTable> sm(Sink{&out}, Counter{10});
  sm.start();
  StateMachine<DataTable, ext::SM::Data<Counter, Sink>, QuietLogger> copy(sm);
  EXPECT_TRUE(copy.process(E1{}));
  EXPECT_EQ(out.front(), "guard 10");
}

struct MoveOnlyState {
  std::unique_ptr<int> p;
};

struct MoveOnlyData {
  std::unique_ptr<int> p;
};

void keep(MoveOnlyData&) {
}

struct MoveOnlyStateTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<MoveOnlyState>);
  }
};

struct MoveOnlyDataTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / keep == state<S2>);
  }
};

// A machine has copy operations only if its states and data are copyable;
// it is movable anyway.
TEST(StateMachineCopy, CopyOperationsNeedCopyableStatesAndData) {
  using StateMoveOnly = StateMachine<MoveOnlyStateTable>;
  using DataMoveOnly = StateMachine<MoveOnlyDataTable>;
  EXPECT_FALSE((std::is_copy_constructible_v<StateMoveOnly>));
  EXPECT_FALSE((std::is_copy_assignable_v<StateMoveOnly>));
  EXPECT_FALSE(
      (std::is_constructible_v<StateMachine<MoveOnlyStateTable, QuietLogger>,
                               const StateMoveOnly&>));
  EXPECT_FALSE((std::is_copy_constructible_v<DataMoveOnly>));
  EXPECT_FALSE((std::is_copy_assignable_v<DataMoveOnly>));
  EXPECT_FALSE(
      (std::is_constructible_v<StateMachine<MoveOnlyDataTable, QuietLogger>,
                               const DataMoveOnly&>));
  EXPECT_TRUE((std::is_copy_constructible_v<Ping>));
  EXPECT_TRUE((std::is_copy_assignable_v<Ping>));

  StateMoveOnly a;
  a.start();
  EXPECT_TRUE(a.process(E1{}));
  StateMoveOnly b(std::move(a));
  EXPECT_TRUE(b.isAt<MoveOnlyState>());
  a = std::move(b);
  EXPECT_TRUE(a.isAt<MoveOnlyState>());
  StateMachine<MoveOnlyStateTable, QuietLogger> c(std::move(a));
  EXPECT_TRUE(c.isAt<MoveOnlyState>());
  EXPECT_FALSE(a.isStarted());
}

void quiet_leave(S2&) noexcept {
}

struct NothrowExitTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> >>= quiet_leave);
  }
};

// A move is noexcept if the data are nothrow movable; a move assignment also
// exits the old state, so it is noexcept only if no on_exit throws.
TEST(StateMachineCopy, MoveIsNoexceptIfDataAndExitsAre) {
  using NothrowExit = StateMachine<NothrowExitTable>;
  EXPECT_TRUE(std::is_nothrow_move_constructible_v<NothrowExit>);
  EXPECT_TRUE(std::is_nothrow_move_assignable_v<NothrowExit>);
  EXPECT_TRUE(std::is_nothrow_move_constructible_v<Ping>);
  EXPECT_FALSE(std::is_nothrow_move_assignable_v<Ping>);
  EXPECT_TRUE(
      (std::is_nothrow_constructible_v<StateMachine<PingTable, QuietLogger>,
                                       Ping&&>));
}

static_assert(Logger::isLogger<QuietLogger>);
static_assert(Logger::isLogger<Logger::Cout>);
static_assert(Logger::isLogger<Logger::None>);
static_assert(!Logger::isLogger<Sink>);
static_assert(ext::SM::isDataSpec<ext::SM::Data<>>);
static_assert(ext::SM::isDataSpec<ext::SM::DeducedData>);
static_assert(!ext::SM::isDataSpec<TL::List<>>);

// The options after the table are recognised by their kind.
TEST(StateMachineCopy, OptionsInAnyOrder) {
  using Listed = ext::SM::Data<Sink, Resource, Counter>;
  using LoggerFirst = StateMachine<DataTable, QuietLogger, Listed>;
  static_assert(
      std::is_same_v<LoggerFirst::DepList, TL::List<Sink, Resource, Counter>>);
  static_assert(
      std::is_same_v<StateMachine<DataTable, Listed, QuietLogger>::DepList,
                     LoggerFirst::DepList>);
  static_assert(std::is_same_v<
                StateMachine<DataTable, QuietLogger, ext::SM::DeducedData>::
                    DepList,
                StateMachine<DataTable>::DepList>);
  Log out;
  LoggerFirst sm(Counter{3}, Sink{&out});
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(out.front(), "guard 3");
}

//------------------------------------------------------------------------------
// Logger
//------------------------------------------------------------------------------

// Hooks of some notices only, and not for Idle: the others are skipped.
struct StepLogger : Logger::Tag {
  template<int n>
  void on(Logger::Enter<S<n>> notice) const {
    note("log enter " + name<S<n>>() + "=" +
         std::to_string(notice.state.value));
  }
  template<int n>
  static void on(Logger::Exit<S<n>>) {
    note("log exit " + name<S<n>>());
  }
  static void on(Logger::Guard guard) {
    note(guard == Logger::Guard::Passed ? "log pass" : "log reject");
  }
};

TEST(StateMachineLogger, CallsOnlyTheHooksOfTheLogger) {
  g_log.clear();
  {
    StateMachine<PingTable, StepLogger> sm;
    sm.start();
    EXPECT_TRUE(sm.process(E1{}));
    StateMachine<PingTable, StepLogger> other;
    other = std::move(sm);
  }
  EXPECT_EQ(take(), (Log{"log enter S1=0", "enter S1", "log pass",
                         "log exit S1", "exit S1", "log enter S2=0",
                         "enter S2", "log exit S2", "exit S2"}));
}

class CoutCapture {
public:
  CoutCapture() : saved_(std::cout.rdbuf(out_.rdbuf())) {
  }
  CoutCapture(const CoutCapture&) = delete;
  CoutCapture& operator=(const CoutCapture&) = delete;
  ~CoutCapture() {
    std::cout.rdbuf(saved_);
  }

  std::string text() const {
    return out_.str();
  }

private:
  std::ostringstream out_;
  std::streambuf* saved_;
};

struct GuardedTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[fail<S1>] == state<S2>,
                      state<S1> + event<E1> / stay<S1>,
                      state<S1> + event<E2> == state<S2>,
                      state<S2> == state<S3>);
  }
};

TEST(StateMachineLogger, CoutPrintsTheNotices) {
  CoutCapture capture;
  {
    StateMachine<GuardedTable, Logger::Cout> sm;
    sm.start();
    sm.process(E1{});
    auto copy = sm;
    sm.process(E2{});
    copy = sm;
  }
  take();
  EXPECT_EQ(capture.text(), "SM()\n"
                            "start(S<1>)\n"
                            "  Force: (idle) -> S<1>\n"
                            "    Entering: S<1>\n"
                            "process(E<1>)\n"
                            "  Try: S<1> + E<1> -> S<2>\n"
                            "    guard: rejected\n"
                            "  Try: S<1> + E<1> -> S<1>\n"
                            "    guard: passed\n"
                            "    action\n"
                            "SM(const SM&)\n"
                            "process(E<2>)\n"
                            "  Try: S<1> + E<2> -> S<2>\n"
                            "    guard: passed\n"
                            "    Exiting: S<1>\n"
                            "    action\n"
                            "    Entering: S<2>\n"
                            "  Try: S<2> -> S<3>\n"
                            "    guard: passed\n"
                            "    Exiting: S<2>\n"
                            "    action\n"
                            "    Entering: S<3>\n"
                            "op=(const SM&)\n"
                            "  Force: S<1> -> (idle)\n"
                            "    Exiting: S<1>\n"
                            "~SM()\n"
                            "  Force: S<3> -> (idle)\n"
                            "    Exiting: S<3>\n"
                            "~SM()\n"
                            "  Force: S<3> -> (idle)\n"
                            "    Exiting: S<3>\n");
}

TEST(StateMachineLogger, CoutPrintsTheConversions) {
  Ping quiet;
  quiet.start();
  CoutCapture capture;
  {
    StateMachine<PingTable, Logger::Cout> copy(quiet);
    StateMachine<PingTable, Logger::Cout> moved(std::move(quiet));
  }
  take();
  EXPECT_EQ(capture.text(), "SM(const SM<other logger>&)\n"
                            "SM(SM<other logger>&&)\n"
                            "~SM()\n"
                            "  Force: S<1> -> (idle)\n"
                            "    Exiting: S<1>\n"
                            "~SM()\n"
                            "  Force: S<1> -> (idle)\n"
                            "    Exiting: S<1>\n");
}

namespace door {
struct Closed {};
struct Opened {};
struct Locked {};
struct Push {};
struct Lock {};
} // namespace door

struct DoorTable {
  constexpr auto operator()() const noexcept {
    using door::Closed, door::Opened;
    return transition(*state<Closed> + event<door::Push> == state<Opened>,
                      state<Opened> == state<Closed>,
                      state<Closed> + event<door::Lock> == state<door::Locked>);
  }
};

TEST(StateMachineLogger, CoutPrintsARunWithNamespacedTypes) {
  CoutCapture capture;
  {
    StateMachine<DoorTable, Logger::Cout> sm;
    sm.start();
    sm.process(door::Push{});
    sm.process(door::Lock{});
    sm.start();
    sm.reset();
  }
  EXPECT_EQ(capture.text(), "SM()\n"
                            "start(Closed)\n"
                            "  Force: (idle) -> Closed\n"
                            "    Entering: Closed\n"
                            "process(Push)\n"
                            "  Try: Closed + Push -> Opened\n"
                            "    guard: passed\n"
                            "    Exiting: Closed\n"
                            "    action\n"
                            "    Entering: Opened\n"
                            "  Try: Opened -> Closed\n"
                            "    guard: passed\n"
                            "    Exiting: Opened\n"
                            "    action\n"
                            "    Entering: Closed\n"
                            "process(Lock)\n"
                            "  Try: Closed + Lock -> Locked\n"
                            "    guard: passed\n"
                            "    Exiting: Closed\n"
                            "    action\n"
                            "    Entering: Locked\n"
                            "start(Closed)\n"
                            "  Force: Locked -> Closed\n"
                            "    Exiting: Locked\n"
                            "    Entering: Closed\n"
                            "reset()\n"
                            "  Force: Closed -> (idle)\n"
                            "    Exiting: Closed\n"
                            "~SM()\n");
}

TEST(StateMachineCopy, MachineIsNotConvertibleFromAnything) {
  EXPECT_FALSE((std::is_convertible_v<int, Ping>));
  EXPECT_FALSE((std::is_convertible_v<std::string, Ping>));
  EXPECT_FALSE((std::is_convertible_v<Counter, StateMachine<DataTable>>));
  EXPECT_TRUE((std::is_constructible_v<StateMachine<DataTable>, Counter>));
  EXPECT_FALSE((std::is_constructible_v<Ping, StateMachine<RestartTable>>));
  EXPECT_FALSE((std::is_constructible_v<Ping, StateMachine<RestartTable>&>));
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

// A throwing guard or target constructor leaves the machine in the source.
TEST(StateMachineExceptions, GuardOrTargetConstructionThrowKeepsSource) {
  {
    StateMachine<ThrowTable> sm;
    sm.start();
    g_log.clear();
    EXPECT_THROW(sm.process(E1{}), std::runtime_error);
    EXPECT_TRUE(sm.isAt<S1>());
    EXPECT_EQ(take(), (Log{"guard throws"}));
    EXPECT_THROW(sm.process(E4{}), std::runtime_error);
    EXPECT_TRUE(sm.isAt<S1>());
    EXPECT_EQ(take(), (Log{"construct throws"}));
  }
  EXPECT_EQ(take(), (Log{"exit S1"}));
}

// After on_exit has run, a throwing action or on_entry sends the machine to
// Idle; the source is not exited a second time.
TEST(StateMachineExceptions, ActionOrEntryThrowGoesIdle) {
  for (auto process : {+[](StateMachine<ThrowTable>& sm) {
                         sm.process(E2{});
                       },
                       +[](StateMachine<ThrowTable>& sm) {
                         sm.process(E3{});
                       }}) {
    {
      StateMachine<ThrowTable> sm;
      sm.start();
      g_log.clear();
      EXPECT_THROW(process(sm), std::runtime_error);
      EXPECT_FALSE(sm.isStarted());
      EXPECT_EQ(take().size(), 2u);
      EXPECT_FALSE(sm.process(E1{}));
    }
    EXPECT_EQ(take(), (Log{}));
  }
}

bool g_exit_throws = false;

void exit_maybe_throwing(S1&) {
  note("exit S1");
  if (g_exit_throws)
    throw std::runtime_error("exit");
}

struct ExitThrowTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> >>= exit_maybe_throwing);
  }
};

TEST(StateMachineExceptions, ExitThrowKeepsSource) {
  {
    StateMachine<ExitThrowTable> sm;
    sm.start();
    g_log.clear();
    g_exit_throws = true;
    EXPECT_THROW(sm.process(E1{}), std::runtime_error);
    EXPECT_TRUE(sm.isAt<S1>());
    EXPECT_THROW(sm.reset(), std::runtime_error);
    EXPECT_TRUE(sm.isAt<S1>());
    g_exit_throws = false;
    EXPECT_EQ(take(), (Log{"exit S1", "exit S1"}));
  }
  EXPECT_EQ(take(), (Log{"exit S1"}));
}

// An assignment exits the old state of the target first: if its on_exit
// throws, the target is left in Idle and the source is unchanged.
TEST(StateMachineExceptions, AssignmentExitThrowLeavesTargetIdle) {
  using Machine = StateMachine<ExitThrowTable>;
  for (auto assign :
       {+[](Machine& target, Machine& source) { target = source; },
        +[](Machine& target, Machine& source) {
          target = std::move(source);
        }}) {
    {
      Machine source;
      Machine target;
      source.start();
      target.start();
      g_log.clear();
      g_exit_throws = true;
      EXPECT_THROW(assign(target, source), std::runtime_error);
      g_exit_throws = false;
      EXPECT_FALSE(target.isStarted());
      EXPECT_TRUE(source.isAt<S1>());
      EXPECT_EQ(take(), (Log{"exit S1"}));
    }
    EXPECT_EQ(take(), (Log{"exit S1"}));
  }
}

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

// A throwing move of the data propagates: the move constructor leaves the
// source as it was, the move assignment leaves the target in Idle.
TEST(StateMachineExceptions, ThrowingMoveOfDataPropagates) {
  using Machine = StateMachine<ThrowingMoveTable>;
  EXPECT_FALSE(std::is_nothrow_move_constructible_v<Machine>);
  EXPECT_FALSE(std::is_nothrow_move_assignable_v<Machine>);
  {
    Machine source;
    Machine target;
    source.start();
    target.start();
    g_log.clear();
    g_move_throws = true;
    EXPECT_THROW(Machine{std::move(source)}, std::runtime_error);
    EXPECT_TRUE(source.isAt<S1>());
    EXPECT_THROW(target = std::move(source), std::runtime_error);
    g_move_throws = false;
    EXPECT_FALSE(target.isStarted());
    EXPECT_TRUE(source.isAt<S1>());
    EXPECT_EQ(take(), (Log{"exit S1"}));
  }
  EXPECT_EQ(take(), (Log{"exit S1"}));
}

struct EntryThrowOnStartTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S3> + event<E1> == state<S1>,
                      state<S3> <<= throwing_entry);
  }
};

TEST(StateMachineExceptions, EntryThrowOnStartLeavesMachineIdle) {
  StateMachine<EntryThrowOnStartTable> sm;
  EXPECT_THROW(sm.start(), std::runtime_error);
  EXPECT_FALSE(sm.isStarted());
}

struct InternalThrowTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / throwing_action,
                      state<S1> + event<E2> == state<S2>,
                      state<S1> >>= leave<S1>);
  }
};

// An internal transition does not leave its state, so a throwing action
// keeps the machine there.
TEST(StateMachineExceptions, InternalActionThrowKeepsState) {
  {
    StateMachine<InternalThrowTable> sm;
    sm.start();
    g_log.clear();
    EXPECT_THROW(sm.process(E1{}), std::runtime_error);
    EXPECT_TRUE(sm.isAt<S1>());
    EXPECT_TRUE(sm.process(E2{}));
    EXPECT_TRUE(sm.isAt<S2>());
  }
  EXPECT_EQ(take(), (Log{"action throws", "exit S1"}));
}

struct AnonymousInternalThrowTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S2> + event<E1> == state<S1>,
                      state<S1> / throwing_action, state<S1> >>= leave<S1>);
  }
};

TEST(StateMachineExceptions, AnonymousInternalActionThrowKeepsState) {
  {
    StateMachine<AnonymousInternalThrowTable> sm;
    sm.start();
    g_log.clear();
    EXPECT_THROW(sm.process(E1{}), std::runtime_error);
    EXPECT_TRUE(sm.isAt<S1>());
  }
  EXPECT_EQ(take(), (Log{"action throws", "exit S1"}));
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

// A noexcept action or on_entry taking data, the event or the state by value
// throws where the parameter is copied: after on_exit, the machine goes to
// Idle as with any throwing action or on_entry.
TEST(StateMachineExceptions, ThrowingCopyOfByValueParameterGoesIdle) {
  using Machine = StateMachine<ByValueTable>;
  for (auto run : {+[](Machine& sm) { sm.process(E1{}); },
                   +[](Machine& sm) { sm.process(CopiedEvent{}); },
                   +[](Machine& sm) { sm.process(E2{}); },
                   +[](Machine& sm) { sm.process(E3{}); },
                   +[](Machine& sm) { sm.start<S3>(); }}) {
    {
      Machine sm;
      sm.start();
      g_log.clear();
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

TEST(StateMachineExceptions, ThrowInAnonymousChainGoesIdle) {
  {
    StateMachine<ChainThrowTable> sm;
    sm.start();
    g_log.clear();
    EXPECT_THROW(sm.process(E1{}), std::runtime_error);
    EXPECT_FALSE(sm.isStarted());
  }
  EXPECT_EQ(take(), (Log{"exit S2", "entry throws"}));
}

} // namespace
