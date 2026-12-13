#include "Lists/SM2/StateMachine.h"

#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using ext::SM2::CheckResult;
using ext::SM2::Checks;
using ext::SM2::Context;
using ext::SM2::Data;
using ext::SM2::DeducedData;
using ext::SM2::event;
using ext::SM2::init;
using ext::SM2::QueueCapacity;
using ext::SM2::state;
using ext::SM2::transition;

namespace TL = ext::TL;

namespace {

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

struct Counter {
  int n = 0;
};

struct Limit {
  int max = 0;
};

struct Device {
  int id = 0;
};

template<class T, class... Options>
constexpr bool isChecked = Checks<T, Options...>::result == CheckResult::Passed;

template<class T, class Expected, class... Options>
constexpr bool hasData =
    std::is_same_v<typename Checks<T, Options...>::DataTypes, Expected>;

bool isBelow(const S1& s, const E1& e, const Limit& limit) {
  return s.value + e.payload < limit.max;
}

void count(S1&, const E1&, Counter& counter) {
  ++counter.n;
}

bool isIdle(const S2&, const Counter& counter) {
  return counter.n == 0;
}

void store(S2& s, const E1& e) {
  s.value = e.payload;
}

void enterS2(S2&, Counter& counter) {
  ++counter.n;
}

void leaveS2(S2&) {
}

struct Flat {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<S1> + event<E1>[isBelow] / count == state<S2>,
        state<S1> + event<E2> == state<S3>, state<S2>[isIdle] == state<S1>,
        state<S2> + event<E1> / store, state<S2> <<= enterS2,
        state<S2> >>= leaveS2, state<S2> + event<E2> == !state<S3>);
  }
};

TEST(SM2Checks, FlatTable) {
  static_assert(isChecked<Flat>);
  static_assert(hasData<Flat, TL::List<Counter, Limit>>);
  static_assert(isChecked<Flat, DeducedData, QueueCapacity<4>>);
  static_assert(isChecked<Flat, QueueCapacity<1>, Data<Limit, Counter>>);
  static_assert(hasData<Flat, TL::List<Limit, Counter>, Data<Limit, Counter>>);
  static_assert(hasData<Flat, TL::List<Counter>, Context<Limit>>);
  static_assert(
      hasData<Flat, TL::List<Counter>, Context<Limit>, Data<Counter>>);
  static_assert(isChecked<Flat, Context<Limit, Device>>);
  static_assert(hasData<Flat, TL::List<Counter>, Context<Limit, Device>>);
}

S1 makeS1(const Device& device) {
  return S1{device.id};
}

S2 makeS2(const S1& s, const E1& e) {
  return S2{s.value + e.payload};
}

S3 makeS3(const Limit& limit) {
  return S3{limit.max};
}

Device openDevice(int id) {
  return Device{id};
}

struct WithFactories {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>(makeS1) + event<E1> == state<S2>(makeS2),
                      state<S2> + event<E2> == state<S3>,
                      state<S3> + event<E1> == state<S1>, state<S3>(makeS3),
                      init(openDevice));
  }
};

TEST(SM2Checks, Factories) {
  static_assert(isChecked<WithFactories>);
  static_assert(hasData<WithFactories, TL::List<Limit, Device>>);
  static_assert(isChecked<WithFactories, Context<Limit>, Data<Device>>);
  static_assert(
      hasData<WithFactories, TL::List<Device>, Context<Limit>, Data<Device>>);
}

// Not default constructible.
struct Port {
  explicit Port(int n) : number(n) {
  }
  int number;
};

Port openPort(const Device& device) {
  return Port{device.id};
}

struct NoDefault {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<Port>(openPort),
                      state<Port> + event<E1> == state<S1>,
                      state<S1> + event<E2> == state<Port>,
                      state<Port>(openPort));
  }
};

TEST(SM2Checks, StateWithoutDefaultConstructor) {
  static_assert(!std::is_default_constructible_v<Port>);
  static_assert(isChecked<NoDefault>);
  static_assert(hasData<NoDefault, TL::List<Device>>);
}

struct Named {
  std::string name;
};

void grow(S1& s) {
  ++s.value;
}

Named rename(S1& s, const E2&) {
  return Named{std::to_string(s.value)};
}

bool isLong(const Named& s) {
  return s.name.size() > 8;
}

void shorten(Named& s) {
  s.name.pop_back();
}

struct Loops {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / grow == state<S1>,
                      state<S1> + event<E2> == state<Named>(rename),
                      state<Named>[isLong] / shorten,
                      state<Named> + event<E1> == state<S1>);
  }
};

TEST(SM2Checks, LoopsAndSourceFactory) {
  static_assert(std::is_nothrow_move_constructible_v<Named>);
  static_assert(isChecked<Loops>);
  static_assert(hasData<Loops, TL::List<>>);
}
} // namespace
