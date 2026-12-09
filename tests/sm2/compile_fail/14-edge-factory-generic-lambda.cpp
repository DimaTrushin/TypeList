// EXPECT: fail
// EXPECT-ERROR: MUST be a function, a capture-less lambda or a function object
// A generic lambda as the factory of the target of an edge.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> ==
                      state<S2>([](auto...) { return S2{}; }));
  }
};

static_assert(!isAccepted<Table>);

int main() {
}
