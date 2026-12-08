// EXPECT: fail
// EXPECT-ERROR: MUST be SM::Data<...>, SM::DeducedData or a logger
// A wrong option, a dead edge and isAt() with a type that is not a state:
// only the option is reported.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S1> + event<E1> == state<S3>);
  }
};

int main() {
  StateMachine<Table, int> sm;
  sm.start();
  return sm.isAt<E1>();
}
