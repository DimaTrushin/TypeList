// EXPECT: fail
// EXPECT-ERROR: MUST take a composite state C as SM2::StateRef<C>
// The library holds the machine of a composite state, not an object of its
// description.
#include "common.h"

struct InnerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

struct Inner : ext::SM2::StateMachine<InnerTable> {};

void arm(const Inner&) {
}

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S3> + event<E2> == state<Inner>,
                      state<Inner> <<= arm);
  }
};

int main() {
  ext::SM2::Object<ext::SM2::StateMachine<OuterTable>> sm;
  sm.start();
}
