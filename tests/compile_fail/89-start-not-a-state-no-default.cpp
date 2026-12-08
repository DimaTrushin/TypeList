// EXPECT: fail
// EXPECT-ERROR: The state of start() MUST be a state of the transition table
// start<X>() with a type that is neither a state nor default constructible:
// one error, it is not constructed.
#include "common.h"

struct NoDefault {
  explicit NoDefault(int) {
  }
};

int main() {
  Basic sm;
  return sm.start<NoDefault>();
}
