// EXPECT: fail
// EXPECT-ERROR: MUST be the initial state or the source or the target of an
// The factory of S3 in an entry of its own, where no edge has S3: a typo in
// the type does not make a new state.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> + event<E2> == state<S1>, state<S3>(make<3>));
  }
};

static_assert(!isChecked<Table>);
