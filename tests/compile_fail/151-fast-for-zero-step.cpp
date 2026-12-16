// EXPECT: fail
// EXPECT-ERROR: The step parameter of For MUST be non-zero!
// fast::For with a zero step.
#include "Lists/Loop.h"

int main() {
  using ext::Loop::FromI;
  using ext::Loop::StepI;
  using ext::Loop::ToI;
  ext::Loop::fast::For<FromI{0}, ToI{1}, StepI{0}>::Do([](int) {});
}
