// EXPECT: fail
// EXPECT-ERROR: The state of isAt<State>() MUST be a state of the transition
// isAt<S>() with an event of the machine instead of a state.
#include "common.h"

int main() {
  Basic sm;
  sm.start();
  return sm.isAt<E1>();
}
