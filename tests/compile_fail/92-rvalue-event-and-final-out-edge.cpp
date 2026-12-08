// EXPECT: fail
// EXPECT-ERROR: no out edges for final states
// An action takes its event by rvalue reference and a final state has an
// outgoing edge: only the final state is reported, because the graph is
// checked before the parameters.
#include "common.h"

void consume(E1&& e) {
  e.payload = 0;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / consume == !state<S2>,
                      state<S2> + event<E2> == state<S1>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
