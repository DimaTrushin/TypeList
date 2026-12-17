#include "Lists/Loop.h"

#include <gtest/gtest.h>
#include <string>
#include <type_traits>

using ext::Loop::For;
using ext::Loop::ForEach;
using ext::Loop::From;
using ext::Loop::FromCh;
using ext::Loop::FromI;
using ext::Loop::FromSz;
using ext::Loop::FromUI;
using ext::Loop::StepCh;
using ext::Loop::StepI;
using ext::Loop::StepSz;
using ext::Loop::StepUI;
using ext::Loop::To;
using ext::Loop::ToCh;
using ext::Loop::ToI;
using ext::Loop::ToSz;
using ext::Loop::ToUI;

namespace {

template<class T, T... Es>
struct EVec {};

template<auto... Es>
struct AVec {};

template<class... Ts>
struct Vec {};

template<auto E>
struct AddE {
  constexpr void operator()(int& s) const {
    s += static_cast<int>(E);
  }
};

template<class T>
struct AddSizeof {
  constexpr void operator()(int& s) const {
    s += static_cast<int>(sizeof(T));
  }
};

template<auto E>
struct StaticAddE {
  StaticAddE() = delete;
  static constexpr void operator()(int& s) {
    s += static_cast<int>(E);
  }
};

template<class T>
struct StaticAddSizeof {
  StaticAddSizeof() = delete;
  static constexpr void operator()(int& s) {
    s += static_cast<int>(sizeof(T));
  }
};

struct Acc {
  int* p;
  constexpr void operator()(int i) const {
    *p += i;
  }
};

constexpr void add_i(int i, int& s) {
  s += i;
}

// Called as f.template operator()<E>() for the even elements and as f(E) for
// the odd ones.
struct EvenByTemplate {
  int* p;
  template<auto E>
    requires(E % 2 == 0)
  constexpr void operator()() const {
    *p += 10 * static_cast<int>(E);
  }
  constexpr void operator()(int i) const {
    *p += i;
  }
};

template<auto E>
struct StaticIfEven {
  constexpr void operator()(int& s) const {
    s += static_cast<int>(E);
  }
};

template<auto E>
  requires(E % 2 == 0)
struct StaticIfEven<E> {
  StaticIfEven() = delete;
  static constexpr void operator()(int& s) {
    s += 10 * static_cast<int>(E);
  }
};

template<class Seq>
struct LongTypeListImpl;

template<int... is>
struct LongTypeListImpl<std::integer_sequence<int, is...>> {
  using type = Vec<std::integral_constant<int, is>...>;
};

// Longer than clang's limit of 2048 operands of a fold expression.
constexpr int longSize = 2500;

using LongTypeList =
    typename LongTypeListImpl<std::make_integer_sequence<int, longSize>>::type;

constexpr long long sum_long_for() {
  long long s = 0;
  For<FromI{0}, ToI{longSize}>::Do([&](int i) { s += i; });
  return s;
}

constexpr long long sum_long_tl() {
  long long s = 0;
  ForEach<LongTypeList>::Do([&]<class T>() { s += T::value; });
  return s;
}

constexpr int sum_for() {
  int s = 0;
  For<FromI{0}, ToI{4}>::Do([&](int i) { s += i; });
  return s;
}

constexpr int sum_for_tmpl() {
  int s = 0;
  For<FromI{1}, ToI{4}>::Do<AddE>(s);
  return s;
}

constexpr int sum_for_static_tmpl() {
  int s = 0;
  For<FromI{1}, ToI{4}>::Do<StaticAddE>(s);
  return s;
}

constexpr int sum_for_typepos() {
  int s = 0;
  For<FromI{1}, ToI{4}>::Do([&]<auto i>() { s += static_cast<int>(i); });
  return s;
}

constexpr int sum_for_fn() {
  int s = 0;
  For<FromI{0}, ToI{4}>::Do(add_i, s);
  return s;
}

constexpr int sum_for_step2() {
  int s = 0;
  For<FromI{0}, ToI{6}, StepI{2}>::Do([&](int i) { s += i; });
  return s;
}

constexpr int sum_el() {
  int s = 0;
  ForEach<EVec<int, 1, 2, 3>>::Do([&](int e) { s += e; });
  return s;
}

constexpr int sum_al() {
  int s = 0;
  ForEach<AVec<1, 2, 3>>::Do([&](auto e) { s += static_cast<int>(e); });
  return s;
}

constexpr int sum_tl() {
  int s = 0;
  ForEach<Vec<char, int, short>>::Do<AddSizeof>(s);
  return s;
}

constexpr int sum_tl_obj() {
  int s = 0;
  ForEach<Vec<char, int, short>>::Do(
      [&]<class T>() { s += static_cast<int>(sizeof(T)); });
  return s;
}

static_assert(sum_for() == 6);
static_assert(sum_for_tmpl() == 6);
static_assert(sum_for_static_tmpl() == 6);
static_assert(sum_for_typepos() == 6);
static_assert(sum_for_fn() == 6);
static_assert(sum_for_step2() == 6);
static_assert(sum_el() == 6);
static_assert(sum_al() == 6);
static_assert(sum_long_for() == 2499LL * 2500 / 2);
static_assert(sum_long_tl() == 2499LL * 2500 / 2);

} // namespace

