// EXPECT: fail
// EXPECT-ERROR: MUST be a transition table
// The operator() of the table does not return the transition(...).
#include "common.h"

struct Table {
  constexpr void operator()() const noexcept {
    transition(*state<S1> + event<E1> == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
