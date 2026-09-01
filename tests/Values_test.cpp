#include "Lists/LContainers.h"
#include "Lists/Values.h"

#include <gtest/gtest.h>
#include <type_traits>

using namespace ext::Values;

namespace {

struct Empty {};

struct OnlyType {
  using type = int;
};

struct OnlyValue {
  static constexpr int value = 3;
};

struct MismatchedValue {
  using value_type = int;
  static constexpr long value = 1;
};

struct WrapAL {
  template<auto... Es>
  using type = ext::AL::List<Es...>;
};

struct WrapEL {
  template<class T, T... Es>
  using type = ext::EL::List<T, Es...>;
};

struct WrapTL {
  template<class... Ts>
  using type = ext::TL::List<Ts...>;
};

} // namespace

TEST(isOfType, MatchesValueTypeAgainstT) {
  EXPECT_TRUE((isOfType<5, int>));
  EXPECT_TRUE((isOfType<5, const int>));
  EXPECT_FALSE((isOfType<5, long>));
  EXPECT_TRUE((isOfType<true, bool>));
  EXPECT_TRUE((isOfType_t<5L, long>::value));
  EXPECT_TRUE((isOfType_u<Int_t<5>, Type_t<int>>));
  EXPECT_FALSE((isOfType_u<Int_t<5>, Type_t<long>>));
}

TEST(ForgetT, YieldsVoidAndZero) {
  EXPECT_TRUE((std::is_same_v<ForgetT<int>, void>));
  EXPECT_TRUE((std::is_same_v<ForgetT<int, double, Empty>, void>));
  EXPECT_EQ((ForgetT_v<int>), 0);
  EXPECT_EQ((ForgetT_v<int, Empty>), 0);
  EXPECT_TRUE((std::is_same_v<ForgetT_u<Type_t<int>>, void>));
  EXPECT_TRUE((std::is_base_of_v<Int_t<0>, ForgetT_t<char>>));
}

TEST(hasType, DetectsNestedTypeMember) {
  EXPECT_TRUE((hasType<Type_t<int>>));
  EXPECT_TRUE((hasType<OnlyType>));
  EXPECT_FALSE((hasType<int>));
  EXPECT_FALSE((hasType<Empty>));
  EXPECT_FALSE((hasType<Int_t<1>>));
  EXPECT_TRUE((hasType_u<Type_t<Type_t<int>>>));
  EXPECT_FALSE((hasType_u<Type_t<int>>));
}

TEST(hasListTemplateType, DetectsALELAndTLNestedTemplates) {
  EXPECT_TRUE((hasListTemplateType<WrapAL>));
  EXPECT_TRUE((hasListTemplateType<WrapEL>));
  EXPECT_TRUE((hasListTemplateType<WrapTL>));
  EXPECT_FALSE((hasListTemplateType<OnlyType>));
  EXPECT_FALSE((hasListTemplateType<Empty>));
  EXPECT_FALSE((hasListTemplateType<int>));
  EXPECT_TRUE((hasListTemplateType_u<Type_t<WrapAL>>));
  EXPECT_FALSE((hasListTemplateType_u<Type_t<OnlyType>>));
}

TEST(hasValue, DetectsStaticValueMember) {
  EXPECT_TRUE((hasValue<Int_t<1>>));
  EXPECT_TRUE((hasValue<OnlyValue>));
  EXPECT_TRUE((hasValue<MismatchedValue>));
  EXPECT_FALSE((hasValue<Type_t<int>>));
  EXPECT_FALSE((hasValue<Empty>));
  EXPECT_FALSE((hasValue<int>));
  EXPECT_TRUE((hasValue_u<Type_t<Int_t<1>>>));
  EXPECT_FALSE((hasValue_u<Type_t<int>>));
}

TEST(hasValueOfType, ChecksValuePresenceAndType) {
  EXPECT_TRUE((hasValueOfType<Int_t<1>, int>));
  EXPECT_FALSE((hasValueOfType<Int_t<1>, long>));
  EXPECT_TRUE((hasValueOfType<OnlyValue, int>));
  EXPECT_FALSE((hasValueOfType<OnlyValue, long>));
  EXPECT_TRUE((hasValueOfType<MismatchedValue, long>));
  EXPECT_FALSE((hasValueOfType<MismatchedValue, int>));
  EXPECT_FALSE((hasValueOfType<Type_t<int>, int>));
  EXPECT_TRUE((hasValueOfType_u<Type_t<Int_t<1>>, Type_t<int>>));
  EXPECT_FALSE((hasValueOfType_u<Type_t<Int_t<1>>, Type_t<long>>));
}

