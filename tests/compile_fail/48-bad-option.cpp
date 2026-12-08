// EXPECT: fail
// EXPECT-ERROR: MUST be SM::Data<...>, SM::DeducedData or a logger
// An option after the table that is neither a data specification nor a logger.
#include "common.h"

int main() {
  StateMachine<BasicTable, int> sm;
  return sm.start();
}
