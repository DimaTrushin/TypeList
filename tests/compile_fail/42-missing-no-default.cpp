// EXPECT: fail
// EXPECT-ERROR: MUST be default constructible
// Internal data without a default constructor is not passed to the constructor.
#include "common.h"

struct Port {
  explicit Port(int n) : number(n) {
  }
  int number;
};

void use_port(Port& p) {
  ++p.number;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_port == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  return sm.start();
}
