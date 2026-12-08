// EXPECT: fail
// EXPECT-ERROR: only for the action of a self-loop
// From<S> and To<S> in the action of an ordinary edge.
#include "common.h"

using ext::SM::From;
using ext::SM::To;

void move_value(From<S1>& from, To<S2>& to) {
  to->value = from->value;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / move_value == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
