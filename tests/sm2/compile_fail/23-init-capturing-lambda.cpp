// EXPECT: fail
// EXPECT-ERROR: MUST be usable as a template argument
// A lambda with a capture as the initializer of the data of a table.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(init([level = 3] { return level; }),
                      *state<S1> + event<E1> == state<S2>);
  }
};

static_assert(hasNoRows<Table>);

int main() {
}
