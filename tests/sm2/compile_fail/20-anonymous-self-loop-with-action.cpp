// EXPECT: fail
// EXPECT-ERROR: unguarded anonymous transitions from a state to itself
// An unguarded anonymous self-loop with an action and a factory.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> / stay<S1> == state<S1>(make<1>),
                      state<S1> + event<E1> == state<S2>);
  }
};

static_assert(!isAccepted<Table>);

int main() {
}
