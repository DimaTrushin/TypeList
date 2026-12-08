// EXPECT: fail
// EXPECT-ERROR: no matching
// The table type names the machine: a machine of another table type does not
// convert, even with the same transitions, states and internal data.
#include "common.h"
#include "Lists/SMCout.h"

namespace Logger = ext::SM::Logger;

struct SameTable {
  constexpr auto operator()() const noexcept {
    return BasicTable{}();
  }
};

int main() {
  Basic quiet(Counter{1}, Name{"x"});
  quiet.start();
  StateMachine<SameTable, Logger::Cout> loud(quiet);
  return loud.isAt<S1>();
}
