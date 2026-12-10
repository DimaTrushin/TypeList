// EXPECT: fail
// EXPECT-ERROR: The event of process() MUST be an event of the transition table
// process of a type that is no event of the table.
#include "common.h"

int main() {
  auto sm = Create<Description<BasicTable>>();
  sm.start();
  return sm.process(S1{}) ? 1 : 0;
}
