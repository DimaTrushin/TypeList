// EXPECT: fail
// EXPECT-ERROR: MUST be taken by value or as const SM2::StateRef<C>&
// The library makes the StateRef for the call, a prvalue.
#include "common.h"

struct InnerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

struct Inner : ext::SM2::StateMachine<InnerTable> {};

void disarm(ext::SM2::StateRef<Inner>&) {
}

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S3> + event<E2> == state<Inner>,
                      state<Inner> >>= disarm);
  }
};

int main() {
  ext::SM2::Object<ext::SM2::StateMachine<OuterTable>> sm;
  sm.start();
}
