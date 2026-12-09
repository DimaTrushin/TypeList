// EXPECT: fail
// EXPECT-ERROR: A factory MUST NOT take a state other than the source of its
// The factory of S3 in an entry of its own takes S1, which is not the source
// of the edge where S3 is built.
#include "common.h"

S3 from_s1(const S1& s) {
  return S3{s.value};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> + event<E2> == state<S3>,
                      state<S3> + event<E1> == state<S1>, state<S3>(from_s1));
  }
};

static_assert(!isChecked<Table>);