TEST(isValue, RequiresValueAndMatchingValueType) {
  EXPECT_TRUE((isValue<Int_t<1>>));
  EXPECT_TRUE((isValue<Bool_t<false>>));
  EXPECT_TRUE((isValue<Float_t<1.5f>>));
  EXPECT_FALSE((isValue<OnlyValue>));
  EXPECT_FALSE((isValue<MismatchedValue>));
  EXPECT_FALSE((isValue<Type_t<int>>));
  EXPECT_FALSE((isValue<int>));
  EXPECT_TRUE((isValue_u<Type_t<Int_t<1>>>));
  EXPECT_FALSE((isValue_u<Type_t<int>>));
}

TEST(isValueOfType, RequiresIsValueAndMatchingValueType) {
  EXPECT_TRUE((isInt<Int_t<1>>));
  EXPECT_FALSE((isInt<Long_t<1>>));
  EXPECT_FALSE((isInt<int>));
  EXPECT_FALSE((isInt<Type_t<int>>));
  EXPECT_FALSE((isInt<OnlyValue>));
  EXPECT_FALSE((isInt<MismatchedValue>));
}

TEST(isBool, MatchesBoolWrappersOnly) {
  EXPECT_TRUE((isBool<Bool_t<true>>));
  EXPECT_TRUE((isBool_u<Type_t<Bool_t<false>>>));
  EXPECT_FALSE((isBool<Int_t<1>>));
  EXPECT_FALSE((isBool<bool>));
}

TEST(isChar, MatchesCharWrappersOnly) {
  EXPECT_TRUE((isChar<Char_t<'a'>>));
  EXPECT_TRUE((isChar_u<Type_t<Char_t<'z'>>>));
  EXPECT_FALSE((isChar<UChar_t<1>>));
  EXPECT_FALSE((isChar<char>));
}

TEST(isUChar, MatchesUnsignedCharWrappersOnly) {
  EXPECT_TRUE((isUChar<UChar_t<1>>));
  EXPECT_TRUE((isUChar_u<Type_t<UChar_t<2>>>));
  EXPECT_FALSE((isUChar<Char_t<1>>));
}

TEST(isShort, MatchesShortWrappersOnly) {
  EXPECT_TRUE((isShort<Short_t<1>>));
  EXPECT_TRUE((isShort_u<Type_t<Short_t<2>>>));
  EXPECT_FALSE((isShort<Int_t<1>>));
}

TEST(isUShort, MatchesUnsignedShortWrappersOnly) {
  EXPECT_TRUE((isUShort<UShort_t<1>>));
  EXPECT_TRUE((isUShort_u<Type_t<UShort_t<2>>>));
  EXPECT_FALSE((isUShort<Short_t<1>>));
}

TEST(isInt, MatchesIntWrappersOnly) {
  EXPECT_TRUE((isInt<Int_t<1>>));
  EXPECT_TRUE((isInt_u<Type_t<Int_t<1>>>));
  EXPECT_FALSE((isInt<UInt_t<1>>));
}

TEST(isUInt, MatchesUnsignedIntWrappersOnly) {
  EXPECT_TRUE((isUInt<UInt_t<1>>));
  EXPECT_TRUE((isUInt_u<Type_t<UInt_t<1>>>));
  EXPECT_FALSE((isUInt<Int_t<1>>));
}

TEST(isLong, MatchesLongWrappersOnly) {
  EXPECT_TRUE((isLong<Long_t<1>>));
  EXPECT_TRUE((isLong_u<Type_t<Long_t<1>>>));
  EXPECT_FALSE((isLong<Int_t<1>>));
  EXPECT_FALSE((isLong<LongLong_t<1>>));
  EXPECT_FALSE((isLong<Type_t<long>>));
}

TEST(isULong, MatchesUnsignedLongWrappersOnly) {
  EXPECT_TRUE((isULong<ULong_t<1>>));
  EXPECT_TRUE((isULong_u<Type_t<ULong_t<1>>>));
  EXPECT_FALSE((isULong<UInt_t<1>>));
  EXPECT_FALSE((isULong<ULongLong_t<1>>));
  EXPECT_TRUE((isULong<MakeValue<1UL>>));
}

