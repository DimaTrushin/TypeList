// EXPECT: fail
// EXPECT-ERROR: only one initial state
// No initial state.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(state<S1> + event<E1> == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  return sm.start();
}
