// EXPECT: compile
// Plain A& and B& in any order on an ordinary edge; From<S> and To<S> in a
// self-loop action and S& in its guard.
#include "common.h"

using ext::SM::From;
using ext::SM::To;

void move_value(S2& target, const S1& source) {
  target.value = source.value + 1;
}

bool small(S2& s) {
  return s.value < 3;
}

void again(From<S2>& from, To<S2>& to) {
  to->value = from->value + 1;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / move_value == state<S2>,
                      state<S2> + event<E1>[small] / again == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
