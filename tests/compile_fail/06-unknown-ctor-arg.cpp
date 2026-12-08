// EXPECT: fail
// EXPECT-ERROR: MUST be of one of its internal data types
// A constructor argument of a type that is not internal data (Nmae is a typo
// of Name).
#include "common.h"

struct Nmae {
  const char* text = "";
};

int main() {
  Basic sm(Counter{1}, Name{"x"}, Nmae{"y"});
  sm.start();
  return sm.isStarted();
}
