// EXPECT: fail
// EXPECT-ERROR: operator[]
// An overloaded function as a guard: the compiler reports the operator[] of
// the table, the machine adds no errors.
#include "common.h"

bool ready(S1&) {
  return true;
}

bool ready(S2&) {
  return true;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[ready] == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
