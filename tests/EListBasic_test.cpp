#include "Lists/EListBasic.h"

#include <gtest/gtest.h>
#include <type_traits>

using namespace ext::EL;
using ext::Values::Type_t;

namespace TL = ext::TL;

namespace {

template<class T, T... Es>
struct EVec {};

template<class T, T... Es>
struct ESeq {};

constexpr int twice(int x) {
  return x * 2;
}
constexpr bool isOdd(int x) {
  return x % 2 != 0;
}
constexpr bool isPos(int x) {
  return x > 0;
}
constexpr int add(int a, int b) {
  return a + b;
}
constexpr int sub(int a, int b) {
  return a - b;
}

template<auto E>
struct TwiceT {
  static constexpr auto value = E * 2;
};

template<auto E>
struct IsOddT : std::bool_constant<(E % 2 != 0)> {};

template<auto E>
struct IsPosT : std::bool_constant<(E > 0)> {};

template<auto A, auto B>
struct AddT {
  static constexpr auto value = A + B;
};

template<auto A, auto B>
struct SubT {
  static constexpr auto value = A - B;
};

struct TwiceC {
  constexpr int operator()(int x) const {
    return x * 2;
  }
};

struct IsOddC {
  constexpr bool operator()(int x) const {
    return x % 2 != 0;
  }
};

struct AddC {
  constexpr int operator()(int a, int b) const {
    return a + b;
  }
};

struct SubC {
  constexpr int operator()(int a, int b) const {
    return a - b;
  }
};

struct TwiceTW {
  template<auto E>
  using type = TwiceT<E>;
};

} // namespace

TEST(EListBasic_Identity, isListTypeOfKind) {
  EXPECT_TRUE((isList<EVec<int>>));
  EXPECT_TRUE((isList<EVec<int, 1, 2>>));
  EXPECT_TRUE((isList<List<char, 'a'>>));
  EXPECT_FALSE((isList<int>));
  EXPECT_FALSE((isList<TL::List<int>>));

  EXPECT_TRUE((std::is_same_v<TypeOf<EVec<int, 1, 2>>, int>));
  EXPECT_TRUE((std::is_same_v<TypeOf<EVec<long>>, long>));
  EXPECT_TRUE((areSame2Lists<EVec<int, 1>, EVec<int, 9, 8>>));
  EXPECT_FALSE((areSame2Lists<EVec<int>, List<int>>));
  EXPECT_TRUE((areSameLists<EVec<int>, EVec<int, 1>, EVec<int, 2, 3>>));
  EXPECT_FALSE((areSameLists<EVec<int>, ESeq<int>>));
  EXPECT_TRUE((areSameLists<>));
  EXPECT_TRUE((areSameLists<EVec<int>, EVec<char, 'a'>>));
  EXPECT_FALSE((areSameLists<EVec<int>, int>));
  EXPECT_FALSE((areSameLists<int, EVec<int>>));

  EXPECT_TRUE((areSameType<1, 2, 3>));
  EXPECT_FALSE((areSameType<1, 2L>));
  EXPECT_TRUE((areSameType<>));
}

TEST(EListBasic_Identity, EmptyConvertMakeLike) {
  EXPECT_TRUE((std::is_same_v<EmptyLike<EVec<int, 1, 2>, int>, EVec<int>>));
  EXPECT_TRUE((std::is_same_v<EmptyLike<EVec<int, 1>, long>, EVec<long>>));

  EXPECT_TRUE(
      (std::is_same_v<Convert<EVec<int, 1, 2>, ESeq>, ESeq<int, 1, 2>>));
  EXPECT_TRUE(
      (std::is_same_v<Convert<EVec<int, 1, 2>, List>, List<int, 1, 2>>));
  EXPECT_TRUE((std::is_same_v<ConvertToList<EVec<int, 7>>, List<int, 7>>));
  EXPECT_TRUE((std::is_same_v<ConvertLike<EVec<int, 1, 2>, List<long, 9>>,
                              List<int, 1, 2>>));
  EXPECT_TRUE(
      (std::is_same_v<MakeLike<ESeq<int, 1>, int, 7, 8>, ESeq<int, 7, 8>>));
  EXPECT_TRUE((std::is_same_v<MakeLike<EVec<int>, long>, EVec<long>>));

  using LT = ListTemplate_t<EVec<int, 1>>;
  EXPECT_TRUE(
      (std::is_same_v<LT::template type<long, 7, 8>, EVec<long, 7, 8>>));
}

