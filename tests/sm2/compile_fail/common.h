#pragma once

#include "Lists/SM2/Table.h"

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
