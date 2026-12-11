// EXPECT: fail
// EXPECT-ERROR: MUST return the explicit values of its machine
// The library builds the machine of a composite state from the values that
// its factory returns.
#include "common.h"

struct InnerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

struct Inner : ext::SM2::StateMachine<InnerTable> {};

Inner make_inner();

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S3> + event<E2> == state<Inner>(make_inner));
  }
};

int main() {
  ext::SM2::Object<ext::SM2::StateMachine<OuterTable>> sm;
  sm.start();
}
