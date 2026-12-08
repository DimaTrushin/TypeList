// EXPECT: fail
// EXPECT-ERROR: only for the action of a self-loop
// To<S> in a guard.
#include "common.h"

using ext::SM::To;

bool peek(To<S2>&) {
  return true;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[peek] == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
