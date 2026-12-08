// EXPECT: fail
// EXPECT-ERROR: at most one on_entry action
// Two different on_entry actions of one state.
#include "common.h"

void other_entry(S2&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> <<= enter<S2>, state<S2> <<= other_entry);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
