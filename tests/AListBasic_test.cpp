#include "Lists/AListBasic.h"

#include <gtest/gtest.h>
#include <type_traits>

using namespace ext::AL;
using ext::Values::Int_t;
using ext::Values::Type_t;

namespace EL = ext::EL;
namespace TL = ext::TL;

namespace {

template<auto... Es>
struct AVec {};

template<auto... Es>
struct ASeq {};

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

struct Methods {
  int g() const {
    return 0;
  }
  int k() const {
    return 0;
  }
  void f() const {
  }
  int h() {
    return 0;
  }
};

} // namespace

TEST(AListBasic_Identity, isListEqualKind) {
  EXPECT_TRUE((isList<AVec<>>));
  EXPECT_TRUE((isList<AVec<1, 2, true>>));
  EXPECT_TRUE((isList<List<1, 'a'>>));
  EXPECT_FALSE((isList<int>));
  EXPECT_FALSE((isList<EL::List<int, 1>>));

  EXPECT_TRUE((Equal<1, 1>));
  EXPECT_FALSE((Equal<1, 2>));
  EXPECT_FALSE((Equal<1, 1L>));
  EXPECT_TRUE((areSame2Lists<AVec<1>, AVec<true, 2>>));
  EXPECT_FALSE((areSame2Lists<AVec<1>, List<1>>));
  EXPECT_TRUE((areSameLists<AVec<>, AVec<1>, AVec<2, 3>>));
  EXPECT_FALSE((areSameLists<AVec<1>, ASeq<1>>));
  EXPECT_TRUE((areSameLists<>));
  EXPECT_FALSE((areSameLists<AVec<1>, int>));
  EXPECT_FALSE((areSameLists<int, AVec<1>>));
}

TEST(AListBasic_Identity, EmptyConvertMakeLike) {
  EXPECT_TRUE((std::is_same_v<EmptyLike<AVec<1, 2>>, AVec<>>));
  EXPECT_TRUE((std::is_same_v<EmptyLike<List<1>>, List<>>));

  EXPECT_TRUE(
      (std::is_same_v<Convert<AVec<1, 2, true>, ASeq>, ASeq<1, 2, true>>));
  EXPECT_TRUE((std::is_same_v<Convert<AVec<1, 'a'>, List>, List<1, 'a'>>));
  EXPECT_TRUE((std::is_same_v<ConvertToList<AVec<7, 8>>, List<7, 8>>));
  EXPECT_TRUE(
      (std::is_same_v<ConvertLike<AVec<1, 2>, List<9, true>>, List<1, 2>>));
  EXPECT_TRUE((std::is_same_v<MakeLike<ASeq<1>, 7, 8>, ASeq<7, 8>>));
  EXPECT_TRUE((std::is_same_v<MakeLike<AVec<1, 2>>, AVec<>>));

  using LT = ListTemplate_t<AVec<1, 2>>;
  EXPECT_TRUE((std::is_same_v<LT::template type<7, 8>, AVec<7, 8>>));
}

TEST(AListBasic_Identity, SizeEmptyFrontBackTypeAt) {
  EXPECT_EQ((Size<AVec<>>), 0);
  EXPECT_EQ((Size<AVec<1, 2L, true>>), 3);
  EXPECT_EQ((Size_u<Type_t<List<4, 5>>>), 2);

  EXPECT_TRUE((isEmpty<AVec<>>));
  EXPECT_FALSE((isEmpty<AVec<1>>));
  EXPECT_TRUE((isEmptyList<ASeq<>>));
  EXPECT_TRUE((isNonEmptyList<AVec<1>>));

  EXPECT_EQ((Front<AVec<9, 8, 7>>), 9);
  EXPECT_EQ((Back<AVec<9, 8, 7>>), 7);
  EXPECT_EQ((At<AVec<9, 8L, 7>, 1>), 8L);
  EXPECT_EQ((First<AVec<9, 8, 7>>), 9);
  EXPECT_EQ((Second<AVec<9, 8L, 7>>), 8L);
  EXPECT_TRUE((std::is_same_v<TypeAt<AVec<9, 8L, true>, 1>, long>));
  EXPECT_TRUE((std::is_same_v<TypeAt<AVec<9, 8L, true>, 2>, bool>));
  EXPECT_EQ((Front<const AVec<4, 5>>), 4);
}

