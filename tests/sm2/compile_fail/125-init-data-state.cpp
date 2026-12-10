// EXPECT: fail
// EXPECT-ERROR: MUST be internal data, each once
// init(f) returns a state among SM2::InitData<...>.
#include "common.h"

ext::SM2::InitData<Counter, S2> both() {
  return ext::SM2::InitData<Counter, S2>{Counter{}, S2{}};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_data == state<S2>,
                      init(both));
  }
};

static_assert(!isChecked<Table>);
