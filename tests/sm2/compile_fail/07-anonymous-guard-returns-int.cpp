// EXPECT: fail
// EXPECT-ERROR: A guard MUST return bool
// A lambda returning int as the guard of an anonymous edge.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition((*state<S1>)[([](const S1& s) { return s.value; })] ==
                      state<S2>);
  }
};

static_assert(!isAccepted<Table>);

int main() {
}
