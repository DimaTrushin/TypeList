// EXPECT: compile
// process() with a non-const lvalue event.
#include "common.h"

int main() {
  Basic sm;
  sm.start();
  E1 e;
  return sm.process(e);
}
