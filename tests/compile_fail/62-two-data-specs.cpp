// EXPECT: fail
// EXPECT-ERROR: at most one data specification
// Two data specifications among the options.
#include "common.h"

namespace SM = ext::SM;

int main() {
  StateMachine<BasicTable, SM::Data<Counter, Name>, SM::Logger::Cout,
               SM::DeducedData>
      sm;
  return sm.start();
}
