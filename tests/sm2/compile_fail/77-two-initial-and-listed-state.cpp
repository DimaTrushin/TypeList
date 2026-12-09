// EXPECT: fail
// EXPECT-ERROR: There MUST be only one initial state
// Two initial states and a state in the explicit data list: only the table is
// reported.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      *state<S2> + event<E2> == state<S1>);
  }
};

static_assert(!isChecked<Table, ext::SM2::Data<S1>>);
