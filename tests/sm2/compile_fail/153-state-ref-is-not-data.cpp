// EXPECT: compile
// A StateRef parameter is never a deduced datum.
#include "common.h"

struct InnerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

struct Inner : ext::SM2::StateMachine<InnerTable> {};

void arm(ext::SM2::StateRef<Inner>, Counter& counter) {
  ++counter.n;
}

void retreat(const ext::SM2::StateRef<Inner>&) {
}

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S3> + event<E2> == state<Inner>,
                      state<Inner> + event<E2> / retreat == state<S3>,
                      state<Inner> <<= arm);
  }
};

using Outer = ext::SM2::StateMachine<OuterTable, ext::SM2::DeducedData>;

static_assert(std::is_same_v<ext::SM2::detail::LevelOf<Outer>::DataTypes,
                             TL::List<Counter>>);

int main() {
  auto sm = Create<Outer>();
  sm.start();
  return sm.process(E2{}) && sm.stateIf<Inner>().isAt<S1>();
}
