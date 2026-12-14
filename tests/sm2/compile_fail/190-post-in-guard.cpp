// EXPECT: fail
// EXPECT-ERROR: A guard MUST NOT take SM2::Post
// A guard has no side effects.
#include "common.h"

bool bad_guard(S1&, const E1&, ext::SM2::Post<E2>&) {
  return true;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[bad_guard] == state<S2>);
  }
};

static_assert(!isChecked<Table>);
