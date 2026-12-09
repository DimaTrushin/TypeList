// EXPECT: fail
// EXPECT-ERROR: A guard MUST return bool
// A rejected guard, two initial states and process() with a type that is not
// an event: only the guard is reported, the machine adds no errors.
#include "common.h"

void not_a_guard(S1&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[not_a_guard] == state<S2>,
                      *state<S3> + event<E2> == state<S1>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(S1{});
}
