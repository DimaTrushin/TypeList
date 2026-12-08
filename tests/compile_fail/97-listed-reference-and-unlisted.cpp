// EXPECT: fail
// EXPECT-ERROR: MUST NOT be references or cv-qualified
// A reference type in the explicit data list, which also misses Name: only
// the reference is reported.
#include "common.h"

int main() {
  StateMachine<BasicTable, ext::SM::Data<Counter&>> sm;
  return sm.start();
}
