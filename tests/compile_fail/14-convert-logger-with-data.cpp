// EXPECT: compile
// A conversion from the same machine with another logger copies the state and
// the internal data.
#include "common.h"
#include "Lists/SMCout.h"

namespace Logger = ext::SM::Logger;

int main() {
  Basic quiet(Counter{1}, Name{"x"});
  quiet.start();
  StateMachine<BasicTable, Logger::Cout> loud(quiet);
  return loud.isAt<S1>();
}
