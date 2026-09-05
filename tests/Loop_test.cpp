#include "Lists/Loop.h"

#include <gtest/gtest.h>
#include <string>
#include <type_traits>

using ext::Loop::For;
using ext::Loop::ForEach;
using ext::Loop::FromCh;
using ext::Loop::FromI;
using ext::Loop::FromSz;
using ext::Loop::FromUI;
using ext::Loop::StepI;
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

constexpr int sum_for_typepos() {
  int s = 0;
  For<FromI{1}, ToI{4}>::Do([&]<auto i>() { s += static_cast<int>(i); });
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

} // namespace

TEST(LoopFor, ClassTemplateAndObject) {
  EXPECT_EQ(sum_for(), 6);
  EXPECT_EQ(sum_for_tmpl(), 6);
  EXPECT_EQ(sum_for_typepos(), 6);

  int s = 0;
  ext::Loop::fast::For<FromI{0}, ToI{4}>::Do([&](int i) { s += i; });
  EXPECT_EQ(s, 6);

  s = 0;
  For<FromI{5}, ToI{1}, StepI{-1}>::Do([&](int i) { s += i; });
  EXPECT_EQ(s, 14);

  s = 0;
  For<FromI{3}, ToI{3}>::Do([&](int i) { s += i; });
  EXPECT_EQ(s, 0);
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
  For<FromCh{0}, ToCh{3}>::Do([&](auto c) { s += static_cast<int>(c); });
  EXPECT_EQ(s, 3);

  s = 0;
  For<FromUI{0}, ToUI{4}>::Do([&](auto i) { s += static_cast<int>(i); });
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
}
