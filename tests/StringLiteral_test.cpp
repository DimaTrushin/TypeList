#include "Lists/StringLiteral.h"

#include <charconv>
#include <cstdint>
#include <gtest/gtest.h>
#include <limits>
#include <sstream>
#include <string>
#include <string_view>
#include <system_error>
#include <type_traits>

using ext::Values::Int_t;
using ext::Values::isStringLiteral;
using ext::Values::isStringLiteral_t;
using ext::Values::isStringLiteral_u;
using ext::Values::isStringLiteral_w;
using ext::Values::Str_t;
using ext::Values::str_v;
using ext::Values::StringLiteral;
using ext::Values::ToStringLiteral;
using ext::Values::toStringLiteral;
using ext::Values::ToStringLiteral_t;
using ext::Values::ToStringLiteral_u;
using ext::Values::detail::to_string;

TEST(StringLiteral, SizeAndView) {
  constexpr StringLiteral empty = "";
  EXPECT_EQ(empty.size(), 0u);
  EXPECT_EQ(empty.capacity(), 1u);
  EXPECT_EQ(empty.view(), std::string_view{});
  EXPECT_TRUE(empty.isCorrect());

  constexpr StringLiteral abc = "abc";
  EXPECT_EQ(abc.size(), 3u);
  EXPECT_EQ(abc.capacity(), 4u);
  EXPECT_EQ(abc.view(), std::string_view{"abc"});
  EXPECT_TRUE(abc.isCorrect());
  EXPECT_FALSE((std::is_default_constructible_v<StringLiteral<4>>));
}

TEST(StringLiteral, IndexFrontBack) {
  constexpr StringLiteral abc = "abc";
  constexpr char a0 = abc[0];
  constexpr char a2 = abc[2];
  static_assert(a0 == 'a');
  static_assert(a2 == 'c');
  EXPECT_EQ(abc[0], 'a');
  EXPECT_EQ(abc[2], 'c');
  EXPECT_EQ(abc.front(), 'a');
  EXPECT_EQ(abc.back(), 'c');

  constexpr auto pre = abc.front<2>();
  EXPECT_EQ(pre.view(), std::string_view{"ab"});
  constexpr auto suf = abc.back<2>();
  EXPECT_EQ(suf.view(), std::string_view{"bc"});
  constexpr auto clamped = abc.front<10>();
  EXPECT_EQ(clamped.view(), std::string_view{"abc"});
  constexpr auto back_clamped = abc.back<10>();
  EXPECT_EQ(back_clamped.view(), std::string_view{"abc"});
}

TEST(StringLiteral, Pop) {
  constexpr StringLiteral abc = "abc";
  EXPECT_EQ(abc.pop_front().view(), std::string_view{"bc"});
  EXPECT_EQ(abc.pop_back().view(), std::string_view{"ab"});
  EXPECT_EQ(abc.pop_front<2>().view(), std::string_view{"c"});
  EXPECT_EQ(abc.pop_back<2>().view(), std::string_view{"a"});

  constexpr StringLiteral empty = "";
  EXPECT_EQ(empty.pop_front<1>().view(), std::string_view{});
  EXPECT_EQ(empty.pop_back<5>().view(), std::string_view{});
  EXPECT_EQ(abc.pop_front<10>().view(), std::string_view{});
  EXPECT_EQ(abc.pop_back<10>().view(), std::string_view{});
}

TEST(StringLiteral, ConcatAndCompare) {
  constexpr StringLiteral a = "ab";
  constexpr StringLiteral b = "cd";
  constexpr StringLiteral empty = "";
  EXPECT_EQ((a + b).view(), std::string_view{"abcd"});
  EXPECT_EQ((a + "cd").view(), std::string_view{"abcd"});
  EXPECT_EQ(("ab" + b).view(), std::string_view{"abcd"});
  EXPECT_EQ((empty + a).view(), std::string_view{"ab"});
  EXPECT_EQ((a + empty).view(), std::string_view{"ab"});

  EXPECT_TRUE(a == StringLiteral{"ab"});
  EXPECT_TRUE(a == "ab");
  EXPECT_TRUE("ab" == a);
  EXPECT_FALSE(a == b);
  EXPECT_FALSE(a == "abc");
  EXPECT_TRUE(a != b);
  EXPECT_TRUE(a != "a");
  EXPECT_TRUE(empty == "");
  EXPECT_TRUE(empty != a);
}

