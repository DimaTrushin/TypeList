// EXPECT: fail
// EXPECT-ERROR: at most one factory in an entry of its own
// Two factories of S2 in entries of their own; the same factory twice is one.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, state<S2>(make<2>),
                      state<S2>(make<2>), state<S2>([] { return S2{4}; }));
  }
};

static_assert(!isChecked<Table>);
