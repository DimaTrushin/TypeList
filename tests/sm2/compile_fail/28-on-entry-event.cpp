// EXPECT: fail
// EXPECT-ERROR: on_entry MUST NOT take an event
// on_entry takes the event that enters the state.
#include "common.h"

void entry_with_event(S2&, const E1&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> <<= entry_with_event);
  }
};

static_assert(!isChecked<Table>);
