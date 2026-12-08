// EXPECT: compile
// An anonymous internal transition state<S1>[Guard] / Action.
#include "common.h"

bool below_three(const Counter& c) {
  return c.n < 3;
}

void increment(Counter& c) {
  ++c.n;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition((*state<S1>)[below_three] / increment,
                      state<S1> + event<E1> == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.isStarted();
}
