// EXPECT: fail
// EXPECT-ERROR: MUST be internal data, each once
// init(f) returns one datum twice among SM2::InitData<...>.
#include "common.h"

ext::SM2::InitData<Counter, Name, Counter> twice() {
  return ext::SM2::InitData<Counter, Name, Counter>{Counter{}, Name{},
                                                    Counter{}};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_data == state<S2>,
                      init(twice));
  }
};

static_assert(!isChecked<Table>);
