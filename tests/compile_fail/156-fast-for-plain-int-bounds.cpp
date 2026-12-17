// EXPECT: fail
// EXPECT-ERROR: The first argument of For MUST be From<T>!
// fast::For of plain int bounds, with the default step.
#include "Lists/Loop.h"

int main() {
  ext::Loop::fast::For<0, 3>::Do([](int) {});
}
