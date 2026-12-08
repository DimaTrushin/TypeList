// EXPECT: fail
// EXPECT-ERROR: only one initial state
// Two initial states, then start<S>() and isAt<S>() with a type that is not
// a state: only the table check is reported.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, *state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start<S3>();
  return sm.isAt<S3>();
}
