// EXPECT: fail
// EXPECT-ERROR: on_entry MUST NOT take From<S> or To<S>
// on_entry takes From<S>.
#include "common.h"

using ext::SM::From;

void enter_from(S2&, From<S1>&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> <<= enter_from);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
