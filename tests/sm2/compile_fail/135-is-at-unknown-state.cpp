// EXPECT: fail
// EXPECT-ERROR: The state of isAt<State>() MUST be a state of the
// isAt of a type that is no state of the table.
#include "common.h"

int main() {
  auto sm = Create<Description<BasicTable>>();
  return sm.isAt<S3>() ? 1 : 0;
}
