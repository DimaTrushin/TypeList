// EXPECT: fail
// EXPECT-ERROR: The factory of the initial state MUST NOT take a state or an
// The factory on the initial marker takes an event.
#include "common.h"

S1 start_with(const E1& e) {
  return S1{e.payload};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>(start_with) + event<E1> == state<S2>);
  }
};

static_assert(!isChecked<Table>);
