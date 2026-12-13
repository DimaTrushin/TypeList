// EXPECT: fail
// EXPECT-ERROR: non-const lvalue reference
#include "common.h"

int main() {
  const Name name{};
  auto sm = Create<Description<BasicTable, ext::SM2::Context<Name>>>();
  sm.reset(name);
}
