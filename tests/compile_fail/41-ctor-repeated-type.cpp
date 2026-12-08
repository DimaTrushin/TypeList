// EXPECT: fail
// EXPECT-ERROR: passed to the State Machine constructor at most once
// Two constructor arguments of one internal data type.
#include "common.h"

int main() {
  Basic sm(Counter{1}, Name{"x"}, Counter{2});
  return sm.start();
}
