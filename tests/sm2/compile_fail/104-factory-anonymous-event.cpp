// EXPECT: fail
// EXPECT-ERROR: A factory MUST NOT take an event other than the event of its
// The factory on an anonymous edge takes an event.
#include "common.h"

S3 from_event(const E1& e) {
  return S3{e.payload};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2>[pass<S2>] == state<S3>(from_event));
  }
};

static_assert(!isChecked<Table>);
