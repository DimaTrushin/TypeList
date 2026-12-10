// EXPECT: fail
// EXPECT-ERROR: a value that nothing takes is a mistake
// With init(f), an argument of Create of a datum type that f does not take:
// the arguments go to f only.
#include "common.h"

Counter count_from(int n) {
  return Counter{n};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_data == state<S2>,
                      init(count_from));
  }
};

int main() {
  auto sm = Create<Description<Table>>(1, Name{"x"});
  sm.start();
}
