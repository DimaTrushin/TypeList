#include "Lists/ArgDispatcher.h"

#include <gtest/gtest.h>

using ext::Fun::auto_call;
using ext::Fun::auto_call_first_unused;
using ext::Fun::auto_call_since;
using ext::Fun::Dispatcher;

namespace {

constexpr int sum_ic(int x, char c) {
  return x + c;
}

constexpr int sub_ii(int a, int b) {
  return a - b;
}

void take_cref(const int&) {
}

} // namespace

TEST(ArgDispatcher, AutoCallReordersAndDropsExtra) {
  static_assert(auto_call(sum_ic, 'a', 2) == 2 + 'a');
  static_assert(auto_call<sum_ic>('a', 2, 3.5) == 2 + 'a');
  EXPECT_EQ(auto_call(sum_ic, 'b', 1), 1 + 'b');
}

TEST(ArgDispatcher, AutoCallBindsConstRefFromLvalue) {
  int x = 4;
  auto_call(take_cref, x, 'z');
  auto_call<take_cref>(x);
  EXPECT_EQ(x, 4);
}

TEST(ArgDispatcher, AutoCallSincePositionalThenByType) {
  static_assert(auto_call_since<1>(sum_ic, 10, 'c') == 10 + 'c');
  static_assert(auto_call_since<1, sum_ic>(7, 'd', 1.5) == 7 + 'd');
  EXPECT_EQ((auto_call_since<0>(sum_ic, 3, 'e')), 3 + 'e');
}

TEST(ArgDispatcher, AutoCallFirstUnusedTakesNthOfType) {
  EXPECT_EQ(auto_call_first_unused(sub_ii, 5, 2), 3);
  EXPECT_EQ((auto_call_first_unused<sub_ii>(8, 3)), 5);
}

TEST(ArgDispatcher, DispatcherStoresAndCalls) {
  Dispatcher d(3, 'x');
  EXPECT_EQ(d.call(sum_ic), 3 + 'x');
  EXPECT_EQ(d.call<sum_ic>(), 3 + 'x');
  const Dispatcher cd(4, 'y');
  EXPECT_EQ(cd.call(sum_ic), 4 + 'y');
  EXPECT_EQ(cd.call<sum_ic>(), 4 + 'y');
}
