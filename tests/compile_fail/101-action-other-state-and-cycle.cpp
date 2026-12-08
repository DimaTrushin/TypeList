// EXPECT: fail
// EXPECT-ERROR: Anonymous transitions MUST be without loops
// An action takes a state that is neither its source nor its target, and the
// anonymous edges make a cycle: only the cycle is reported, because the graph
// is checked before the parameters.
#include "common.h"

void peek(S1&, S3&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / peek == state<S2>,
                      state<S2>[pass<S2>] == state<S3>,
                      state<S3>[pass<S3>] == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
