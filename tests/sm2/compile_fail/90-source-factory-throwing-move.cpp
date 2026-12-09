// EXPECT: fail
// EXPECT-ERROR: MUST build a nothrow move constructible state
// The factory of an edge takes its source and builds a state whose move
// constructor may throw, and a guard takes data missing in the explicit data
// list: only the factory is reported.
#include "common.h"

bool is_first(const Counter& c) {
  return c.n == 0;
}

struct Fragile {
  Fragile() = default;
  Fragile(Fragile&&) {
  }
};

Fragile make_fragile(const S1&) {
  return {};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<Fragile>(make_fragile),
                      state<S1> + event<E2>[is_first] == state<S2>);
  }
};

static_assert(!isChecked<Table, ext::SM2::Data<>>);
