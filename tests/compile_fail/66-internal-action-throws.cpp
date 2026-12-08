// EXPECT: compile
// A possibly throwing action of an internal edge and of an anonymous internal
// edge.
#include "common.h"

void may_throw(S1&);

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / may_throw,
                      state<S2> + event<E1> == state<S1>,
                      state<S1> / may_throw,
                      state<S1> + event<E2> == state<S2>);
  }
};

bool run(StateMachine<Table>& sm) {
  return sm.start() && sm.process(E1{});
}
