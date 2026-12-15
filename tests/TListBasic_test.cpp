#include "Lists/TListBasic.h"

#include <gtest/gtest.h>
#include <type_traits>

using namespace ext::TL;
using ext::Values::Int_t;
using ext::Values::Type_t;
using ext::Values::Value_t;

namespace EL = ext::EL;
namespace AL = ext::AL;

namespace {

template<class... Ts>
struct Vec {};

template<class... Ts>
struct Seq {};

template<class T>
using AddPtr = T*;

template<class T>
struct isInt : std::bool_constant<std::is_same_v<T, int>> {};

struct IsIntW {
  template<class T>
  using type = isInt<T>;
};

struct AddPtrW {
  template<class T>
  using type = AddPtr<T>;
};

struct NoCopy {
  NoCopy() = delete;
  NoCopy(const NoCopy&) = delete;
  NoCopy(NoCopy&&) = delete;
};

template<class T>
struct Holder {
  T t;
};

template<class... Ts>
struct Fat : Holder<Ts>... {};

} // namespace

TEST(TListBasic_Identity, isListAndKind) {
  EXPECT_TRUE((isList<Vec<>>));
  EXPECT_TRUE((isList<Vec<int, char>>));
  EXPECT_TRUE((isList<List<double>>));
  EXPECT_FALSE((isList<int>));
  EXPECT_TRUE((isList_u<Type_t<Seq<int>>>));

  EXPECT_TRUE((areSame2Lists<Vec<int>, Vec<char, double>>));
  EXPECT_FALSE((areSame2Lists<Vec<int>, List<int>>));
  EXPECT_TRUE((areSameLists<Vec<>, Vec<int>, Vec<char, int>>));
  EXPECT_FALSE((areSameLists<Vec<int>, Seq<int>>));
  EXPECT_TRUE((areSameLists<>));
  EXPECT_FALSE((areSameLists<Vec<int>, int>));
  EXPECT_FALSE((areSameLists<int, Vec<int>>));
  EXPECT_FALSE((areSameLists<Vec<int>, Vec<>, Seq<>, Vec<char>>));
}

TEST(TListBasic_Identity, EmptyLikeConvertMakeLike) {
  EXPECT_TRUE((std::is_same_v<EmptyLike<Vec<int, char>>, Vec<>>));
  EXPECT_TRUE((std::is_same_v<EmptyLike<List<int>>, List<>>));

  using LT = ListTemplate_t<Vec<int, char>>;
  EXPECT_TRUE(
      (std::is_same_v<LT::template type<double, bool>, Vec<double, bool>>));

  EXPECT_TRUE((std::is_same_v<Convert<Vec<int, char>, Seq>, Seq<int, char>>));
  EXPECT_TRUE((std::is_same_v<Convert<Vec<int>, List>, List<int>>));
  EXPECT_TRUE((std::is_same_v<ConvertToList<Vec<int, char>>, List<int, char>>));
  EXPECT_TRUE((std::is_same_v<ConvertLike<Vec<int, char>, Seq<double>>,
                              Seq<int, char>>));
  EXPECT_TRUE(
      (std::is_same_v<MakeLike<Seq<int>, char, double>, Seq<char, double>>));
  EXPECT_TRUE((std::is_same_v<MakeLike<Vec<int>>, Vec<>>));
}

TEST(TListBasic_Identity, SizeEmptyFrontBack) {
  EXPECT_EQ((Size<Vec<>>), 0);
  EXPECT_EQ((Size<Vec<int, char, double>>), 3);
  EXPECT_EQ((Size_u<Type_t<List<int, int>>>), 2);

  EXPECT_TRUE((isEmpty<Vec<>>));
  EXPECT_FALSE((isEmpty<Vec<int>>));
  EXPECT_TRUE((isEmptyList<Vec<>>));
  EXPECT_TRUE((isNonEmptyList<Vec<int>>));
  EXPECT_FALSE((isNonEmptyList<Seq<>>));

  EXPECT_TRUE((std::is_same_v<Front<Vec<int, char>>, int>));
  EXPECT_TRUE((std::is_same_v<Back<Vec<int, char, double>>, double>));
  EXPECT_TRUE((std::is_same_v<At<Vec<int, char, double>, 1>, char>));
  EXPECT_TRUE((std::is_same_v<First<Vec<int, char>>, int>));
  EXPECT_TRUE((std::is_same_v<Second<Vec<int, char>>, char>));
  EXPECT_TRUE((std::is_same_v<Front<const Vec<int, char>>, int>));
  EXPECT_TRUE((std::is_same_v<At<Fat<int, NoCopy, char>, 1>, NoCopy>));
}

