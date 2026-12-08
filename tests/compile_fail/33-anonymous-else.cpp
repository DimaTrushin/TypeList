// EXPECT: compile
// A guarded anonymous edge followed by an unguarded one from the same state
// (the else branch).
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition((*state<S1>)[pass<S1>] == state<S2>,
                      state<S1> == state<S3>);
  }
};

int main() {
  StateMachine<Table> sm;
  return sm.start();
}
