// EXPECT: fail
// EXPECT-ERROR: MUST NOT be a pointer to member
// A pointer to a member function of the source state as an action.
#include "common.h"

struct Worker {
  void work(E1&) {
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<Worker> + event<E1> / &Worker::work == state<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
