// EXPECT: fail
// EXPECT-ERROR: A factory MUST NOT take the state that it builds
// The factory of an edge takes the state that it builds.
#include "common.h"

S2 copy_of(const S2& s) {
  return s;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>(copy_of));
  }
};

static_assert(!isChecked<Table>);
