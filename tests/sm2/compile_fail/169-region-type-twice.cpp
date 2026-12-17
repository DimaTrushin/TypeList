// EXPECT: fail
// EXPECT-ERROR: region<Region>() MUST be a region of the region table exactly
// once
#include "Lists/SM2/Parallel.h"
#include "common.h"

struct SoundTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

using Sound = Description<SoundTable>;

struct Table {
  constexpr auto operator()() const noexcept {
    return parallel(region<Sound>, region<Sound>);
  }
};

int main() {
  auto sm = Create<Description<Table>>();
  sm.start();
  return sm.region<Sound>().isStarted();
}
