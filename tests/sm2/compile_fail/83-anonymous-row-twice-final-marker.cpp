// EXPECT: compile
// The same unguarded anonymous edge written twice, once with the final marker
// on its target: the two rows are one edge, and the target is final.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> == state<S2>, state<S1> == !state<S2>);
  }
};

static_assert(isChecked<Table>);
