// EXPECT: fail
// EXPECT-ERROR: A guard MUST return bool
// A function returning void as a guard.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[stay<S1>] == state<S2>);
  }
};

static_assert(!isAccepted<Table>);

int main() {
}
