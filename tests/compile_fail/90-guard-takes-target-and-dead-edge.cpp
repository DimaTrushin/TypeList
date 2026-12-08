// EXPECT: fail
// EXPECT-ERROR: only the last one MAY be without a guard
// A guard takes the target and an edge after an unguarded one is dead: only
// the dead edge is reported, because the graph is checked before the
// parameters.
#include "common.h"

bool target_guard(const S2&) {
  return true;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[target_guard] == state<S2>,
                      state<S2> + event<E2> == state<S1>,
                      state<S2> + event<E2> == state<S3>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
