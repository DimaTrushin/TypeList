#pragma once

#include "Lists/StateMachine.h"

using ext::SM::event;
using ext::SM::state;
using ext::SM::StateMachine;
using ext::SM::transition;

namespace TL = ext::TL;

template<int n>
struct S {
  int value = 0;
};

template<int n>
struct E {
  int payload = 0;
};

using S1 = S<1>;
using S2 = S<2>;
using S3 = S<3>;
using E1 = E<1>;
using E2 = E<2>;

template<class St>
void enter(St&) {
}

template<class St>
void leave(St&) {
}

template<class St>
bool pass(St&) {
  return true;
}

template<class St>
void stay(St&) {
}

struct Counter {
  int n = 0;
};

struct Name {
  const char* text = "";
};

// Uses both internal data types.
inline void use_data(Counter& c, Name&) {
  ++c.n;
}

// S1 -E1-> S2 -E2-> S1 with entry/exit actions and internal data.
struct BasicTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_data == state<S2>,
                      state<S2> + event<E2> == state<S1>,
                      state<S1> >>= leave<S1>, state<S2> <<= enter<S2>);
  }
};

using Basic = StateMachine<BasicTable>;
