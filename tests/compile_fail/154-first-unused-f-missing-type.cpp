// EXPECT: fail
// EXPECT-ERROR: Not enough values for auto_call_first_unused!
// auto_call_first_unused<f> of a function whose parameter type is not
// supplied.
#include "Lists/ArgDispatcher.h"

int take_double(double) {
  return 0;
}

int main() {
  ext::Fun::auto_call_first_unused<take_double>(1);
}
