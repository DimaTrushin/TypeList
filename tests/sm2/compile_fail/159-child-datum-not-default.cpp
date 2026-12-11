// EXPECT: fail
// EXPECT-ERROR: that its factory does not return MUST be default
// A composite state without a factory builds its data by T{}.
#include "common.h"

struct Port {
  explicit Port(int number) : number(number) {
  }
  int number;
};

struct InnerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

struct Inner : ext::SM2::StateMachine<InnerTable, ext::SM2::Data<Port>> {};

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S3> + event<E2> == state<Inner>);
  }
};

int main() {
  ext::SM2::Object<ext::SM2::StateMachine<OuterTable>> sm;
  sm.start();
}
