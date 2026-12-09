// EXPECT: fail
// EXPECT-ERROR: only the last one MAY be without a guard
// An unguarded edge followed by a guarded edge with the same source and event:
// the second one is never tried.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> + event<E1>[pass<S1>] == state<S3>);
  }
};

static_assert(!isChecked<Table>);
