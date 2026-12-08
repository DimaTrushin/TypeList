// EXPECT: fail
// EXPECT-ERROR: MUST NOT be references or cv-qualified
// A reference type in the explicit data list.
#include "common.h"

int main() {
  StateMachine<BasicTable, ext::SM::Data<Counter&, Name>> sm;
  return sm.start();
}
