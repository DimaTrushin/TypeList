// EXPECT: fail
// EXPECT-ERROR: only one initial state
// Two initial states and a dead edge: only the first failed table check is
// reported.
#include "common.h"
struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> + event<E1> == state<S3>, *state<S2>);
  }
};
int main() {
  StateMachine<Table> sm;
  return sm.start();
}
