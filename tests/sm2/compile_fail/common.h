#pragma once

#include "Lists/SM2/Front.h"

using ext::SM2::event;
using ext::SM2::state;
using ext::SM2::transition;

namespace DSL = ext::SM2::DSL;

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

template<int n>
S<n> make() {
  return S<n>{n};
}

// The entries of the table T, evaluated at compile time.
template<class T>
constexpr auto rows = T{}();

// Whether the table T holds no part rejected by a check of the DSL.
template<class T>
constexpr bool isAccepted = !DSL::hasRejected<decltype(T{}())>;