TEST(AListBasic_Build, AppendPrependMerge) {
  EXPECT_TRUE((std::is_same_v<Append<AVec<1>, 2, true>, AVec<1, 2, true>>));
  EXPECT_TRUE((std::is_same_v<PushBack<AVec<1>, 2>, AVec<1, 2>>));
  EXPECT_TRUE((std::is_same_v<Prepend1<0, AVec<1, 2>>, AVec<0, 1, 2>>));
  EXPECT_TRUE((std::is_same_v<PushFront1<0, ASeq<1>>, ASeq<0, 1>>));
  EXPECT_TRUE((std::is_same_v<Prepend<AVec<3, 4>, 1, 2>, AVec<1, 2, 3, 4>>));
  EXPECT_TRUE((std::is_same_v<PushFront<AVec<3, 4>, 1, 2>, AVec<1, 2, 3, 4>>));

  EXPECT_TRUE((std::is_same_v<Merge2<AVec<1, 2>, AVec<3>>, AVec<1, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<Merge<AVec<1>>, AVec<1>>));
  EXPECT_TRUE(
      (std::is_same_v<Merge<AVec<1>, AVec<2, 3>, AVec<4>>, AVec<1, 2, 3, 4>>));
  EXPECT_TRUE((std::is_same_v<Merge2<List<1>, List<>>, List<1>>));
}

TEST(AListBasic_Build, PopReverseHeadTail) {
  EXPECT_TRUE((std::is_same_v<PopFront1<AVec<1, 2, 3>>, AVec<2, 3>>));
  EXPECT_TRUE((std::is_same_v<PopBack1<AVec<1, 2, 3>>, AVec<1, 2>>));
  EXPECT_TRUE((std::is_same_v<PopFront<AVec<1, 2, 3>, 2>, AVec<3>>));
  EXPECT_TRUE((std::is_same_v<PopFront<AVec<1, 2>, 0>, AVec<1, 2>>));
  EXPECT_TRUE((std::is_same_v<PopBack<AVec<1, 2, 3>, 2>, AVec<1>>));
  EXPECT_TRUE((std::is_same_v<Reverse<AVec<1, 2, 3>>, AVec<3, 2, 1>>));
  EXPECT_TRUE((std::is_same_v<Reverse<ASeq<>>, ASeq<>>));

  EXPECT_TRUE((std::is_same_v<Head<AVec<1, 2, 3>, 2>, AVec<1, 2>>));
  EXPECT_TRUE((std::is_same_v<Head<AVec<1, 2>, 10>, AVec<1, 2>>));
  EXPECT_TRUE((std::is_same_v<Head<AVec<1, 2>, 0>, AVec<>>));
  EXPECT_TRUE((std::is_same_v<Tail<AVec<1, 2, 3>, 2>, AVec<2, 3>>));
  EXPECT_TRUE((std::is_same_v<Tail<AVec<1, 2>, 10>, AVec<1, 2>>));
}

TEST(AListBasic_MapFilter, MapFTC) {
  EXPECT_TRUE((std::is_same_v<MapF<twice, AVec<1, 2, 3>>, AVec<2, 4, 6>>));
  EXPECT_TRUE((std::is_same_v<MapT<TwiceT, AVec<1, 2, 3>>, AVec<2, 4, 6>>));
  EXPECT_TRUE((std::is_same_v<MapC<TwiceC, AVec<1, 2, 3>>, AVec<2, 4, 6>>));
  EXPECT_TRUE((std::is_same_v<MapF<twice, AVec<>>, AVec<>>));
  EXPECT_TRUE((std::is_same_v<MapT<TwiceT, AVec<>>, AVec<>>));
  EXPECT_TRUE((std::is_same_v<MapT_u<TwiceTW, Type_t<AVec<3>>>, AVec<6>>));
}

