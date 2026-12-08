// EXPECT: fail
// EXPECT-ERROR: only for the action of a self-loop
// A guard takes From<S> and a data type missing in the explicit data list:
// only the guard is reported.
#include "common.h"

using ext::SM::From;

bool counted(From<S1>&, Counter& counter) {
  return counter.n == 0;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[counted] == state<S2>);
  }
};

int main() {
  StateMachine<Table, ext::SM::Data<>> sm;
  sm.start();
  return sm.process(E1{});
}
