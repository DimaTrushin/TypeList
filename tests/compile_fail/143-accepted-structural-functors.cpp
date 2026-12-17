// EXPECT: compile
// Function objects with constants in public members in every place of the
// table: an aggregate, a class with a constructor and no default one, a const
// member, a pointer to a constant and a function object with a base.
#include "common.h"

struct Above {
  int limit;

  constexpr bool operator()(const E1& e) const {
    return e.payload > limit;
  }
};

struct Add {
  constexpr explicit Add(int s) : step(s) {
  }

  int step;

  constexpr void operator()(S2& s) const {
    s.value += step;
  }
};

struct Reset {
  const int value = 0;

  constexpr void operator()(S1& s) const {
    s.value = value;
  }
};

constexpr int limit = 2;

struct BelowLimit {
  const int* limit_ptr = &limit;

  constexpr bool operator()(const S2& s) const {
    return s.value < *limit_ptr;
  }
};

struct Twice : Above {
  constexpr bool operator()(const E2& e) const {
    return e.payload > 2 * limit;
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[Above{5}] / Add{1} == state<S2>,
                      state<S2>[BelowLimit{}] / Add(3),
                      state<S2> + event<E2>[Twice{{1}}] == state<S3>,
                      state<S1> <<= Reset{}, state<S2> >>= Add{2},
                      Add{4} >>= state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{6}) && sm.process(E2{3});
}
