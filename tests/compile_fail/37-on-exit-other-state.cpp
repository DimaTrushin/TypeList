// EXPECT: fail
// EXPECT-ERROR: on_exit MUST NOT take another state
// on_exit takes another state.
#include "common.h"

void exit_with_target(S1&, const S2&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> >>= exit_with_target);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
