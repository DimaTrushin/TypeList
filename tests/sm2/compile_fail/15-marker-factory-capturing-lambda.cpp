// EXPECT: fail
// EXPECT-ERROR: MUST be usable as a template argument
// A lambda with a capture as the factory on the initial marker.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<S1>([value = 1] { return S1{value}; }) + event<E1> == state<S2>);
  }
};

static_assert(!isAccepted<Table>);

int main() {
}
