// EXPECT: fail
// EXPECT-ERROR: MUST NOT be a pointer to member
// A pointer to a member function as the factory in an entry of its own.
#include "common.h"

struct Builder {
  S2 build() const {
    return S2{};
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2>(&Builder::build));
  }
};

static_assert(!isAccepted<Table>);

int main() {
}
