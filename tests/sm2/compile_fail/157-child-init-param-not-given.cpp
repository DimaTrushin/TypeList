// EXPECT: fail
// EXPECT-ERROR: MUST be returned by the factory of the state
// A composite state without a factory has no explicit values for init(f).
#include "common.h"

inline Counter make_counter(int n) {
  return Counter{n};
}

struct InnerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, init(make_counter));
  }
};

struct Inner : ext::SM2::StateMachine<InnerTable, ext::SM2::Data<Counter>> {};

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S3> + event<E2> == state<Inner>);
  }
};

int main() {
  ext::SM2::Object<ext::SM2::StateMachine<OuterTable>> sm;
  sm.start();
}
