// EXPECT: fail
// EXPECT-ERROR: There MUST be only one initial state!
// The child reports its error; the checks of its final states add none.
#include "common.h"

struct InnerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      *state<S2> + event<E1> == state<S1>);
  }
};

struct Inner : ext::SM2::StateMachine<InnerTable> {};

struct LeafTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

struct Leaf : ext::SM2::StateMachine<LeafTable> {};

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S3> + event<E2> == !state<Inner>,
                      state<S3> + event<E1> == state<Leaf>,
                      state<Leaf> == state<S3>);
  }
};

int main() {
  ext::SM2::Object<ext::SM2::StateMachine<OuterTable>> sm;
  sm.start();
}