TEST(TListBasic_Build, AppendPrependMerge) {
  EXPECT_TRUE(
      (std::is_same_v<Append<Vec<int>, char, double>, Vec<int, char, double>>));
  EXPECT_TRUE((std::is_same_v<PushBack<Vec<int>, char>, Vec<int, char>>));
  EXPECT_TRUE(
      (std::is_same_v<Prepend1<bool, Vec<int, char>>, Vec<bool, int, char>>));
  EXPECT_TRUE((std::is_same_v<PushFront1<bool, Seq<int>>, Seq<bool, int>>));
  EXPECT_TRUE(
      (std::is_same_v<Prepend<long, Vec<int, char>>, Vec<long, int, char>>));
  EXPECT_TRUE(
      (std::is_same_v<PushFront<bool, Vec<int, char>>, Vec<bool, int, char>>));
  EXPECT_TRUE((std::is_same_v<Prepend<Vec<int>>, Vec<int>>));

  EXPECT_TRUE((
      std::is_same_v<Merge2<Vec<int, char>, Vec<bool>>, Vec<int, char, bool>>));
  EXPECT_TRUE((std::is_same_v<Merge<Vec<int>>, Vec<int>>));
  EXPECT_TRUE((std::is_same_v<Merge<Vec<int>, Vec<char>, Vec<bool, double>>,
                              Vec<int, char, bool, double>>));
  EXPECT_TRUE((std::is_same_v<Merge2<List<int>, List<>>, List<int>>));
  EXPECT_TRUE(
      (std::is_same_v<Merge<Vec<int>, Vec<>, Vec<char, bool>, Vec<int&>,
                            Vec<void>, Vec<>, Vec<double>, Vec<NoCopy>,
                            Vec<int()>>,
                      Vec<int, char, bool, int&, void, double, NoCopy, int()>>));
  EXPECT_TRUE(
      (std::is_same_v<Merge<const Vec<int>, Vec<char>>, Vec<int, char>>));
}

TEST(TListBasic_Build, PopReverseHeadTail) {
  EXPECT_TRUE(
      (std::is_same_v<PopFront1<Vec<int, char, double>>, Vec<char, double>>));
  EXPECT_TRUE(
      (std::is_same_v<PopBack1<Vec<int, char, double>>, Vec<int, char>>));
  EXPECT_TRUE(
      (std::is_same_v<PopFront<Vec<int, char, double>, 2>, Vec<double>>));
  EXPECT_TRUE((std::is_same_v<PopFront<Vec<int, char>, 0>, Vec<int, char>>));
  EXPECT_TRUE((std::is_same_v<PopBack<Vec<int, char, double>, 2>, Vec<int>>));
  EXPECT_TRUE((
      std::is_same_v<Reverse<Vec<int, char, double>>, Vec<double, char, int>>));
  EXPECT_TRUE((std::is_same_v<Reverse<Seq<>>, Seq<>>));

  EXPECT_TRUE(
      (std::is_same_v<Head<Vec<int, char, double>, 2>, Vec<int, char>>));
  EXPECT_TRUE((std::is_same_v<Head<Vec<int, char>, 10>, Vec<int, char>>));
  EXPECT_TRUE((std::is_same_v<Head<Vec<int, char>, 0>, Vec<>>));
  EXPECT_TRUE(
      (std::is_same_v<Tail<Vec<int, char, double>, 2>, Vec<char, double>>));
  EXPECT_TRUE((std::is_same_v<Tail<Vec<int, char>, 10>, Vec<int, char>>));
  EXPECT_TRUE((std::is_same_v<Tail<Vec<int, char>, 0>, Vec<>>));
  EXPECT_TRUE(
      (std::is_same_v<Tail<Vec<int&, void, int(), NoCopy, const int>, 4>,
                      Vec<void, int(), NoCopy, const int>>));
  EXPECT_TRUE((std::is_same_v<PopFront<Vec<int&, void, int[]>, 2>, Vec<int[]>>));
}