TEST(AListBasic_MapFilter, FilterLogicJoinSplit) {
  EXPECT_TRUE((std::is_same_v<FilterF<isOdd, AVec<1, 2, 3, 4>>, AVec<1, 3>>));
  EXPECT_TRUE((std::is_same_v<FilterT<IsOddT, AVec<1, 2, 3, 4>>, AVec<1, 3>>));
  EXPECT_TRUE((std::is_same_v<FilterC<IsOddC, AVec<1, 2, 3, 4>>, AVec<1, 3>>));
  EXPECT_TRUE((std::is_same_v<FilterT<IsOddT, AVec<>>, AVec<>>));
  EXPECT_TRUE((std::is_same_v<FilterT<IsOddT, AVec<2, 4>>, AVec<>>));

  EXPECT_TRUE((ifAllF<isPos, AVec<1, 2>>));
  EXPECT_FALSE((ifAllF<isPos, AVec<1, -1>>));
  EXPECT_TRUE((ifAllT<IsPosT, AVec<>>));
  EXPECT_TRUE((ifExistsT<IsOddT, AVec<2, 3>>));
  EXPECT_FALSE((ifExistsF<isOdd, AVec<2, 4>>));
  EXPECT_FALSE((ifExistsT<IsOddT, AVec<>>));
  EXPECT_TRUE((ifNoneT<IsOddT, AVec<2, 4>>));
  EXPECT_TRUE((ifNoneF<isOdd, AVec<>>));
  EXPECT_TRUE((ifAllC<IsOddC, AVec<1, 3>>));
  EXPECT_FALSE((ifAllC<IsOddC, AVec<1, 2>>));
  EXPECT_TRUE((ifExistsC<IsOddC, AVec<2, 3>>));
  EXPECT_FALSE((ifExistsC<IsOddC, AVec<2, 4>>));
  EXPECT_TRUE((ifNoneC<IsOddC, AVec<2, 4>>));
  EXPECT_FALSE((ifNoneC<IsOddC, AVec<1, 2>>));

  EXPECT_TRUE((std::is_same_v<Split<AVec<1, 2, 3>>,
                              TL::List<AVec<1>, AVec<2>, AVec<3>>>));
  EXPECT_TRUE((std::is_same_v<Split<ASeq<>>, TL::List<>>));
}

