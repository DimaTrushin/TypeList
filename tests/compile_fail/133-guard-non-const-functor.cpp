// EXPECT: fail
// EXPECT-ERROR: MUST be const
// A function object whose operator() is not const as a guard.
#include "common.h"

struct Ready {
  bool operator()(S1&) {
    return true;
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[Ready{}] == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