TEST(TListBasic_MapFilter, MapFilterJoinSplit) {
  EXPECT_TRUE((std::is_same_v<Map<AddPtr, Vec<int, char>>, Vec<int*, char*>>));
  EXPECT_TRUE((std::is_same_v<Map<AddPtr, Seq<>>, Seq<>>));
  EXPECT_TRUE((std::is_same_v<Map_u<AddPtrW, Type_t<Vec<int>>>, Vec<int*>>));

  EXPECT_TRUE((std::is_same_v<Filter<isInt, Vec<int, char, int, double>>,
                              Vec<int, int>>));
  EXPECT_TRUE((std::is_same_v<Filter<isInt, Vec<char, double>>, Vec<>>));
  EXPECT_TRUE((std::is_same_v<Filter<isInt, Vec<>>, Vec<>>));
  EXPECT_TRUE(
      (std::is_same_v<Filter_u<IsIntW, Type_t<Vec<int, char>>>, Vec<int>>));

  EXPECT_TRUE((std::is_same_v<Join<Vec<Vec<int, char>, Vec<bool>, Vec<>>>,
                              Vec<int, char, bool>>));
  EXPECT_TRUE((std::is_same_v<Join<Seq<Seq<int>, Seq<char, double>>>,
                              Seq<int, char, double>>));
  EXPECT_TRUE((std::is_same_v<Join<Vec<>>, Vec<>>));
  EXPECT_TRUE((std::is_same_v<Join<Vec<Vec<int&, void>>>, Vec<int&, void>>));
  EXPECT_TRUE((std::is_same_v<Join<Vec<Vec<>, Vec<>>>, Vec<>>));

  EXPECT_TRUE((std::is_same_v<Split<Vec<int, char, bool>>,
                              Vec<Vec<int>, Vec<char>, Vec<bool>>>));
  EXPECT_TRUE((std::is_same_v<Split<Seq<>>, Seq<>>));
}

TEST(TListBasic_Query, CountContainsLogic) {
  EXPECT_EQ((Count<Vec<int, char, int, int>, int>), 3);
  EXPECT_EQ((Count<Vec<char, double>, int>), 0);
  EXPECT_EQ((CountIf<isInt, Vec<int, char, int, int>>), 3);
  EXPECT_EQ((CountIf<isInt, Vec<char, double>>), 0);
  EXPECT_EQ((CountIf<isInt, Vec<>>), 0);
  EXPECT_EQ((CountIf<isInt, const Vec<int, char, int>>), 2);
  EXPECT_EQ((CountIf_u<IsIntW, Type_t<Vec<int, int>>>), 2);
  EXPECT_TRUE((Contains<Vec<int, char>, char>));
  EXPECT_FALSE((Contains<Vec<int, char>, double>));
  EXPECT_TRUE((hasNoDuplicates<Vec<>>));
  EXPECT_TRUE((hasNoDuplicates<Vec<int, char>>));
  EXPECT_FALSE((hasNoDuplicates<Vec<int, char, int>>));
  EXPECT_TRUE((hasNoDuplicates_u<Type_t<Vec<bool>>>));
}

struct Incomplete;

struct Final final {};

struct Abstract {
  virtual void f() = 0;
};

