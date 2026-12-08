// EXPECT: fail
// EXPECT-ERROR: MUST be in the SM::Data<...> list
// A data type of a signature is missing in the explicit data list.
#include "common.h"

int main() {
  StateMachine<BasicTable, ext::SM::Data<Counter>> sm;
  return sm.start();
}
