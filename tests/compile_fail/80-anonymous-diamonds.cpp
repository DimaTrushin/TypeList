// EXPECT: compile
// Two anonymous diamonds in a row: no cycle, although S6 is reached on four
// paths.
#include "common.h"

using S4 = S<4>;
using S5 = S<5>;
using S6 = S<6>;

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      (state<S2>)[pass<S2>] == state<S3>,
                      state<S2> == state<S4>, state<S3> == state<S4>,
                      (state<S4>)[pass<S4>] == state<S5>,
                      state<S4> == state<S6>, state<S5> == state<S6>,
                      state<S6> + event<E2> == state<S1>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
