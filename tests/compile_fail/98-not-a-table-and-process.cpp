// EXPECT: fail
// EXPECT-ERROR: MUST be a transition table
// Not a table and process() with any event: only the table is reported.
#include "common.h"

int main() {
  StateMachine<int> sm;
  sm.start();
  return sm.process(E1{});
}
