// EXPECT: fail
// EXPECT-ERROR: A state without a factory MUST be default constructible
// The initial state has no default constructor and the start has no factory;
// the edge into it has one.
#include "common.h"

struct Port {
  explicit Port(int n) : number(n) {
  }
  int number;
};

Port reopen(const E2& e) {
  return Port{e.payload};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<Port> + event<E1> == state<S1>,
                      state<S1> + event<E2> == state<Port>(reopen));
  }
};

static_assert(!isChecked<Table>);