TEST(EListBasic_Identity, SizeEmptyFrontBack) {
  EXPECT_EQ((Size<EVec<int>>), 0);
  EXPECT_EQ((Size<EVec<int, 1, 2, 3>>), 3);
  EXPECT_EQ((Size_u<Type_t<List<int, 4, 5>>>), 2);

  EXPECT_TRUE((isEmpty<EVec<int>>));
  EXPECT_FALSE((isEmpty<EVec<int, 1>>));
  EXPECT_TRUE((isEmptyList<EVec<char>>));
  EXPECT_TRUE((isNonEmptyList<EVec<int, 1>>));

  EXPECT_EQ((Front<EVec<int, 9, 8, 7>>), 9);
  EXPECT_EQ((Back<EVec<int, 9, 8, 7>>), 7);
  EXPECT_EQ((At<EVec<int, 9, 8, 7>, 1>), 8);
  EXPECT_EQ((First<EVec<int, 9, 8, 7>>), 9);
  EXPECT_EQ((Second<EVec<int, 9, 8, 7>>), 8);
  EXPECT_EQ((Front<const EVec<int, 4, 5>>), 4);
}

TEST(EListBasic_Build, AppendPrependMerge) {
  EXPECT_TRUE((std::is_same_v<Append<EVec<int, 1>, 2, 3>, EVec<int, 1, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<PushBack<EVec<int, 1>, 2>, EVec<int, 1, 2>>));
  EXPECT_TRUE(
      (std::is_same_v<Prepend1<0, EVec<int, 1, 2>>, EVec<int, 0, 1, 2>>));
  EXPECT_TRUE((std::is_same_v<PushFront1<0, ESeq<int, 1>>, ESeq<int, 0, 1>>));
  EXPECT_TRUE(
      (std::is_same_v<Prepend<EVec<int, 3, 4>, 1, 2>, EVec<int, 1, 2, 3, 4>>));
  EXPECT_TRUE((
      std::is_same_v<PushFront<EVec<int, 3, 4>, 1, 2>, EVec<int, 1, 2, 3, 4>>));

  EXPECT_TRUE((std::is_same_v<Merge2<EVec<int, 1, 2>, EVec<int, 3>>,
                              EVec<int, 1, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<Merge<EVec<int, 1>>, EVec<int, 1>>));
  EXPECT_TRUE(
      (std::is_same_v<Merge<EVec<int, 1>, EVec<int, 2, 3>, EVec<int, 4>>,
                      EVec<int, 1, 2, 3, 4>>));
  EXPECT_TRUE((std::is_same_v<Merge2<List<int, 1>, List<int>>, List<int, 1>>));
}

TEST(EListBasic_Build, PopReverseHeadTail) {
  EXPECT_TRUE((std::is_same_v<PopFront1<EVec<int, 1, 2, 3>>, EVec<int, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<PopBack1<EVec<int, 1, 2, 3>>, EVec<int, 1, 2>>));
  EXPECT_TRUE((std::is_same_v<PopFront<EVec<int, 1, 2, 3>, 2>, EVec<int, 3>>));
  EXPECT_TRUE((std::is_same_v<PopFront<EVec<int, 1, 2>, 0>, EVec<int, 1, 2>>));
  EXPECT_TRUE((std::is_same_v<PopBack<EVec<int, 1, 2, 3>, 2>, EVec<int, 1>>));
  EXPECT_TRUE(
      (std::is_same_v<Reverse<EVec<int, 1, 2, 3>>, EVec<int, 3, 2, 1>>));
  EXPECT_TRUE((std::is_same_v<Reverse<ESeq<int>>, ESeq<int>>));

  EXPECT_TRUE((std::is_same_v<Head<EVec<int, 1, 2, 3>, 2>, EVec<int, 1, 2>>));
  EXPECT_TRUE((std::is_same_v<Head<EVec<int, 1, 2>, 10>, EVec<int, 1, 2>>));
  EXPECT_TRUE((std::is_same_v<Head<EVec<int, 1, 2>, 0>, EVec<int>>));
  EXPECT_TRUE((std::is_same_v<Tail<EVec<int, 1, 2, 3>, 2>, EVec<int, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<Tail<EVec<int, 1, 2>, 10>, EVec<int, 1, 2>>));
}

