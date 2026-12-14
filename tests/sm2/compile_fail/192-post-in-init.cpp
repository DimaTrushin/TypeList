// EXPECT: fail
// EXPECT-ERROR: init(f) MUST NOT take SM2::Post
// Posting is a side effect of a step, not of building the data.
#include "common.h"

Counter bad_init(ext::SM2::Post<E1>&) {
  return Counter{};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, init(bad_init));
  }
};

static_assert(!isChecked<Table, ext::SM2::Data<Counter>>);
