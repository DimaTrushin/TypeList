// EXPECT: fail
// EXPECT-ERROR: nothrow move constructible
// A state whose move constructor may throw.
#include "common.h"

struct Fragile {
  Fragile() = default;
  Fragile(Fragile&&) {
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<Fragile>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