TEST(EListBasic_MapFilter, MapFTC) {
  EXPECT_TRUE(
      (std::is_same_v<MapF<twice, EVec<int, 1, 2, 3>>, EVec<int, 2, 4, 6>>));
  EXPECT_TRUE(
      (std::is_same_v<MapT<TwiceT, EVec<int, 1, 2, 3>>, EVec<int, 2, 4, 6>>));
  EXPECT_TRUE(
      (std::is_same_v<MapC<TwiceC, EVec<int, 1, 2, 3>>, EVec<int, 2, 4, 6>>));
  EXPECT_TRUE((std::is_same_v<MapF<twice, EVec<int>>, EVec<int>>));
  EXPECT_TRUE((std::is_same_v<MapT<TwiceT, EVec<int>>, EVec<int>>));
  EXPECT_TRUE(
      (std::is_same_v<MapT_u<TwiceTW, Type_t<EVec<int, 3>>>, EVec<int, 6>>));
}

TEST(EListBasic_MapFilter, FilterLogicJoinSplit) {
  EXPECT_TRUE(
      (std::is_same_v<FilterF<isOdd, EVec<int, 1, 2, 3, 4>>, EVec<int, 1, 3>>));
  EXPECT_TRUE((
      std::is_same_v<FilterT<IsOddT, EVec<int, 1, 2, 3, 4>>, EVec<int, 1, 3>>));
  EXPECT_TRUE((
      std::is_same_v<FilterC<IsOddC, EVec<int, 1, 2, 3, 4>>, EVec<int, 1, 3>>));
  EXPECT_TRUE((std::is_same_v<FilterT<IsOddT, EVec<int>>, EVec<int>>));
  EXPECT_TRUE((std::is_same_v<FilterT<IsOddT, EVec<int, 2, 4>>, EVec<int>>));

  EXPECT_TRUE((ifAllF<isPos, EVec<int, 1, 2>>));
  EXPECT_FALSE((ifAllF<isPos, EVec<int, 1, -1>>));
  EXPECT_TRUE((ifAllT<IsPosT, EVec<int>>));
  EXPECT_TRUE((ifExistsT<IsOddT, EVec<int, 2, 3>>));
  EXPECT_FALSE((ifExistsF<isOdd, EVec<int, 2, 4>>));
  EXPECT_FALSE((ifExistsT<IsOddT, EVec<int>>));
  EXPECT_TRUE((ifNoneT<IsOddT, EVec<int, 2, 4>>));
  EXPECT_TRUE((ifNoneF<isOdd, EVec<int>>));
  EXPECT_TRUE((ifAllC<IsOddC, EVec<int, 1, 3>>));
  EXPECT_FALSE((ifAllC<IsOddC, EVec<int, 1, 2>>));
  EXPECT_TRUE((ifExistsC<IsOddC, EVec<int, 2, 3>>));
  EXPECT_FALSE((ifExistsC<IsOddC, EVec<int, 2, 4>>));
  EXPECT_TRUE((ifNoneC<IsOddC, EVec<int, 2, 4>>));
  EXPECT_FALSE((ifNoneC<IsOddC, EVec<int, 1, 2>>));

  EXPECT_TRUE(
      (std::is_same_v<Split<EVec<int, 1, 2, 3>>,
                      TL::List<EVec<int, 1>, EVec<int, 2>, EVec<int, 3>>>));
  EXPECT_TRUE((std::is_same_v<Split<ESeq<int>>, TL::List<>>));
}

