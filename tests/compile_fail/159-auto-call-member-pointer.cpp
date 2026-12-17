// EXPECT: fail
// EXPECT-ERROR: no matching function for call to
// auto_call of a pointer to member, with its object among the values.
#include "Lists/ArgDispatcher.h"

struct Host {
  int add(int x) const {
    return x + 1;
  }
};

int main() {
  Host host;
  ext::Fun::auto_call(&Host::add, host, 1);
}
