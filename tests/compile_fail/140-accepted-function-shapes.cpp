// EXPECT: compile
// The accepted shapes of guards and actions in every place of the table: a
// function, a function pointer, a capture-less lambda, an empty function object
// with a const (also noexcept or static) operator().
#include "common.h"

bool ready(const S1&) {
  return true;
}

constexpr bool (*ready_pointer)(const S1&) = ready;

struct Ready {
  bool operator()(const E2&) const noexcept {
    return true;
  }
};

struct Count {
  static void operator()(Counter& c) {
    ++c.n;
  }
};

constexpr auto positive = [](const E1& e) { return e.payload >= 0; };

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<S1> + event<E1>[ready] / Count{} == state<S2>,
        state<S1> + event<E2>[ready_pointer] == state<S3>,
        state<S2> + event<E2>[Ready{}] / [](S2& s) { ++s.value; } == state<S3>,
        state<S3> + event<E1>[positive] / &stay<S3>,
        state<S3>[([](const S3& s) { return s.value > 1; })] == state<S1>,
        state<S1> <<= [](S1& s) { s.value = 0; }, state<S1> >>= Count{},
        Count{} >>= state<S2> >>= leave<S2>);
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{}) && sm.process(E2{}) && sm.process(E1{});
}
