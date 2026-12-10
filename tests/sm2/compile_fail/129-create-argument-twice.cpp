// EXPECT: fail
// EXPECT-ERROR: A type MUST be passed to SM2::Create at most once
// One datum passed twice to Create.
#include "common.h"

int main() {
  const Counter counter{};
  auto sm = Create<Description<BasicTable>>(Counter{}, Name{}, counter);
  sm.start();
}
