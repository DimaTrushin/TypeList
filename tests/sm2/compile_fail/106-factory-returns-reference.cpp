// EXPECT: fail
// EXPECT-ERROR: A factory MUST return the state that it builds, by value
// The factory of S2 in an entry of its own returns a reference.
#include "common.h"

const S2& shared_s2() {
  static const S2 s{2};
  return s;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2>(shared_s2));
  }
};

static_assert(!isChecked<Table>);
