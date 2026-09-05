#include "Lists/Tuple.h"

#include <gtest/gtest.h>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>

using ext::Values::Apply;
using ext::Values::Apply_t;
using ext::Values::Filter;
using ext::Values::Filter_t;
using ext::Values::Forward;
using ext::Values::ForwardAsTuple;
using ext::Values::Get;
using ext::Values::Int_t;
using ext::Values::isTuple;
using ext::Values::isTuple_u;
using ext::Values::MakeTuple;
using ext::Values::Tuple;
using ext::Values::Type_t;
using ext::Values::TypeAt;
using ext::Values::TypeAt_u;

namespace {

template<auto x>
struct Twice {
  static constexpr auto value = x * 2;
};

template<auto x>
struct IsOdd {
  static constexpr bool value = (x % 2) != 0;
};

constexpr Tuple<int, int, int> nums(1, 2, 3);

} // namespace

TEST(Tuple, IdentityAndSize) {
  EXPECT_TRUE((isTuple<Tuple<>>));
  EXPECT_TRUE((isTuple<Tuple<int, double>>));
  EXPECT_TRUE((isTuple<const Tuple<char>>));
  EXPECT_FALSE((isTuple<int>));
  EXPECT_TRUE((isTuple_u<Type_t<Tuple<int>>>));

  EXPECT_EQ((Tuple<>::size), 0);
  EXPECT_EQ((Tuple<int, char, double>::size), 3);
  EXPECT_EQ((std::tuple_size_v<Tuple<int, char>>), 2u);
  EXPECT_TRUE(
      (std::is_same_v<std::tuple_element_t<1, Tuple<int, char>>, char>));
}

TEST(Tuple, ConstructAndMake) {
  Tuple<> empty;
  EXPECT_EQ(empty.size, 0);

  Tuple<int> y(2);
  EXPECT_EQ(Get<0>(y), 2);
  EXPECT_FALSE((std::is_convertible_v<int, Tuple<int>>));
  EXPECT_TRUE((std::is_constructible_v<Tuple<int>, int>));

  int w = 1;
  Tuple<int&> yr{w};
  EXPECT_EQ(Get<0>(yr), 1);
  Get<0>(yr) = 7;
  EXPECT_EQ(w, 7);

  auto m = MakeTuple(w, 2.5);
  EXPECT_TRUE((std::is_same_v<decltype(m), Tuple<int, double>>));
  EXPECT_EQ(Get<0>(m), 7);
  EXPECT_TRUE((noexcept(MakeTuple(1, 2))));

  auto f = ForwardAsTuple(w, 3);
  EXPECT_TRUE((std::is_same_v<decltype(f), Tuple<int&, int&&>>));
  EXPECT_EQ(Get<0>(f), 7);
}

TEST(Tuple, TypeAtAndGet) {
  using T = Tuple<int, double, char>;
  EXPECT_TRUE((std::is_same_v<TypeAt<T, 0>, int>));
  EXPECT_TRUE((std::is_same_v<TypeAt<T, 1>, double>));
  EXPECT_TRUE((std::is_same_v<TypeAt<const T, 2>, char>));
  EXPECT_TRUE((std::is_same_v<TypeAt_u<Type_t<T>, Int_t<1>>, double>));

  T z(1, 2.5, 'a');
  EXPECT_EQ(Get<0>(z), 1);
  EXPECT_EQ(Get<1>(z), 2.5);
  EXPECT_EQ(Get<2>(z), 'a');
  EXPECT_EQ(Get<int>(z), 1);
  EXPECT_EQ(Get<char>(z), 'a');

  const T cz = z;
  EXPECT_EQ(Get<0>(cz), 1);
  EXPECT_EQ(Get<double>(cz), 2.5);

  Tuple<int, int> dup(4, 5);
  EXPECT_EQ(Get<0>(dup), 4);
  EXPECT_EQ(Get<1>(dup), 5);

  std::string s = "hi";
  Tuple<std::string> ts(std::move(s));
  std::string out = Get<0>(std::move(ts));
  EXPECT_EQ(out, "hi");
}

TEST(Tuple, StructuredBindings) {
  Tuple<int, char> t(3, 'x');
  auto [a, b] = t;
  EXPECT_EQ(a, 3);
  EXPECT_EQ(b, 'x');

  const Tuple<int, double> ct(1, 2.25);
  auto [c, d] = ct;
  EXPECT_EQ(c, 1);
  EXPECT_EQ(d, 2.25);

  int n = 0;
  Tuple<int&> r{n};
  auto& [e] = r;
  e = 9;
  EXPECT_EQ(n, 9);
}

TEST(Tuple, ApplyAndFilter) {
  constexpr auto twice = Apply<Twice, nums>;
  EXPECT_EQ(Get<0>(twice), 2);
  EXPECT_EQ(Get<1>(twice), 4);
  EXPECT_EQ(Get<2>(twice), 6);
  EXPECT_TRUE((std::is_same_v<std::remove_cvref_t<decltype(twice)>,
                              Tuple<int, int, int>>));
  EXPECT_TRUE((std::is_same_v<Apply_t<Twice, nums>, Tuple<int, int, int>>));
  EXPECT_TRUE((std::is_same_v<Filter_t<IsOdd, nums>, Tuple<int, int>>));

  constexpr auto odds = Filter<IsOdd, nums>;
  EXPECT_EQ(odds.size, 2);
  EXPECT_EQ(Get<0>(odds), 1);
  EXPECT_EQ(Get<1>(odds), 3);

  constexpr Tuple<> empty;
  constexpr auto empty_map = Apply<Twice, empty>;
  EXPECT_EQ(empty_map.size, 0);
  constexpr auto empty_filter = Filter<IsOdd, empty>;
  EXPECT_EQ(empty_filter.size, 0);

  constexpr Tuple<int, int> evens(2, 4);
  constexpr auto none = Filter<IsOdd, evens>;
  EXPECT_EQ(none.size, 0);
}

TEST(Tuple, Forward) {
  int x = 4;
  int& r = Forward<int&>(x);
  EXPECT_EQ(&r, &x);
  int&& rr = Forward<int>(x);
  EXPECT_EQ(&rr, &x);
}
