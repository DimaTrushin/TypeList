// EXPECT: fail
// EXPECT-ERROR: for call to
// A class whose operator() is a template that cannot be called without
// arguments: the compiler reports the call.
#include "common.h"

struct Table {
  template<class T>
  constexpr auto operator()(T) const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
