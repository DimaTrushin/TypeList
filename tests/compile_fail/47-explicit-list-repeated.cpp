// EXPECT: fail
// EXPECT-ERROR: listed in SM::Data<...> only once
// A type listed twice in the explicit data list.
#include "common.h"

int main() {
  StateMachine<BasicTable, ext::SM::Data<Counter, Name, Counter>> sm;
  return sm.start();
}
