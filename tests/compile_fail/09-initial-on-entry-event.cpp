// EXPECT: fail
// EXPECT-ERROR: on_entry MUST NOT take an event
// on_entry of the initial state takes an event; only start() is called.
#include "common.h"

void entry_with_event(S1&, const E2&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> + event<E2> == state<S1>,
                      state<S1> <<= entry_with_event);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.isStarted();
}
