// EXPECT: compile
// A guarded anonymous self-loop state<S1>[Guard] == state<S1>.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition((*state<S1>)[pass<S1>] == state<S1>,
                      state<S1> + event<E1> == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  return sm.start();
}
