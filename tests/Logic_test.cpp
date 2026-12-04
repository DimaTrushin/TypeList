#include "Lists/Logic.h"

#include <cstddef>
#include <gtest/gtest.h>
#include <type_traits>
#include <utility>

using namespace ext::Values;
using namespace ext::Logic;

namespace {

template<int N>
struct Bomb {
  static_assert(N != N, "unused IfElse branch was instantiated");
  using type = int;
  static constexpr bool value = false;
};

struct NoValue {};

// Longer than clang's limit of 2048 operands of a fold expression and than
// the default depth of template instantiation.
constexpr std::size_t longPack = 3000;

template<std::size_t... is>
constexpr bool allTrueAnd(std::index_sequence<is...>) {
  return And<(is < sizeof...(is))...> && And_t<(is < sizeof...(is))...>::value;
}

template<std::size_t... is>
constexpr bool lastFalseAnd(std::index_sequence<is...>) {
  return And<(is + 1 < sizeof...(is))...>;
}

template<std::size_t... is>
constexpr bool allFalseOr(std::index_sequence<is...>) {
  return Or<(is >= sizeof...(is))...> || Or_t<(is >= sizeof...(is))...>::value;
}

template<std::size_t... is>
constexpr bool lastTrueOr(std::index_sequence<is...>) {
  return Or<(is + 1 == sizeof...(is))...>;
}

template<std::size_t i>
using Index_t = std::integral_constant<std::size_t, i>;

template<std::size_t... is>
constexpr bool allSameTypes(std::index_sequence<is...>) {
  return areSame<Index_t<is - is>...> &&
         areSame_u<Type_t<Index_t<is - is>>...>;
}

template<std::size_t... is>
constexpr bool lastOtherType(std::index_sequence<is...>) {
  return areSame<Index_t<(is + 1 == sizeof...(is))>...>;
}

} // namespace

TEST(FalseTrue, AreDependentConstants) {
  EXPECT_FALSE(False<int>);
  EXPECT_FALSE(False<void>);
  EXPECT_FALSE((False_u<Type_t<int>>));
  EXPECT_FALSE((False_t<int>::value));

  EXPECT_TRUE(True<int>);
  EXPECT_TRUE(True<void>);
  EXPECT_TRUE((True_u<Type_t<int>>));
  EXPECT_TRUE((True_t<int>::value));
}

TEST(IfElse, SelectsType) {
  EXPECT_TRUE((std::is_same_v<IfElse<true, int, double>, int>));
  EXPECT_TRUE((std::is_same_v<IfElse<false, int, double>, double>));
  EXPECT_TRUE(
      (std::is_same_v<IfElse_u<true, Type_t<int>, Type_t<double>>, int>));
  EXPECT_TRUE(
      (std::is_same_v<IfElse_u<false, Type_t<int>, Type_t<double>>, double>));
}

TEST(IfElse, SelectsValue) {
  EXPECT_TRUE((IfElse_v<true, Bool_t<true>, Bool_t<false>>));
  EXPECT_FALSE((IfElse_v<false, Bool_t<true>, Bool_t<false>>));
  EXPECT_EQ((IfElse_v<true, Int_t<1>, Int_t<2>>), 1);
  EXPECT_EQ((IfElse_v<false, Int_t<1>, Int_t<2>>), 2);
}

TEST(IfElse, UnusedClassBranchIsNotInstantiated) {
  using Chosen = IfElse_w<true, Bool_t<true>, Bomb<0>>;
  EXPECT_TRUE(Chosen::value);
  EXPECT_TRUE((std::is_base_of_v<Bool_t<true>, Chosen>));
}

TEST(And, TruthTableAndEmpty) {
  EXPECT_TRUE((And<>));
  EXPECT_TRUE((And<true>));
  EXPECT_FALSE((And<false>));
  EXPECT_TRUE((And<true, true, true>));
  EXPECT_FALSE((And<true, false, true>));
  EXPECT_TRUE((And2<true, true>));
  EXPECT_FALSE((And2<true, false>));
  EXPECT_TRUE((And_u<Bool_t<true>, Bool_t<true>>));
  EXPECT_FALSE((And_u<Bool_t<true>, Bool_t<false>>));
}

TEST(And, LongPack) {
  EXPECT_TRUE(allTrueAnd(std::make_index_sequence<longPack>{}));
  EXPECT_FALSE(lastFalseAnd(std::make_index_sequence<longPack>{}));
  EXPECT_TRUE((std::is_base_of_v<Bool_t<false>, And_t<true, false>>));
}

TEST(And, InheritsFirstFalsyWrapper) {
  using R = And_w<Bool_t<true>, Int_t<0>, Bool_t<true>>;
  EXPECT_EQ(R::value, 0);
  EXPECT_TRUE((std::is_base_of_v<Int_t<0>, R>));
}

TEST(And, DoesNotReadTailValueWhenHeadIsFalse) {
  EXPECT_FALSE((And_u<Bool_t<false>, NoValue>));
}

