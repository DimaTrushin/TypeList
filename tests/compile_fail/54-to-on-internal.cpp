// EXPECT: fail
// EXPECT-ERROR: only for the action of a self-loop
// To<S> in the action of an internal transition.
#include "common.h"

using ext::SM::To;

void bump_to(To<S1>& to) {
  ++to->value;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / bump_to,
                      state<S1> + event<E2> == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
