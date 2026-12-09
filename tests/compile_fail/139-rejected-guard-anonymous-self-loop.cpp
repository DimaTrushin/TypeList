// EXPECT: fail
// EXPECT-ERROR: MUST be a function, a capture-less lambda or a function object
// A rejected guard of an anonymous self-loop whose action takes S2& instead of
// From<S2>& and To<S2>&: the edge does not become unguarded, so only the guard
// is reported.
#include "common.h"

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2>[([](auto&) { return true; })] / leave<S2> ==
                          state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
