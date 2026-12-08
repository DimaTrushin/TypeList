// EXPECT: compile
// The positive control: rvalue events, all data from the constructor, start,
// process, reset, copy and move.
#include "common.h"

int main() {
  Basic sm(Counter{1}, Name{"x"});
  sm.start();
  sm.process(E1{});
  sm.process(E2{});
  Basic copy = sm;
  Basic moved = std::move(copy);
  moved = sm;
  sm.reset();
  return sm.isStarted() || moved.isRunning() || moved.isComplete() ||
         moved.isAt<S1>();
}
