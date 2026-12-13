// EXPECT: fail
// EXPECT-ERROR: not a datum of the region table
// The root is built by Create, which has no call context.
#include "Lists/SM2/Parallel.h"
#include "common.h"

struct Limit {
  int value = 0;
};

struct Pod {
  int n = 0;
};

Pod makePod(const Limit& limit) {
  return Pod{limit.value};
}

struct PodTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>);
  }
};

struct PodMachine : Description<PodTable, ext::SM2::Data<Pod>> {};

struct Table {
  constexpr auto operator()() const noexcept {
    return parallel(region<PodMachine>(makePod));
  }
};

int main() {
  auto sm = Create<Description<Table, ext::SM2::Context<Limit>>>();
  static_cast<void>(sm);
}