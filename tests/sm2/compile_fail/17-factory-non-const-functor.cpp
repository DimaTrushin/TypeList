// EXPECT: fail
// EXPECT-ERROR: MUST be const
// A function object with a non-const operator() as a factory.
#include "common.h"

struct MakeS2 {
  S2 operator()() {
    return S2{};
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>(MakeS2{}));
  }
};

static_assert(!isAccepted<Table>);

int main() {
}
