// EXPECT: fail
// EXPECT-ERROR: A guard MUST return bool
// The guard of an anonymous edge returns int.
#include "common.h"

int count_down(S2& s) {
  return s.value;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2>[count_down] == state<S3>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
