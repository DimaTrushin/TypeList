// EXPECT: fail
// EXPECT-ERROR: MUST NOT take an rvalue reference
// An action takes its event by rvalue reference.
#include "common.h"

void consume(E1&& e) {
  e.payload = 0;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / consume == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
