// EXPECT: fail
// EXPECT-ERROR: MUST NOT take an rvalue reference
// The factory of an edge takes its event by rvalue reference.
#include "common.h"

S2 consume(E1&& e) {
  return S2{e.payload};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>(consume));
  }
};

static_assert(!isChecked<Table>);
