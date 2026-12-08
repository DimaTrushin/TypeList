// EXPECT: fail
// EXPECT-ERROR: only one initial state
// An action takes Counter twice and there are two initial states: only the
// initial states are reported, because the roles of the states are checked
// before the parameters.
#include "common.h"

void twice(Counter& a, const Counter& b) {
  a.n += b.n;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / twice == state<S2>,
                      *state<S2> + event<E2> == state<S1>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
