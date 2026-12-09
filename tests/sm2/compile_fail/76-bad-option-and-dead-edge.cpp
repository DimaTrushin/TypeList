// EXPECT: fail
// EXPECT-ERROR: MUST be SM2::Data<...>, SM2::DeducedData
// A wrong option and a dead edge: only the option is reported.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> + event<E1> == state<S3>);
  }
};

static_assert(!isChecked<Table, int>);
