// EXPECT: fail
// EXPECT-ERROR: no out edges for final states
// An edge from a final state.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == !state<S2>,
                      state<S2> + event<E2> == state<S1>);
  }
};

int main() {
  StateMachine<Table> sm;
  return sm.start();
}
