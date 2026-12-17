// EXPECT: fail
// EXPECT-ERROR: If From < To the step of For MUST be positive
// For from 0 to -1 with the default step.
#include "Lists/Loop.h"

int main() {
  using ext::Loop::FromI;
  using ext::Loop::ToI;
  ext::Loop::For<FromI{0}, ToI{-1}>::Do([](int) {});
}
