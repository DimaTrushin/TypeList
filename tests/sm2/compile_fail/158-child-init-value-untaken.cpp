// EXPECT: fail
// EXPECT-ERROR: a parameter of init(f) of its table
// With init(f) the values that the factory of a composite state returns are
// its arguments.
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

ext::SM2::InitData<int, Name> make_values(const E2& event) {
  return ext::SM2::InitData<int, Name>{event.payload, Name{"inner"}};
}

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S3> + event<E2> == state<Inner>,
                      state<Inner>(make_values));
  }
};

int main() {
  ext::SM2::Object<ext::SM2::StateMachine<OuterTable>> sm;
  sm.start();
}
