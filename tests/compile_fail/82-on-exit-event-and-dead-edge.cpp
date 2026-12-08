// EXPECT: fail
// EXPECT-ERROR: only the last one MAY be without a guard
// on_exit takes an event, a guard takes From<S> and there is a dead edge:
// only the dead edge is reported, because the graph is checked before the
// parameters.
#include "common.h"

using ext::SM::From;

void exit_with_event(S1&, const E1&) {
}

bool fresh(From<S1>& from) {
  return from->value == 0;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[fresh] == state<S2>,
                      state<S2> + event<E2> == state<S1>,
                      state<S2> + event<E2> == state<S2>,
                      state<S1> >>= exit_with_event);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
