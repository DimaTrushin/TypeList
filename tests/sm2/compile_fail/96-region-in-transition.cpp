// EXPECT: fail
// EXPECT-ERROR: region<R> MUST be an entry of parallel(...)
// A region among the entries of transition(...).
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, region<S3>);
  }
};

static_assert(!isChecked<Table>);
