// EXPECT: fail
// EXPECT-ERROR: Cannot define a transition without source
// An event with a guard as an entry of the table, and two initial states:
// only the entry is reported.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, event<E2>[pass<S2>],
                      *state<S2>);
  }
};

static_assert(!isChecked<Table>);
