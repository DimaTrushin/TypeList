// Built with -fno-exceptions, without gtest: the functions of the table may
// throw by their declarations, and the node and the variant select no guard
// for them.
#include "Lists/SM2/Object.h"

using ext::SM2::event;
using ext::SM2::state;
using ext::SM2::transition;

static_assert(!ext::SM2::detail::exceptionsOn);
static_assert(!ext::SM2::detail::mayThrow<false>);

namespace {

struct S1 {
  int value = 0;
};

struct S2 {
  int value = 0;
};

struct E1 {};

int g_calls = 0;

bool allow(S1&) {
  ++g_calls;
  return true;
}

void act(S1&) {
  ++g_calls;
}

void leave_s1(S1&) {
  ++g_calls;
}

S2 hand_over(const S1& from) {
  ++g_calls;
  return S2{from.value + 10};
}

void enter_s2(S2& s) {
  ++g_calls;
  ++s.value;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[allow] / act ==
                          state<S2>(hand_over),
                      state<S2> + event<E1> == state<S1>,
                      state<S1> >>= leave_s1, state<S2> <<= enter_s2);
  }
};

using Machine = ext::SM2::Object<ext::SM2::StateMachine<Table>>;

} // namespace

int main() {
  Machine sm;
  sm.start();
  if (!sm.process(E1{}) || !sm.isAt<S2>() || sm.stateIf<S2>()->value != 11)
    return 1;
  if (!sm.process(E1{}) || !sm.isAt<S1>())
    return 2;
  sm.reset();
  return sm.isStarted() || g_calls != 6 ? 3 : 0;
}