TEST(TListBasic_Query, ContainsCountAndDuplicatesOfAnyTypes) {
  using L = Vec<void, int&, int&&, int(), const int, int[], Incomplete, Final,
                Abstract>;
  EXPECT_TRUE((Contains<L, void>));
  EXPECT_TRUE((Contains<L, int&>));
  EXPECT_TRUE((Contains<L, int&&>));
  EXPECT_TRUE((Contains<L, int()>));
  EXPECT_TRUE((Contains<L, const int>));
  EXPECT_TRUE((Contains<L, int[]>));
  EXPECT_TRUE((Contains<L, Incomplete>));
  EXPECT_TRUE((Contains<L, Final>));
  EXPECT_TRUE((Contains<L, Abstract>));
  EXPECT_FALSE((Contains<L, int>));
  EXPECT_FALSE((Contains<L, const void>));
  EXPECT_FALSE((Contains<Vec<>, int>));
  EXPECT_TRUE((fast::Contains<L, Final>));
  EXPECT_TRUE((Contains_u<Type_t<L>, Type_t<void>>));
  EXPECT_TRUE((Contains<const L, void>));
  EXPECT_TRUE((Contains<Vec<int, int>, int>));

  EXPECT_EQ((Count<Vec<void, int&, void, Incomplete, void>, void>), 3);
  EXPECT_EQ((Count<L, int>), 0);

  EXPECT_TRUE((hasNoDuplicates<L>));
  EXPECT_FALSE((hasNoDuplicates<Vec<void, int, void>>));
  EXPECT_FALSE((hasNoDuplicates<Vec<int&, Final, int&>>));
  EXPECT_FALSE((hasNoDuplicates<Vec<Incomplete, Incomplete>>));
  EXPECT_FALSE((hasNoDuplicates<Vec<int, char, int, char>>));
  EXPECT_TRUE((fast::hasNoDuplicates<Vec<int, const int, volatile int>>));

  EXPECT_TRUE((ifAll<isInt, Vec<int, int>>));
  EXPECT_FALSE((ifAll<isInt, Vec<int, char>>));
  EXPECT_TRUE((ifAll<isInt, Vec<>>));
  EXPECT_TRUE((ifExists<isInt, Vec<char, int>>));
  EXPECT_FALSE((ifExists<isInt, Vec<char, double>>));
  EXPECT_FALSE((ifExists<isInt, Vec<>>));
  EXPECT_TRUE((ifNone<isInt, Vec<char, double>>));
  EXPECT_FALSE((ifNone<isInt, Vec<int, char>>));
  EXPECT_TRUE((ifNone<isInt, Vec<>>));
  EXPECT_TRUE((ifAll_u<IsIntW, Type_t<Vec<int, int>>>));
}

TEST(TListBasic_MapFilter, FilterAndCutOfAnyTypes) {
  using L = Vec<void, int&, int&&, int(), const int, int[], Incomplete, Final,
                Abstract>;
  EXPECT_TRUE((std::is_same_v<Filter<std::is_reference, L>, Vec<int&, int&&>>));
  EXPECT_TRUE((std::is_same_v<Filter<std::is_class, L>,
                              Vec<Incomplete, Final, Abstract>>));
  EXPECT_TRUE((std::is_same_v<fast::Filter<std::is_void, L>, Vec<void>>));
  EXPECT_TRUE((std::is_same_v<Filter<std::is_void, const L>, Vec<void>>));
  EXPECT_TRUE((std::is_same_v<Filter<isInt, Fat<int, NoCopy, int>>,
                              Fat<int, int>>));

  EXPECT_TRUE((std::is_same_v<Cut<L, EL::List<int, 8, 0, 2, 3, 4, 5, 6, 7>>,
                              Vec<int&>>));
  EXPECT_TRUE((std::is_same_v<Cut<L, AL::List<1, 1, 8>>,
                              Vec<void, int&&, int(), const int, int[],
                                  Incomplete, Final>>));
  EXPECT_TRUE((std::is_same_v<Cut<Vec<int, char>, EL::List<int, -1, 2, 1>>,
                              Vec<int>>));
  EXPECT_TRUE((std::is_same_v<Cut<Vec<>, EL::List<int, 0>>, Vec<>>));
  EXPECT_TRUE((std::is_same_v<fast::Cut<Fat<int, NoCopy>, AL::List<0>>,
                              Fat<NoCopy>>));
}

