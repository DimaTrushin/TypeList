#include "Lists/Tuple.h"

#include <concepts>
#include <functional>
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
using ext::Values::get;
using ext::Values::GetAs;
using ext::Values::Int_t;
using ext::Values::isTuple;
using ext::Values::isTuple_t;
using ext::Values::isTuple_u;
using ext::Values::isTuple_w;
using ext::Values::MakeTuple;
using ext::Values::Tuple;
using ext::Values::Type_t;
using ext::Values::TypeAt;
using ext::Values::TypeAt_t;
using ext::Values::TypeAt_u;
using ext::Values::TypeAt_w;

namespace {

template<auto x>
struct Twice {
  static constexpr auto value = x * 2;
};

template<auto x>
struct AsLong {
  static constexpr long value = x;
};

template<auto x>
struct IsOdd {
  static constexpr bool value = (x % 2) != 0;
};

template<auto x>
struct Always {
  static constexpr bool value = true;
};

template<auto t>
constexpr auto nttp_first = Get<0>(t);

template<auto t>
constexpr const auto& nttp_second = GetAs<1, char>(t);

template<class Tup>
concept hasCharAt0 = requires(Tup t) { GetAs<0, char>(t); };

constexpr Tuple<int, int, int> nums(1, 2, 3);
constexpr Tuple<int, char> pair(7, 'z');

} // namespace

TEST(Tuple, IdentityAndSize) {
  EXPECT_TRUE((isTuple<Tuple<>>));
  EXPECT_TRUE((isTuple<Tuple<int, double>>));
  EXPECT_TRUE((isTuple<const Tuple<char>>));
  EXPECT_TRUE((isTuple<volatile Tuple<int>>));
  EXPECT_FALSE((isTuple<int>));
  EXPECT_FALSE((isTuple<ext::TL::List<int, char>>));
  EXPECT_TRUE((isTuple_t<Tuple<int>>::value));
  EXPECT_TRUE((isTuple_w<Type_t<Tuple<>>>::value));
  EXPECT_TRUE((isTuple_u<Type_t<Tuple<int>>>));
  EXPECT_FALSE((isTuple_u<Type_t<int>>));

  EXPECT_EQ((Tuple<>::size), 0);
  EXPECT_EQ((Tuple<int, char, double>::size), 3);
  EXPECT_EQ((std::tuple_size_v<Tuple<int, char>>), 2u);
  EXPECT_EQ((std::tuple_size_v<const Tuple<int, char>>), 2u);
  EXPECT_TRUE(
      (std::is_same_v<std::tuple_element_t<1, Tuple<int, char>>, char>));
}

TEST(Tuple, IsATypeList) {
  using T = Tuple<int, char, double>;
  EXPECT_TRUE((ext::TL::isList<T>));
  EXPECT_EQ((ext::TL::Size<T>), 3);
  EXPECT_TRUE((std::is_same_v<ext::TL::At<T, 1>, char>));
  EXPECT_TRUE((ext::TL::Contains<T, double>));
  EXPECT_FALSE((ext::TL::Contains<T, float>));
}

TEST(Tuple, ConstructAndMake) {
  Tuple<> empty;
  EXPECT_EQ(empty.size, 0);

  Tuple<int, char> def{};
  EXPECT_EQ(Get<0>(def), 0);
  EXPECT_EQ(Get<1>(def), '\0');

  Tuple<int> y(2);
  EXPECT_EQ(Get<0>(y), 2);
  EXPECT_FALSE((std::is_convertible_v<int, Tuple<int>>));
  EXPECT_TRUE((std::is_constructible_v<Tuple<int>, int>));
  EXPECT_FALSE((std::is_constructible_v<Tuple<int>, double>));
  EXPECT_FALSE((std::is_constructible_v<Tuple<int, int>, int>));
  EXPECT_FALSE((std::is_constructible_v<Tuple<int>, std::string>));

  int w = 1;
  Tuple<int&> yr{w};
  EXPECT_EQ(Get<0>(yr), 1);
  Get<0>(yr) = 7;
  EXPECT_EQ(w, 7);

  auto none = MakeTuple();
  EXPECT_TRUE((std::is_same_v<decltype(none), Tuple<>>));

  auto m = MakeTuple(w, 2.5);
  EXPECT_TRUE((std::is_same_v<decltype(m), Tuple<int, double>>));
  EXPECT_EQ(Get<0>(m), 7);
  EXPECT_TRUE((noexcept(MakeTuple(1, 2))));

  auto r = MakeTuple(std::ref(w));
  EXPECT_TRUE((std::is_same_v<decltype(r), Tuple<int&>>));
  Get<0>(r) = 9;
  EXPECT_EQ(w, 9);

  auto f = ForwardAsTuple(w, 3);
  EXPECT_TRUE((std::is_same_v<decltype(f), Tuple<int&, int&&>>));
  EXPECT_EQ(Get<0>(f), 9);
}

