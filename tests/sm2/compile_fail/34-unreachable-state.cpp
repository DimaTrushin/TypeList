// EXPECT: compile
// An unreachable state and its edge are accepted.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S3> + event<E1> == state<S1>);
  }
};

static_assert(isChecked<Table>);
