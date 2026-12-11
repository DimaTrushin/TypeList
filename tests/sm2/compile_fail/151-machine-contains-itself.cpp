// EXPECT: fail
// EXPECT-ERROR: MUST NOT contain itself
// Here through another machine; the machine is inert and adds no error.
#include "common.h"

struct OuterTable;
struct InnerTable;

struct Outer : ext::SM2::StateMachine<OuterTable> {};
struct Inner : ext::SM2::StateMachine<InnerTable> {};

struct InnerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<Outer>);
  }
};

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<Inner>);
  }
};

int main() {
  ext::SM2::Object<Outer> sm;
  sm.start();
  return sm.process(E1{}) && sm.isAt<Inner>();
}
