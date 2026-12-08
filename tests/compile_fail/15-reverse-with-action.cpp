// EXPECT: compile
// The reverse form with an action: state<S2> <= state<S1> + event<E1> / Action.
#include "common.h"

void act(S1&, S2&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(state<S2> <= *state<S1> + event<E1> / act);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
