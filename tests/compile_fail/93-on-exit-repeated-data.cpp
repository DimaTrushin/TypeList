// EXPECT: fail
// EXPECT-ERROR: MUST NOT take two parameters of the same type
// on_exit takes Counter twice.
#include "common.h"

void leave_twice(S1&, Counter& a, Counter& b) {
  ++a.n;
  ++b.n;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> >>= leave_twice);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
