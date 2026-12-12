// EXPECT: fail
// EXPECT-ERROR: A final composite state MUST have a final state
#include "Lists/SM2/Parallel.h"
#include "common.h"

struct SoundTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

struct LightTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E2> == !state<S2>);
  }
};

struct RegionsTable {
  constexpr auto operator()() const noexcept {
    return parallel(region<Description<SoundTable>>,
                    region<Description<LightTable>>);
  }
};

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S3> + event<E1> ==
                      !state<Description<RegionsTable>>);
  }
};

int main() {
  auto sm = Create<Description<OuterTable>>();
  sm.start();
}
