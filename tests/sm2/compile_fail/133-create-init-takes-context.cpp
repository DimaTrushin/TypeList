// EXPECT: fail
// EXPECT-ERROR: pass the value as an argument of SM2::Create
// init(f) of the root takes the context: the root has no parent to give it.
#include "common.h"

struct Limit {
  int value = 0;
};

Counter count_to(const Limit& limit) {
  return Counter{limit.value};
}

void check_limit(const Limit&, Counter&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / check_limit == state<S2>,
                      init(count_to));
  }
};

int main() {
  auto sm = Create<Description<Table, ext::SM2::Context<Limit>>>();
  static_cast<void>(sm);
}
