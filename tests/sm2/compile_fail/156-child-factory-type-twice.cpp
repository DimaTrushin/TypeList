// EXPECT: fail
// EXPECT-ERROR: returned by the factory of a composite state at most once
// Two values of one type would be the same datum.
#include "common.h"

struct InnerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

struct Inner : ext::SM2::StateMachine<InnerTable, ext::SM2::Data<Counter>> {};

ext::SM2::InitData<Counter, Counter> make_counters() {
  return ext::SM2::InitData<Counter, Counter>{Counter{1}, Counter{2}};
}

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(state<S3> + event<E2> == state<Inner>,
                      *state<Inner>(make_counters) + event<E2> == state<S3>);
  }
};

int main() {
  ext::SM2::Object<ext::SM2::StateMachine<OuterTable>> sm;
  sm.start();
}
