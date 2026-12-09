// EXPECT: fail
// EXPECT-ERROR: MUST be usable as a template argument
// An on_exit action with a capture.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<S1> + event<E1> == state<S2>,
        state<S1> >>= [step = 1](S1& s) { s.value += step; });
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
