#include "Lists/TypeName.h"

#include <gtest/gtest.h>
#include <string>
#include <string_view>

using ext::TypeName::brief;
using ext::TypeName::full;
using ext::Values::StringLiteral;

namespace type_name_tests {

struct Foo {};

template<class T>
struct Vec {};

template<ext::Values::StringLiteral S>
struct Holder {};

template<class T>
struct Wrap {};

template<int N>
struct MyStringLiteral {};

template<int depth>
struct Nested {
  using type = Wrap<typename Nested<depth - 1>::type>;
};

template<>
struct Nested<0> {
  using type = int;
};

namespace ns {
struct Bar {};
template<class T>
struct Outer {};
} // namespace ns

} // namespace type_name_tests

using type_name_tests::Foo;
using type_name_tests::Holder;
using type_name_tests::MyStringLiteral;
using type_name_tests::Vec;
using type_name_tests::Wrap;
namespace ns = type_name_tests::ns;

namespace {

constexpr bool isIntArray5(std::string_view s) noexcept {
  return s == "int [5]" || s == "int[5]";
}

constexpr bool isConstIntRef(std::string_view s) noexcept {
  return s == "const int&" || s == "const int &";
}

constexpr bool isIntPtr(std::string_view s) noexcept {
  return s == "int*" || s == "int *";
}

constexpr bool isVoidFn(std::string_view s) noexcept {
  return s == "void()" || s == "void ()";
}

} // namespace

TEST(TypeName, FullPrimitivesAndUserTypes) {
  static_assert(full<int>().view() == "int");
  static_assert(full<Foo>().view() == "type_name_tests::Foo");
  static_assert(full<ns::Bar>().view() == "type_name_tests::ns::Bar");
  static_assert(full<Vec<int>>().view() == "type_name_tests::Vec<int>");
  static_assert(full<ns::Outer<ns::Bar>>().view() ==
                "type_name_tests::ns::Outer<type_name_tests::ns::Bar>");
  static_assert(full<ext::Values::StringLiteral<4>>().view() ==
                "ext::Values::StringLiteral<4>");

  EXPECT_EQ(full<int>().view(), "int");
  EXPECT_EQ(full<Foo>().view(), "type_name_tests::Foo");
  EXPECT_EQ(full<ns::Bar>().view(), "type_name_tests::ns::Bar");
  EXPECT_EQ(full<Vec<int>>().view(), "type_name_tests::Vec<int>");
  EXPECT_EQ(full<ns::Outer<ns::Bar>>().view(),
            "type_name_tests::ns::Outer<type_name_tests::ns::Bar>");
  EXPECT_EQ(full<ext::Values::StringLiteral<4>>().view(),
            "ext::Values::StringLiteral<4>");
  EXPECT_TRUE(full<int>().isCorrect());
}

TEST(TypeName, FullSpacingAndStd) {
  EXPECT_TRUE(isIntArray5(full<int[5]>().view()));
  EXPECT_TRUE(isConstIntRef(full<const int&>().view()));
  EXPECT_TRUE(isIntPtr(full<int*>().view()));
  EXPECT_TRUE(isVoidFn(full<void()>().view()));

  const auto name = full<std::string>();
  const auto v = name.view();
  EXPECT_TRUE(v == "std::string" ||
              (v.find("basic_string") != std::string_view::npos &&
               v.back() == '>'))
      << v;
}

