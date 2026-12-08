// EXPECT: fail
// EXPECT-ERROR: MUST name its state
// From<S> in the action of a self-loop naming another state.
#include "common.h"

using ext::SM::From;
using ext::SM::To;

void wrong(From<S2>&, To<S1>&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / wrong == state<S1>,
                      state<S1> + event<E2> == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
