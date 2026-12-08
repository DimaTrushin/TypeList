// EXPECT: fail
// EXPECT-ERROR: only one initial state
// Two initial states and a guard taking a base class of its event: only the
// table check is reported.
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
    return transition(*state<S1> + event<Derived>[positive] == state<S2>,
                      *state<S3>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(Derived{{5}});
}
