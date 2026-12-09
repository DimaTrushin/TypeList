// EXPECT: compile
// Function objects holding constants in public members, with default member
// initializers and with a public base, in every place of the table.
#include "common.h"

struct Above {
  int limit;
  constexpr bool operator()(const E1& e) const noexcept {
    return e.payload > limit;
  }
};

struct Add {
  int amount = 1;
  constexpr void operator()(S2& s) const noexcept {
    s.value += amount;
  }
};

struct Range {
  int low = 0;
  int high = 9;
};

struct Within : Range {
  constexpr bool operator()(const S1& s) const noexcept {
    return low <= s.value && s.value <= high;
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[Above{5}] / Add{10} == state<S2>,
                      state<S2> + event<E1>[Above{}] / Add{} == state<S1>,
                      (state<S1>)[Within{{1, 3}}] == state<S3>,
                      Add{2} >>= state<S2> >>= Add{3});
  }
};

static_assert(isAccepted<Table>);

int main() {
  return rows<Table>.size;
}
