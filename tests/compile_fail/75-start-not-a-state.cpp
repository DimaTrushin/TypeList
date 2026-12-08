// EXPECT: fail
// EXPECT-ERROR: The state of start() MUST be a state of the transition table
// start<S>() with a type that is not a state of the machine.
#include "common.h"

int main() {
  Basic sm;
  return sm.start<S3>();
}
