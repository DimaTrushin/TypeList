// EXPECT: fail
// EXPECT-ERROR: SM2::Create MUST be of one of its internal data types
// An argument of Create that is no datum: no conversion makes it one.
#include "common.h"

int main() {
  auto sm = Create<Description<BasicTable>>(Counter{}, 5);
  sm.start();
}
