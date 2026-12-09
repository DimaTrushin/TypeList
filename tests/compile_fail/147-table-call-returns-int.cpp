// EXPECT: fail
// EXPECT-ERROR: MUST be a transition table
// A class with an overloaded operator() whose call without arguments returns
// int.
#include "common.h"

struct Table {
  constexpr int operator()() const noexcept {
    return 0;
  }
  constexpr int operator()(int value) const noexcept {
    return value;
  }
};

int main() {
  StateMachine<Table> sm;
  sm.start();
  return sm.process(E1{});
}
