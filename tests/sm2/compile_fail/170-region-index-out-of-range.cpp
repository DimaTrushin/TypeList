// EXPECT: fail
// EXPECT-ERROR: The index of region<index>() MUST be less than the number of
// regions
#include "Lists/SM2/Parallel.h"
#include "common.h"

struct SoundTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return parallel(region<Description<SoundTable>>);
  }
};

int main() {
  auto sm = Create<Description<Table>>();
  sm.start();
  return sm.region<1>().isStarted();
}