TEST(TypeName, BriefStripsNamespaces) {
  static_assert(brief<int>().view() == "int");
  static_assert(brief<Foo>().view() == "Foo");
  static_assert(brief<ns::Bar>().view() == "Bar");
  static_assert(brief<Vec<int>>().view() == "Vec<int>");
  static_assert(brief<ns::Outer<ns::Bar>>().view() == "Outer<Bar>");
  static_assert(brief<ext::Values::StringLiteral<4>>().view() ==
                "StringLiteral<4>");

  EXPECT_EQ(brief<int>().view(), "int");
  EXPECT_EQ(brief<Foo>().view(), "Foo");
  EXPECT_EQ(brief<ns::Bar>().view(), "Bar");
  EXPECT_EQ(brief<Vec<int>>().view(), "Vec<int>");
  EXPECT_EQ(brief<ns::Outer<ns::Bar>>().view(), "Outer<Bar>");
  EXPECT_EQ(brief<ext::Values::StringLiteral<4>>().view(), "StringLiteral<4>");
  EXPECT_EQ(brief<int>().view().size(), 3u) << "must not drop the last char";
}

TEST(TypeName, BriefKeepsTheClassOfAMemberPointer) {
  static_assert(brief<int ns::Bar::*>().view() == "int Bar::*");
  static_assert(brief<void (ns::Bar::*)(int) const>().view() ==
                "void (Bar::*)(int) const");
  static_assert(brief<ns::Outer<int ns::Bar::*>>().view() ==
                "Outer<int Bar::*>");
}

TEST(TypeName, BriefStripsDeeplyNestedNamespaces) {
  using Deep = type_name_tests::Nested<100>::type;
  constexpr auto name = brief<Deep>();
  static_assert(name.view().find("type_name_tests") ==
                std::string_view::npos);
  static_assert(name.view().starts_with("Wrap<Wrap<"));
  static_assert(name.view().find("Wrap<int>") != std::string_view::npos);
  EXPECT_EQ(name.view().find("type_name_tests"), std::string_view::npos)
      << name.view();
}

TEST(TypeName, BriefStdString) {
  const auto name = brief<std::string>();
  const auto v = name.view();
  EXPECT_EQ(v.find("::"), std::string_view::npos);
  EXPECT_TRUE(v == "string" ||
              (v.find("basic_string") != std::string_view::npos &&
               v.back() == '>'))
      << "must not drop the last char: " << v;
}

TEST(TypeName, BriefStringLiteralValues) {
  static_assert(brief<Holder<"abc">>().view() == "Holder<\"abc\">");
  static_assert(brief<Holder<"abc::def">>().view() == "Holder<\"abc::def\">");
  static_assert(brief<Holder<"a}b">>().view() == "Holder<\"a}b\">");
  static_assert(brief<Holder<"a\"b">>().view() == "Holder<\"a\\\"b\">");
  static_assert(brief<Holder<"">>().view() == "Holder<\"\">");

  EXPECT_EQ(brief<Holder<"abc">>().view(), "Holder<\"abc\">");
  EXPECT_EQ(brief<Holder<"abc::def">>().view(), "Holder<\"abc::def\">");
  EXPECT_EQ(brief<Holder<"a}b">>().view(), "Holder<\"a}b\">");
  EXPECT_EQ(brief<Holder<"a\"b">>().view(), "Holder<\"a\\\"b\">");
  EXPECT_EQ(brief<Holder<"">>().view(), "Holder<\"\">");

  const auto wrapped = brief<Wrap<Holder<"x::y">>>();
  EXPECT_NE(wrapped.view().find("Wrap<Holder<\"x::y\">"),
            std::string_view::npos);
  EXPECT_EQ(wrapped.view().find("StringLiteral"), std::string_view::npos);
}

TEST(TypeName, BriefDoesNotRewriteMyStringLiteral) {
  static_assert(brief<MyStringLiteral<4>>().view() == "MyStringLiteral<4>");
  EXPECT_EQ(brief<MyStringLiteral<4>>().view(), "MyStringLiteral<4>");
}

TEST(TypeName, ResultsCompareAsStringLiterals) {
  static_assert(full<int>() == "int");
  static_assert("int" == full<int>());
  static_assert(full<int>().isCorrect());
  static_assert(brief<Vec<int>>() == "Vec<int>");
  static_assert(brief<Vec<int>>() != "Vec<long>");
  static_assert(brief<Vec<int>>().isCorrect());
  static_assert(brief<Holder<"abc">>() == brief<Holder<"abc">>());
  static_assert(full<Foo>() == StringLiteral{"type_name_tests::Foo"});
}

