#pragma once

#include "Lists/SM2/Object.h"

using ext::SM2::Create;
using ext::SM2::event;
using ext::SM2::init;
using ext::SM2::parallel;
using ext::SM2::region;
using ext::SM2::state;
using ext::SM2::transition;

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

template<int n>
S<n> make() {
  return S<n>{n};
}

// The entries of the table T, evaluated at compile time.
template<class T>
constexpr auto rows = T{}();

template<class T>
using Lists = ext::SM2::Table<T>;

// The table T is accepted and all its entries are supported.
template<class T>
constexpr bool isParsed = Lists<T>::isTable && !Lists<T>::hasRejected &&
                          TL::fast::isEmpty<typename Lists<T>::Unsupported> &&
                          !TL::fast::isEmpty<typename Lists<T>::States>;

// The description of the machine of the table T with the Options.
template<class T, class... Options>
using Description = ext::SM2::StateMachine<T, Options...>;

// The machine of the table T with the Options passes all the checks.
template<class T, class... Options>
constexpr bool isChecked =
    ext::SM2::Checks<T, Options...>::result == ext::SM2::CheckResult::Passed;

// The table T holds a part rejected by a check of the DSL, and its lists
// are empty: the table adds no error of its own.
template<class T>
constexpr bool hasNoRows =
    Lists<T>::hasRejected && TL::fast::isEmpty<typename Lists<T>::Edges> &&
    TL::fast::isEmpty<typename Lists<T>::States> &&
    TL::fast::isEmpty<typename Lists<T>::Events> &&
    TL::fast::isEmpty<typename Lists<T>::Mentions> &&
    TL::fast::isEmpty<typename Lists<T>::OnEntries> &&
    TL::fast::isEmpty<typename Lists<T>::OnExits> &&
    TL::fast::isEmpty<typename Lists<T>::Unsupported>;
