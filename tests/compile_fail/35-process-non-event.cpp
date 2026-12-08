// EXPECT: fail
// EXPECT-ERROR: MUST be an event of the transition table
// process() with a type that is no event at all.
#include "common.h"

int main() {
  Basic sm;
  sm.start();
  return sm.process(42);
}
