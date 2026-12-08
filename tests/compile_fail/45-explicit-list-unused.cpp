// EXPECT: compile
// Unused data in the explicit data list, in any order.
#include "common.h"

struct Resource {
  int id = 0;
};

int main() {
  StateMachine<BasicTable, ext::SM::Data<Resource, Name, Counter>> sm(
      Name{"x"}, Resource{1});
  return sm.start();
}
