// EXPECT: fail
// EXPECT-ERROR: on_entry MUST NOT take another state
// on_entry takes another state.
#include "common.h"

void entry_with_source(S2&, S1&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> <<= entry_with_source);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