TEST(EListBasic_Query, CountContainsFoldReduce) {
  EXPECT_EQ((Count<EVec<int, 1, 2, 1, 1>, 1>), 3);
  EXPECT_EQ((Count<EVec<int, 2, 3>, 1>), 0);
  EXPECT_EQ((CountIfF<isOdd, EVec<int, 1, 2, 3, 4>>), 2);
  EXPECT_EQ((CountIfT<IsOddT, EVec<int, 1, 2, 3, 4>>), 2);
  EXPECT_EQ((CountIfC<IsOddC, EVec<int, 1, 2, 3, 4>>), 2);
  EXPECT_EQ((CountIfT<IsOddT, EVec<int>>), 0);
  EXPECT_EQ((CountIfF<isOdd, EVec<int, 2, 4>>), 0);
  EXPECT_EQ((CountIfF<isOdd, const EVec<int, 1, 2, 3>>), 2);
  EXPECT_TRUE((Contains<EVec<int, 1, 2>, 2>));
  EXPECT_FALSE((Contains<EVec<int, 1, 2>, 3>));
  EXPECT_TRUE((hasNoDuplicates<EVec<int>>));
  EXPECT_TRUE((hasNoDuplicates<EVec<int, 1, 2, 3>>));
  EXPECT_FALSE((hasNoDuplicates<EVec<int, 1, 2, 1>>));
  EXPECT_TRUE((hasNoDuplicates_u<Type_t<EVec<char, 'a'>>>));

  EXPECT_EQ((FoldLF<add, 10, EVec<int, 1, 2>>), 13);
  EXPECT_EQ((FoldLT<AddT, 0, EVec<int, 1, 2, 3>>), 6);
  EXPECT_EQ((FoldLC<AddC, 1, EVec<int, 2, 3>>), 6);
  EXPECT_EQ((FoldL0F<add, EVec<int, 1, 2, 3>>), 6);
  EXPECT_EQ((FoldL0T<AddT, EVec<int, 1, 2, 3>>), 6);
  EXPECT_EQ((FoldL0C<AddC, EVec<int, 4, 5>>), 9);
  EXPECT_EQ((FoldRF<sub, EVec<int, 1, 2>, 10>), 9);
  EXPECT_EQ((FoldRT<SubT, EVec<int, 1, 2>, 10>), 9);
  EXPECT_EQ((FoldRC<SubC, EVec<int, 1, 2>, 10>), 9);
  EXPECT_EQ((FoldR0F<sub, EVec<int, 1, 2, 3>>), 2);
  EXPECT_EQ((FoldR0T<SubT, EVec<int, 1, 2, 3>>), 2);
  EXPECT_EQ((FoldR0C<SubC, EVec<int, 1, 2, 3>>), 2);
  EXPECT_EQ((FoldLF<add, char(1), EVec<char, 2, 3>>), char(6));
  EXPECT_EQ((FoldRF<sub, EVec<char, 1, 2>, char(10)>), char(9));
  EXPECT_TRUE(
      (std::is_same_v<FoldLF_t<add, char(1), EVec<char, 2>>::value_type,
                      char>));

  EXPECT_EQ((Max<EVec<int, 3, 1, 4, 2>>), 4);
  EXPECT_EQ((Min<EVec<int, 3, 1, 4, 2>>), 1);
  EXPECT_EQ((Max<EVec<double, 0.5, -2.0, 1.5>>), 1.5);
  EXPECT_EQ((Min<EVec<char, 'b', 'a', 'c'>>), 'a');
  EXPECT_EQ((Max<EVec<bool, false, true>>), true);
  EXPECT_EQ((Max<EVec<int, 7>>), 7);
  EXPECT_EQ((Sum<EVec<int, 1, 2, 3>>), 6);
  EXPECT_EQ((Sum<EVec<int>>), 0);
  EXPECT_EQ((Prod<EVec<int, 2, 3, 4>>), 24);
  EXPECT_EQ((Prod<EVec<int>>), 1);
}

