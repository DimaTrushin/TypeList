// EXPECT: fail
// EXPECT-ERROR: non-const lvalue reference
// No SM2::Context<...>, so start() takes no context argument.
#include "common.h"

int main() {
  Name name;
  auto sm = Create<Description<BasicTable>>();
  sm.start(name);
}
