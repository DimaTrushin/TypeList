// EXPECT: fail
// EXPECT-ERROR: no common type in States and Events
// S2 is both a state and an event, and on_entry of S1 and a guard take it:
// only the common type is reported, not the parameters.
#include "common.h"

void enter_with(S1&, const S2&) {
}

bool seen(const S2&) {
  return true;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<S2> == state<S2>,
                      state<S2> + event<E1>[seen] == state<S1>,
                      state<S1> <<= enter_with);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(S2{});
}
