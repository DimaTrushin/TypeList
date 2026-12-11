// EXPECT: fail
// EXPECT-ERROR: There MUST be only one initial state!
// The child reports its error; the parent is inert and adds none.
#include "common.h"

struct InnerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      *state<S2> + event<E1> == state<S1>);
  }
};

struct Inner : ext::SM2::StateMachine<InnerTable> {};

void arm(ext::SM2::StateRef<Inner> inner) {
  static_cast<void>(inner.isAt<S1>());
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
  return sm.process(E2{}) && sm.isAt<Inner>();
}