TEST(TListBasic_Slice, SliceCutZipEnum) {
  using L = Vec<int, char, double, bool>;
  EXPECT_TRUE((std::is_same_v<Slice<L, EL::List<int, 2, 0, 2>>,
                              Vec<double, int, double>>));
  EXPECT_TRUE((std::is_same_v<Slice<L, AL::List<1, 3>>, Vec<char, bool>>));

  EXPECT_TRUE(
      (std::is_same_v<Cut<L, EL::List<int, 1, 99>>, Vec<int, double, bool>>));
  EXPECT_TRUE((std::is_same_v<Cut<L, EL::List<int>>, L>));
  EXPECT_TRUE((std::is_same_v<EraseAt<L, AL::List<0, 3>>, Vec<char, double>>));

  EXPECT_TRUE((std::is_same_v<ZipSame<Vec<int, char>, Vec<bool, double>>,
                              Vec<Vec<int, bool>, Vec<char, double>>>));
  EXPECT_TRUE(
      (std::is_same_v<ZipSame<Seq<int>, Seq<char>>, Seq<Seq<int, char>>>));
  EXPECT_TRUE((std::is_same_v<Zip<Vec<int, char, double>, Vec<bool>>,
                              Vec<Vec<int, bool>>>));
  EXPECT_TRUE((std::is_same_v<Zip<Vec<int>, Vec<char, double, bool>>,
                              Vec<Vec<int, char>>>));

  using E = Enum<Vec<char, double>>;
  EXPECT_TRUE(
      (std::is_same_v<E, Vec<Vec<Int_t<0>, char>, Vec<Int_t<1>, double>>>));
}

TEST(TListBasic_Fold, FoldLFoldRMakeSeq) {
  EXPECT_TRUE(
      (std::is_same_v<FoldL<Merge2, Vec<int>, Vec<Vec<char>, Vec<bool>>>,
                      Vec<int, char, bool>>));
  EXPECT_TRUE((std::is_same_v<FoldL0<Merge2, Vec<Vec<int>, Vec<char, double>>>,
                              Vec<int, char, double>>));
  EXPECT_TRUE(
      (std::is_same_v<FoldR<Merge2, Vec<Vec<int>, Vec<char>>, Vec<bool>>,
                      Vec<int, char, bool>>));
  EXPECT_TRUE((std::is_same_v<FoldR0<Merge2, Vec<Vec<int, char>, Vec<bool>>>,
                              Vec<int, char, bool>>));

  EXPECT_TRUE(
      (std::is_same_v<MakeSeq0<int, 3>, List<Int_t<0>, Int_t<1>, Int_t<2>>>));
  EXPECT_TRUE(
      (std::is_same_v<MakeSeq<int, 1, 4>, List<Int_t<1>, Int_t<2>, Int_t<3>>>));
  EXPECT_TRUE((std::is_same_v<MakeSeq<int, 0, 6, 2>,
                              List<Int_t<0>, Int_t<2>, Int_t<4>>>));
  EXPECT_TRUE((std::is_same_v<MakeSeq<int, 5, 1, -1>,
                              List<Int_t<5>, Int_t<4>, Int_t<3>, Int_t<2>>>));
  EXPECT_TRUE((std::is_same_v<MakeSeq<int, 3, 3>, List<>>));
  EXPECT_TRUE((std::is_same_v<
               MakeSeq<signed char, -20, 10, 3>,
               List<Value_t<signed char, -20>, Value_t<signed char, -17>,
                    Value_t<signed char, -14>, Value_t<signed char, -11>,
                    Value_t<signed char, -8>, Value_t<signed char, -5>,
                    Value_t<signed char, -2>, Value_t<signed char, 1>,
                    Value_t<signed char, 4>, Value_t<signed char, 7>>>));
}

