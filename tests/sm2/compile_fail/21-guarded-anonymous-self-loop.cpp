// EXPECT: compile
// A guarded anonymous self-loop state<S1>[guard] == state<S1>.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition((*state<S1>)[pass<S1>] == state<S1>,
                      state<S1> + event<E1> == state<S2>);
  }
};

static_assert(isAccepted<Table>);

int main() {
  return rows<Table>.size;
}
