// EXPECT: fail
// EXPECT-ERROR: MUST be among the types of the supplied values
// A guard takes the target state, which does not exist yet.
#include "common.h"

bool target_guard(const S2&) {
  return true;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[target_guard] == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
