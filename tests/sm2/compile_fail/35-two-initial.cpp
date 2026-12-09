// EXPECT: fail
// EXPECT-ERROR: only one initial state
// Two initial states.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, *state<S2>);
  }
};

static_assert(!isChecked<Table>);
