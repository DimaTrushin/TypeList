// EXPECT: fail
// EXPECT-ERROR: at most one logger
// Two loggers among the options.
#include "common.h"
#include "Lists/SMCout.h"

namespace Logger = ext::SM::Logger;

int main() {
  StateMachine<BasicTable, Logger::Cout, Logger::None> sm;
  return sm.start();
}
