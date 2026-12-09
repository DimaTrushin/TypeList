// EXPECT: fail
// EXPECT-ERROR: The capacity N of SM2::QueueCapacity<N> MUST be positive
// A queue that holds no events, and a dead edge: only the option is
// reported.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> + event<E1> == state<S3>);
  }
};

static_assert(!isChecked<Table, ext::SM2::QueueCapacity<0>>);
