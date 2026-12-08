// EXPECT: fail
// EXPECT-ERROR: Anonymous transitions MUST be without loops
// An anonymous diamond S1 -> S2, S3 -> S4 and a cycle S4 -> S5 -> S3 -> S4
// reached through one of its sides.
#include "common.h"

using S4 = S<4>;
using S5 = S<5>;

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      (state<S2>)[pass<S2>] == state<S3>,
                      state<S2> == state<S4>, state<S3> == state<S4>,
                      (state<S4>)[pass<S4>] == state<S5>,
                      state<S5> == state<S3>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
