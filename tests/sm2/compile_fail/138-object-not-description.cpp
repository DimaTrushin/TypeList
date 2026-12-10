// EXPECT: fail
// EXPECT-ERROR: MUST be the description of a State Machine
// Create of a table instead of a description.
#include "common.h"

int main() {
  auto sm = Create<BasicTable>();
  sm.start();
}
