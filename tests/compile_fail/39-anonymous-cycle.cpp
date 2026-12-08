// EXPECT: fail
// EXPECT-ERROR: Anonymous transitions MUST be without loops
// A cycle of guarded anonymous edges through two states.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition((*state<S1>)[pass<S1>] == state<S2>,
                      state<S2>[pass<S2>] == state<S1>,
                      state<S1> + event<E1> == state<S3>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
