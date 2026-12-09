// EXPECT: fail
// EXPECT-ERROR: MUST be a function, a capture-less lambda or a function object
// A generic lambda as a guard has no signature to deliver the arguments by.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[([](auto&) { return true; })] ==
                      state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
