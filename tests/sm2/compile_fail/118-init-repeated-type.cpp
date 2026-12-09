// EXPECT: fail
// EXPECT-ERROR: MUST NOT take two parameters of the same type
// init(f) takes two explicit values of one type.
#include "common.h"

Counter sum(int a, const int& b) {
  return Counter{a + b};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, init(sum));
  }
};

static_assert(!isChecked<Table>);
