// EXPECT: fail
// EXPECT-ERROR: instead of S&
// const S& in the action of a guarded external self-loop.
#include "common.h"

void look(const S1&, E1&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[pass<S1>] / look == state<S1>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
