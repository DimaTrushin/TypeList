// EXPECT: fail
// EXPECT-ERROR: non-const lvalue reference
#include "common.h"

int main() {
  int value = 0;
  auto sm = Create<Description<BasicTable, ext::SM2::Context<Name>>>();
  sm.process(E1{}, value);
}
