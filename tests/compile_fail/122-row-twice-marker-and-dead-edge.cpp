// EXPECT: fail
// EXPECT-ERROR: only the last one MAY be without a guard
// An unguarded edge written twice, once with the initial marker, around
// another unguarded edge with the same source and event: the third row is
// merged into the first, which is still followed by an unguarded edge.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> + event<E1> == state<S3>,
                      state<S1> + event<E1> == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