TEST(TypeName, ExtractPrettyType) {
  using ext::TypeName::detail::extract_pretty_type;

  EXPECT_EQ(extract_pretty_type(""), "");
  EXPECT_EQ(extract_pretty_type("no type marker"), "no type marker");

#if defined(_MSC_VER) && !defined(__clang__)
  EXPECT_EQ(extract_pretty_type(
                "auto __cdecl ext::TypeName::full<int>(void) noexcept"),
            "int");
  EXPECT_EQ(extract_pretty_type(
                "auto __cdecl ns::full<Vec<int>>(void) noexcept"),
            "Vec<int>");
  EXPECT_EQ(extract_pretty_type("auto __cdecl ns::full<int>(void)"), "int");
#else
  EXPECT_EQ(extract_pretty_type(
                "constexpr auto ext::TypeName::full() [with T = int]"),
            "int");
  EXPECT_EQ(extract_pretty_type("auto ext::TypeName::full() [T = Vec<int>]"),
            "Vec<int>");
  EXPECT_EQ(extract_pretty_type("auto foo() [T = int [5]]"), "int [5]");
  EXPECT_EQ(extract_pretty_type("auto foo() [with T = ns::Bar]"), "ns::Bar");
  EXPECT_EQ(extract_pretty_type("auto foo() [T = Foo"), "Foo");
#endif
}

TEST(TypeName, StripNS) {
  using ext::TypeName::detail::stripNS;

  EXPECT_EQ(stripNS(StringLiteral{"int"}).view(), "int");
  EXPECT_EQ(stripNS(StringLiteral{"ns::Bar"}).view(), "Bar");
  EXPECT_EQ(stripNS(StringLiteral{"a::b::c"}).view(), "c");
  EXPECT_EQ(stripNS(StringLiteral{"ns::Outer<ns::Bar>"}).view(), "Outer<Bar>");
  EXPECT_EQ(stripNS(StringLiteral{"Holder<\"abc::def\">"}).view(),
            "Holder<\"abc::def\">");
  EXPECT_EQ(stripNS(StringLiteral{"ns::Holder<\"abc::def\">"}).view(),
            "Holder<\"abc::def\">");
  EXPECT_EQ(stripNS(StringLiteral{"Holder<\"a\\\"b\">"}).view(),
            "Holder<\"a\\\"b\">");
  EXPECT_EQ(stripNS(StringLiteral{"ext::Values::StringLiteral<4>"}).view(),
            "StringLiteral<4>");
}

TEST(TypeName, ReplaceStringLiterals) {
  using ext::TypeName::detail::replace_string_literals;

  EXPECT_EQ(replace_string_literals(StringLiteral{"int"}).view(), "int");
  EXPECT_EQ(replace_string_literals(StringLiteral{"StringLiteral<4>"}).view(),
            "StringLiteral<4>");
  EXPECT_EQ(replace_string_literals(
                StringLiteral{"Holder<StringLiteral<4>{\"abc\"}>"})
                .view(),
            "Holder<\"abc\">");
  EXPECT_EQ(replace_string_literals(
                StringLiteral{"Holder<StringLiteral<9>{\"abc::def\"}>"})
                .view(),
            "Holder<\"abc::def\">");
  EXPECT_EQ(replace_string_literals(
                StringLiteral{"Holder<StringLiteral<4>{\"a}b\"}>"})
                .view(),
            "Holder<\"a}b\">");
  EXPECT_EQ(replace_string_literals(
                StringLiteral{"Holder<StringLiteral<4>{\"a\\\"b\"}>"})
                .view(),
            "Holder<\"a\\\"b\">");
  EXPECT_EQ(replace_string_literals(StringLiteral{"MyStringLiteral<4>"}).view(),
            "MyStringLiteral<4>");
}
