// EXPECT: fail
// EXPECT-ERROR: The source of an edge MUST NOT have a factory
// A factory on the source of an internal edge, a guarded anonymous edge, an
// anonymous edge with an action, an edge written from its target and an
// unguarded anonymous self-loop: one error for the state.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2>(make<2>) + event<E1>[pass<S2>] / stay<S2>,
                      state<S2>(make<2>)[pass<S2>] == state<S1>,
                      state<S2>(make<2>) / stay<S2> == state<S1>,
                      state<S1> <= state<S2>(make<2>) + event<E2>,
                      state<S2>(make<2>) == state<S2>);
  }
};

static_assert(hasNoRows<Table>);

int main() {
}
