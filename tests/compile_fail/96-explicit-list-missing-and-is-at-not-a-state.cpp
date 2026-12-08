// EXPECT: fail
// EXPECT-ERROR: MUST be in the SM::Data<...> list
// A data type missing in the explicit data list and isAt() with a type that
// is not a state: only the data list is reported.
#include "common.h"

int main() {
  StateMachine<BasicTable, ext::SM::Data<Counter>> sm;
  sm.start();
  return sm.isAt<E1>();
}
