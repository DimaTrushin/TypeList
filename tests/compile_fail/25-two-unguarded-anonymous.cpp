// EXPECT: fail
// EXPECT-ERROR: only the last one MAY be without a guard
// Two anonymous edges from one state, the first one without a guard.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> == state<S2>,
                      (*state<S1>)[pass<S1>] == state<S3>);
  }
};

int main() {
  StateMachine<Table> sm;
  return sm.start();
}
