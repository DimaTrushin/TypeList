// EXPECT: fail
// EXPECT-ERROR: A factory MUST return the state that it builds, by value
// The factory of S2 returns S3.
#include "common.h"

S3 wrong_state(const E1& e) {
  return S3{e.payload};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>(wrong_state));
  }
};

static_assert(!isChecked<Table>);
