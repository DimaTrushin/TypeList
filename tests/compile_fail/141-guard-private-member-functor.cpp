// EXPECT: fail
// EXPECT-ERROR: MUST be usable as a template argument
// A function object with a private member as a guard: not a structural type.
#include "common.h"

class Below {
  int limit = 3;

public:
  constexpr bool operator()(const E1& e) const {
    return e.payload < limit;
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[Below{}] == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
