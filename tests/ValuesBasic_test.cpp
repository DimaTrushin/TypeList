#include "Lists/ValuesBasic.h"

#include <gtest/gtest.h>
#include <type_traits>

using namespace ext::Values;

TEST(Value_t, HoldsTypeAndValue) {
  using V = Value_t<int, 7>;
  EXPECT_TRUE((std::is_same_v<typename V::value_type, int>));
  EXPECT_EQ(V::value, 7);
  EXPECT_EQ(V{}(), 7);
  EXPECT_EQ((val_v<int, 7>()), 7);
}

TEST(Value_t, TypedAliasesAreValue_t) {
  EXPECT_TRUE((std::is_same_v<Bool_t<true>, Value_t<bool, true>>));
  EXPECT_TRUE((std::is_same_v<Char_t<'a'>, Value_t<char, 'a'>>));
  EXPECT_TRUE((std::is_same_v<UChar_t<1>, Value_t<unsigned char, 1>>));
  EXPECT_TRUE((std::is_same_v<Short_t<2>, Value_t<short, 2>>));
  EXPECT_TRUE((std::is_same_v<UShort_t<3>, Value_t<unsigned short, 3>>));
  EXPECT_TRUE((std::is_same_v<Int_t<4>, Value_t<int, 4>>));
  EXPECT_TRUE((std::is_same_v<UInt_t<5>, Value_t<unsigned int, 5>>));
  EXPECT_TRUE((std::is_same_v<Long_t<6>, Value_t<long, 6>>));
  EXPECT_TRUE((std::is_same_v<ULong_t<7>, Value_t<unsigned long, 7>>));
  EXPECT_TRUE((std::is_same_v<LongLong_t<8>, Value_t<long long, 8>>));
  EXPECT_TRUE((std::is_same_v<ULongLong_t<9>, Value_t<unsigned long long, 9>>));
  EXPECT_TRUE((std::is_same_v<Float_t<1.5f>, Value_t<float, 1.5f>>));
  EXPECT_TRUE((std::is_same_v<Double_t<2.5>, Value_t<double, 2.5>>));
}

TEST(Value_t, VariableTemplatesMatchAliases) {
  EXPECT_TRUE((std::is_same_v<std::remove_const_t<decltype(bool_v<true>)>,
                              Bool_t<true>>));
  EXPECT_TRUE(
      (std::is_same_v<std::remove_const_t<decltype(int_v<42>)>, Int_t<42>>));
  EXPECT_TRUE(
      (std::is_same_v<std::remove_const_t<decltype(long_v<1>)>, Long_t<1>>));
  EXPECT_TRUE(
      (std::is_same_v<std::remove_const_t<decltype(ulong_v<1>)>, ULong_t<1>>));
  EXPECT_TRUE((std::is_same_v<std::remove_const_t<decltype(float_v<0.5f>)>,
                              Float_t<0.5f>>));
  EXPECT_TRUE((std::is_same_v<std::remove_const_t<decltype(double_v<0.25>)>,
                              Double_t<0.25>>));
  EXPECT_EQ(int_v<42>(), 42);
  EXPECT_EQ(bool_v<false>(), false);
}

TEST(Value_t, BoolAliasMatchesMakeValue) {
  EXPECT_TRUE((std::is_same_v<Bool_t<true>, MakeValue<true>>));
  EXPECT_TRUE((std::is_same_v<Int_t<5>, MakeValue<5>>));
}

TEST(Type_t, WrapsAType) {
  EXPECT_TRUE((std::is_same_v<typename Type_t<int>::type, int>));
  EXPECT_TRUE((
      std::is_same_v<std::remove_const_t<decltype(type_t<int>)>, Type_t<int>>));
}

TEST(TypeOf, ExtractsTypeOfAValue) {
  EXPECT_TRUE((std::is_same_v<TypeOf<42>, int>));
  EXPECT_TRUE((std::is_same_v<TypeOf<42L>, long>));
  EXPECT_TRUE((std::is_same_v<TypeOf<true>, bool>));
  EXPECT_TRUE((std::is_same_v<typename TypeOf_t<42>::type, int>));
}

TEST(TypeOf, UnwrapsValueWrapper) {
  EXPECT_TRUE((std::is_same_v<TypeOf_u<Int_t<5>>, int>));
  EXPECT_TRUE((std::is_same_v<TypeOf_u<Bool_t<false>>, bool>));
  EXPECT_TRUE((std::is_same_v<TypeOf_u<Long_t<1>>, long>));
  EXPECT_TRUE((std::is_same_v<typename TypeOf_w<Int_t<5>>::type, int>));
}

TEST(MakeValue, LiftsAValueToValue_t) {
  EXPECT_TRUE((std::is_same_v<MakeValue<5>, Value_t<int, 5>>));
  EXPECT_TRUE((std::is_same_v<MakeValue<5L>, Value_t<long, 5>>));
  EXPECT_EQ(MakeValue<9>::value, 9);
}

TEST(MakeValue, WrapperFamily) {
  EXPECT_TRUE((std::is_same_v<typename MakeValue_t<5>::type, MakeValue<5>>));
  EXPECT_TRUE((std::is_same_v<MakeValue_u<Int_t<5>>, Int_t<5>>));
  EXPECT_TRUE((std::is_same_v<typename MakeValue_w<Int_t<5>>::type, Int_t<5>>));
}

TEST(MakeValue, SizeofUsesThePlatformSizeType) {
  using Sz = MakeValue<sizeof(int)>;
  EXPECT_TRUE((std::is_same_v<typename Sz::value_type, decltype(sizeof(int))>));
  EXPECT_EQ(Sz::value, sizeof(int));
}
