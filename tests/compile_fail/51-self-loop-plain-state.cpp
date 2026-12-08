// EXPECT: fail
// EXPECT-ERROR: instead of S&
// A plain S& in the action of an external self-loop.
#include "common.h"

void touch(S1& s) {
  ++s.value;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / touch == state<S1>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
