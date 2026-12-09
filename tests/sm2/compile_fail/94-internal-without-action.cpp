// EXPECT: fail
// EXPECT-ERROR: Cannot define an internal transition without action
// An entry with a source and an event but no action or target.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> + event<E2>[pass<S2>]);
  }
};

static_assert(!isChecked<Table>);
