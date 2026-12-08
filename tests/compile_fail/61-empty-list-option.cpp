// EXPECT: fail
// EXPECT-ERROR: MUST be SM::Data<...>, SM::DeducedData or a logger
// A bare TL::List<> after the table is an option of unknown kind.
#include "common.h"

int main() {
  StateMachine<BasicTable, TL::List<>> sm;
  return sm.start();
}
