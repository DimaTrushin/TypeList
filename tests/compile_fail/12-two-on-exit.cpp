// EXPECT: fail
// EXPECT-ERROR: at most one on_exit action
// Two different on_exit actions of one state.
#include "common.h"

void other_exit(S1&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      other_exit <<= state<S1>, state<S1> >>= leave<S1>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
