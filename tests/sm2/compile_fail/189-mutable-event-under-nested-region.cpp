// EXPECT: fail
// EXPECT-ERROR: take the event as E&: every region gets it as const E&
// An action under a composite inside a region takes E&; the region check
// only walks that region's own rows, so Checks pass and Call fails later.
#include "Lists/SM2/Parallel.h"
#include "common.h"

void bump(E1& event) {
  ++event.payload;
}

struct InnerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / bump == state<S2>);
  }
};

struct Inner : Description<InnerTable> {};

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Inner>);
  }
};

struct Outer : Description<OuterTable> {};

struct Table {
  constexpr auto operator()() const noexcept {
    return parallel(region<Outer>);
  }
};

int main() {
  auto sm = Create<Description<Table>>();
  static_cast<void>(sm);
}
