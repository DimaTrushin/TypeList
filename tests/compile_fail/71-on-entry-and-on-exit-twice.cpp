// EXPECT: fail
// EXPECT-ERROR: at most one on_entry action
// One state with two on_entry and two on_exit actions: one error.
#include "common.h"

template<class St>
void enter2(St&) {
}

template<class St>
void leave2(St&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> <<= enter<S1>, state<S1> <<= enter2<S1>,
                      state<S1> >>= leave<S1>, state<S1> >>= leave2<S1>);
  }
};

int main() {
  StateMachine<Table> sm;
  return sm.start();
}
