// EXPECT: fail
// EXPECT-ERROR: A deduced internal data type MUST NOT be a base class
// on_entry takes a base class of its state.
#include "common.h"

struct StateBase {
  int value = 0;
};

struct Derived : StateBase {};

void count(StateBase& state) {
  ++state.value;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<Derived>,
                      state<Derived> <<= count);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
