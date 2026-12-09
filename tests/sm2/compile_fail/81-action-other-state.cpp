// EXPECT: fail
// EXPECT-ERROR: An action MUST NOT take a state other than the source of its
// An action takes a state that is neither its source nor its target.
#include "common.h"

void peek(S1&, S3&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / peek == state<S2>,
                      state<S2> + event<E2> == state<S3>);
  }
};

static_assert(!isChecked<Table>);
