// EXPECT: fail
// EXPECT-ERROR: only for the action of a self-loop
// From<S> in the guard of a self-loop.
#include "common.h"

using ext::SM::From;
using ext::SM::To;

bool fresh(From<S1>& from) {
  return from->value == 0;
}

void again(From<S1>& from, To<S1>& to) {
  to->value = from->value + 1;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[fresh] / again == state<S1>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
