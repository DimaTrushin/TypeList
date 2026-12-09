// EXPECT: fail
// EXPECT-ERROR: Cannot define an unguarded anonymous internal transition
// An anonymous internal edge without a guard, state<S1> / action, and a dead
// edge after it: only the internal edge is reported.
#include "common.h"

void may_throw(S1&);

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / may_throw,
                      state<S2> + event<E1> == state<S1>, state<S1> / may_throw,
                      state<S1> == state<S2>);
  }
};

static_assert(!isChecked<Table>);
