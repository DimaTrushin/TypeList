#include "Lists/ArgDispatcher.h"
#include "Lists/Tuple.h"

#include <gtest/gtest.h>
#include <type_traits>
#include <utility>

using ext::Fun::auto_call;
using ext::Fun::auto_call_first_unused;
using ext::Fun::auto_call_since;
using ext::Fun::Dispatcher;
using ext::Fun::isNothrowAutoCall;
using ext::Values::Get;

namespace {

constexpr int sum_ic(int x, char c) {
  return x + c;
}

constexpr int sub_ii(int a, int b) {
  return a - b;
}

constexpr int sum3(int a, char c, double d) {
  return a + c + static_cast<int>(d);
}

constexpr int mix_ici(int a, char c, int b) {
  return a + c + b;
}

constexpr int ping() {
  return 7;
}

void take_cref(const int&) {
}

void bump(int& x) {
  ++x;
}

struct AddIC {
  constexpr int operator()(int x, char c) const {
    return x + c;
  }
};

int& ref_ic(int& x, char) {
  return x;
}

int& ref_first(int& a, int&) {
  return a;
}

const int& cref_i(const int& x) {
  return x;
}

struct ThrowingCopy {
  ThrowingCopy() = default;
  ThrowingCopy(const ThrowingCopy&) noexcept(false) {
  }
};

void take_copy(ThrowingCopy, int) noexcept {
}

void take_ref(const ThrowingCopy&, int) noexcept {
}

void may_throw(int) {
}

struct Host {
  int add(int x) const {
    return x + 1;
  }
};

template<class F, class... Args>
constexpr bool canAutoCall =
    requires(F f, Args... args) { auto_call(f, args...); };

template<auto f, class... Args>
constexpr bool canAutoCallOf =
    requires(Args... args) { auto_call<f>(args...); };

struct ConstRefQualified {
  void operator()(int&) const& noexcept {
  }
};

} // namespace

TEST(ArgDispatcher, AutoCallReordersAndDropsExtra) {
  static_assert(auto_call(sum_ic, 'a', 2) == 2 + 'a');
  static_assert(auto_call<sum_ic>('a', 2, 3.5) == 2 + 'a');
  static_assert(auto_call(ping, 1, 'z') == 7);
  static_assert(auto_call<ping>() == 7);
  constexpr auto lam = [](int x, char c) { return x + c; };
  static_assert(auto_call(lam, 'a', 2) == 2 + 'a');
  EXPECT_EQ(auto_call(sum_ic, 'b', 1), 1 + 'b');
}

TEST(ArgDispatcher, AutoCallFunctorAndConstRef) {
  static_assert(auto_call(AddIC{}, 'a', 3) == 3 + 'a');
  int x = 4;
  auto_call(take_cref, x, 'z');
  auto_call<take_cref>(4);
  auto_call(take_cref, 5);
  EXPECT_EQ(x, 4);
}

TEST(ArgDispatcher, AutoCallMutatesLvalueRef) {
  int x = 1;
  auto_call(bump, x, 'a');
  EXPECT_EQ(x, 2);
  auto_call<bump>(x);
  EXPECT_EQ(x, 3);
}

// The copy of a parameter taken by value is a part of the call.
TEST(ArgDispatcher, IsNothrowAutoCallCountsParameterCopies) {
  static_assert(!isNothrowAutoCall<take_copy, int&, ThrowingCopy&>);
  static_assert(!isNothrowAutoCall<take_copy, int, ThrowingCopy>);
  static_assert(isNothrowAutoCall<take_ref, int&, ThrowingCopy&>);
  static_assert(!isNothrowAutoCall<may_throw, int&>);
  static_assert(isNothrowAutoCall<ConstRefQualified{}, char, int&>);
  int x = 1;
  auto_call<ConstRefQualified{}>('a', x);
  EXPECT_EQ(x, 1);
}

TEST(ArgDispatcher, AutoCallFirstUnusedTakesNthOfType) {
  static_assert(auto_call_first_unused(sub_ii, 9, 4) == 5);
  static_assert(auto_call_first_unused<sub_ii>(8, 3) == 5);
  static_assert(auto_call_first_unused(sub_ii, 9, 4, 'z') == 5);
  static_assert(auto_call_first_unused(sum_ic, 1, 2, 'a') == 1 + 'a');
  static_assert(auto_call_first_unused<sum_ic>(10, 20, 'b') == 10 + 'b');
  static_assert(auto_call_first_unused(mix_ici, 1, 2, 'x') == 1 + 'x' + 2);
  static_assert(auto_call_first_unused<mix_ici>(3, 4, 'y', 5) == 3 + 'y' + 4);
  EXPECT_EQ(auto_call_first_unused(sub_ii, 5, 2), 3);
}

