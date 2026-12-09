// EXPECT: fail
// EXPECT-ERROR: at most one init(f)
// Two initializers of the data in one table.
#include "common.h"

Counter count_from(int n) {
  return Counter{n};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, init(count_from),
                      init([] { return Counter{}; }));
  }
};

static_assert(!isChecked<Table>);
