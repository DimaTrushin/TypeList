// EXPECT: compile
// process() with a const lvalue event.
#include "common.h"

int main() {
  Basic sm;
  sm.start();
  const E1 e;
  return sm.process(e);
}
