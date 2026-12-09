// EXPECT: fail
// EXPECT-ERROR: The factory of the initial state MUST NOT take a state or an
// The factory of S1 in an entry of its own takes the source S2 of the edge
// into S1, and it builds S1 at the start too, where there is no S2.
#include "common.h"

S1 back_from(const S2& s) {
  return S1{s.value};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> + event<E2> == state<S1>, state<S1>(back_from));
  }
};

static_assert(!isChecked<Table>);
