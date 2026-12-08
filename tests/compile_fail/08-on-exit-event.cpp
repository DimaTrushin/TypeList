// EXPECT: fail
// EXPECT-ERROR: on_exit MUST NOT take an event
// on_exit takes the event that leaves the state.
#include "common.h"

void exit_with_event(S1&, const E1&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> >>= exit_with_event);
  }
};

int main() {
  StateMachine<Table> sm;
  return sm.isStarted();
}
