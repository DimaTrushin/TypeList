// EXPECT: fail
// EXPECT-ERROR: A state without a factory MUST be default constructible
// Port has a factory on one edge into it but not on the other.
#include "common.h"

struct Port {
  explicit Port(int n) : number(n) {
  }
  int number;
};

Port open_port(const E1& e) {
  return Port{e.payload};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<Port>(open_port),
                      state<Port> + event<E1> == state<S1>,
                      state<S1> + event<E2> == state<Port>);
  }
};

static_assert(!isChecked<Table>);
