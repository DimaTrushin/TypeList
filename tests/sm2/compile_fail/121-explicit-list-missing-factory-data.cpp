// EXPECT: fail
// EXPECT-ERROR: MUST be in the SM2::Data<...> list
// The factory of a state takes a data type that is missing in the explicit
// data list; a type of the context is not data.
#include "common.h"

struct Limit {
  int max = 0;
};

S2 make_s2(const E1& e, const Limit& limit, Counter& c) {
  ++c.n;
  return S2{e.payload < limit.max ? e.payload : limit.max};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, state<S2>(make_s2),
                      state<S2> + event<E2> == state<S1>);
  }
};

static_assert(
    isChecked<Table, ext::SM2::Data<Counter>, ext::SM2::Context<Limit>>);
static_assert(!isChecked<Table, ext::SM2::Data<Counter>>);
