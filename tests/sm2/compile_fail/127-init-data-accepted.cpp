// EXPECT: compile
// init(f) returns all or some of the data as SM2::InitData<...>, in any order;
// the machine is made by Create with the arguments of init(f).
#include "common.h"

ext::SM2::InitData<Name, Counter> all(int n) {
  return ext::SM2::InitData<Name, Counter>{Name{"all"}, Counter{n}};
}

ext::SM2::InitData<Name> some() {
  return ext::SM2::InitData<Name>{Name{"some"}};
}

struct AllTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_data == state<S2>,
                      init(all));
  }
};

struct SomeTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_data == state<S2>,
                      init(some));
  }
};

static_assert(isChecked<AllTable>);
static_assert(isChecked<SomeTable>);

int main() {
  auto a = Create<Description<AllTable>>(3);
  auto s = Create<Description<SomeTable>>();
  a.start();
  s.start();
  return a.process(E1{}) && s.process(E1{}) ? 0 : 1;
}
