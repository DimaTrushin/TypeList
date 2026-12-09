// EXPECT: fail
// EXPECT-ERROR: MUST be usable as a template argument
// A lambda with a capture as a guard: clang rejects it as a template argument
// and g++ accepts it, so it is rejected on both.
#include "common.h"

constexpr auto below_limit = [limit = 3](const E1& e) {
  return e.payload < limit;
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[below_limit] == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
