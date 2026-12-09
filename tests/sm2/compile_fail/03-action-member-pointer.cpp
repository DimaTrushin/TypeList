// EXPECT: fail
// EXPECT-ERROR: MUST NOT be a pointer to member
// A pointer to a member function as an action.
#include "common.h"

struct Machine {
  void bump(S1& s) const {
    ++s.value;
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / &Machine::bump == state<S2>);
  }
};

static_assert(!isAccepted<Table>);

int main() {
}
