// EXPECT: fail
// EXPECT-ERROR: MUST be among the types of the supplied values
// The guard of an E2 edge takes E1.
#include "common.h"

bool wrong_event(const E1&) {
  return true;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> + event<E2>[wrong_event] == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E2{});
}