namespace {
struct Bound {
  int value;
};

// Neither copied nor moved, with a user destructor: g++ builds it in place
// only in a member without [[no_unique_address]].
struct Pinned {
  Pinned(Bound&& bound) noexcept : value(bound.value) {
  }
  Pinned(const Pinned&) = delete;
  Pinned(Pinned&&) = delete;
  ~Pinned() {
  }
  int value;
};

struct Converter {
  int value;
  operator Pinned() const noexcept {
    return Pinned(Bound{value});
  }
};

struct EmptyPinned {
  EmptyPinned(Bound&&) noexcept {
  }
  EmptyPinned(const EmptyPinned&) = delete;
  EmptyPinned(EmptyPinned&&) = delete;
  ~EmptyPinned() {
  }
};

struct Explicit {
  explicit Explicit(int v) : value(v) {
  }
  int value;
};

struct EmptyExplicit {
  explicit EmptyExplicit(int) {
  }
};

struct FromInt {
  FromInt(int v) : value(v) {
  }
  int value;
};

struct EmptyFromInt {
  EmptyFromInt(int) {
  }
};

struct Tag {};
struct OtherTag {};
} // namespace

TEST(Tuple, BuildsElementsInPlace) {
  Tuple<Pinned, int> fromCtor(Bound{3}, 1);
  EXPECT_EQ(Get<0>(fromCtor).value, 3);
  EXPECT_EQ(Get<1>(fromCtor), 1);
  EXPECT_TRUE(
      (std::is_nothrow_constructible_v<Tuple<Pinned, int>, Bound, int>));

  Tuple<Pinned, int> fromConversion(Converter{4}, 2);
  EXPECT_EQ(Get<0>(fromConversion).value, 4);
  EXPECT_EQ(Get<1>(fromConversion), 2);

  Tuple<EmptyPinned, int> empty(Bound{5}, 6);
  EXPECT_EQ(Get<1>(empty), 6);

  Tuple<EmptyExplicit, int> emptyExplicit(1, 2);
  EXPECT_EQ(Get<1>(emptyExplicit), 2);
  EXPECT_FALSE((std::is_nothrow_constructible_v<Tuple<EmptyExplicit>, int>));
}

TEST(Tuple, RejectsWhatTheAggregateCannotBuild) {
  EXPECT_FALSE((std::is_constructible_v<Tuple<Explicit>, int>));
  EXPECT_TRUE((std::is_constructible_v<Tuple<Explicit>, Explicit>));
  EXPECT_FALSE((std::is_constructible_v<Tuple<int>, double&>));
  EXPECT_FALSE((std::is_constructible_v<Tuple<char, int>, int&, int>));
  EXPECT_TRUE((std::is_constructible_v<Tuple<long, double>, int, float>));
}

TEST(Tuple, RejectsNarrowingIntoElementConstructor) {
  EXPECT_FALSE((std::is_constructible_v<Tuple<FromInt>, double>));
  EXPECT_FALSE((std::is_constructible_v<Tuple<EmptyFromInt>, double>));
  EXPECT_FALSE((std::is_constructible_v<Tuple<FromInt, int>, int, double>));

  Tuple<FromInt, EmptyFromInt> built(4, 5);
  EXPECT_EQ(Get<0>(built).value, 4);
}

TEST(Tuple, ComparesElementwise) {
  static_assert(Tuple<int, char>(1, 'a') == Tuple<int, char>(1, 'a'));
  static_assert(Tuple<int, char>(1, 'a') != Tuple<int, char>(1, 'b'));
  static_assert(Tuple<>() == Tuple<>());
  static_assert(!std::equality_comparable<Tuple<int, Explicit>>);

  int left = 2;
  int right = 2;
  EXPECT_TRUE(ForwardAsTuple(left) == ForwardAsTuple(right));
  right = 3;
  EXPECT_TRUE(ForwardAsTuple(left) != ForwardAsTuple(right));
}

TEST(Tuple, EmptyElementsTakeNoSpace) {
  EXPECT_EQ(sizeof(Tuple<Tag, int>), sizeof(int));
  EXPECT_EQ(sizeof(Tuple<int, Tag>), sizeof(int));
  EXPECT_EQ(sizeof(Tuple<Tag, OtherTag>), 1u);
  EXPECT_EQ(sizeof(Tuple<Tag, OtherTag, void (*)()>), sizeof(void (*)()));
  EXPECT_EQ(sizeof(Tuple<EmptyPinned, int>), sizeof(int));
}

