// EXPECT: compile
// The action and the on_entry are function objects whose operator() is
// const&-qualified.
#include "common.h"

struct Act {
  void operator()(S1&) const& noexcept {
  }
};

struct Enter {
  void operator()(S2&) const& {
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / Act{} == state<S2>,
                      state<S2> <<= Enter{});
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{}) ? 0 : 1;
}
