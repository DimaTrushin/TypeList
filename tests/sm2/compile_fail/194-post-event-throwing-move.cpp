// EXPECT: fail
// EXPECT-ERROR: MUST be nothrow move constructible
// post must not leave a half-built slot in the ring.
#include "common.h"

struct ThrowingMove {
  ThrowingMove() = default;
  ThrowingMove(ThrowingMove&&) noexcept(false) {
  }
  ThrowingMove& operator=(ThrowingMove&&) noexcept(false) {
    return *this;
  }
};

void bad_action(S1&, const E1&, ext::SM2::Post<ThrowingMove>&) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / bad_action == state<S2>);
  }
};

static_assert(!isChecked<Table>);
