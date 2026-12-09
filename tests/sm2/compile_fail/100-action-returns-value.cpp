// EXPECT: fail
// EXPECT-ERROR: An action, on_entry or on_exit MUST return void
// An action returns the new value of a state.
#include "common.h"

int next_value(const S1& s) {
  return s.value + 1;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / next_value == state<S2>);
  }
};

static_assert(!isChecked<Table>);
