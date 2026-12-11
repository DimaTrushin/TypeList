// EXPECT: fail
// EXPECT-ERROR: There MUST be no common type in States and Events!
// The events of a machine include those of its composite states.
#include "common.h"

struct InnerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

struct Inner : ext::SM2::StateMachine<InnerTable> {};

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<E1> + event<E2> == state<Inner>);
  }
};

int main() {
  ext::SM2::Object<ext::SM2::StateMachine<OuterTable>> sm;
  sm.start();
}