TEST(LoopFor, ClassTemplateAndObject) {
  EXPECT_EQ(sum_for(), 6);
  EXPECT_EQ(sum_for_tmpl(), 6);
  EXPECT_EQ(sum_for_static_tmpl(), 6);
  EXPECT_EQ(sum_for_typepos(), 6);
  EXPECT_EQ(sum_for_fn(), 6);

  int s = 0;
  Acc acc{&s};
  For<FromI{1}, ToI{4}>::Do(acc);
  EXPECT_EQ(s, 6);

  s = 0;
  ext::Loop::fast::For<FromI{0}, ToI{4}>::Do([&](int i) { s += i; });
  EXPECT_EQ(s, 6);

  s = 0;
  ext::Loop::fast::For<FromI{1}, ToI{4}>::Do([&](int i) { s += i; });
  EXPECT_EQ(s, 6);

  s = 0;
  For<FromI{5}, ToI{1}, StepI{-1}>::Do([&](int i) { s += i; });
  EXPECT_EQ(s, 14);

  int order[4] = {};
  int k = 0;
  For<FromI{5}, ToI{1}, StepI{-1}>::Do([&](int i) { order[k++] = i; });
  EXPECT_EQ(k, 4);
  EXPECT_EQ(order[0], 5);
  EXPECT_EQ(order[1], 4);
  EXPECT_EQ(order[2], 3);
  EXPECT_EQ(order[3], 2);

  s = 0;
  For<FromI{3}, ToI{3}>::Do([&](int i) { s += i; });
  EXPECT_EQ(s, 0);

  s = 0;
  For<FromI{0}, ToI{0}>::Do([&](int i) { s += i; });
  EXPECT_EQ(s, 0);
}

TEST(LoopFor, StepAndMakeList0) {
  EXPECT_EQ(sum_for_step2(), 6);

  int s = 0;
  For<FromI{0}, ToI{4}, StepI{1}>::Do([&](int i) { s += i; });
  EXPECT_EQ(s, 6);

  s = 0;
  ext::Loop::fast::For<FromI{0}, ToI{6}, StepI{2}>::Do([&](int i) { s += i; });
  EXPECT_EQ(s, 6);

  int order[4] = {};
  int k = 0;
  For<FromI{0}, ToI{4}>::Do([&](int i) { order[k++] = i; });
  EXPECT_EQ(k, 4);
  EXPECT_EQ(order[0], 0);
  EXPECT_EQ(order[1], 1);
  EXPECT_EQ(order[2], 2);
  EXPECT_EQ(order[3], 3);
}

