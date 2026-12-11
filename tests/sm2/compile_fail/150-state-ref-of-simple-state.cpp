// EXPECT: fail
// EXPECT-ERROR: MUST name a composite state
#include "common.h"

void arm(ext::SM2::StateRef<S2>) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, state<S2> <<= arm);
  }
};

int main() {
  ext::SM2::Object<ext::SM2::StateMachine<Table>> sm;
  sm.start();
}
