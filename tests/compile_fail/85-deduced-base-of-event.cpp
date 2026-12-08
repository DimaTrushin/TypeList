// EXPECT: fail
// EXPECT-ERROR: A deduced internal data type MUST NOT be a base class
// A guard takes a base class of its event: it would be deduced as internal
// data and get a default-constructed object instead of the event.
#include "common.h"

struct EventBase {
  int payload = 0;
};

struct Derived : EventBase {};

bool positive(const EventBase& event) {
  return event.payload > 0;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<Derived>[positive] == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(Derived{{5}});
}
