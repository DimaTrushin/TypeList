// EXPECT: fail
// EXPECT-ERROR: MUST be const
// A function object with a non-const operator() as a guard.
#include "common.h"

struct Ready {
  bool operator()(const E1&) {
    return true;
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[Ready{}] == state<S2>);
  }
};

static_assert(!isAccepted<Table>);

int main() {
}
