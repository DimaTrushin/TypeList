// EXPECT: fail
// EXPECT-ERROR: init(f) MUST return the internal data
// init(f) returns a state of its table.
#include "common.h"

S2 setup(int n) {
  return S2{n};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, init(setup));
  }
};

static_assert(!isChecked<Table>);
