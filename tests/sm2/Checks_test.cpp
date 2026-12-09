#include "Lists/SM2/Checks.h"

#include <gtest/gtest.h>

using ext::SM2::CheckResult;
using ext::SM2::Checks;
using ext::SM2::Context;
using ext::SM2::Data;
using ext::SM2::DeducedData;
using ext::SM2::event;
using ext::SM2::QueueCapacity;
using ext::SM2::state;
using ext::SM2::transition;

namespace {

template<int n>
struct S {
  int value = 0;
};

template<int n>
struct E {
  int payload = 0;
};

using S1 = S<1>;
using S2 = S<2>;
using E1 = E<1>;

struct Counter {
  int n = 0;
};

struct Limit {
  int max = 0;
};

template<class T, class... Options>
constexpr bool isChecked = Checks<T, Options...>::result == CheckResult::Passed;

void count(S1&, const E1&, Counter& counter) {
  ++counter.n;
}

struct Flat {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / count == state<S2>);
  }
};

TEST(SM2Checks, Options) {
  static_assert(isChecked<Flat>);
  static_assert(isChecked<Flat, DeducedData, QueueCapacity<4>>);
  static_assert(isChecked<Flat, QueueCapacity<1>, Data<Limit, Counter>>);
  static_assert(isChecked<Flat, Context<Limit>, Data<Counter>>);
}
} // namespace