TEST(EListBasic_Slice, SliceCutZipEnumMakeList) {
  using L = EVec<int, 10, 20, 30, 40>;
  EXPECT_TRUE(
      (std::is_same_v<Slice<L, List<int, 2, 0, 2>>, EVec<int, 30, 10, 30>>));
  EXPECT_TRUE(
      (std::is_same_v<Cut<L, List<int, 1, 99>>, EVec<int, 10, 30, 40>>));
  EXPECT_TRUE((std::is_same_v<Cut<L, List<int>>, L>));
  EXPECT_TRUE((std::is_same_v<EraseAt<L, ESeq<int, 0, 3>>, EVec<int, 20, 30>>));

  EXPECT_TRUE((std::is_same_v<ZipSame<EVec<int, 1, 2>, EVec<int, 3, 4>>,
                              TL::List<Pair<1, 3>, Pair<2, 4>>>));
  EXPECT_TRUE((std::is_same_v<Zip<EVec<int, 1, 2, 3>, EVec<int, 9>>,
                              TL::List<Pair<1, 9>>>));

  using E = Enum<EVec<char, 'a', 'b'>>;
  EXPECT_TRUE((std::is_same_v<E, TL::List<Pair<0, 'a'>, Pair<1, 'b'>>>));

  EXPECT_TRUE(
      (std::is_same_v<Convert<MakeList0<int, 3>, EVec>, EVec<int, 0, 1, 2>>));
  EXPECT_TRUE(
      (std::is_same_v<Convert<MakeList<int, 1, 4>, EVec>, EVec<int, 1, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<Convert<MakeList<int, 0, 6, 2>, EVec>,
                              EVec<int, 0, 2, 4>>));
  EXPECT_TRUE((std::is_same_v<Convert<MakeList<int, 5, 1, -1>, EVec>,
                              EVec<int, 5, 4, 3, 2>>));
  EXPECT_TRUE((std::is_same_v<Convert<MakeList<int, 3, 3>, EVec>, EVec<int>>));
  EXPECT_TRUE(
      (std::is_same_v<
          Convert<MakeList<signed char, -20, 10, 3>, EVec>,
          EVec<signed char, -20, -17, -14, -11, -8, -5, -2, 1, 4, 7>>));
}

namespace {
template<class Seq>
struct LongListImpl;

template<int... is>
struct LongListImpl<std::integer_sequence<int, is...>> {
  using type = EVec<int, is...>;
};

// Longer than clang's limit of 2048 operands of a fold expression.
using LongList =
    typename LongListImpl<std::make_integer_sequence<int, 2500>>::type;

// Longer than the default depth of template instantiation: 900 for gcc, 1024
// for clang.
using DeepList =
    typename LongListImpl<std::make_integer_sequence<int, 1200>>::type;

constexpr bool isNotNegative(int x) {
  return x >= 0;
}

template<auto E>
struct IsNotNegativeT : std::bool_constant<(E >= 0)> {};

struct IsNotNegativeC {
  constexpr bool operator()(int x) const {
    return isNotNegative(x);
  }
};

// No constant expression for 0.
constexpr bool dividesTen(int x) {
  return 10 / x * x == 10;
}

struct DividesTenC {
  constexpr bool operator()(int x) const {
    return dividesTen(x);
  }
};

template<class Seq>
struct OneElementLists;

template<int... is>
struct OneElementLists<std::integer_sequence<int, is...>> {
  using Merged = Merge<EVec<int, is>...>;
  static constexpr bool areOfSameList = areSameLists<EVec<int, is>...>;
  static constexpr bool areOfOneType = areSameType<is...>;
  using Appended = Append<EVec<int>, is...>;
  using MergedAfterLong = Merge<LongList, EVec<int, is>...>;
  static constexpr bool areAfterLongOfSameList =
      areSameLists<LongList, EVec<int, is>...>;
};

using DeepLists = OneElementLists<std::make_integer_sequence<int, 1200>>;

// 0 + 1 + ... + 2499 and 0 - 1 + 2 - ... - 2499.
constexpr int longSum = 2499 * 2500 / 2;
constexpr int longAlternatingSum = -1250;
} // namespace

