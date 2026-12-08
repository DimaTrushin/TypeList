// EXPECT: fail
// EXPECT-ERROR: MUST be of one of its internal data types
// A constructor argument of a type derived from internal data.
#include "common.h"

struct LoudCounter : Counter {};

int main() {
  Basic sm(LoudCounter{});
  return sm.start();
}
