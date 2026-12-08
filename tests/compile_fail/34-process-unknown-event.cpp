// EXPECT: fail
// EXPECT-ERROR: MUST be an event of the transition table
// process() with an event that is not in the table.
#include "common.h"

int main() {
  Basic sm;
  sm.start();
  return sm.process(E<3>{});
}
