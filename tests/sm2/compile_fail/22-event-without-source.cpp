// EXPECT: fail
// EXPECT-ERROR: Cannot define a transition without source
// An edge from an event with an action, but without a source state.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      event<E2> / stay<S2> == state<S1>);
  }
};

static_assert(!isAccepted<Table>);

int main() {
}
