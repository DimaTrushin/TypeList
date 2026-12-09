// EXPECT: compile
// The same unguarded edge written twice, once with the initial marker on its
// source: the two rows are one edge, not a dead edge.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> + event<E1> == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{}) ? 0 : 1;
}
