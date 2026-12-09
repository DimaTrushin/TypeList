// EXPECT: fail
// EXPECT-ERROR: MUST be a function, a capture-less lambda or a function object
// A generic lambda as the initializer of a region.
#include "common.h"

struct Regions {
  constexpr auto operator()() const noexcept {
    return parallel(region<S1>([](auto...) { return 1; }), region<S2>());
  }
};

static_assert(hasNoRows<Regions>);

int main() {
}
