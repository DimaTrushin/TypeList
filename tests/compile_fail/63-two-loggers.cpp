// EXPECT: fail
// EXPECT-ERROR: at most one logger
// Two loggers among the options.
#include "Lists/SMCout.h"
#include "common.h"

namespace Logger = ext::SM::Logger;

int main() {
  StateMachine<BasicTable, Logger::Cout, Logger::None> sm;
  return sm.start();
}