namespace {
struct TwoStrings {
  StringLiteral<3> first{"xy"};
  StringLiteral<3> second{"ab"};
};

template<StringLiteral str>
struct ComparedInClass {
  static constexpr bool value = str == "ab" && "ab" == str && str == str &&
                                str != "ac" && str.isCorrect();
};

template<StringLiteral str>
constexpr bool comparedWithTemporary() {
  return str == StringLiteral{"ab"} && StringLiteral{"ab"} == str;
}

template<StringLiteral left, StringLiteral right>
constexpr bool sameStrings = left == right;

consteval bool constevalParam(StringLiteral<3> str) {
  return str == "ab" && "ab" == str && str.isCorrect();
}

constexpr bool constexprParam(StringLiteral<3> str) {
  return str == "ab" && str != "ac" && str.isCorrect();
}

constexpr bool modifiedLocal() {
  StringLiteral<3> str{"zz"};
  str.data[0] = 'a';
  str.data[1] = 'b';
  return str == "ab" && str.isCorrect();
}
} // namespace

TEST(StringLiteral, CompareTemporariesAtCompileTime) {
  static_assert(StringLiteral{"ab"} == "ab");
  static_assert("ab" == StringLiteral{"ab"});
  static_assert(StringLiteral{"ab"} == StringLiteral{"ab"});
  static_assert(StringLiteral{"ab"} != "ac");
  static_assert("ac" != StringLiteral{"ab"});
  static_assert(StringLiteral{"ab"} != StringLiteral{"abc"});
  static_assert(StringLiteral{""} == "");
  static_assert(StringLiteral{"ab"}.isCorrect());
  static_assert(!StringLiteral{"a\0b"}.isCorrect());
  static_assert(TwoStrings{}.second == "ab");
  static_assert(TwoStrings{}.second.isCorrect());
  static_assert((StringLiteral{"a"} + "b") == "ab");
  static_assert(toStringLiteral<42>() == "42");
  static_assert(ToStringLiteral<-7> == "-7");

  constexpr StringLiteral ab = "ab";
  static_assert(ab == StringLiteral{"ab"});
  static_assert(StringLiteral{"ab"} == ab);
  static_assert(ab.pop_front() == "b");
  static_assert(ab.map([](char c) { return c; }) == "ab");

  static_assert(ComparedInClass<"ab">::value);
  static_assert(comparedWithTemporary<"ab">());
  static_assert(sameStrings<"ab", "ab">);
  static_assert(!sameStrings<"ab", "ac">);
  static_assert(constevalParam("ab"));
  static_assert(constexprParam("ab"));
  static_assert(constexprParam(ab));
  static_assert(modifiedLocal());
  static_assert(std::bool_constant<StringLiteral{"ab"} == "ab">::value);
}

TEST(StringLiteral, Map) {
  constexpr auto up = StringLiteral{"abc"}.map([](char c) { return c + 1; });
  EXPECT_EQ(up.view(), std::string_view{"bcd"});
  constexpr auto empty_map =
      StringLiteral{""}.map([](char c) { return c + 1; });
  EXPECT_EQ(empty_map.size(), 0u);
}

TEST(StringLiteral, IdentityAndWrapper) {
  constexpr StringLiteral hello = "hello";
  EXPECT_TRUE((isStringLiteral<hello>));
  EXPECT_TRUE((isStringLiteral_t<hello>::value));
  EXPECT_FALSE((isStringLiteral<42>));
  EXPECT_TRUE((isStringLiteral_u<Str_t<"hi">>));
  EXPECT_TRUE((isStringLiteral_w<Str_t<"hi">>::value));
  EXPECT_EQ((str_v<"xy">()).view(), std::string_view{"xy"});
}

namespace {
template<auto val>
constexpr bool isPrintable = requires { toStringLiteral<val>(); };
} // namespace

TEST(StringLiteral, ToStringLiteralRefusesUnprintableFloat) {
  static_assert(isPrintable<1.0>);
  static_assert(isPrintable<1.0f>);
  static_assert(isPrintable<1.0L> == (sizeof(long double) == sizeof(double)));
}

TEST(StringLiteral, ToStringLiteralPrintsAsciiWideChars) {
  EXPECT_EQ((toStringLiteral<L'A'>().view()), std::string_view{"A"});
  EXPECT_EQ((toStringLiteral<u8'A'>().view()), std::string_view{"A"});
  EXPECT_EQ((toStringLiteral<u'A'>().view()), std::string_view{"A"});
  EXPECT_EQ((toStringLiteral<U'A'>().view()), std::string_view{"A"});
  static_assert(!isPrintable<U'é'>);
  static_assert(!isPrintable<u'é'>);
  static_assert(!isPrintable<static_cast<char8_t>(0xc3)>);
  static_assert(!isPrintable<static_cast<wchar_t>(-1)>);
  static_assert(isPrintable<static_cast<signed char>(-1)>);
}

