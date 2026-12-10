// EXPECT: fail
// EXPECT-ERROR: after the description MUST be parameters of the object
// Create with a parameter of the object that is none.
#include "common.h"

int main() {
  auto sm = Create<Description<BasicTable>, int>();
  sm.start();
}