TEST(Or, TruthTableAndEmpty) {
  EXPECT_FALSE((Or<>));
  EXPECT_FALSE((Or<false>));
  EXPECT_TRUE((Or<true>));
  EXPECT_TRUE((Or<false, false, true>));
  EXPECT_FALSE((Or<false, false, false>));
  EXPECT_TRUE((Or2<false, true>));
  EXPECT_FALSE((Or2<false, false>));
  EXPECT_TRUE((Or_u<Bool_t<false>, Bool_t<true>>));
}

TEST(Or, LongPack) {
  EXPECT_FALSE(allFalseOr(std::make_index_sequence<longPack>{}));
  EXPECT_TRUE(lastTrueOr(std::make_index_sequence<longPack>{}));
  EXPECT_TRUE((std::is_base_of_v<Bool_t<true>, Or_t<false, true>>));
}

TEST(Or, InheritsFirstTruthyWrapper) {
  using R = Or_w<Bool_t<false>, Int_t<3>, Bool_t<true>>;
  EXPECT_EQ(R::value, 3);
  EXPECT_TRUE((std::is_base_of_v<Int_t<3>, R>));
}

TEST(Or, DoesNotReadTailValueWhenHeadIsTrue) {
  EXPECT_TRUE((Or_u<Bool_t<true>, NoValue>));
}

TEST(Not, Negates) {
  EXPECT_FALSE((Not<true>));
  EXPECT_TRUE((Not<false>));
  EXPECT_FALSE((Not_u<Bool_t<true>>));
  EXPECT_FALSE((Not_u<Int_t<1>>));
  EXPECT_TRUE((Not_u<Int_t<0>>));
  EXPECT_TRUE((std::is_base_of_v<Bool_t<false>, Not_t<true>>));
}

TEST(Imply, TruthTable) {
  EXPECT_TRUE((Imply<true, true>));
  EXPECT_FALSE((Imply<true, false>));
  EXPECT_TRUE((Imply<false, true>));
  EXPECT_TRUE((Imply<false, false>));
  EXPECT_TRUE((Imply_u<Bool_t<false>, Bool_t<false>>));
  EXPECT_TRUE((std::is_base_of_v<Bool_t<false>, Imply_t<true, false>>));
}

TEST(Imply, DoesNotReadConsequentValueWhenPremiseIsFalse) {
  EXPECT_TRUE((Imply_u<Bool_t<false>, Bomb<0>>));
}

TEST(Equiv, TruthTable) {
  EXPECT_TRUE((Equiv<true, true>));
  EXPECT_FALSE((Equiv<true, false>));
  EXPECT_FALSE((Equiv<false, true>));
  EXPECT_TRUE((Equiv<false, false>));
  EXPECT_TRUE((Equiv_u<Int_t<1>, Int_t<2>>));
  EXPECT_FALSE((Equiv_u<Int_t<0>, Int_t<2>>));
  EXPECT_TRUE((std::is_base_of_v<Bool_t<true>, Equiv_t<false, false>>));
}

TEST(areSame2, TypeIdentity) {
  EXPECT_TRUE((areSame2<int, int>));
  EXPECT_FALSE((areSame2<int, long>));
  EXPECT_TRUE((areSame2_u<Type_t<int>, Type_t<int>>));
  EXPECT_FALSE((areSame2_u<Type_t<int>, Type_t<long>>));
}

TEST(areSame, NaryTypeIdentity) {
  EXPECT_TRUE((areSame<>));
  EXPECT_TRUE((areSame<int>));
  EXPECT_TRUE((areSame<int, int, int>));
  EXPECT_FALSE((areSame<int, int, long>));
  EXPECT_TRUE((areSame_u<Type_t<int>, Type_t<int>>));
  EXPECT_FALSE((areSame_u<Type_t<int>, Type_t<long>>));
}

TEST(areSame, LongPack) {
  EXPECT_TRUE(allSameTypes(std::make_index_sequence<longPack>()));
  EXPECT_FALSE(lastOtherType(std::make_index_sequence<longPack>()));
}

TEST(areEqualValues, ComparesValuesNotTypes) {
  EXPECT_TRUE((areEqualValues<1, 1>));
  EXPECT_FALSE((areEqualValues<1, 2>));
  EXPECT_TRUE((areEqualValues_u<Int_t<1>, Long_t<1>>));
  EXPECT_FALSE((areSame2<Int_t<1>, Long_t<1>>));
  EXPECT_TRUE((areEqualValues_u<Int_t<1>, Int_t<1>>));
}

TEST(Order, LessGreaterAndNegations) {
  EXPECT_TRUE((isLess<1, 2>));
  EXPECT_FALSE((isLess<2, 2>));
  EXPECT_FALSE((isLess<3, 2>));

  EXPECT_TRUE((isNotLess<2, 2>));
  EXPECT_TRUE((isNotLess<3, 2>));
  EXPECT_FALSE((isNotLess<1, 2>));

  EXPECT_TRUE((isGreater<3, 2>));
  EXPECT_FALSE((isGreater<2, 2>));

  EXPECT_TRUE((isNotGreater<2, 2>));
  EXPECT_TRUE((isNotGreater<1, 2>));
  EXPECT_FALSE((isNotGreater<3, 2>));

  EXPECT_TRUE((isLess_u<Int_t<1>, Int_t<2>>));
  EXPECT_TRUE((isLess_u<Int_t<1>, Long_t<2>>));
}
