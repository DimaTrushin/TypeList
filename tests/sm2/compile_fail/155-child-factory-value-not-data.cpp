// EXPECT: fail
// EXPECT-ERROR: internal data types of its machine
// Without init(f) each value that the factory of a composite state returns
// becomes the datum of its type.
#include "common.h"

struct InnerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

struct Inner : ext::SM2::StateMachine<InnerTable, ext::SM2::Data<Counter>> {};

Name make_name() {
  return Name{"inner"};
}

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S3> + event<E2> == state<Inner>(make_name));
  }
};

int main() {
  ext::SM2::Object<ext::SM2::StateMachine<OuterTable>> sm;
  sm.start();
}
