// EXPECT: fail
// EXPECT-ERROR: MUST be a function, a capture-less lambda or a function object
// An on_entry function object with two operator() overloads, in the form
// on_entry >>= state.
#include "common.h"

struct Enter {
  void operator()(S2&) const {
  }
  void operator()(S2&, Counter&) const {
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      Enter{} >>= state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
