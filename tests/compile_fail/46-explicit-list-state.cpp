// EXPECT: fail
// EXPECT-ERROR: MUST NOT be states or events
// A state in the explicit data list.
#include "common.h"

int main() {
  StateMachine<BasicTable, ext::SM::Data<Counter, Name, S1>> sm;
  return sm.start();
}
