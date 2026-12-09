// EXPECT: fail
// EXPECT-ERROR: The source of an edge MUST NOT have a factory
// A factory on the source of an edge without the initial marker.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2>(make<2>) + event<E1> == state<S1>);
  }
};

static_assert(hasNoRows<Table>);

int main() {
}
