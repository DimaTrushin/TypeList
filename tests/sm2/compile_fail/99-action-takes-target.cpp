// EXPECT: fail
// EXPECT-ERROR: An action MUST NOT take the target of its edge
// An action takes the target of its edge, which is built after the action.
#include "common.h"

void fill(const S1& from, S2& to) {
  to.value = from.value;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / fill == state<S2>);
  }
};

static_assert(!isChecked<Table>);
