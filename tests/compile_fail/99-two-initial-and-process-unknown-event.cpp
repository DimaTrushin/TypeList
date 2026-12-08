// EXPECT: fail
// EXPECT-ERROR: There MUST be only one initial state
// Two initial states and process() with an event that is not in the table:
// only the table is reported.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      *state<S2> + event<E1> == state<S1>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E2{});
}
