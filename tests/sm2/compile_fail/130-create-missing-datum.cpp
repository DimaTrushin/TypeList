// EXPECT: fail
// EXPECT-ERROR: not passed to SM2::Create MUST be default constructible
// A datum without a default constructor not passed to Create.
#include "common.h"

struct Port {
  explicit Port(int n) : number(n) {
  }
  int number;
};

void use_port(Port&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_port == state<S2>);
  }
};

int main() {
  auto sm = Create<Description<Table>>();
  sm.start();
}
