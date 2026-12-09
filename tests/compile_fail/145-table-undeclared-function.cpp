// EXPECT: fail
// EXPECT-ERROR: no_such_function
// A typo in the table: the compiler reports the name, the machine adds no
// errors.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / no_such_function == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
