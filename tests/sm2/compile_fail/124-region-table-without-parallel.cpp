// EXPECT: fail
// EXPECT-ERROR: MUST be used with Lists/SM2/Parallel.h included
// A machine of a region table made without Lists/SM2/Parallel.h.
#include "common.h"

struct Region {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return parallel(region<Region>);
  }
};

int main() {
  auto sm = Create<Description<Table>>();
  sm.start();
}
