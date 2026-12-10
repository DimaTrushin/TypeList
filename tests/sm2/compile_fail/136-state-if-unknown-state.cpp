// EXPECT: fail
// EXPECT-ERROR: The state of stateIf<State>() MUST be a state of the
// stateIf of a type that is no state of the table.
#include "common.h"

int main() {
  const auto sm = Create<Description<BasicTable>>();
  return sm.stateIf<E1>() == nullptr ? 0 : 1;
}
