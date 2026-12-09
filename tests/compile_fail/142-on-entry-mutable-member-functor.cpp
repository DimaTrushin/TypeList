// EXPECT: fail
// EXPECT-ERROR: MUST be usable as a template argument
// An on_entry function object with a mutable member: not a structural type.
#include "common.h"

struct Step {
  mutable int calls = 0;

  constexpr void operator()(S2& s) const {
    s.value += ++calls;
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> <<= Step{});
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
