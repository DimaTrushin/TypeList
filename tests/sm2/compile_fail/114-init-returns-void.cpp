// EXPECT: fail
// EXPECT-ERROR: init(f) MUST return the internal data
// init(f) returns nothing.
#include "common.h"

void setup(int) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, init(setup));
  }
};

static_assert(!isChecked<Table>);
