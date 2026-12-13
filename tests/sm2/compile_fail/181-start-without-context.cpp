// EXPECT: fail
// EXPECT-ERROR: non-const lvalue reference
// The root has a context, and start() was given none.
#include "common.h"

int main() {
  auto sm = Create<Description<BasicTable, ext::SM2::Context<Name>>>();
  sm.start();
}
