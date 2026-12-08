// EXPECT: fail
// EXPECT-ERROR: no out edges for final states
// From<S> in a guard and an edge from a final state: only the final state
// is reported, because the graph is checked before the parameters.
#include "common.h"

using ext::SM::From;

bool fresh(From<S1>& from) {
  return from->value == 0;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[fresh] == !state<S2>,
                      state<S2> + event<E2> == state<S1>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
