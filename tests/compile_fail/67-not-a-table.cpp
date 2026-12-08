// EXPECT: fail
// EXPECT-ERROR: MUST be a transition table
// The first template argument is not a transition table.
#include "common.h"
int main() {
  StateMachine<int> sm;
  return sm.start();
}
