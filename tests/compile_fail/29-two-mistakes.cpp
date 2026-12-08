// EXPECT: fail
// EXPECT-ERROR: nothrow move constructible
// Two independent mistakes: a state with a throwing move constructor and the
// guard of an E2 edge taking E1. Only the table check is reported.
#include "common.h"

bool wrong_event(const E1&) {
  return true;
}

struct Fragile {
  Fragile() = default;
  Fragile(Fragile&&) {
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<Fragile>,
                      state<S1> + event<E2>[wrong_event] == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  sm.process(E1{});
  return sm.process(E2{});
}