TEST(Tuple, TypeAtAndGet) {
  using T = Tuple<int, double, char>;
  EXPECT_TRUE((std::is_same_v<TypeAt<T, 0>, int>));
  EXPECT_TRUE((std::is_same_v<TypeAt<T, 1>, double>));
  EXPECT_TRUE((std::is_same_v<TypeAt<const T, 2>, char>));
  EXPECT_TRUE((std::is_same_v<typename TypeAt_t<T, 0>::type, int>));
  EXPECT_TRUE(
      (std::is_same_v<typename TypeAt_w<Type_t<T>, Int_t<2>>::type, char>));
  EXPECT_TRUE((std::is_same_v<TypeAt_u<Type_t<T>, Int_t<1>>, double>));
  EXPECT_TRUE((std::is_same_v<TypeAt<Tuple<int&>, 0>, int&>));

  struct NoCopy {
    NoCopy() = delete;
    NoCopy(const NoCopy&) = delete;
    NoCopy(NoCopy&&) = delete;
  };
  EXPECT_TRUE((std::is_same_v<TypeAt<Tuple<NoCopy, int>, 0>, NoCopy>));
  EXPECT_TRUE((std::is_same_v<TypeAt<Tuple<int, NoCopy>, 1>, NoCopy>));

  T z(1, 2.5, 'a');
  EXPECT_TRUE((std::is_same_v<decltype(Get<0>(z)), int&>));
  EXPECT_EQ(Get<0>(z), 1);
  EXPECT_EQ(Get<1>(z), 2.5);
  EXPECT_EQ(Get<2>(z), 'a');
  EXPECT_EQ(Get<int>(z), 1);
  EXPECT_EQ(Get<char>(z), 'a');
  Get<int>(z) = 8;
  EXPECT_EQ(Get<0>(z), 8);

  const T cz = z;
  EXPECT_TRUE((std::is_same_v<decltype(Get<0>(cz)), const int&>));
  EXPECT_EQ(Get<0>(cz), 8);
  EXPECT_EQ(Get<double>(cz), 2.5);

  Tuple<int, int> dup(4, 5);
  EXPECT_EQ(Get<0>(dup), 4);
  EXPECT_EQ(Get<1>(dup), 5);
  Tuple<int, char, int> dupc(4, 'c', 5);
  EXPECT_TRUE((std::is_same_v<decltype(Get<char>(dupc)), char&>));
  EXPECT_TRUE(
      (std::is_same_v<decltype(Get<char>(std::as_const(dupc))), const char&>));
  EXPECT_TRUE((std::is_same_v<decltype(Get<char>(std::move(dupc))), char&&>));
  EXPECT_TRUE(
      (std::is_same_v<decltype(Get<char>(std::move(std::as_const(dupc)))),
                      const char&&>));
  EXPECT_EQ(Get<char>(dupc), 'c');

  std::string s = "hi";
  Tuple<std::string> ts(std::move(s));
  EXPECT_TRUE((std::is_same_v<decltype(Get<0>(std::move(ts))), std::string&&>));
  std::string out = Get<0>(std::move(ts));
  EXPECT_EQ(out, "hi");

  Tuple<std::string, int> mixed("ab", 1);
  std::string taken = Get<std::string>(std::move(mixed));
  EXPECT_EQ(taken, "ab");

  EXPECT_EQ(nttp_first<pair>, 7);
  EXPECT_EQ(Get<1>(pair), 'z');

  struct Derived : Tuple<int, char> {
    using Tuple::Tuple;
  };
  Derived d(6, 'd');
  EXPECT_TRUE((std::is_same_v<decltype(Get<0>(d)), int&>));
  EXPECT_EQ(Get<0>(d), 6);
  EXPECT_EQ(Get<char>(std::as_const(d)), 'd');
  EXPECT_TRUE((std::is_same_v<decltype(get<1>(std::move(d))), char&&>));
}