TEST(ArgDispatcher, AutoCallSincePositionalThenByType) {
  static_assert(auto_call_since<1>(sum_ic, 10, 'c') == 10 + 'c');
  static_assert(auto_call_since<1, sum_ic>(7, 'd', 1.5) == 7 + 'd');
  static_assert(auto_call_since<0>(sum_ic, 3, 'e') == 3 + 'e');
  static_assert(auto_call_since<0, sum_ic>('f', 4) == 4 + 'f');
  static_assert(auto_call_since<2>(sum_ic, 6, 'g') == 6 + 'g');
  static_assert(auto_call_since<2, sum_ic>(6, 'g', 9) == 6 + 'g');
  static_assert(auto_call_since<1>(sum3, 5, 2.0, 'x') == 5 + 'x' + 2);
  static_assert(auto_call_since<1, sum3>(5, 2.0, 'x') == 5 + 'x' + 2);
  EXPECT_EQ((auto_call_since<1>(sum_ic, 8, 'h')), 8 + 'h');
}

TEST(ArgDispatcher, AutoCallSinceIgnoresSameTypeAfterIndex) {
  static_assert(auto_call_since<1>(sum_ic, 10, 20, 'b') == 10 + 'b');
  static_assert(auto_call_since<1, sum_ic>(1, 2, 'c') == 1 + 'c');
  EXPECT_EQ((auto_call_since<1>(sum_ic, 3, 4, 'd')), 3 + 'd');
}

TEST(ArgDispatcher, DispatcherFourOverloads) {
  Dispatcher d(3, 'x');
  EXPECT_EQ(d.call(sum_ic), 3 + 'x');
  EXPECT_EQ(d.call<sum_ic>(), 3 + 'x');
  EXPECT_EQ(d.call(AddIC{}), 3 + 'x');

  const Dispatcher cd(4, 'y');
  EXPECT_EQ(cd.call(sum_ic), 4 + 'y');
  EXPECT_EQ(cd.call<sum_ic>(), 4 + 'y');
  EXPECT_EQ(cd.call(AddIC{}), 4 + 'y');
}

TEST(ArgDispatcher, DispatcherMutatesStoredValue) {
  Dispatcher d(1, 'a');
  d.call(bump);
  EXPECT_EQ(Get<0>(d.data), 2);
  d.call<bump>();
  EXPECT_EQ(Get<int>(d.data), 3);
}

TEST(ArgDispatcher, DispatcherCopiesLvalues) {
  int number = 5;
  const char letter = 'q';
  Dispatcher deduced(number, letter);
  static_assert(std::is_same_v<decltype(deduced), Dispatcher<int, char>>);
  deduced.call(bump);
  EXPECT_EQ(Get<int>(deduced.data), 6);
  EXPECT_EQ(number, 5);

  Dispatcher<int> named(number);
  named.call(bump);
  EXPECT_EQ(Get<int>(named.data), 6);
  EXPECT_EQ(number, 5);
}

TEST(ArgDispatcher, RefusesPointerToMember) {
  static_assert(canAutoCall<int (*)(int, char), int, char>);
  static_assert(!canAutoCall<int (Host::*)(int) const, Host, int>);
  static_assert(canAutoCallOf<sum_ic, int, char>);
  static_assert(!canAutoCallOf<&Host::add, Host, int>);
}

TEST(ArgDispatcher, ReturnsReferencesUnchanged) {
  static_assert(std::is_same_v<decltype(auto_call(sum_ic, 'a', 2)), int>);

  int x = 1;
  int y = 2;
  char c = 'c';
  static_assert(std::is_same_v<decltype(auto_call(ref_ic, c, x)), int&>);
  EXPECT_EQ(&auto_call(ref_ic, c, x), &x);
  EXPECT_EQ(&auto_call<ref_ic>(c, x), &x);
  EXPECT_EQ(&auto_call(cref_i, x), &x);
  EXPECT_EQ(&auto_call_first_unused(ref_first, y, x), &y);
  EXPECT_EQ(&auto_call_first_unused<ref_first>(y, x), &y);
  EXPECT_EQ(&auto_call_since<1>(ref_ic, x, c), &x);
  EXPECT_EQ((&auto_call_since<1, ref_ic>(x, c)), &x);

  Dispatcher d(1, 'a');
  EXPECT_EQ(&d.call(ref_ic), &Get<int>(d.data));
  EXPECT_EQ(&d.call<ref_ic>(), &Get<int>(d.data));
  const auto& cd = std::as_const(d);
  EXPECT_EQ(&cd.call(cref_i), &Get<int>(d.data));
  EXPECT_EQ(&cd.call<cref_i>(), &Get<int>(d.data));
}
