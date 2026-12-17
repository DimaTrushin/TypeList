// EXPECT: fail
// EXPECT-ERROR: cascade_auto_call MUST NOT be pointers to members!
// cascade_auto_call of a pointer to member, with its object among the values.
#include "Lists/CascadeCall.h"

struct Host {
  bool isPositive(int x) const {
    return x > 0;
  }
};

int main() {
  Host host;
  ext::Fun::cascade_auto_call<ext::AL::List<&Host::isPositive>>(host, 1);
}
