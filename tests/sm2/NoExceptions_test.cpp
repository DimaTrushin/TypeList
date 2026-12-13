// Built with -fno-exceptions, without gtest: the functions of the table may
// throw by their declarations, and the node and the variant select no guard
// for them.
#include "Lists/SM2/Parallel.h"

using ext::SM2::event;
using ext::SM2::state;
using ext::SM2::transition;

static_assert(!ext::SM2::detail::areExceptionsOn);
static_assert(!ext::SM2::detail::mayThrow<false>);

namespace {

struct S1 {
  int value = 0;
};

struct S2 {
  int value = 0;
};

struct E1 {};

int g_calls = 0;

bool allow(S1&) {
  ++g_calls;
  return true;
}

void act(S1&) {
  ++g_calls;
}

void leave_s1(S1&) {
  ++g_calls;
}

S2 hand_over(const S1& from) {
  ++g_calls;
  return S2{from.value + 10};
}

void enter_s2(S2& s) {
  ++g_calls;
  ++s.value;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[allow] / act ==
                          state<S2>(hand_over),
                      state<S2> + event<E1> == state<S1>,
                      state<S1> >>= leave_s1, state<S2> <<= enter_s2);
  }
};

using Machine = ext::SM2::Object<ext::SM2::StateMachine<Table>>;

// A composite state whose child may throw by its declarations: no
// compensation is selected.
struct Child : ext::SM2::StateMachine<Table> {};

void arm(ext::SM2::StateRef<Child> child) {
  g_calls += child.isStarted() ? 100 : 1;
}

void disarm(ext::SM2::StateRef<Child> child) {
  g_calls += child.isAt<S1>() ? 1 : 1000;
}

struct ParentTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<Child>,
                      state<Child> <<= arm, state<Child> >>= disarm);
  }
};

using Parent = ext::SM2::Object<ext::SM2::StateMachine<ParentTable>>;

struct RegionTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

using Reg = ext::SM2::StateMachine<RegionTable>;

struct ParallelTable {
  constexpr auto operator()() const noexcept {
    return ext::SM2::parallel(ext::SM2::region<Reg>, ext::SM2::region<Reg>);
  }
};

using ParallelMachine = ext::SM2::Object<ext::SM2::StateMachine<ParallelTable>>;

} // namespace

int main() {
  Machine sm;
  sm.start();
  if (!sm.process(E1{}) || !sm.isAt<S2>() || sm.stateIf<S2>()->value != 11)
    return 1;
  if (!sm.process(E1{}) || !sm.isAt<S1>())
    return 2;
  sm.reset();
  if (sm.isStarted() || g_calls != 6)
    return 3;
  g_calls = 0;
  Parent parent;
  parent.start();
  if (!parent.process(E1{}) || !parent.stateIf<Child>().isAt<S1>())
    return 4;
  parent.reset();
  if (parent.isStarted() || g_calls != 3)
    return 5;
  ParallelMachine regions;
  regions.start();
  if (!regions.process(E1{}) || !regions.isAt<S2>())
    return 6;
  regions.reset();
  return regions.isStarted() ? 7 : 0;
}