TEST(LoopFor, OtherIndexTypes) {
  int s = 0;
  For<FromSz{0}, ToSz{4}>::Do([&](auto i) { s += static_cast<int>(i); });
  EXPECT_EQ(s, 6);

  s = 0;
  ext::Loop::fast::For<FromSz{0}, ToSz{3}>::Do(
      [&](auto i) { s += static_cast<int>(i); });
  EXPECT_EQ(s, 3);

  s = 0;
  For<FromSz{1}, ToSz{4}>::Do([&](auto i) { s += static_cast<int>(i); });
  EXPECT_EQ(s, 6);

  s = 0;
  For<FromSz{0}, ToSz{6}, StepSz{2}>::Do(
      [&](auto i) { s += static_cast<int>(i); });
  EXPECT_EQ(s, 6);

  s = 0;
  For<FromCh{0}, ToCh{3}>::Do([&](auto c) { s += static_cast<int>(c); });
  EXPECT_EQ(s, 3);

  s = 0;
  For<FromCh{'a'}, ToCh{'d'}>::Do([&](auto c) { s += static_cast<int>(c); });
  EXPECT_EQ(s, static_cast<int>('a' + 'b' + 'c'));

  s = 0;
  For<FromCh{'a'}, ToCh{'e'}, StepCh{2}>::Do(
      [&](auto c) { s += static_cast<int>(c); });
  EXPECT_EQ(s, static_cast<int>('a' + 'c'));

  s = 0;
  For<FromUI{0}, ToUI{4}>::Do([&](auto i) { s += static_cast<int>(i); });
  EXPECT_EQ(s, 6);

  s = 0;
  For<FromUI{0}, ToUI{6}, StepUI{2}>::Do(
      [&](auto i) { s += static_cast<int>(i); });
  EXPECT_EQ(s, 6);

  s = 0;
  For<From<long>{0}, To<long>{4}>::Do(
      [&](auto i) { s += static_cast<int>(i); });
  EXPECT_EQ(s, 6);
}

TEST(LoopFor, ExtraArgsAreNotMoved) {
  int n = 0;
  For<FromI{0}, ToI{3}>::Do(
      [&](int, std::string s) { n += static_cast<int>(s.size()); },
      std::string("hi"));
  EXPECT_EQ(n, 6);

  std::string label = "ab";
  n = 0;
  For<FromI{0}, ToI{2}>::Do(
      [&](int, std::string& s) {
        s.push_back('x');
        n += static_cast<int>(s.size());
      },
      label);
  EXPECT_EQ(label, "abxx");
  EXPECT_EQ(n, 3 + 4);
}

TEST(LoopForEach, ValueListsShareAutoFunctor) {
  EXPECT_EQ(sum_el(), 6);
  EXPECT_EQ(sum_al(), 6);

  int s = 0;
  ForEach<EVec<char, 'a', 'b'>>::Do<AddE>(s);
  ForEach<AVec<'c'>>::Do<AddE>(s);
  EXPECT_EQ(s, static_cast<int>('a' + 'b' + 'c'));

  s = 0;
  ForEach<EVec<int, 1, 2, 3>>::Do<StaticAddE>(s);
  EXPECT_EQ(s, 6);

  s = 0;
  ForEach<EVec<int, 2, 4>>::Do([&]<auto e>() { s += static_cast<int>(e); });
  EXPECT_EQ(s, 6);

  s = 0;
  ForEach<AVec<2, 4>>::Do([&]<auto e>() { s += static_cast<int>(e); });
  EXPECT_EQ(s, 6);

  s = 0;
  ForEach<EVec<int>>::Do([&](int e) { s += e; });
  ForEach<AVec<>>::Do([&](auto e) { s += static_cast<int>(e); });
  EXPECT_EQ(s, 0);

  s = 0;
  ForEach<const EVec<int, 1, 2>>::Do([&](int e) { s += e; });
  EXPECT_EQ(s, 3);

  s = 0;
  ForEach<const AVec<1, 2>>::Do([&](auto e) { s += static_cast<int>(e); });
  EXPECT_EQ(s, 3);

  s = 0;
  ext::Loop::fast::ForEach<EVec<int, 1, 2, 3>>::Do([&](int e) { s += e; });
  EXPECT_EQ(s, 6);

  s = 0;
  ext::Loop::fast::ForEach<const EVec<int, 1, 2>>::Do([&](int e) { s += e; });
  EXPECT_EQ(s, 3);

  s = 0;
  ForEach<ext::EL::List<int, 1, 2, 3>>::Do([&](int e) { s += e; });
  EXPECT_EQ(s, 6);

  s = 0;
  ForEach<ext::AL::List<1, 2, 3>>::Do(
      [&](auto e) { s += static_cast<int>(e); });
  EXPECT_EQ(s, 6);
}