TEST(Tuple, GetAs) {
  Tuple<int, double, int> z(1, 2.5, 3);
  EXPECT_TRUE((std::is_same_v<decltype(GetAs<0, int>(z)), int&>));
  EXPECT_EQ((GetAs<0, int>(z)), 1);
  EXPECT_EQ((GetAs<1, double>(z)), 2.5);
  EXPECT_EQ((GetAs<2, int>(z)), 3);
  GetAs<2, int>(z) = 8;
  EXPECT_EQ(Get<2>(z), 8);

  const auto& cz = z;
  EXPECT_TRUE((std::is_same_v<decltype(GetAs<1, double>(cz)), const double&>));
  EXPECT_TRUE(
      (std::is_same_v<decltype(GetAs<1, double>(std::move(z))), double&&>));

  int w = 4;
  Tuple<int&> yr{w};
  GetAs<0, int&>(yr) = 5;
  EXPECT_EQ(w, 5);

  Tuple<std::string> ts("hi");
  std::string out = GetAs<0, std::string>(std::move(ts));
  EXPECT_EQ(out, "hi");

  struct Derived : Tuple<int, char> {
    using Tuple::Tuple;
  };
  const Derived d(6, 'd');
  EXPECT_EQ((GetAs<1, char>(d)), 'd');

  static_assert(GetAs<1, char>(pair) == 'z');
  EXPECT_EQ(nttp_second<pair>, 'z');
  EXPECT_TRUE((hasCharAt0<Tuple<char, int>>));
  EXPECT_FALSE((hasCharAt0<Tuple<int, char>>));
  EXPECT_FALSE((hasCharAt0<Tuple<>>));
}

TEST(Tuple, AdlGet) {
  Tuple<int, char> t(3, 'x');
  EXPECT_EQ(get<0>(t), 3);
  EXPECT_EQ(get<1>(t), 'x');
  EXPECT_EQ(get<0>(std::as_const(t)), 3);
  EXPECT_TRUE((std::is_same_v<decltype(get<0>(std::move(t))), int&&>));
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

  auto [p, q] = Tuple<int, char>(4, 'y');
  EXPECT_EQ(p, 4);
  EXPECT_EQ(q, 'y');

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

  constexpr auto as_long = Apply<AsLong, nums>;
  EXPECT_TRUE((std::is_same_v<Apply_t<AsLong, nums>, Tuple<long, long, long>>));
  EXPECT_EQ(Get<0>(as_long), 1);
  EXPECT_EQ(Get<2>(as_long), 3);

  constexpr auto odds = Filter<IsOdd, nums>;
  EXPECT_EQ(odds.size, 2);
  EXPECT_EQ(Get<0>(odds), 1);
  EXPECT_EQ(Get<1>(odds), 3);

  constexpr auto all = Filter<Always, nums>;
  EXPECT_EQ(all.size, 3);
  EXPECT_EQ(Get<1>(all), 2);

  constexpr Tuple<> empty;
  constexpr auto empty_map = Apply<Twice, empty>;
  EXPECT_EQ(empty_map.size, 0);
  EXPECT_TRUE((std::is_same_v<Apply_t<Twice, empty>, Tuple<>>));
  constexpr auto empty_filter = Filter<IsOdd, empty>;
  EXPECT_EQ(empty_filter.size, 0);
  EXPECT_TRUE((std::is_same_v<Filter_t<IsOdd, empty>, Tuple<>>));

  constexpr Tuple<int, int> evens(2, 4);
  constexpr auto none = Filter<IsOdd, evens>;
  EXPECT_EQ(none.size, 0);
}

namespace {
constexpr Tuple<long, const char, short, int> mixed(1L, 'b', short{3}, 4);

template<int... is>
constexpr Tuple<decltype(is)...> tupleOf(std::integer_sequence<int, is...>) {
  return Tuple<decltype(is)...>(is...);
}

constexpr auto longTuple = tupleOf(std::make_integer_sequence<int, 300>{});
} // namespace

TEST(Tuple, FilterKeepsOrderAndDecaysTypes) {
  EXPECT_TRUE((std::is_same_v<Filter_t<IsOdd, mixed>, Tuple<long, short>>));
  constexpr auto odds = Filter<IsOdd, mixed>;
  EXPECT_EQ(Get<0>(odds), 1);
  EXPECT_EQ(Get<1>(odds), 3);
  EXPECT_TRUE((std::is_same_v<Filter_t<Always, mixed>,
                              Tuple<long, char, short, int>>));

  constexpr auto longOdds = Filter<IsOdd, longTuple>;
  EXPECT_EQ(longOdds.size, 150);
  EXPECT_EQ(Get<0>(longOdds), 1);
  EXPECT_EQ(Get<149>(longOdds), 299);
  EXPECT_EQ((Filter<Always, longTuple>.size), 300);
}

TEST(Tuple, Forward) {
  int x = 4;
  int& r = Forward<int&>(x);
  EXPECT_EQ(&r, &x);
  int&& rr = Forward<int>(x);
  EXPECT_EQ(&rr, &x);
  int y = 5;
  int&& moved = Forward<int>(std::move(y));
  EXPECT_EQ(&moved, &y);
}
