// EXPECT: compile
// The calls of an object: events as lvalues, const lvalues and rvalues;
// states with qualifiers; a factory in an entry of its own that takes data;
// a derived description; an object in a constant check.
#include "common.h"

S2 from_counter(const Counter& c) {
  return S2{c.n};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_data == state<S2>,
                      state<S2> + event<E2> == state<S1>,
                      state<S2>(from_counter));
  }
};

struct Door : Description<Table> {};

using Object = ext::SM2::Object<Door>;

static_assert(Object::acceptsEvent<const E1&>);
static_assert(!Object::acceptsEvent<S1>);
static_assert(Object::isValidState<S2&&>);
static_assert(std::is_default_constructible_v<Object>);

int main() {
  auto sm = Create<Door>(Name{"door"}, Counter{2});
  sm.start();
  E2 e2;
  const E1 e1;
  bool fired = sm.process(e1) && sm.process(e2) && sm.process(E1{});
  const auto& view = sm;
  return fired && view.isAt<S2&>() && view.stateIf<const S2>() &&
                 !view.isComplete() && view.isRunning()
             ? 0
             : 1;
}