TEST(LoopForEach, TypeList) {
  EXPECT_EQ(sum_tl(),
            static_cast<int>(sizeof(char) + sizeof(int) + sizeof(short)));
  EXPECT_EQ(sum_tl_obj(),
            static_cast<int>(sizeof(char) + sizeof(int) + sizeof(short)));

  int s = 0;
  ForEach<Vec<>>::Do<AddSizeof>(s);
  ForEach<Vec<>>::Do([&]<class T>() { s += static_cast<int>(sizeof(T)); });
  EXPECT_EQ(s, 0);

  s = 0;
  ForEach<const Vec<char, int>>::Do<AddSizeof>(s);
  EXPECT_EQ(s, static_cast<int>(sizeof(char) + sizeof(int)));

  s = 0;
  ForEach<ext::TL::List<char, int>>::Do<AddSizeof>(s);
  EXPECT_EQ(s, static_cast<int>(sizeof(char) + sizeof(int)));

  s = 0;
  ForEach<Vec<char, int>>::Do<StaticAddSizeof>(s);
  EXPECT_EQ(s, static_cast<int>(sizeof(char) + sizeof(int)));

  s = 0;
  ext::Loop::fast::ForEach<Vec<int, short>>::Do<AddSizeof>(s);
  EXPECT_EQ(s, static_cast<int>(sizeof(int) + sizeof(short)));

  s = 0;
  ext::Loop::fast::ForEach<const volatile Vec<int, short>>::Do<AddSizeof>(s);
  EXPECT_EQ(s, static_cast<int>(sizeof(int) + sizeof(short)));
}

TEST(LoopForEach, ExtraArgsAreNotMoved) {
  int n = 0;
  ForEach<EVec<int, 1, 2, 3>>::Do(
      [&](int, std::string s) { n += static_cast<int>(s.size()); },
      std::string("hi"));
  EXPECT_EQ(n, 6);

  n = 0;
  ForEach<AVec<1, 2>>::Do(
      [&](auto, std::string s) { n += static_cast<int>(s.size()); },
      std::string("hi"));
  EXPECT_EQ(n, 4);

  std::string label = "ab";
  n = 0;
  ForEach<Vec<int, char>>::Do(
      [&]<class T>(std::string& s) {
        s.push_back('x');
        n += static_cast<int>(s.size() + sizeof(T));
      },
      label);
  EXPECT_EQ(label, "abxx");
}

TEST(LoopFor, CallFormChosenPerElement) {
  int s = 0;
  For<FromI{0}, ToI{4}>::Do(EvenByTemplate{&s});
  EXPECT_EQ(s, 0 + 1 + 20 + 3);

  s = 0;
  ForEach<AVec<0, 1, 2, 3>>::Do(EvenByTemplate{&s});
  EXPECT_EQ(s, 0 + 1 + 20 + 3);

  s = 0;
  For<FromI{0}, ToI{4}>::Do<StaticIfEven>(s);
  EXPECT_EQ(s, 0 + 1 + 20 + 3);
}

TEST(LoopFor, LongLoops) {
  EXPECT_EQ(sum_long_for(), 2499LL * 2500 / 2);
  EXPECT_EQ(sum_long_tl(), 2499LL * 2500 / 2);

  int k = 0;
  bool inOrder = true;
  ext::Loop::fast::For<FromI{0}, ToI{longSize}>::Do([&](int i) {
    inOrder = inOrder && i == k;
    ++k;
  });
  EXPECT_TRUE(inOrder);
  EXPECT_EQ(k, longSize);

  long long s = 0;
  ForEach<ext::EL::MakeList0<int, longSize>>::Do([&]<auto e>() { s += e; });
  EXPECT_EQ(s, 2499LL * 2500 / 2);
}