TEST(AListBasic_Query, CountContainsFoldReduce) {
  EXPECT_EQ((Count<AVec<1, 1L, 1, 1>, 1>), 3);
  EXPECT_EQ((Count<AVec<2, 3>, 1>), 0);
  EXPECT_EQ((CountIfF<isOdd, AVec<1, 2, 3, 4>>), 2);
  EXPECT_EQ((CountIfT<IsOddT, AVec<1, 2, 3, 4>>), 2);
  EXPECT_EQ((CountIfC<IsOddC, AVec<1, 2, 3, 4>>), 2);
  EXPECT_EQ((CountIfT<IsOddT, AVec<>>), 0);
  EXPECT_EQ((CountIfF<isOdd, AVec<2, 4>>), 0);
  EXPECT_EQ((CountIfF<isOdd, const AVec<1, 2, 3>>), 2);
  EXPECT_TRUE((Contains<AVec<1, 2L>, 2L>));
  EXPECT_FALSE((Contains<AVec<1, 2L>, 2>));
  EXPECT_TRUE((hasNoDuplicates<AVec<>>));
  EXPECT_TRUE((hasNoDuplicates<AVec<1, 2, 3>>));
  EXPECT_FALSE((hasNoDuplicates<AVec<1, 2, 1>>));
  EXPECT_TRUE((hasNoDuplicates_u<Type_t<AVec<true>>>));

  using M = AVec<&Methods::g, &Methods::f, &Methods::h, &Methods::k>;
  EXPECT_TRUE((Equal<&Methods::g, &Methods::g>));
  EXPECT_FALSE((Equal<&Methods::g, &Methods::k>));
  EXPECT_FALSE((Equal<&Methods::g, &Methods::f>));
  EXPECT_FALSE((equal<&Methods::g>(&Methods::h)));
  EXPECT_EQ((Count<M, &Methods::f>), 1);
  EXPECT_TRUE((Contains<M, &Methods::k>));
  EXPECT_TRUE((hasNoDuplicates<M>));
  EXPECT_FALSE((hasNoDuplicates<AVec<&Methods::g, &Methods::f, &Methods::g>>));

  EXPECT_EQ((FoldLF<add, 10, AVec<1, 2>>), 13);
  EXPECT_EQ((FoldLT<AddT, 0, AVec<1, 2, 3>>), 6);
  EXPECT_EQ((FoldLC<AddC, 1, AVec<2, 3>>), 6);
  EXPECT_EQ((FoldL0F<add, AVec<1, 2, 3>>), 6);
  EXPECT_EQ((FoldL0T<AddT, AVec<1, 2, 3>>), 6);
  EXPECT_EQ((FoldL0C<AddC, AVec<4, 5>>), 9);
  EXPECT_EQ((FoldRF<sub, AVec<1, 2>, 10>), 9);
  EXPECT_EQ((FoldRT<SubT, AVec<1, 2>, 10>), 9);
  EXPECT_EQ((FoldRC<SubC, AVec<1, 2>, 10>), 9);
  EXPECT_EQ((FoldR0F<sub, AVec<1, 2, 3>>), 2);
  EXPECT_EQ((FoldR0T<SubT, AVec<1, 2, 3>>), 2);
  EXPECT_EQ((FoldR0C<SubC, AVec<1, 2, 3>>), 2);

  EXPECT_EQ((Max<AVec<3, 1, 4, 2>>), 4);
  EXPECT_EQ((Min<AVec<3, 1, 4, 2>>), 1);
  EXPECT_EQ((Max<AVec<0.5, -2.0, 1.5>>), 1.5);
  EXPECT_EQ((Min<AVec<'b', 'a', 'c'>>), 'a');
  EXPECT_EQ((Max<AVec<7>>), 7);
  EXPECT_EQ((Max<AVec<1, 3L, 2>>), 3L);
  EXPECT_TRUE((std::is_same_v<Max_t<AVec<1, 3L, 2>>::value_type, long>));
  EXPECT_EQ((Sum<AVec<1, 2, 3>>), 6);
  EXPECT_EQ((Prod<AVec<2, 3, 4>>), 24);
}

TEST(AListBasic_Slice, SliceCutZipEnumMakeList) {
  using L = AVec<10, 20, 30, 40>;
  EXPECT_TRUE((std::is_same_v<Slice<L, AVec<2, 0, 2>>, AVec<30, 10, 30>>));
  EXPECT_TRUE((std::is_same_v<Cut<L, AVec<1, 99>>, AVec<10, 30, 40>>));
  EXPECT_TRUE((std::is_same_v<Cut<L, AVec<>>, L>));
  EXPECT_TRUE((std::is_same_v<EraseAt<L, ASeq<0, 3>>, AVec<20, 30>>));

  EXPECT_TRUE((std::is_same_v<ZipSame<AVec<1, 2>, AVec<3, 4>>,
                              TL::List<EL::Pair<1, 3>, EL::Pair<2, 4>>>));
  EXPECT_TRUE(
      (std::is_same_v<Zip<AVec<1, 2, 3>, AVec<9>>, TL::List<EL::Pair<1, 9>>>));

  using E = Enum<AVec<'a', 'b'>>;
  EXPECT_TRUE(
      (std::is_same_v<E, TL::List<EL::Pair<0, 'a'>, EL::Pair<1, 'b'>>>));

  EXPECT_TRUE(
      (std::is_same_v<Convert<MakeList0<int, 3>, AVec>, AVec<0, 1, 2>>));
  EXPECT_TRUE(
      (std::is_same_v<Convert<MakeList<int, 1, 4>, AVec>, AVec<1, 2, 3>>));
  EXPECT_TRUE(
      (std::is_same_v<Convert<MakeList<int, 0, 6, 2>, AVec>, AVec<0, 2, 4>>));
  EXPECT_TRUE((std::is_same_v<Convert<MakeList<int, 5, 1, -1>, AVec>,
                              AVec<5, 4, 3, 2>>));
  EXPECT_TRUE((std::is_same_v<Convert<MakeList<int, 3, 3>, AVec>, AVec<>>));
  EXPECT_TRUE((std::is_same_v<
               Convert<MakeList<signed char, -20, 10, 3>, AVec>,
               AVec<-20, -17, -14, -11, -8, -5, -2, 1, 4, 7>>));
}

