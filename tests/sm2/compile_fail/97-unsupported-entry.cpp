// EXPECT: fail
// EXPECT-ERROR: Unsupported entry of transition table
// A number and a region table among the entries of transition(...): only the
// first one is reported.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, 42,
                      parallel(region<S3>));
  }
};

static_assert(!isChecked<Table>);
