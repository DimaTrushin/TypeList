// EXPECT: fail
// EXPECT-ERROR: on_exit MUST NOT take an event
// on_entry returns a value, and on_exit takes an event: only on_exit is
// reported, because the parameters are checked before the results.
#include "common.h"

bool entered(S2&) {
  return true;
}

void leave_with(S2&, const E2&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> + event<E2> == state<S1>, state<S2> <<= entered,
                      state<S2> >>= leave_with);
  }
};

static_assert(!isChecked<Table>);
