#include "Lists/CascadeCall.h"

#include <gtest/gtest.h>

using ext::AL::List;
using ext::Fun::cascade_auto_call;
using ext::Fun::cascade_call;

namespace {

constexpr bool never_i(int) {
  return false;
}

constexpr bool always_i(int) {
  return true;
}

constexpr bool is_even(int x) {
  return x % 2 == 0;
}

constexpr bool is_odd(int x) {
  return x % 2 != 0;
}

constexpr bool never_ic(int, char) {
  return false;
}

constexpr bool always_ic(int, char) {
  return true;
}

constexpr bool never_c(char) {
  return false;
}

constexpr bool is_a(char c) {
  return c == 'a';
}

constexpr bool no() {
  return false;
}

constexpr bool yes() {
  return true;
}

int g_calls = 0;

bool count_false(int) {
  ++g_calls;
  return false;
}

bool count_true(int) {
  ++g_calls;
  return true;
}

bool count_false_c(char) {
  ++g_calls;
  return false;
}

bool count_true_c(char) {
  ++g_calls;
  return true;
}

bool bump_even(int& x) {
  if (x % 2 == 0) {
    ++x;
    return true;
  }
  ++x;
  return false;
}

bool bump_always(int& x) {
  ++x;
  return true;
}

} // namespace

TEST(CascadeCall, EmptyAndNoneMatch) {
  static_assert(cascade_call<List<>>() == -1);
  static_assert(cascade_call<List<>>(1, 'a') == -1);
  static_assert(cascade_call<List<never_i>>(1) == -1);
  static_assert(cascade_call<List<never_i, is_even>>(1) == -1);
  static_assert(cascade_call<List<no, no>>() == -1);
  EXPECT_EQ((cascade_call<List<never_ic, never_ic>>(2, 'x')), -1);
}

TEST(CascadeCall, ReturnsFirstTrueIndex) {
  static_assert(cascade_call<List<always_i>>(0) == 0);
  static_assert(cascade_call<List<never_i, always_i>>(1) == 1);
  static_assert(cascade_call<List<never_i, is_odd, always_i>>(2) == 2);
  static_assert(cascade_call<List<is_even, is_odd>>(3) == 1);
  static_assert(cascade_call<List<no, yes>>() == 1);
  using CL = const List<never_i, always_i>;
  static_assert(cascade_call<CL>(4) == 1);
  EXPECT_EQ((cascade_call<List<never_ic, always_ic>>(1, 'z')), 1);
}

TEST(CascadeCall, StopsAfterFirstTrue) {
  g_calls = 0;
  EXPECT_EQ((cascade_call<List<count_true, count_true>>(1)), 0);
  EXPECT_EQ(g_calls, 1);

  g_calls = 0;
  EXPECT_EQ((cascade_call<List<count_false, count_true, count_true>>(1)), 1);
  EXPECT_EQ(g_calls, 2);
}

TEST(CascadeCall, MutatesUntilWinner) {
  int x = 2;
  EXPECT_EQ((cascade_call<List<bump_even, bump_always>>(x)), 0);
  EXPECT_EQ(x, 3);

  x = 1;
  EXPECT_EQ((cascade_call<List<bump_even, bump_always>>(x)), 1);
  EXPECT_EQ(x, 3);
}

TEST(CascadeCall, ReusesBagAsLvalues) {
  static_assert(cascade_call<List<never_i, is_odd>>(5) == 1);
  EXPECT_EQ((cascade_call<List<never_i, always_i>>(7)), 1);
}

TEST(CascadeAutoCall, EmptyAndNoneMatch) {
  static_assert(cascade_auto_call<List<>>() == -1);
  static_assert(cascade_auto_call<List<never_i>>(1, 'a') == -1);
  static_assert(cascade_auto_call<List<never_i, never_c>>(1, 'b') == -1);
  EXPECT_EQ((cascade_auto_call<List<never_ic>>(2, 'x', 1.5)), -1);
}

TEST(CascadeAutoCall, SubsetReorderAndFirstTrue) {
  static_assert(cascade_auto_call<List<never_c, is_even>>(2, 'z') == 1);
  static_assert(cascade_auto_call<List<never_ic, is_a>>('a', 3) == 1);
  static_assert(cascade_auto_call<List<is_odd, is_a>>(2, 'a') == 1);
  static_assert(cascade_auto_call<List<always_i, is_a>>(1, 'x') == 0);
  using CL = const List<never_i, is_a>;
  static_assert(cascade_auto_call<CL>('a', 0) == 1);
  EXPECT_EQ((cascade_auto_call<List<never_ic, always_i>>('c', 4)), 1);
}

TEST(CascadeAutoCall, StopsAfterFirstTrue) {
  g_calls = 0;
  EXPECT_EQ((cascade_auto_call<List<count_true, count_true_c>>(1, 'a')), 0);
  EXPECT_EQ(g_calls, 1);

  g_calls = 0;
  EXPECT_EQ((cascade_auto_call<List<count_false_c, count_true>>(1, 'a')), 1);
  EXPECT_EQ(g_calls, 2);
}

TEST(CascadeAutoCall, MutatesUntilWinner) {
  int x = 2;
  EXPECT_EQ((cascade_auto_call<List<bump_even, bump_always>>(x, 'k')), 0);
  EXPECT_EQ(x, 3);

  x = 1;
  EXPECT_EQ((cascade_auto_call<List<never_c, bump_always>>('k', x)), 1);
  EXPECT_EQ(x, 2);
}
