// EXPECT: fail
// EXPECT-ERROR: at most one on_entry action
// Two states with two on_entry actions each: one error.
#include "common.h"
template<class St>
void enter2(St&) {
}
struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> <<= enter<S1>, state<S1> <<= enter2<S1>,
                      state<S2> <<= enter<S2>, state<S2> <<= enter2<S2>);
  }
};
int main() {
  StateMachine<Table> sm;
  return sm.start();
}
