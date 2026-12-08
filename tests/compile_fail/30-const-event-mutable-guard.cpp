// EXPECT: fail
// EXPECT-ERROR: MUST be initializable as the function parameters
// A const event cannot reach a guard taking the event by non-const reference.
#include "common.h"

bool scale(E1& e) {
  e.payload *= 10;
  return true;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[scale] == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  const E1 e;
  return sm.process(e);
}
