// EXPECT: compile
// start() with an lvalue state object.
#include "common.h"

int main() {
  Basic sm;
  S1 initial{5};
  return sm.start(initial);
}