TEST(StringLiteral, ToStringLiteralBuiltins) {
  EXPECT_EQ((toStringLiteral<0>().view()), std::string_view{"0"});
  EXPECT_EQ((toStringLiteral<-1>().view()), std::string_view{"-1"});
  EXPECT_EQ((toStringLiteral<true>().view()), std::string_view{"true"});
  EXPECT_EQ((toStringLiteral<false>().view()), std::string_view{"false"});
  EXPECT_EQ((toStringLiteral<'A'>().view()), std::string_view{"A"});
  EXPECT_EQ(
      (toStringLiteral<std::numeric_limits<std::int64_t>::min()>().view()),
      std::string_view{"-9223372036854775808"});
  EXPECT_EQ(
      (toStringLiteral<std::numeric_limits<std::uint64_t>::max()>().view()),
      std::string_view{"18446744073709551615"});

  EXPECT_EQ((toStringLiteral<123.456>().view()), std::string_view{"123.456"});
  EXPECT_EQ((toStringLiteral<0.0001>().view()), std::string_view{"0.0001"});
  EXPECT_EQ((toStringLiteral<-123.456>().view()), std::string_view{"-123.456"});
  EXPECT_EQ((toStringLiteral<1.0>().view()), std::string_view{"1"});

  EXPECT_EQ(to_string(0.999999999999999).view(), std::string_view{"1"});
  EXPECT_EQ(to_string(9.999999999999999).view(), std::string_view{"10"});
  EXPECT_EQ(to_string(0.999999f).view(), std::string_view{"1"});
  EXPECT_EQ(to_string(9.999999f).view(), std::string_view{"10"});

  EXPECT_EQ((toStringLiteral<1e20>().view()), std::string_view{"1e+20"});
  EXPECT_EQ((toStringLiteral<1e-20>().view()), std::string_view{"1e-20"});
  EXPECT_EQ(to_string(-0.0).view(), std::string_view{"-0"});
  EXPECT_EQ(to_string(std::numeric_limits<double>::infinity()).view(),
            std::string_view{"inf"});
  EXPECT_EQ(to_string(-std::numeric_limits<double>::infinity()).view(),
            std::string_view{"-inf"});
  EXPECT_EQ(to_string(std::numeric_limits<double>::quiet_NaN()).view(),
            std::string_view{"nan"});
  EXPECT_EQ(to_string(std::numeric_limits<float>::infinity()).view(),
            std::string_view{"inf"});
  EXPECT_EQ(to_string(std::numeric_limits<float>::quiet_NaN()).view(),
            std::string_view{"nan"});
}

TEST(StringLiteral, ToStringLiteralWrappersAndIdentity) {
  constexpr StringLiteral hi = "hi";
  EXPECT_EQ((toStringLiteral<hi>().view()), std::string_view{"hi"});
  EXPECT_EQ((ToStringLiteral_t<42>::value.view()), std::string_view{"42"});
  EXPECT_EQ((ToStringLiteral<42>.view()), std::string_view{"42"});
  EXPECT_EQ((ToStringLiteral_u<Str_t<"ab">>.view()), std::string_view{"ab"});
}

TEST(StringLiteral, Stream) {
  std::ostringstream os;
  os << StringLiteral{"xyz"};
  EXPECT_EQ(os.str(), "xyz");
}

TEST(StringLiteral, AllLength6DecimalStringsRoundTrip) {
  static constexpr std::string_view alphabet = "0123456789.+-";
  constexpr int A = static_cast<int>(alphabet.size());
  constexpr int L = 6;
  int total = 1;
  for (int i = 0; i < L; ++i)
    total *= A;

  int parsed = 0;
  int mismatches = 0;
  for (int n = 0; n < total; ++n) {
    char s[L];
    int x = n;
    for (int i = 0; i < L; ++i) {
      s[i] = alphabet[x % A];
      x /= A;
    }

    double v = 0;
    auto r = std::from_chars(s, s + L, v);
    if (r.ec != std::errc{} || r.ptr != s + L)
      continue;
    ++parsed;

    auto out = to_string(v);
    double back = 0;
    auto r2 =
        std::from_chars(out.data.data(), out.data.data() + out.size, back);
    if (r2.ec != std::errc{} || back != v) {
      ADD_FAILURE() << "in=[" << std::string_view(s, L) << "] v=" << v
                    << " out=[" << out.view() << "] back=" << back;
      if (++mismatches >= 20)
        break;
    }
  }
  EXPECT_EQ(mismatches, 0);
  EXPECT_GT(parsed, 1000);
}