namespace {
template<class Seq>
struct LongListImpl;

template<int... is>
struct LongListImpl<std::integer_sequence<int, is...>> {
  using type = AVec<is...>;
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
  using Merged = Merge<AVec<is>...>;
  static constexpr bool areOfSameList = areSameLists<AVec<is>...>;
  using MergedAfterLong = Merge<LongList, AVec<is>...>;
  static constexpr bool areAfterLongOfSameList =
      areSameLists<LongList, AVec<is>...>;
};

using DeepLists = OneElementLists<std::make_integer_sequence<int, 1200>>;

// 0 + 1 + ... + 2499 and 0 - 1 + 2 - ... - 2499.
constexpr int longSum = 2499 * 2500 / 2;
constexpr int longAlternatingSum = -1250;
} // namespace

TEST(AListBasic, LongList) {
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

namespace {
template<int i>
constexpr auto intOrLong() {
  if constexpr (i % 2 == 0)
    return i;
  else
    return static_cast<long>(i);
}

template<class Seq>
struct MixedListImpl;

template<int... is>
struct MixedListImpl<std::integer_sequence<int, is...>> {
  using type = AVec<intOrLong<is>()...>;
  using Reversed = AVec<intOrLong<int(sizeof...(is)) - 1 - is>()...>;
};

// Longer than foldChunk, of elements of different types: 0, 1L, 2, 3L, ...
using MixedList =
    typename MixedListImpl<std::make_integer_sequence<int, 300>>::type;
using MixedReversed =
    typename MixedListImpl<std::make_integer_sequence<int, 300>>::Reversed;

constexpr auto subAny = [](auto a, auto b) { return a - b; };

struct SubAnyC {
  constexpr auto operator()(auto a, auto b) const {
    return a - b;
  }
};
} // namespace

TEST(AListBasic, MixedList) {
  EXPECT_EQ((FoldRF<subAny, MixedList, 0>), -150);
  EXPECT_EQ((FoldR0F<subAny, MixedList>), -150);
  EXPECT_EQ((FoldR0T<SubT, MixedList>), -150);
  EXPECT_EQ((FoldR0C<SubAnyC, MixedList>), -150);
  EXPECT_TRUE((std::is_same_v<decltype(FoldR0F<subAny, MixedList>),
                              const long>));
  EXPECT_EQ((FoldL0F<subAny, MixedList>), -(299 * 300 / 2));
  EXPECT_TRUE((std::is_same_v<Reverse<MixedList>, MixedReversed>));
}

TEST(AListBasic, DeepList) {
  EXPECT_TRUE((std::is_same_v<FilterF<isNotNegative, DeepList>, DeepList>));
  EXPECT_TRUE((std::is_same_v<FilterT<IsNotNegativeT, DeepList>, DeepList>));
  EXPECT_TRUE((std::is_same_v<FilterC<IsNotNegativeC, DeepList>, DeepList>));
  EXPECT_TRUE((std::is_same_v<DeepLists::Merged, DeepList>));
  EXPECT_TRUE(DeepLists::areOfSameList);
  EXPECT_TRUE((std::is_same_v<DeepLists::MergedAfterLong,
                              Merge2<LongList, DeepList>>));
  EXPECT_TRUE(DeepLists::areAfterLongOfSameList);
}

// As with || and &&, the predicate is not called after the decisive element.
TEST(AListBasic, PredicateCallsStopAtDecisiveElement) {
  EXPECT_TRUE((ifExistsF<dividesTen, AVec<5, 0>>));
  EXPECT_FALSE((ifAllF<dividesTen, AVec<3, 0>>));
  EXPECT_FALSE((ifNoneF<dividesTen, AVec<5, 0>>));
  EXPECT_TRUE((ifExistsC<DividesTenC, AVec<5, 0>>));
  EXPECT_FALSE((ifAllC<DividesTenC, AVec<3, 0>>));
  EXPECT_FALSE((ifNoneC<DividesTenC, AVec<5, 0>>));
}