TEST(isLongLong, MatchesLongLongWrappersOnly) {
  EXPECT_TRUE((isLongLong<LongLong_t<1>>));
  EXPECT_TRUE((isLongLong_u<Type_t<LongLong_t<1>>>));
  EXPECT_FALSE((isLongLong<Long_t<1>>));
}

TEST(isULongLong, MatchesUnsignedLongLongWrappersOnly) {
  EXPECT_TRUE((isULongLong<ULongLong_t<1>>));
  EXPECT_TRUE((isULongLong_u<Type_t<ULongLong_t<1>>>));
  EXPECT_FALSE((isULongLong<ULong_t<1>>));
}

TEST(isFloat, MatchesFloatWrappersOnly) {
  EXPECT_TRUE((isFloat<Float_t<1.5f>>));
  EXPECT_TRUE((isFloat_u<Type_t<Float_t<0.5f>>>));
  EXPECT_FALSE((isFloat<Double_t<1.5>>));
  EXPECT_FALSE((isFloat<Int_t<1>>));
}

TEST(isDouble, MatchesDoubleWrappersOnly) {
  EXPECT_TRUE((isDouble<Double_t<2.5>>));
  EXPECT_TRUE((isDouble_u<Type_t<Double_t<0.25>>>));
  EXPECT_FALSE((isDouble<Float_t<2.5f>>));
}

TEST(Operators, Arithmetic) {
  EXPECT_EQ((+int_v<3>).value, 3);
  EXPECT_EQ((-int_v<3>).value, -3);
  EXPECT_EQ((int_v<3> + int_v<2>).value, 5);
  EXPECT_EQ((int_v<3> - int_v<2>).value, 1);
  EXPECT_EQ((int_v<3> * int_v<2>).value, 6);
  EXPECT_EQ((int_v<7> / int_v<2>).value, 3);
  EXPECT_EQ((int_v<7> % int_v<3>).value, 1);
  EXPECT_TRUE((std::is_same_v<std::remove_cv_t<decltype(int_v<3> + int_v<2>)>,
                              Int_t<5>>));
  EXPECT_EQ((float_v<1.5f> + float_v<2.0f>).value, 3.5f);
  EXPECT_EQ((int_v<1> + long_v<2>).value, 3L);
}

TEST(Operators, Bitwise) {
  EXPECT_EQ((~int_v<0>).value, ~0);
  EXPECT_EQ((int_v<0b1100> & int_v<0b1010>).value, 0b1000);
  EXPECT_EQ((int_v<0b1100> | int_v<0b1010>).value, 0b1110);
  EXPECT_EQ((int_v<0b1100> ^ int_v<0b1010>).value, 0b0110);
  EXPECT_EQ((int_v<1> << int_v<3>).value, 8);
  EXPECT_EQ((int_v<16> >> int_v<2>).value, 4);
}

TEST(Operators, Logical) {
  EXPECT_FALSE((!bool_v<true>).value);
  EXPECT_TRUE((!bool_v<false>).value);
  EXPECT_TRUE((bool_v<true> && bool_v<true>).value);
  EXPECT_FALSE((bool_v<true> && bool_v<false>).value);
  EXPECT_TRUE((bool_v<false> || bool_v<true>).value);
  EXPECT_FALSE((bool_v<false> || bool_v<false>).value);
  EXPECT_TRUE((std::is_same_v<std::remove_cv_t<decltype(!bool_v<true>)>,
                              Bool_t<false>>));
}

TEST(Operators, Comparison) {
  EXPECT_TRUE((int_v<2> == int_v<2>).value);
  EXPECT_FALSE((int_v<2> == int_v<3>).value);
  EXPECT_TRUE((int_v<2> != int_v<3>).value);
  EXPECT_TRUE((int_v<1> < int_v<2>).value);
  EXPECT_FALSE((int_v<2> < int_v<1>).value);
  EXPECT_TRUE((int_v<2> > int_v<1>).value);
  EXPECT_TRUE((int_v<2> <= int_v<2>).value);
  EXPECT_TRUE((int_v<2> >= int_v<2>).value);
  EXPECT_TRUE((float_v<1.0f> < float_v<2.0f>).value);
}
