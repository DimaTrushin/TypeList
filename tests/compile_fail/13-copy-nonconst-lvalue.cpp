// EXPECT: compile
// A copy from a non-const lvalue of a machine with internal data uses the copy
// constructor, not the data constructor.
#include "common.h"

int main() {
  Basic sm(Counter{1}, Name{"x"});
  sm.start();
  Basic copy(sm);
  Basic assigned;
  assigned = sm;
  return copy.isAt<S1>() && assigned.isAt<S1>();
}
