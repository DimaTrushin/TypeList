// EXPECT: compile
// The action of a self-loop takes From and To of a state whose unary
// operator& is deleted.
#include "common.h"

struct Handle {
  int id = 0;
  void operator&() const = delete;
};

void renew(ext::SM::From<Handle> from, ext::SM::To<Handle> to) {
  to->id = from->id + 1;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<Handle> + event<E1> / renew == state<Handle>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{}) ? 0 : 1;
}
