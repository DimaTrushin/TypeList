// EXPECT: fail
// EXPECT-ERROR: A guard MUST return bool
// A function returning void as a guard (guard and action swapped).
#include "common.h"

void not_a_guard(S1&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[not_a_guard] == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
