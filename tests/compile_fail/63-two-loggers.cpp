// EXPECT: fail
// EXPECT-ERROR: at most one logger
// Two loggers among the options.
#include "common.h"

namespace Logger = ext::SM::Logger;

int main() {
  StateMachine<BasicTable, Logger::Cout, Logger::Silent> sm;
  return sm.start();
}
