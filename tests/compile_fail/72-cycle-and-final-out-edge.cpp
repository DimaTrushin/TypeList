// EXPECT: fail
// EXPECT-ERROR: no out edges for final states
// An anonymous cycle and an edge from a final state: only the final state
// check is reported, and the cycle is not unrolled.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == !state<S3>,
                      state<S3> + event<E2> == state<S1>,
                      (state<S1>)[pass<S1>] == state<S2>,
                      (state<S2>)[pass<S2>] == state<S1>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