TEST(EListBasic, LongList) {
  EXPECT_TRUE((Contains<LongList, 2499>));
  EXPECT_FALSE((Contains<LongList, -1>));
  EXPECT_EQ((Count<LongList, 2499>), 1);
  EXPECT_EQ((CountIfF<isNotNegative, LongList>), 2500);
  EXPECT_EQ((CountIfT<IsNotNegativeT, LongList>), 2500);
  EXPECT_EQ((CountIfC<IsNotNegativeC, LongList>), 2500);
  EXPECT_TRUE((ifAllF<isNotNegative, LongList>));
  EXPECT_TRUE((ifAllT<IsNotNegativeT, LongList>));
  EXPECT_TRUE((ifAllC<IsNotNegativeC, LongList>));
  EXPECT_TRUE((ifExistsF<isNotNegative, LongList>));
  EXPECT_TRUE((ifExistsT<IsNotNegativeT, LongList>));
  EXPECT_TRUE((ifExistsC<IsNotNegativeC, LongList>));
  EXPECT_FALSE((ifNoneF<isNotNegative, LongList>));
  EXPECT_FALSE((ifNoneT<IsNotNegativeT, LongList>));
  EXPECT_FALSE((ifNoneC<IsNotNegativeC, LongList>));
  EXPECT_EQ((FoldLF<add, 0, LongList>), longSum);
  EXPECT_EQ((FoldLT<AddT, 0, LongList>), longSum);
  EXPECT_EQ((FoldLC<AddC, 0, LongList>), longSum);
  EXPECT_EQ((FoldL0F<sub, LongList>), -longSum);
  EXPECT_EQ((FoldRF<sub, LongList, 0>), longAlternatingSum);
  EXPECT_EQ((FoldRT<SubT, LongList, 0>), longAlternatingSum);
  EXPECT_EQ((FoldRC<SubC, LongList, 0>), longAlternatingSum);
  EXPECT_EQ((FoldR0F<sub, LongList>), longAlternatingSum);
  EXPECT_EQ((FoldR0T<SubT, LongList>), longAlternatingSum);
  EXPECT_EQ((FoldR0C<SubC, LongList>), longAlternatingSum);
  EXPECT_EQ((Sum<LongList>), longSum);
  EXPECT_EQ((Prod<LongList>), 0);
  EXPECT_EQ((Max<LongList>), 2499);
  EXPECT_EQ((Min<LongList>), 0);
}

TEST(EListBasic, DeepList) {
  EXPECT_TRUE((std::is_same_v<FilterF<isNotNegative, DeepList>, DeepList>));
  EXPECT_TRUE((std::is_same_v<FilterT<IsNotNegativeT, DeepList>, DeepList>));
  EXPECT_TRUE((std::is_same_v<FilterC<IsNotNegativeC, DeepList>, DeepList>));
  EXPECT_TRUE((std::is_same_v<DeepLists::Merged, DeepList>));
  EXPECT_TRUE(DeepLists::areOfSameList);
  EXPECT_TRUE(DeepLists::areOfOneType);
  EXPECT_TRUE((std::is_same_v<DeepLists::Appended, DeepList>));
  EXPECT_TRUE((std::is_same_v<DeepLists::MergedAfterLong,
                              Merge2<LongList, DeepList>>));
  EXPECT_TRUE(DeepLists::areAfterLongOfSameList);
}

// As with || and &&, the predicate is not called after the decisive element.
TEST(EListBasic, PredicateCallsStopAtDecisiveElement) {
  EXPECT_TRUE((ifExistsF<dividesTen, EVec<int, 5, 0>>));
  EXPECT_FALSE((ifAllF<dividesTen, EVec<int, 3, 0>>));
  EXPECT_FALSE((ifNoneF<dividesTen, EVec<int, 5, 0>>));
  EXPECT_TRUE((ifExistsC<DividesTenC, EVec<int, 5, 0>>));
  EXPECT_FALSE((ifAllC<DividesTenC, EVec<int, 3, 0>>));
  EXPECT_FALSE((ifNoneC<DividesTenC, EVec<int, 5, 0>>));
}
