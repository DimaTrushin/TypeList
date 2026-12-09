// EXPECT: fail
// EXPECT-ERROR: The result of init(f) MUST be in the SM2::Data<...> list
// init(f) returns a type that is not in the explicit data list.
#include "common.h"

Name setup(const char* text) {
  return Name{text};
}

void bump(Counter& c) {
  ++c.n;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / bump == state<S2>, init(setup));
  }
};

static_assert(isChecked<Table, ext::SM2::Data<Name, Counter>>);
static_assert(!isChecked<Table, ext::SM2::Data<Counter>>);
