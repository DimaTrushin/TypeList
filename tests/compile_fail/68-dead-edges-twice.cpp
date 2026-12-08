// EXPECT: fail
// EXPECT-ERROR: only the last one MAY be without a guard
// Dead edges at two (source, event) pairs: one error.
#include "common.h"
struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> + event<E1> == state<S3>,
                      state<S2> + event<E2> == state<S1>,
                      state<S2> + event<E2> == state<S3>);
  }
};
int main() {
  StateMachine<Table> sm;
  return sm.start();
}
