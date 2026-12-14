// EXPECT: fail
// EXPECT-ERROR: MUST NOT take two SM2::Post parameters
// At most one Post on a function.
#include "common.h"

void bad_action(S1&, const E1&, ext::SM2::Post<E1>&, ext::SM2::Post<E2>&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / bad_action == state<S2>);
  }
};

static_assert(!isChecked<Table>);
