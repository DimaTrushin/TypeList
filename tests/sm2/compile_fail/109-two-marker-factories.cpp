// EXPECT: fail
// EXPECT-ERROR: at most one factory on the initial marker
// Two factories on the initial marker of S1.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>(make<1>) + event<E1> == state<S2>,
                      *state<S1>([] { return S1{4}; }));
  }
};

static_assert(!isChecked<Table>);
