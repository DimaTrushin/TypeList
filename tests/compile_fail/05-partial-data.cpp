// EXPECT: compile
// The constructor gets only some internal data types, the rest is default
// constructed.
#include "common.h"

int main() {
  Basic sm(Counter{1});
  sm.start();
  return sm.isStarted();
}
