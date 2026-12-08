// EXPECT: fail
// EXPECT-ERROR: no common type in States and Events
// A type used both as a state and as an event.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<S2> == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  return sm.start();
}
