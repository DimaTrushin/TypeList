// EXPECT: fail
// EXPECT-ERROR: on_entry MUST NOT take an event
// on_entry takes an event and another state, on_exit takes an event: only the
// first wrong parameter is reported.
#include "common.h"

void entry_mixed(S2&, const E1&, S1&) {
}

void exit_with_event(S2&, E1&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> <<= entry_mixed,
                      state<S2> >>= exit_with_event);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
