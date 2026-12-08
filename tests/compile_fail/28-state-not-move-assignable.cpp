// EXPECT: compile
// A state that is nothrow move constructible but not move assignable.
#include "common.h"

struct Locked {
  Locked() = default;
  Locked(Locked&&) = default;
  Locked& operator=(Locked&&) = delete;
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<Locked>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
