// EXPECT: fail
// EXPECT-ERROR: A factory MUST NOT take SM2::Post
// Posting is a side effect of a step, not of building a state.
#include "common.h"

S2 bad_factory(const S1&, const E1&, ext::SM2::Post<E2>&) {
  return S2{};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>(bad_factory));
  }
};

static_assert(!isChecked<Table>);
