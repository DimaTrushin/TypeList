// EXPECT: fail
// EXPECT-ERROR: that init(f) does not return MUST be default constructible
// A datum without a default constructor that init(f) does not return.
#include "common.h"

struct Port {
  explicit Port(int n) : number(n) {
  }
  int number;
};

void use_both(Port&, Counter&) {
}

Counter count_from(int n) {
  return Counter{n};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_both == state<S2>,
                      init(count_from));
  }
};

int main() {
  auto sm = Create<Description<Table>>(1);
  sm.start();
}
