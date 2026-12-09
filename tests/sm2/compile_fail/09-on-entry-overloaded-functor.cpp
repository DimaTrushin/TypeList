// EXPECT: fail
// EXPECT-ERROR: MUST be a function, a capture-less lambda or a function object
// An on_entry action with two operator().
#include "common.h"

struct Enter {
  void operator()(S1&) const {
  }
  void operator()(Counter&) const {
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      Enter{} >>= state<S1>);
  }
};

static_assert(!isAccepted<Table>);

int main() {
}