namespace {
template<class Seq>
struct OneTypeLists;

template<int... is>
struct OneTypeLists<std::integer_sequence<int, is...>> {
  using Merged = Merge<Vec<Int_t<is>>...>;
  using Expected = Vec<Int_t<is>...>;
  static constexpr bool areOfSameList = areSameLists<Vec<Int_t<is>>...>;
};

// More lists than the default depth of template instantiation: 900 for gcc,
// 1024 for clang.
using DeepLists = OneTypeLists<std::make_integer_sequence<int, 1200>>;
} // namespace

TEST(TListBasic_Build, MergeOfManyLists) {
  EXPECT_TRUE((std::is_same_v<DeepLists::Merged, DeepLists::Expected>));
  EXPECT_TRUE(DeepLists::areOfSameList);
}

namespace {
template<class A, class B>
using AddInts = Int_t<A::value + B::value>;

template<class A, class B>
using SubInts = Int_t<A::value - B::value>;

template<class Seq>
struct LongLists;

template<int... is>
struct LongLists<std::integer_sequence<int, is...>> {
  using type = Vec<Int_t<is>...>;
};

// More elements than clang allows in a fold expression: 2048.
using LongList = LongLists<std::make_integer_sequence<int, 2500>>::type;

template<class Seq>
struct AfterLongList;

template<int... is>
struct AfterLongList<std::integer_sequence<int, is...>> {
  using Merged = Merge<LongList, Vec<Int_t<is>>...>;
  using Expected = Merge2<LongList, Vec<Int_t<is>...>>;
  static constexpr bool areOfSameList =
      areSameLists<LongList, Vec<Int_t<is>>...>;
};

// Many short lists after a long one: the kind of each list is checked once.
using ShortAfterLong = AfterLongList<std::make_integer_sequence<int, 1200>>;
} // namespace

TEST(TListBasic_Build, MergeOfShortListsAfterLongList) {
  EXPECT_TRUE(
      (std::is_same_v<ShortAfterLong::Merged, ShortAfterLong::Expected>));
  EXPECT_TRUE(ShortAfterLong::areOfSameList);
}

TEST(TListBasic_Fold, LongList) {
  // 0 + 1 + ... + 2499 and 0 - (1 - (2 - ... - (2499 - 0))).
  EXPECT_EQ((FoldL<AddInts, Int_t<0>, LongList>::value), 2499 * 2500 / 2);
  EXPECT_EQ((FoldR<SubInts, LongList, Int_t<0>>::value), -1250);
  EXPECT_EQ((FoldL0<AddInts, LongList>::value), 2499 * 2500 / 2);
  EXPECT_EQ((FoldR0<SubInts, LongList>::value), -1250);
}

namespace {
template<class Seq>
struct PickedLists;

template<int... is>
struct PickedLists<std::integer_sequence<int, is...>> {
  using Reversed = Vec<Int_t<int(sizeof...(is)) - 1 - is>...>;
  using Evens = Vec<Int_t<2 * is>...>;
};

template<class T>
struct IsEven : std::bool_constant<T::value % 2 == 0> {};

using LongPicks = PickedLists<std::make_integer_sequence<int, 2500>>;
using HalfPicks = PickedLists<std::make_integer_sequence<int, 1250>>;
} // namespace

TEST(TListBasic_Slice, LongList) {
  EXPECT_TRUE((std::is_same_v<Reverse<LongList>, LongPicks::Reversed>));
  EXPECT_TRUE(
      (std::is_same_v<PopBack1<LongList>,
                      LongLists<std::make_integer_sequence<int, 2499>>::type>));
  EXPECT_TRUE((std::is_same_v<Filter<IsEven, LongList>, HalfPicks::Evens>));
  EXPECT_TRUE((std::is_same_v<Slice<LongList, EL::MakeList<int, 0, 2500, 2>>,
                              HalfPicks::Evens>));
  EXPECT_TRUE((std::is_same_v<Cut<LongList, EL::MakeList<int, 1, 2500, 2>>,
                              HalfPicks::Evens>));
}
