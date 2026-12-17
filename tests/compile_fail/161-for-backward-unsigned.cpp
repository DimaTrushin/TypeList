// EXPECT: fail
// EXPECT-ERROR: If From < To the step of For MUST be positive
// For of unsigned bounds that go down.
#include "Lists/Loop.h"

int main() {
  using ext::Loop::FromUI;
  using ext::Loop::StepUI;
  using ext::Loop::ToUI;
  ext::Loop::For<FromUI{5}, ToUI{1}, StepUI{1}>::Do([](unsigned int) {});
}
