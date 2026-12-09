// EXPECT: compile
// A base class of an event listed in SM2::Data<...> is internal data.
#include "common.h"

struct EventBase {
  int payload = 0;
};

struct Derived : EventBase {};

bool positive(const EventBase& data) {
  return data.payload > 0;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<Derived>[positive] == state<S2>);
  }
};

static_assert(isChecked<Table, ext::SM2::Data<EventBase>>);
