// EXPECT: compile
// States whose move constructor may throw, built by S{}, by a factory that
// does not take the source and by the factory of the start.
#include "common.h"

struct Fragile {
  Fragile() = default;
  Fragile(Fragile&&) {
  }
};

template<int n>
struct Brittle {
  Brittle() = default;
  Brittle(Brittle&&) {
  }
};

Brittle<1> make_brittle(const E1&, Counter&) {
  return {};
}

Brittle<2> start_brittle() {
  return {};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<Brittle<2>>(start_brittle) + event<E1> == state<Fragile>,
        state<Fragile> + event<E1> == state<Brittle<1>>(make_brittle),
        state<Brittle<1>> + event<E2> == state<Brittle<2>>);
  }
};

static_assert(isChecked<Table>);
