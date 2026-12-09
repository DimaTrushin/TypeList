// EXPECT: fail
// EXPECT-ERROR: MUST be usable as a template argument
// A function object with a mutable member is not a structural type.
#include "common.h"

struct Add {
  mutable int amount = 1;
  void operator()(S2& s) const {
    s.value += amount;
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, state<S2> <<= Add{});
  }
};

static_assert(!isAccepted<Table>);

int main() {
}
