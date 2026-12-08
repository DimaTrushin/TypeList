// EXPECT: fail
// EXPECT-ERROR: initial and final at the same time
// A state that is initial and final.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>, !state<S1>);
  }
};

int main() {
  StateMachine<Table> sm;
  return sm.start();
}
