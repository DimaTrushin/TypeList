// EXPECT: fail
// EXPECT-ERROR: only the last one MAY be without a guard
// Two unguarded edges with the same source and event (an internal one and an
// external one).
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / stay<S1>,
                      state<S1> + event<E1> == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
