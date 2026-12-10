// EXPECT: fail
// EXPECT-ERROR: of init(f) of the table MUST be an argument of SM2::Create
// A parameter of init(f) that no argument of Create gives.
#include "common.h"

Counter count_from(int n, const Name&) {
  return Counter{n};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_data == state<S2>,
                      init(count_from));
  }
};

int main() {
  auto sm = Create<Description<Table>>(1);
  sm.start();
}
