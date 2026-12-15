#include "Lists/Lists.h"

#include <gtest/gtest.h>
#include <limits>
#include <type_traits>

using ext::Values::Int_t;
using ext::Values::Type_t;
using ext::Values::Value_t;

namespace {

template<class... Ts>
struct Vec {};

template<class T, T... Es>
struct EVec {};

template<auto... Es>
struct AVec {};

template<class T>
struct isInt : std::bool_constant<std::is_same_v<T, int>> {};

template<class A, class B>
struct ValLess : std::bool_constant<(A::value < B::value)> {};

constexpr bool isOdd(int x) { return x % 2 != 0; }
constexpr bool less(int a, int b) { return a < b; }

template<auto A, auto B>
struct LessT : std::bool_constant<(A < B)> {};

template<auto E>
struct IsOddT : std::bool_constant<(E % 2 != 0)> {};

struct IsOddC {
  constexpr bool operator()(int x) const { return x % 2 != 0; }
};

struct LessC {
  constexpr bool operator()(auto a, auto b) const { return a < b; }
};

struct Methods {
  int g() const { return 0; }
  int k() const { return 0; }
  void f() const {}
  int h() { return 0; }
};

struct ValLessW {
  template<class A, class B>
  using type = ValLess<A, B>;
};

template<int V>
struct NoCopyRank {
  NoCopyRank() = delete;
  NoCopyRank(const NoCopyRank&) = delete;
  NoCopyRank(NoCopyRank&&) = delete;
  static constexpr int value = V;
};

template<class T>
struct Holder {
  T t;
};

template<class... Ts>
struct Fat : Holder<Ts>... {};

struct LessTW {
  template<auto A, auto B>
  using type = LessT<A, B>;
};

struct LessFW {
  static constexpr auto value = less;
};

struct LessCW {
  using type = LessC;
};

template<auto E>
using TwiceWrap = Int_t<static_cast<int>(E) * 2>;

} // namespace

//--------------------------------------------------------------------------------
// TL
//--------------------------------------------------------------------------------

TEST(ListsTL, IndicesAndIndexOf) {
  using L = Vec<int, char, int, double, int>;
  EXPECT_TRUE((std::is_same_v<ext::TL::IndicesOfIf<isInt, L>,
                              ext::EL::List<int, 0, 2, 4>>));
  EXPECT_EQ((ext::TL::IndexOfFirstIf<isInt, L>), 0);
  EXPECT_EQ((ext::TL::IndexOfLastIf<isInt, L>), 4);
  EXPECT_EQ((ext::TL::IndexOfFirstIf<isInt, Vec<char, double>>), -1);
  EXPECT_EQ((ext::TL::IndexOfLastIf<isInt, Vec<char>>), -1);

  EXPECT_TRUE(
      (std::is_same_v<ext::TL::IndicesOf<L, int>, ext::EL::List<int, 0, 2, 4>>));
  EXPECT_EQ((ext::TL::IndexOfFirst<L, int>), 0);
  EXPECT_EQ((ext::TL::IndexOfLast<L, int>), 4);
  EXPECT_EQ((ext::TL::IndexOfFirst<L, bool>), -1);
  EXPECT_EQ((ext::TL::IndexOfLast<L, bool>), -1);
  EXPECT_EQ((ext::TL::IndexOfFirst<Vec<>, int>), -1);
  EXPECT_EQ((ext::TL::IndexOfLast<Vec<>, int>), -1);
  EXPECT_EQ((ext::TL::IndexOfFirstIf<isInt, Vec<>>), -1);

  using ext::Values::Type_t;
  EXPECT_EQ((ext::TL::IndexOfLast_w<Type_t<L>, Type_t<int>>::value), 4);
  EXPECT_EQ((ext::TL::fast::IndexOfLast_w<Type_t<L>, Type_t<int>>::value), 4);
  EXPECT_EQ((ext::TL::fast::IndexOfFirstIf<isInt, L>), 0);
  EXPECT_EQ((ext::TL::fast::IndexOfLastIf<isInt, L>), 4);
}

TEST(ListsTL, EraseReplaceNoDuplicatesDiff) {
  using L = Vec<int, char, int, double, int>;
  EXPECT_TRUE((std::is_same_v<ext::TL::EraseFirst1<L, int>,
                              Vec<char, int, double, int>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::EraseLast1<L, int>,
                              Vec<int, char, int, double>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::EraseAll<L, int>, Vec<char, double>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::EraseFirst<L, int, 2>,
                              Vec<char, double, int>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::EraseLast<L, int, 2>,
                              Vec<int, char, double>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::EraseAllIf<isInt, L>, Vec<char, double>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Erase1At<L, 1>,
                              Vec<int, int, double, int>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Erase1At<L, 99>, L>));

  EXPECT_TRUE((std::is_same_v<ext::TL::ReplaceAt<L, ext::EL::List<int, 0, 4>, long>,
                              Vec<long, char, int, double, long>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::ReplaceFirst<L, int, long>,
                              Vec<long, char, int, double, int>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::ReplaceFirst1<L, int, long>,
                              Vec<long, char, int, double, int>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::ReplaceLast<L, int, long>,
                              Vec<int, char, int, double, long>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::ReplaceLast1<L, int, long>,
                              Vec<int, char, int, double, long>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::ReplaceAll<L, int, long>,
                              Vec<long, char, long, double, long>>));

  EXPECT_TRUE((std::is_same_v<ext::TL::NoDuplicates<Vec<int, char, int, char, double>>,
                              Vec<int, char, double>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::NoDuplicates<Vec<>>, Vec<>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::NoDuplicates<Vec<char, int, char, double, int>>,
                              Vec<char, int, double>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::NoDuplicates<Vec<void, int&, void, int[],
                                                         int&, int[], void>>,
                              Vec<void, int&, int[]>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::fast::NoDuplicates<Vec<int, int, int>>,
                              Vec<int>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Diff<Vec<int, int, char, int>, Vec<int, char>>,
                              Vec<int, int>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Diff<Vec<int, char, int, bool, int>,
                                           Vec<int, double, int, int, int>>,
                              Vec<char, bool>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Diff<Vec<void, int&, void, int()>,
                                           Vec<int(), void>>,
                              Vec<int&, void>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Diff<Vec<int, char>, Vec<>>,
                              Vec<int, char>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Diff<Vec<>, Vec<int>>, Vec<>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::fast::Diff<Vec<int, char>, Vec<char>>,
                              Vec<int>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Intersect2<Vec<int, char, int, double, int>,
                                                 Vec<int, int, char>>,
                              Vec<int, int, char>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Intersect2<Vec<int, char>, Vec<bool, double>>,
                              Vec<>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Intersect2<Vec<>, Vec<int>>, Vec<>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Intersect<Vec<int, char, int>>,
                              Vec<int, char, int>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Intersect<Vec<int, char, int, double, int>,
                                                Vec<int, int, char>>,
                              Vec<int, int, char>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Intersect<Vec<int, char, int>, Vec<int, int>,
                                                Vec<int, char>>,
                              Vec<int>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Intersect<Vec<int, char>, Vec<int>, Vec<char>,
                                                Vec<int, char>>,
                              Vec<>>));
}

TEST(ListsTL, Sort) {
  using Unsorted = Vec<Int_t<3>, Int_t<1>, Int_t<2>>;
  using Sorted = Vec<Int_t<1>, Int_t<2>, Int_t<3>>;
  EXPECT_TRUE((std::is_same_v<ext::TL::Sort<ValLess, Unsorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<typename ext::TL::Sort_t<ValLess, Unsorted>::type,
                              Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Sort_u<ValLessW, Type_t<Unsorted>>, Sorted>));
  EXPECT_TRUE((std::is_same_v<typename ext::TL::Sort_w<ValLessW, Type_t<Unsorted>>::type,
                              Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::TL::fast::Sort<ValLess, Unsorted>, Sorted>));

  EXPECT_TRUE((std::is_same_v<ext::TL::Sort<ValLess, Vec<>>, Vec<>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Sort<ValLess, Vec<Int_t<7>>>, Vec<Int_t<7>>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Sort<ValLess, Sorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Sort<ValLess, const Unsorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Sort<ValLess, ext::TL::List<Int_t<2>, Int_t<0>>>,
                              ext::TL::List<Int_t<0>, Int_t<2>>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::Sort<ValLess, Vec<Int_t<2>, Int_t<1>, Int_t<2>>>,
                              Vec<Int_t<1>, Int_t<2>, Int_t<2>>>));
  EXPECT_TRUE((std::is_same_v<
               ext::TL::Sort<ValLess, Fat<NoCopyRank<3>, NoCopyRank<1>, NoCopyRank<2>>>,
               Fat<NoCopyRank<1>, NoCopyRank<2>, NoCopyRank<3>>>));
}

TEST(ListsTL, PowerPairCProdJoin) {
  EXPECT_TRUE((std::is_same_v<ext::TL::PowerSet<Vec<>>, Vec<Vec<>>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::PowerSet<Vec<int, char>>,
                              Vec<Vec<>, Vec<int>, Vec<char>, Vec<int, char>>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::PowerSet<ext::TL::List<int, char>>,
                              ext::TL::List<ext::TL::List<>, ext::TL::List<int>,
                                           ext::TL::List<char>,
                                           ext::TL::List<int, char>>>));

  EXPECT_TRUE((std::is_same_v<ext::TL::PairSet<Vec<>>, Vec<>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::PairSet<Vec<int, char>>,
                              Vec<Vec<int, int>, Vec<int, char>, Vec<char, int>,
                                  Vec<char, char>>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::SymPairSet<Vec<int, char>>,
                              Vec<Vec<int, int>, Vec<int, char>, Vec<char, char>>>));

  EXPECT_TRUE((std::is_same_v<ext::TL::CProd2<Vec<int, char>, Vec<bool>>,
                              Vec<Vec<int, bool>, Vec<char, bool>>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::CProd<Vec<int, char>>,
                              Vec<Vec<int>, Vec<char>>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::CProd<Vec<>>, Vec<>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::CProd<Vec<int, char>, Vec<bool>>,
                              Vec<Vec<int, bool>, Vec<char, bool>>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::CProd<Vec<int, char>, Vec<bool>, Vec<long>>,
                              Vec<Vec<int, bool, long>, Vec<char, bool, long>>>));
  EXPECT_TRUE(
      (std::is_same_v<ext::TL::CProd<Vec<int>, Vec<char>, Vec<bool>, Vec<long>>,
                      Vec<Vec<int, char, bool, long>>>));

  EXPECT_TRUE((std::is_same_v<ext::TL::Join<Vec<Vec<int, char>, Vec<bool>, Vec<>>>,
                              Vec<int, char, bool>>));
}

TEST(ListsTL, Conversions) {
  using Wraps = Vec<Int_t<1>, Int_t<2>, Int_t<3>>;
  EXPECT_TRUE((std::is_same_v<ext::EL::FromTList<Wraps, EVec, int>, EVec<int, 1, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::FromTList0<Wraps, EVec>, EVec<int, 1, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::FromTList<Vec<>, EVec, int>, EVec<int>>));

  EXPECT_TRUE((std::is_same_v<ext::AL::FromTList<Wraps, AVec>, AVec<1, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::FromEList<EVec<int, 4, 5>, Vec>,
                              Vec<Value_t<int, 4>, Value_t<int, 5>>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::FromAList<AVec<4, 5>, Vec>,
                              Vec<Value_t<int, 4>, Value_t<int, 5>>>));

  EXPECT_TRUE((std::is_same_v<ext::TL::MapFromEL<TwiceWrap, EVec<int, 1, 2>, Vec>,
                              Vec<Int_t<2>, Int_t<4>>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::MapFromAL<TwiceWrap, AVec<1, 2>, Vec>,
                              Vec<Int_t<2>, Int_t<4>>>));
}

//--------------------------------------------------------------------------------
// EL
//--------------------------------------------------------------------------------

TEST(ListsEL, IndicesAndIndexOf) {
  using L = EVec<int, 1, 2, 3, 2, 1>;
  EXPECT_TRUE(
      (std::is_same_v<ext::EL::IndicesOfIfF<isOdd, L>, EVec<int, 0, 2, 4>>));
  EXPECT_TRUE(
      (std::is_same_v<ext::EL::IndicesOfIfT<IsOddT, L>, EVec<int, 0, 2, 4>>));
  EXPECT_TRUE(
      (std::is_same_v<ext::EL::IndicesOfIfC<IsOddC, L>, EVec<int, 0, 2, 4>>));
  EXPECT_EQ((ext::EL::IndexOfFirstIfF<isOdd, L>), 0);
  EXPECT_EQ((ext::EL::IndexOfFirstIfT<IsOddT, L>), 0);
  EXPECT_EQ((ext::EL::IndexOfFirstIfC<IsOddC, L>), 0);
  EXPECT_EQ((ext::EL::IndexOfLastIfF<isOdd, L>), 4);
  EXPECT_EQ((ext::EL::IndexOfLastIfT<IsOddT, L>), 4);
  EXPECT_EQ((ext::EL::IndexOfLastIfC<IsOddC, L>), 4);
  EXPECT_EQ((ext::EL::IndexOfFirstIfT<IsOddT, EVec<int, 2, 4>>), -1);

  EXPECT_TRUE((std::is_same_v<ext::EL::IndicesOf<L, 2>, EVec<int, 1, 3>>));
  EXPECT_EQ((ext::EL::IndexOfFirst<L, 2>), 1);
  EXPECT_EQ((ext::EL::IndexOfLast<L, 1>), 4);
  EXPECT_EQ((ext::EL::IndexOfFirst<L, 9>), -1);
}

TEST(ListsEL, EraseReplaceNoDuplicatesDiff) {
  using L = EVec<int, 1, 2, 1, 3, 1>;
  EXPECT_TRUE((std::is_same_v<ext::EL::EraseFirst1<L, 1>, EVec<int, 2, 1, 3, 1>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::EraseLast1<L, 1>, EVec<int, 1, 2, 1, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::EraseAll<L, 1>, EVec<int, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::EraseFirst<L, 1, 2>, EVec<int, 2, 3, 1>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::EraseLast<L, 1, 2>, EVec<int, 1, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Erase1At<L, 1>, EVec<int, 1, 1, 3, 1>>));

  EXPECT_TRUE((std::is_same_v<ext::EL::ReplaceAt<L, ext::EL::List<int, 0, 4>, 9>,
                              EVec<int, 9, 2, 1, 3, 9>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::ReplaceFirst<L, 1, 9>, EVec<int, 9, 2, 1, 3, 1>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::ReplaceFirst1<L, 1, 9>, EVec<int, 9, 2, 1, 3, 1>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::ReplaceLast<L, 1, 9>, EVec<int, 1, 2, 1, 3, 9>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::ReplaceLast1<L, 1, 9>, EVec<int, 1, 2, 1, 3, 9>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::ReplaceAll<L, 1, 9>, EVec<int, 9, 2, 9, 3, 9>>));

  EXPECT_TRUE((std::is_same_v<ext::EL::NoDuplicates<EVec<int, 1, 2, 1, 3, 2>>,
                              EVec<int, 1, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::NoDuplicates<EVec<int>>, EVec<int>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::NoDuplicates<EVec<int, 2, 1, 2, 3, 1>>,
                              EVec<int, 2, 1, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Diff<EVec<int, 1, 1, 2, 1>, EVec<int, 1, 2>>,
                              EVec<int, 1, 1>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Intersect2<EVec<int, 1, 2, 1, 3, 1>,
                                                 EVec<int, 1, 1, 2>>,
                              EVec<int, 1, 1, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Intersect2<EVec<int, 1, 2>, EVec<int, 9>>,
                              EVec<int>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Intersect2<EVec<int>, EVec<int, 1>>, EVec<int>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Intersect<EVec<int, 1, 2, 1>>,
                              EVec<int, 1, 2, 1>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Intersect<EVec<int, 1, 2, 1, 3, 1>,
                                                EVec<int, 1, 1, 2>>,
                              EVec<int, 1, 1, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Intersect<EVec<int, 1, 2, 1>, EVec<int, 1, 1>,
                                                EVec<int, 1, 2>>,
                              EVec<int, 1>>));
}

TEST(ListsEL, Sort) {
  using Unsorted = EVec<int, 3, 1, 2>;
  using Sorted = EVec<int, 1, 2, 3>;
  EXPECT_TRUE((std::is_same_v<ext::EL::SortT<LessT, Unsorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortF<less, Unsorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortC<LessC, Unsorted>, Sorted>));
  EXPECT_TRUE(
      (std::is_same_v<typename ext::EL::SortT_t<LessT, Unsorted>::type, Sorted>));
  EXPECT_TRUE(
      (std::is_same_v<typename ext::EL::SortF_t<less, Unsorted>::type, Sorted>));
  EXPECT_TRUE(
      (std::is_same_v<typename ext::EL::SortC_t<LessC, Unsorted>::type, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortT_u<LessTW, Type_t<Unsorted>>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortF_u<LessFW, Type_t<Unsorted>>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortC_u<LessCW, Type_t<Unsorted>>, Sorted>));
  EXPECT_TRUE((std::is_same_v<typename ext::EL::SortT_w<LessTW, Type_t<Unsorted>>::type,
                              Sorted>));
  EXPECT_TRUE((std::is_same_v<typename ext::EL::SortF_w<LessFW, Type_t<Unsorted>>::type,
                              Sorted>));
  EXPECT_TRUE((std::is_same_v<typename ext::EL::SortC_w<LessCW, Type_t<Unsorted>>::type,
                              Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::EL::fast::SortT<LessT, Unsorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::EL::fast::SortF<less, Unsorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::EL::fast::SortC<LessC, Unsorted>, Sorted>));

  EXPECT_TRUE((std::is_same_v<ext::EL::SortT<LessT, EVec<int>>, EVec<int>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortF<less, EVec<int>>, EVec<int>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortC<LessC, EVec<int>>, EVec<int>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortT<LessT, EVec<int, 7>>, EVec<int, 7>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortF<less, EVec<int, 7>>, EVec<int, 7>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortC<LessC, EVec<int, 7>>, EVec<int, 7>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortT<LessT, Sorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortF<less, const Unsorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortT<LessT, ext::EL::List<int, 2, 0>>,
                              ext::EL::List<int, 0, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortF<less, ext::EL::List<int, 2, 0>>,
                              ext::EL::List<int, 0, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortC<LessC, ext::EL::List<int, 2, 0>>,
                              ext::EL::List<int, 0, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortT<LessT, EVec<int, 2, 1, 2>>,
                              EVec<int, 1, 2, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortF<less, EVec<int, 2, 1, 2>>,
                              EVec<int, 1, 2, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortC<LessC, EVec<int, 2, 1, 2>>,
                              EVec<int, 1, 2, 2>>));
}

TEST(ListsEL, PowerPairCProdJoin) {
  EXPECT_TRUE((std::is_same_v<ext::EL::PowerSet<EVec<int>>,
                              ext::TL::List<EVec<int>>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::PowerSet<EVec<int, 1, 2>>,
                              ext::TL::List<EVec<int>, EVec<int, 1>, EVec<int, 2>,
                                           EVec<int, 1, 2>>>));

  EXPECT_TRUE((std::is_same_v<ext::EL::PairSet<EVec<int>>, ext::TL::List<>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::PairSet<EVec<int, 1, 2>>,
                              ext::TL::List<EVec<int, 1, 1>, EVec<int, 1, 2>,
                                           EVec<int, 2, 1>, EVec<int, 2, 2>>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SymPairSet<EVec<int>>, ext::TL::List<>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SymPairSet<EVec<int, 1, 2>>,
                              ext::TL::List<EVec<int, 1, 1>, EVec<int, 1, 2>,
                                           EVec<int, 2, 2>>>));

  EXPECT_TRUE((std::is_same_v<ext::EL::CProd2<EVec<int, 1, 2>, EVec<int, 3>>,
                              ext::TL::List<EVec<int, 1, 3>, EVec<int, 2, 3>>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::CProd<EVec<int, 1, 2>>,
                              ext::TL::List<EVec<int, 1>, EVec<int, 2>>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::CProd<EVec<int>>, ext::TL::List<>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::CProd<EVec<int, 1, 2>, EVec<int, 3>>,
                              ext::TL::List<EVec<int, 1, 3>, EVec<int, 2, 3>>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::CProd<EVec<int, 1, 2>, EVec<int, 3>, EVec<int, 4>>,
                              ext::TL::List<EVec<int, 1, 3, 4>, EVec<int, 2, 3, 4>>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::CProd<EVec<int, 1>, EVec<int, 2>, EVec<int, 3>,
                                           EVec<int, 4>>,
                              ext::TL::List<EVec<int, 1, 2, 3, 4>>>));

  EXPECT_TRUE((std::is_same_v<ext::EL::Join<Vec<EVec<int, 1, 2>, EVec<int, 3>, EVec<int>>>,
                              EVec<int, 1, 2, 3>>));
}

TEST(ListsEL, Conversions) {
  EXPECT_TRUE((std::is_same_v<ext::AL::FromEList<EVec<int, 1, 2>, AVec>, AVec<1, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::FromAList<AVec<1, 2>, EVec, int>, EVec<int, 1, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::FromAList0<AVec<1, 2, 3>, EVec>,
                              EVec<int, 1, 2, 3>>));
}

TEST(ListsTL, RemoveCVRec) {
  EXPECT_TRUE((std::is_same_v<ext::TL::RemoveCVRec<ext::EL::List<const int>>,
                              ext::EL::List<int>>));
  EXPECT_TRUE(
      (std::is_same_v<ext::TL::RemoveCVRec<ext::EL::List<const int, 1>>,
                      ext::EL::List<int, 1>>));
  EXPECT_TRUE((std::is_same_v<
               ext::TL::RemoveCVRec<const ext::EL::List<const int>>,
               ext::EL::List<int>>));
  EXPECT_TRUE((std::is_same_v<
               ext::TL::RemoveCVRec<volatile ext::EL::List<volatile int>>,
               ext::EL::List<int>>));
  EXPECT_TRUE((std::is_same_v<ext::TL::RemoveCVRec<ext::TL::List<const int>>,
                              ext::TL::List<int>>));
  EXPECT_TRUE((std::is_same_v<
               ext::TL::RemoveCVRec<
                   ext::TL::List<ext::EL::List<const int>,
                                 ext::EL::List<const int, 1>>>,
               ext::TL::List<ext::EL::List<int>, ext::EL::List<int, 1>>>));
}

//--------------------------------------------------------------------------------
// AL
//--------------------------------------------------------------------------------

TEST(ListsAL, IndicesAndIndexOf) {
  using L = AVec<1, 2, 3, 2, 1>;
  EXPECT_TRUE((std::is_same_v<ext::AL::IndicesOfIfF<isOdd, L>, AVec<0, 2, 4>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::IndicesOfIfT<IsOddT, L>, AVec<0, 2, 4>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::IndicesOfIfC<IsOddC, L>, AVec<0, 2, 4>>));
  EXPECT_EQ((ext::AL::IndexOfFirstIfF<isOdd, L>), 0);
  EXPECT_EQ((ext::AL::IndexOfFirstIfT<IsOddT, L>), 0);
  EXPECT_EQ((ext::AL::IndexOfFirstIfC<IsOddC, L>), 0);
  EXPECT_EQ((ext::AL::IndexOfLastIfF<isOdd, L>), 4);
  EXPECT_EQ((ext::AL::IndexOfLastIfT<IsOddT, L>), 4);
  EXPECT_EQ((ext::AL::IndexOfLastIfC<IsOddC, L>), 4);
  EXPECT_EQ((ext::AL::IndexOfFirstIfT<IsOddT, AVec<2, 4>>), -1);

  EXPECT_TRUE((std::is_same_v<ext::AL::IndicesOf<L, 2>, AVec<1, 3>>));
  EXPECT_EQ((ext::AL::IndexOfFirst<L, 2>), 1);
  EXPECT_EQ((ext::AL::IndexOfLast<L, 1>), 4);
  EXPECT_EQ((ext::AL::IndexOfFirst<AVec<'a', 1L>, 1L>), 1);
  EXPECT_EQ((ext::AL::IndexOfFirst<AVec<1, 1L>, 1L>), 1);

  using M = AVec<&Methods::g, &Methods::f, &Methods::h, &Methods::k, &Methods::f>;
  EXPECT_TRUE((std::is_same_v<ext::AL::IndicesOf<M, &Methods::f>, AVec<1, 4>>));
  EXPECT_EQ((ext::AL::IndexOfFirst<M, &Methods::k>), 3);
  EXPECT_EQ((ext::AL::IndexOfLast<M, &Methods::f>), 4);
  EXPECT_EQ((ext::AL::IndexOfFirst<AVec<&Methods::g>, &Methods::h>), -1);
}

TEST(ListsAL, EraseReplaceNoDuplicatesDiff) {
  using L = AVec<1, 2, 1, 3, 1>;
  EXPECT_TRUE((std::is_same_v<ext::AL::EraseFirst1<L, 1>, AVec<2, 1, 3, 1>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::EraseLast1<L, 1>, AVec<1, 2, 1, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::EraseAll<L, 1>, AVec<2, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::EraseFirst<L, 1, 2>, AVec<2, 3, 1>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::EraseLast<L, 1, 2>, AVec<1, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Erase1At<L, 1>, AVec<1, 1, 3, 1>>));

  EXPECT_TRUE(
      (std::is_same_v<ext::AL::ReplaceAt<L, AVec<0, 4>, 9>, AVec<9, 2, 1, 3, 9>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::ReplaceFirst<L, 1, 9>, AVec<9, 2, 1, 3, 1>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::ReplaceFirst1<L, 1, 9>, AVec<9, 2, 1, 3, 1>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::ReplaceLast<L, 1, 9>, AVec<1, 2, 1, 3, 9>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::ReplaceLast1<L, 1, 9>, AVec<1, 2, 1, 3, 9>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::ReplaceAll<L, 1, 9>, AVec<9, 2, 9, 3, 9>>));

  EXPECT_TRUE((std::is_same_v<ext::AL::NoDuplicates<AVec<1, 2, 1, 3, 2>>, AVec<1, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::NoDuplicates<AVec<>>, AVec<>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::NoDuplicates<AVec<2, 1, 2, 3, 1>>, AVec<2, 1, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::NoDuplicates<AVec<1, 1u, 1, 'a', 1u>>,
                              AVec<1, 1u, 'a'>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Diff<AVec<1, 1, 2, 1>, AVec<1, 2>>, AVec<1, 1>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Intersect2<AVec<1, 2, 1, 3, 1>, AVec<1, 1, 2>>,
                              AVec<1, 1, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Intersect2<AVec<1, 2>, AVec<9>>, AVec<>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Intersect2<AVec<>, AVec<1>>, AVec<>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Intersect<AVec<1, 2, 1>>, AVec<1, 2, 1>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Intersect<AVec<1, 2, 1, 3, 1>, AVec<1, 1, 2>>,
                              AVec<1, 1, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Intersect<AVec<1, 2, 1>, AVec<1, 1>, AVec<1, 2>>,
                              AVec<1>>));
}

TEST(ListsAL, Sort) {
  using Unsorted = AVec<3, 1, 2>;
  using Sorted = AVec<1, 2, 3>;
  EXPECT_TRUE((std::is_same_v<ext::AL::SortT<LessT, Unsorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortF<less, Unsorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortC<LessC, Unsorted>, Sorted>));
  EXPECT_TRUE(
      (std::is_same_v<typename ext::AL::SortT_t<LessT, Unsorted>::type, Sorted>));
  EXPECT_TRUE(
      (std::is_same_v<typename ext::AL::SortF_t<less, Unsorted>::type, Sorted>));
  EXPECT_TRUE(
      (std::is_same_v<typename ext::AL::SortC_t<LessC, Unsorted>::type, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortT_u<LessTW, Type_t<Unsorted>>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortF_u<LessFW, Type_t<Unsorted>>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortC_u<LessCW, Type_t<Unsorted>>, Sorted>));
  EXPECT_TRUE((std::is_same_v<typename ext::AL::SortT_w<LessTW, Type_t<Unsorted>>::type,
                              Sorted>));
  EXPECT_TRUE((std::is_same_v<typename ext::AL::SortF_w<LessFW, Type_t<Unsorted>>::type,
                              Sorted>));
  EXPECT_TRUE((std::is_same_v<typename ext::AL::SortC_w<LessCW, Type_t<Unsorted>>::type,
                              Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::AL::fast::SortT<LessT, Unsorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::AL::fast::SortF<less, Unsorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::AL::fast::SortC<LessC, Unsorted>, Sorted>));

  EXPECT_TRUE((std::is_same_v<ext::AL::SortT<LessT, AVec<>>, AVec<>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortF<less, AVec<>>, AVec<>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortC<LessC, AVec<>>, AVec<>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortT<LessT, AVec<7>>, AVec<7>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortF<less, AVec<7>>, AVec<7>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortC<LessC, AVec<7>>, AVec<7>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortT<LessT, Sorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortF<less, const Unsorted>, Sorted>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortT<LessT, ext::AL::List<2, 0>>,
                              ext::AL::List<0, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortF<less, ext::AL::List<2, 0>>,
                              ext::AL::List<0, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortC<LessC, ext::AL::List<2, 0>>,
                              ext::AL::List<0, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortT<LessT, AVec<3, 1L, 2>>, AVec<1L, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortC<LessC, AVec<3, 1L, 2>>, AVec<1L, 2, 3>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortT<LessT, AVec<2, 1, 2>>, AVec<1, 2, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortF<less, AVec<2, 1, 2>>, AVec<1, 2, 2>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortC<LessC, AVec<2, 1, 2>>, AVec<1, 2, 2>>));
}

TEST(ListsAL, PowerPairCProdJoin) {
  EXPECT_TRUE((std::is_same_v<ext::AL::PowerSet<AVec<>>, ext::TL::List<AVec<>>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::PowerSet<AVec<1, 2>>,
                              ext::TL::List<AVec<>, AVec<1>, AVec<2>, AVec<1, 2>>>));

  EXPECT_TRUE((std::is_same_v<ext::AL::PairSet<AVec<>>, ext::TL::List<>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::PairSet<AVec<1, 2>>,
                              ext::TL::List<AVec<1, 1>, AVec<1, 2>, AVec<2, 1>,
                                           AVec<2, 2>>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SymPairSet<AVec<>>, ext::TL::List<>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SymPairSet<AVec<1, 2>>,
                              ext::TL::List<AVec<1, 1>, AVec<1, 2>, AVec<2, 2>>>));

  EXPECT_TRUE((std::is_same_v<ext::AL::CProd2<AVec<1, 2>, AVec<3>>,
                              ext::TL::List<AVec<1, 3>, AVec<2, 3>>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::CProd<AVec<1, 2>>,
                              ext::TL::List<AVec<1>, AVec<2>>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::CProd<AVec<>>, ext::TL::List<>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::CProd<AVec<1, 2>, AVec<3>>,
                              ext::TL::List<AVec<1, 3>, AVec<2, 3>>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::CProd<AVec<1, 2>, AVec<3>, AVec<4>>,
                              ext::TL::List<AVec<1, 3, 4>, AVec<2, 3, 4>>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::CProd<AVec<1>, AVec<2>, AVec<3>, AVec<4>>,
                              ext::TL::List<AVec<1, 2, 3, 4>>>));

  EXPECT_TRUE((std::is_same_v<ext::AL::Join<Vec<AVec<1, 2>, AVec<3>, AVec<>>>,
                              AVec<1, 2, 3>>));
}

namespace {
template<int>
struct X {};

template<class A, class B>
struct XLess;

template<int a, int b>
struct XLess<X<a>, X<b>> : std::bool_constant<(a < b)> {};

template<class A, class B>
struct XHalfLess;

template<int a, int b>
struct XHalfLess<X<a>, X<b>> : std::bool_constant<(a / 2 < b / 2)> {};

template<auto A, auto B>
struct HalfLessT : std::bool_constant<(A / 2 < B / 2)> {};

constexpr bool halfLess(int a, int b) { return a / 2 < b / 2; }

struct HalfLessC {
  constexpr bool operator()(auto a, auto b) const { return a / 2 < b / 2; }
};

// List templates that the algorithms MUST NOT instantiate.
template<class...>
struct Decl;

template<class...>
struct Final final {};

template<class... Ts>
  requires(sizeof...(Ts) != 2)
struct NoPairs {};

template<template<class...> class L>
void expectWorksWithoutInstantiation() {
  namespace TL = ext::TL;
  using V = L<X<2>, X<0>, X<1>, X<0>>;
  EXPECT_TRUE((std::is_same_v<TL::At<V, 2>, X<1>>));
  EXPECT_TRUE((std::is_same_v<TL::Back<V>, X<0>>));
  EXPECT_TRUE((std::is_same_v<TL::Reverse<V>, L<X<0>, X<1>, X<0>, X<2>>>));
  EXPECT_TRUE((std::is_same_v<TL::Head<V, 2>, L<X<2>, X<0>>>));
  EXPECT_TRUE((std::is_same_v<TL::Tail<V, 1>, L<X<0>>>));
  EXPECT_TRUE((std::is_same_v<TL::PopBack1<V>, L<X<2>, X<0>, X<1>>>));
  EXPECT_TRUE((std::is_same_v<TL::Sort<XLess, V>, L<X<0>, X<0>, X<1>, X<2>>>));
  EXPECT_EQ((TL::IndexOfFirst<V, X<0>>), 1);
  EXPECT_EQ((TL::IndexOfLast<V, X<0>>), 3);
  EXPECT_TRUE((std::is_same_v<TL::Diff<V, L<X<0>>>, L<X<2>, X<1>, X<0>>>));
  EXPECT_TRUE((std::is_same_v<TL::EraseFirst1<V, X<0>>, L<X<2>, X<1>, X<0>>>));
  EXPECT_TRUE((std::is_same_v<TL::ReplaceFirst<V, X<0>, int>,
                              L<X<2>, int, X<1>, X<0>>>));
  EXPECT_TRUE((std::is_same_v<TL::ReplaceAt<V, ext::EL::List<int, 0, 3>, int>,
                              L<int, X<0>, X<1>, int>>));
  EXPECT_TRUE((std::is_same_v<TL::PopFront<V, 3>, L<X<0>>>));
  EXPECT_TRUE((std::is_same_v<TL::Merge<L<X<0>>, L<>, L<X<1>, X<2>>>,
                              L<X<0>, X<1>, X<2>>>));
  EXPECT_TRUE(
      (std::is_same_v<TL::Join<L<L<X<0>>, L<X<1>, X<2>>>>, L<X<0>, X<1>, X<2>>>));
}

template<class Seq>
struct LongListImpl;

template<int... is>
struct LongListImpl<std::integer_sequence<int, is...>> {
  using type = ext::TL::List<X<is>...>;
};

// Longer than clang's limit of 2048 operands of a fold expression.
using LongList =
    typename LongListImpl<std::make_integer_sequence<int, 2500>>::type;

// Longer than the default depth of template instantiation: 900 for gcc, 1024
// for clang.
using DeepList =
    typename LongListImpl<std::make_integer_sequence<int, 1200>>::type;

// Long enough to be grouped by the names of the types.
template<class Seq>
struct TwiceImpl;

template<int... is>
struct TwiceImpl<std::integer_sequence<int, is...>> {
  using type = ext::TL::List<X<is % 300>...>;
};

using Twice = typename TwiceImpl<std::make_integer_sequence<int, 600>>::type;
using Once = typename LongListImpl<std::make_integer_sequence<int, 300>>::type;

// gcc gives these types equal names.
using Unnamed1 = struct {
  int a;
};
using Unnamed2 = struct {
  int a;
};

template<int i>
using UnnamedOr =
    std::conditional_t<i % 3 == 0, Unnamed1,
                       std::conditional_t<i % 3 == 1, Unnamed2, X<i>>>;

template<class Seq>
struct UnnamedImpl;

template<int... is>
struct UnnamedImpl<std::integer_sequence<int, is...>> {
  using type = ext::TL::List<UnnamedOr<is>...>;
  using Unique = ext::TL::List<Unnamed1, Unnamed2, X<is * 3 + 2>...>;
};

using Unnamed = UnnamedImpl<std::make_integer_sequence<int, 300>>::type;
using UnnamedOnce =
    UnnamedImpl<std::make_integer_sequence<int, 100>>::Unique;

template<class A, class B>
using SecondOf = B;

template<class A, class B>
using FirstOf = A;
} // namespace

TEST(ListsTL, DeclaredOnlyListTemplate) {
  expectWorksWithoutInstantiation<Decl>();
}

TEST(ListsTL, FinalListTemplate) {
  expectWorksWithoutInstantiation<Final>();
}

// Zip makes pairs of the list template by definition, so it is not checked
// here.
TEST(ListsTL, ConstrainedListTemplate) {
  namespace TL = ext::TL;
  using V = NoPairs<X<2>, X<0>, X<1>>;
  EXPECT_EQ((TL::IndexOfFirst<V, X<0>>), 1);
  EXPECT_TRUE((std::is_same_v<TL::Reverse<V>, NoPairs<X<1>, X<0>, X<2>>>));
  EXPECT_TRUE((std::is_same_v<TL::Sort<XLess, V>, NoPairs<X<0>, X<1>, X<2>>>));
  EXPECT_TRUE(
      (std::is_same_v<TL::ReplaceAll<V, X<0>, int>, NoPairs<X<2>, int, X<1>>>));
}

TEST(ListsTL, LongList) {
  namespace TL = ext::TL;
  EXPECT_TRUE((TL::Contains<LongList, X<2499>>));
  EXPECT_FALSE((TL::Contains<LongList, int>));
  EXPECT_EQ((TL::Count<LongList, X<7>>), 1);
  EXPECT_EQ((TL::IndexOfFirst<LongList, X<2499>>), 2499);
  EXPECT_EQ((TL::IndexOfLast<LongList, X<0>>), 0);
  EXPECT_EQ((TL::IndexOfFirstIf<std::is_class, LongList>), 0);
  EXPECT_EQ((TL::IndexOfLastIf<std::is_class, LongList>), 2499);
  EXPECT_EQ((TL::CountIf<std::is_class, LongList>), 2500);
  EXPECT_TRUE((TL::ifAll<std::is_class, LongList>));
  EXPECT_TRUE((TL::ifExists<std::is_class, LongList>));
  EXPECT_FALSE((TL::ifNone<std::is_class, LongList>));
  EXPECT_TRUE((std::is_same_v<TL::Back<LongList>, X<2499>>));
  EXPECT_TRUE((std::is_same_v<TL::Front<TL::Tail<LongList, 500>>, X<2000>>));
  using Last = TL::Tail<LongList, 300>;
  EXPECT_TRUE((std::is_same_v<TL::Sort<XLess, TL::Reverse<Last>>, Last>));
  EXPECT_TRUE(
      (std::is_same_v<TL::Sort<XHalfLess, TL::List<X<5>, X<1>, X<4>, X<0>,
                                                   X<3>, X<2>>>,
                      TL::List<X<1>, X<0>, X<3>, X<2>, X<5>, X<4>>>));
  EXPECT_TRUE(
      (std::is_same_v<TL::PopFront<LongList, 2499>, TL::List<X<2499>>>));
  EXPECT_TRUE((std::is_same_v<TL::Join<TL::Split<LongList>>, LongList>));
}

TEST(ListsTL, DeepList) {
  namespace TL = ext::TL;
  EXPECT_EQ((TL::Size<TL::Filter<std::is_class, DeepList>>), 1200);
  EXPECT_TRUE((TL::hasNoDuplicates<DeepList>));
  EXPECT_TRUE((std::is_same_v<TL::NoDuplicates<DeepList>, DeepList>));
  EXPECT_TRUE((std::is_same_v<TL::Diff<DeepList, TL::List<X<0>, int>>,
                              TL::PopFront1<DeepList>>));
  EXPECT_TRUE(
      (std::is_same_v<TL::EraseAll<DeepList, X<0>>, TL::PopFront1<DeepList>>));
  EXPECT_EQ((ext::EL::Size<TL::IndicesOfIf<std::is_class, DeepList>>), 1200);
  EXPECT_TRUE((std::is_same_v<TL::IndicesOf<DeepList, X<1199>>,
                              ext::EL::List<int, 1199>>));
  EXPECT_TRUE((std::is_same_v<TL::Cut<DeepList, ext::EL::List<int, 0>>,
                              TL::PopFront1<DeepList>>));
  EXPECT_TRUE((std::is_same_v<TL::FoldL<SecondOf, int, DeepList>, X<1199>>));
  EXPECT_TRUE((std::is_same_v<TL::FoldR<FirstOf, DeepList, int>, X<0>>));
  EXPECT_TRUE((std::is_same_v<TL::Intersect2<DeepList, DeepList>, DeepList>));
  EXPECT_TRUE(
      (std::is_same_v<TL::Intersect<DeepList, TL::List<X<5>, int, X<0>>>,
                      TL::List<X<0>, X<5>>>));
}

TEST(ListsTL, LongListDuplicates) {
  namespace TL = ext::TL;
  EXPECT_TRUE((TL::hasNoDuplicates<Once>));
  EXPECT_FALSE((TL::hasNoDuplicates<Twice>));
  EXPECT_TRUE((std::is_same_v<TL::NoDuplicates<Twice>, Once>));
  EXPECT_TRUE((std::is_same_v<TL::Diff<Twice, Once>, Once>));
  EXPECT_TRUE((std::is_same_v<TL::Diff<Once, Twice>, TL::List<>>));
  EXPECT_TRUE((std::is_same_v<TL::Intersect2<Twice, Once>, Once>));
  EXPECT_TRUE((std::is_same_v<TL::Intersect2<Once, Twice>, Once>));
  EXPECT_EQ((TL::Size<TL::Intersect2<Twice, Twice>>), 600);
  EXPECT_FALSE((TL::hasNoDuplicates<Unnamed>));
  EXPECT_TRUE((TL::hasNoDuplicates<UnnamedOnce>));
  EXPECT_TRUE((std::is_same_v<TL::NoDuplicates<Unnamed>, UnnamedOnce>));
  EXPECT_TRUE(
      (std::is_same_v<TL::Diff<Unnamed, TL::List<Unnamed2, Unnamed2, X<2>>>,
                      TL::Cut<Unnamed, ext::EL::List<int, 1, 2, 4>>>));
  EXPECT_TRUE((std::is_same_v<TL::Intersect2<UnnamedOnce, Unnamed>,
                              UnnamedOnce>));
}

namespace {
enum class Sign : signed char { Minus = -100, Zero = 0, Plus = 100 };

constexpr int intMin = std::numeric_limits<int>::min();
constexpr int intMax = std::numeric_limits<int>::max();
constexpr auto ullMax = std::numeric_limits<unsigned long long>::max();
constexpr double quietNan = std::numeric_limits<double>::quiet_NaN();

template<class Seq>
struct LongValueListsImpl;

template<int... is>
struct LongValueListsImpl<std::integer_sequence<int, is...>> {
  using EDown = EVec<int, -is...>;
  using EHalves = EVec<int, (is / 2)...>;
  using ADown = AVec<-is...>;
  using ADownLong = AVec<-long(is)...>;
  using AHalves = AVec<(is / 2)...>;
};

using LongValueLists =
    LongValueListsImpl<std::make_integer_sequence<int, 2500>>;
} // namespace

TEST(ListsEL, OrderedElements) {
  using L = EVec<int, 5, -3, 7, -3, 5, intMin, intMax>;
  EXPECT_EQ((ext::EL::Count<L, -3>), 2);
  EXPECT_EQ((ext::EL::Count<L, 0>), 0);
  EXPECT_TRUE((ext::EL::Contains<L, intMin>));
  EXPECT_TRUE((ext::EL::Contains<L, intMax>));
  EXPECT_FALSE((ext::EL::hasNoDuplicates<L>));
  EXPECT_TRUE((ext::EL::hasNoDuplicates<EVec<int, intMax, -1, intMin, 0>>));
  EXPECT_EQ((ext::EL::IndexOfFirst<L, 5>), 0);
  EXPECT_EQ((ext::EL::IndexOfLast<L, 5>), 4);
  EXPECT_EQ((ext::EL::IndexOfLast<L, -3>), 3);
  EXPECT_EQ((ext::EL::IndexOfLast<L, 0>), -1);
  EXPECT_TRUE((std::is_same_v<ext::EL::NoDuplicates<L>,
                              EVec<int, 5, -3, 7, intMin, intMax>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Diff<L, EVec<int, 5, -3, 9, intMax>>,
                              EVec<int, 7, -3, 5, intMin>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Diff<L, EVec<int>>, L>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Diff<EVec<int>, L>, EVec<int>>));

  using S = EVec<Sign, Sign::Plus, Sign::Minus, Sign::Zero, Sign::Minus>;
  EXPECT_EQ((ext::EL::Count<S, Sign::Minus>), 2);
  EXPECT_EQ((ext::EL::IndexOfLast<S, Sign::Minus>), 3);
  EXPECT_TRUE((std::is_same_v<ext::EL::NoDuplicates<S>,
                              EVec<Sign, Sign::Plus, Sign::Minus, Sign::Zero>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Diff<S, EVec<Sign, Sign::Minus>>,
                              EVec<Sign, Sign::Plus, Sign::Zero, Sign::Minus>>));

  using U = EVec<unsigned long long, ullMax, 0, ullMax, 1>;
  EXPECT_EQ((ext::EL::IndexOfLast<U, ullMax>), 2);
  EXPECT_TRUE(
      (std::is_same_v<ext::EL::NoDuplicates<U>,
                      EVec<unsigned long long, ullMax, 0, 1>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::NoDuplicates<EVec<bool, true, false, true>>,
                              EVec<bool, true, false>>));

  EXPECT_EQ((ext::EL::fast::Count<L, -3>), 2);
  EXPECT_TRUE((ext::EL::fast::Contains<L, intMin>));
  EXPECT_FALSE((ext::EL::fast::hasNoDuplicates<L>));
  EXPECT_EQ((ext::EL::fast::IndexOfFirst<L, 7>), 2);
  EXPECT_EQ((ext::EL::fast::IndexOfLast<L, -3>), 3);
  EXPECT_TRUE((std::is_same_v<ext::EL::fast::NoDuplicates<L>,
                              EVec<int, 5, -3, 7, intMin, intMax>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::fast::Diff<L, EVec<int, 5>>,
                              EVec<int, -3, 7, -3, 5, intMin, intMax>>));
}

// Floating point elements are compared by ==, not by their representation.
TEST(ListsEL, FloatingPointElements) {
  EXPECT_TRUE((ext::EL::Contains<EVec<double, 0.0>, -0.0>));
  EXPECT_FALSE((ext::EL::hasNoDuplicates<EVec<double, 0.0, -0.0>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::NoDuplicates<EVec<double, 0.0, -0.0>>,
                              EVec<double, 0.0>>));
  EXPECT_FALSE((ext::EL::Contains<EVec<double, quietNan>, quietNan>));
  EXPECT_EQ((ext::EL::Count<EVec<double, quietNan, 1.0, quietNan>, quietNan>), 0);
  EXPECT_EQ((ext::EL::IndexOfFirst<EVec<double, quietNan>, quietNan>), -1);
  EXPECT_TRUE((ext::EL::hasNoDuplicates<EVec<double, quietNan, quietNan>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::NoDuplicates<EVec<double, quietNan, quietNan>>,
                              EVec<double, quietNan, quietNan>>));
  EXPECT_EQ((ext::EL::IndexOfLast<EVec<double, -0.0, 1.0, 0.0>, 0.0>), 2);

  constexpr double inf = std::numeric_limits<double>::infinity();
  using D = EVec<double, 2.5, -inf, -1.5, quietNan, inf, -1.5, 1e-300, 2.5>;
  EXPECT_EQ((ext::EL::Count<D, -1.5>), 2);
  EXPECT_EQ((ext::EL::IndexOfFirst<D, -inf>), 1);
  EXPECT_EQ((ext::EL::IndexOfLast<D, 2.5>), 7);
  EXPECT_TRUE((ext::EL::Contains<D, 1e-300>));
  EXPECT_FALSE((ext::EL::Contains<D, -1e-300>));
  EXPECT_TRUE((std::is_same_v<ext::EL::NoDuplicates<D>,
                              EVec<double, 2.5, -inf, -1.5, quietNan, inf,
                                   1e-300>>));
  EXPECT_EQ((ext::EL::Count<EVec<float, 0.5f, -0.0f, 0.0f>, 0.0f>), 2);
  EXPECT_TRUE((ext::EL::hasNoDuplicates<EVec<float, 0.5f, -0.5f>>));

  using LD = EVec<long double, 1.0L, -0.0L, 2.0L, 0.0L, 1.0L>;
  EXPECT_EQ((ext::EL::Count<LD, 1.0L>), 2);
  EXPECT_EQ((ext::EL::IndexOfLast<LD, -0.0L>), 3);
  EXPECT_FALSE((ext::EL::Contains<LD, 3.0L>));
  EXPECT_FALSE((ext::EL::hasNoDuplicates<LD>));
  EXPECT_TRUE((std::is_same_v<ext::EL::NoDuplicates<LD>,
                              EVec<long double, 1.0L, -0.0L, 2.0L>>));
}

namespace {
constexpr int anchors[2]{};
}

TEST(ListsEL, PointerElements) {
  using P = EVec<const int*, &anchors[1], nullptr, &anchors[0], &anchors[1]>;
  EXPECT_EQ((ext::EL::Count<P, &anchors[1]>), 2);
  EXPECT_EQ((ext::EL::IndexOfFirst<P, static_cast<const int*>(nullptr)>), 1);
  EXPECT_FALSE((ext::EL::hasNoDuplicates<P>));
  EXPECT_TRUE((std::is_same_v<ext::EL::NoDuplicates<P>,
                              EVec<const int*, &anchors[1], nullptr,
                                   &anchors[0]>>));
}

TEST(ListsEL, LongList) {
  using Down = LongValueLists::EDown;
  using Halves = LongValueLists::EHalves;
  EXPECT_TRUE((ext::EL::Contains<Down, -2499>));
  EXPECT_FALSE((ext::EL::Contains<Down, 1>));
  EXPECT_EQ((ext::EL::IndexOfFirst<Down, -1234>), 1234);
  EXPECT_TRUE((ext::EL::hasNoDuplicates<Down>));
  EXPECT_TRUE((std::is_same_v<ext::EL::NoDuplicates<Down>, Down>));
  EXPECT_EQ((ext::EL::Size<ext::EL::Diff<Down, EVec<int, 0, -2499, 1>>>),
            2498);

  EXPECT_EQ((ext::EL::Count<Halves, 7>), 2);
  EXPECT_EQ((ext::EL::IndexOfFirst<Halves, 7>), 14);
  EXPECT_EQ((ext::EL::IndexOfLast<Halves, 7>), 15);
  EXPECT_FALSE((ext::EL::hasNoDuplicates<Halves>));
  using Once = ext::EL::NoDuplicates<Halves>;
  EXPECT_EQ((ext::EL::Size<Once>), 1250);
  EXPECT_TRUE((ext::EL::hasNoDuplicates<Once>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Diff<Halves, Once>, Once>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Intersect2<Halves, Once>, Once>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Intersect2<Halves, Halves>, Halves>));
  EXPECT_TRUE(
      (std::is_same_v<ext::EL::Intersect2<Down, Halves>, EVec<int, 0>>));
  EXPECT_TRUE(
      (std::is_same_v<ext::EL::Tail<Down, 2>, EVec<int, -2498, -2499>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::PopFront<Down, 2499>, EVec<int, -2499>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::Join<ext::EL::Split<Down>>, Down>));
  EXPECT_TRUE((std::is_same_v<
               ext::EL::Join<ext::TL::Prepend<Down, ext::EL::Split<Halves>>>,
               ext::EL::Merge2<Down, Halves>>));
  EXPECT_TRUE((std::is_same_v<
               ext::EL::Merge<EVec<int, 1>, EVec<int>, EVec<int, 2, 3>,
                              EVec<int, 4>, EVec<int>, EVec<int, 5>,
                              EVec<int, 6>, EVec<int, 7>, EVec<int, 8>>,
               EVec<int, 1, 2, 3, 4, 5, 6, 7, 8>>));

  using Up = ext::EL::Reverse<Down>;
  EXPECT_TRUE((std::is_same_v<ext::EL::SortF<less, Down>, Up>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortC<LessC, Down>, Up>));
  using Last = ext::EL::Tail<Down, 300>;
  EXPECT_TRUE((std::is_same_v<ext::EL::SortT<LessT, Last>,
                              ext::EL::Reverse<Last>>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortF<less, ext::EL::Reverse<Halves>>,
                              Halves>));

  using U = EVec<int, 5, 1, 4, 0, 3, 2>;
  using Stable = EVec<int, 1, 0, 3, 2, 5, 4>;
  EXPECT_TRUE((std::is_same_v<ext::EL::SortF<halfLess, U>, Stable>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortT<HalfLessT, U>, Stable>));
  EXPECT_TRUE((std::is_same_v<ext::EL::SortC<HalfLessC, U>, Stable>));
}

TEST(ListsAL, OrderedElements) {
  using L = AVec<5, -3, 7, -3, 5, intMin, intMax>;
  EXPECT_EQ((ext::AL::Count<L, -3>), 2);
  EXPECT_EQ((ext::AL::Count<L, -3L>), 0);
  EXPECT_TRUE((ext::AL::Contains<L, intMin>));
  EXPECT_FALSE((ext::AL::Contains<L, 5u>));
  EXPECT_FALSE((ext::AL::hasNoDuplicates<L>));
  EXPECT_TRUE((ext::AL::hasNoDuplicates<AVec<intMax, -1, intMin, 0>>));
  EXPECT_EQ((ext::AL::IndexOfFirst<L, 5>), 0);
  EXPECT_EQ((ext::AL::IndexOfLast<L, 5>), 4);
  EXPECT_EQ((ext::AL::IndexOfLast<L, 5L>), -1);
  EXPECT_TRUE((std::is_same_v<ext::AL::NoDuplicates<L>,
                              AVec<5, -3, 7, intMin, intMax>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Diff<L, AVec<5, -3, 9, intMax>>,
                              AVec<7, -3, 5, intMin>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Diff<L, AVec<5L, -3L>>, L>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Diff<L, AVec<>>, L>));

  using S = AVec<Sign::Plus, Sign::Minus, Sign::Zero, Sign::Minus>;
  EXPECT_EQ((ext::AL::Count<S, Sign::Minus>), 2);
  EXPECT_TRUE((std::is_same_v<ext::AL::NoDuplicates<S>,
                              AVec<Sign::Plus, Sign::Minus, Sign::Zero>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Diff<S, AVec<Sign::Minus>>,
                              AVec<Sign::Plus, Sign::Zero, Sign::Minus>>));

  EXPECT_EQ((ext::AL::fast::Count<L, -3>), 2);
  EXPECT_TRUE((ext::AL::fast::Contains<L, intMin>));
  EXPECT_EQ((ext::AL::fast::IndexOfLast<L, -3>), 3);
  EXPECT_TRUE((std::is_same_v<ext::AL::fast::NoDuplicates<L>,
                              AVec<5, -3, 7, intMin, intMax>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::fast::Diff<L, AVec<5>>,
                              AVec<-3, 7, -3, 5, intMin, intMax>>));
}

TEST(ListsAL, MixedElements) {
  using L = AVec<1, 1L, 'a', 1, 0.0, 1L, -0.0, quietNan>;
  EXPECT_EQ((ext::AL::Count<L, 1>), 2);
  EXPECT_EQ((ext::AL::Count<L, 0.0>), 2);
  EXPECT_FALSE((ext::AL::Contains<L, quietNan>));
  EXPECT_FALSE((ext::AL::Contains<L, 'b'>));
  EXPECT_EQ((ext::AL::IndexOfFirst<L, 1L>), 1);
  EXPECT_EQ((ext::AL::IndexOfLast<L, 1L>), 5);
  EXPECT_FALSE((ext::AL::hasNoDuplicates<L>));
  EXPECT_TRUE((ext::AL::hasNoDuplicates<AVec<1, 1L, 1u, quietNan, quietNan>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::NoDuplicates<L>,
                              AVec<1, 1L, 'a', 0.0, quietNan>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Diff<AVec<1, 1L, 1>, AVec<1>>,
                              AVec<1L, 1>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Cut<AVec<1, 1L, 'a'>, AVec<-1, 5, 1>>,
                              AVec<1, 'a'>>));

  using M = AVec<2.0L, &anchors[0], 0, nullptr, 2.0L, 0.5f, &anchors[0],
                 Sign::Zero, 0L, 0.0L, Sign::Zero, nullptr>;
  EXPECT_EQ((ext::AL::Count<M, 2.0L>), 2);
  EXPECT_EQ((ext::AL::Count<M, 0>), 1);
  EXPECT_EQ((ext::AL::IndexOfFirst<M, 0L>), 8);
  EXPECT_EQ((ext::AL::IndexOfLast<M, &anchors[0]>), 6);
  EXPECT_EQ((ext::AL::IndexOfLast<M, nullptr>), 11);
  EXPECT_EQ((ext::AL::IndexOfFirst<M, Sign::Zero>), 7);
  EXPECT_TRUE((ext::AL::Contains<M, 0.5f>));
  EXPECT_FALSE((ext::AL::Contains<M, 0.5>));
  EXPECT_FALSE((ext::AL::Contains<M, &anchors[1]>));
  EXPECT_FALSE((ext::AL::hasNoDuplicates<M>));
  EXPECT_TRUE((std::is_same_v<ext::AL::NoDuplicates<M>,
                              AVec<2.0L, &anchors[0], 0, nullptr, 0.5f,
                                   Sign::Zero, 0L, 0.0L>>));
  EXPECT_TRUE(
      (ext::AL::hasNoDuplicates<AVec<0, 0L, 0.0, 0.0f, 0.0L, nullptr>>));
}

TEST(ListsAL, LongList) {
  using Down = LongValueLists::ADown;
  using Halves = LongValueLists::AHalves;
  EXPECT_TRUE((ext::AL::Contains<Down, -2499>));
  EXPECT_FALSE((ext::AL::Contains<Down, -2499L>));
  EXPECT_EQ((ext::AL::IndexOfFirst<Down, -1234>), 1234);
  EXPECT_TRUE((ext::AL::hasNoDuplicates<Down>));
  EXPECT_TRUE((std::is_same_v<ext::AL::NoDuplicates<Down>, Down>));
  EXPECT_EQ((ext::AL::Size<ext::AL::Diff<Down, AVec<0, -2499, 1>>>), 2498);

  EXPECT_EQ((ext::AL::Count<Halves, 7>), 2);
  EXPECT_EQ((ext::AL::IndexOfLast<Halves, 7>), 15);
  EXPECT_FALSE((ext::AL::hasNoDuplicates<Halves>));
  using Once = ext::AL::NoDuplicates<Halves>;
  EXPECT_EQ((ext::AL::Size<Once>), 1250);
  EXPECT_TRUE((std::is_same_v<ext::AL::Diff<Halves, Once>, Once>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Intersect2<Halves, Once>, Once>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Intersect2<Halves, Halves>, Halves>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Intersect2<Down, Halves>, AVec<0>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Tail<Down, 2>, AVec<-2498, -2499>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::PopFront<Down, 2499>, AVec<-2499>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Join<ext::AL::Split<Down>>, Down>));
  EXPECT_TRUE((std::is_same_v<
               ext::AL::Join<ext::TL::Prepend<Down, ext::AL::Split<Halves>>>,
               ext::AL::Merge2<Down, Halves>>));
  EXPECT_TRUE((std::is_same_v<ext::AL::Tail<AVec<1, 'a', 2L, true>, 3>,
                              AVec<'a', 2L, true>>));
  EXPECT_TRUE(
      (std::is_same_v<ext::AL::Merge<AVec<1>, AVec<>, AVec<'a', 2L>, AVec<true>,
                                     AVec<>, AVec<3u>, AVec<4>, AVec<5>,
                                     AVec<6>>,
                      AVec<1, 'a', 2L, true, 3u, 4, 5, 6>>));

  using Up = ext::AL::Reverse<Down>;
  EXPECT_TRUE((std::is_same_v<ext::AL::SortF<less, Down>, Up>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortC<LessC, Down>, Up>));
  using Last = ext::AL::Tail<Down, 300>;
  EXPECT_TRUE((std::is_same_v<ext::AL::SortT<LessT, Last>,
                              ext::AL::Reverse<Last>>));

  using U = AVec<5, 1, 4, 0, 3, 2>;
  using Stable = AVec<1, 0, 3, 2, 5, 4>;
  EXPECT_TRUE((std::is_same_v<ext::AL::SortF<halfLess, U>, Stable>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortT<HalfLessT, U>, Stable>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortC<HalfLessC, U>, Stable>));

  using Mixed = AVec<5L, 1, 4u, 0, 3LL, 2, 'a'>;
  using MixedStable = AVec<1, 0, 3LL, 2, 5L, 4u, 'a'>;
  EXPECT_TRUE((std::is_same_v<ext::AL::SortF<halfLess, Mixed>, MixedStable>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortT<HalfLessT, Mixed>, MixedStable>));
  EXPECT_TRUE((std::is_same_v<ext::AL::SortC<HalfLessC, Mixed>, MixedStable>));
}

TEST(Lists, LongReplaceAt) {
  namespace TL = ext::TL;
  using TReplaced =
      TL::ReplaceAt<DeepList, ext::AL::List<3, 1199, 3, 1200>, int>;
  EXPECT_TRUE((std::is_same_v<TL::IndicesOf<TReplaced, int>,
                              ext::EL::List<int, 3, 1199>>));
  EXPECT_TRUE(
      (std::is_same_v<TL::ReplaceAt<DeepList, ext::EL::List<int, 0>, X<0>>,
                      DeepList>));

  using EReplaced = ext::EL::ReplaceAt<LongValueLists::EDown,
                                       EVec<int, 1, 2499, 2500>, 7>;
  EXPECT_TRUE((std::is_same_v<ext::EL::IndicesOf<EReplaced, 7>,
                              EVec<int, 1, 2499>>));
  EXPECT_EQ((ext::EL::Size<EReplaced>), 2500);

  using AReplaced =
      ext::AL::ReplaceAt<LongValueLists::ADown, AVec<1, 2499, 2500>, 7>;
  EXPECT_TRUE(
      (std::is_same_v<ext::AL::IndicesOf<AReplaced, 7>, AVec<1, 2499>>));
}

TEST(Lists, LongReplaceAll) {
  namespace TL = ext::TL;
  EXPECT_TRUE(
      (std::is_same_v<TL::IndicesOf<TL::ReplaceAll<DeepList, X<5>, int>, int>,
                      ext::EL::List<int, 5>>));
  EXPECT_TRUE((std::is_same_v<TL::ReplaceAll<DeepList, int, X<0>>, DeepList>));
  using TTwice =
      TL::ReplaceAll<TL::ReplaceAll<DeepList, X<0>, X<1>>, X<1>, int>;
  EXPECT_TRUE((std::is_same_v<TL::IndicesOf<TTwice, int>,
                              ext::EL::List<int, 0, 1>>));

  using EReplaced = ext::EL::ReplaceAll<LongValueLists::EHalves, 3, -1>;
  EXPECT_TRUE((std::is_same_v<ext::EL::IndicesOf<EReplaced, -1>,
                              EVec<int, 6, 7>>));
  EXPECT_EQ((ext::EL::Size<EReplaced>), 2500);
  EXPECT_TRUE(
      (std::is_same_v<ext::EL::ReplaceAll<LongValueLists::EDown, 1, 7>,
                      LongValueLists::EDown>));

  using AReplaced = ext::AL::ReplaceAll<LongValueLists::AHalves, 3, -1>;
  EXPECT_TRUE(
      (std::is_same_v<ext::AL::IndicesOf<AReplaced, -1>, AVec<6, 7>>));
  // The elements that are kept get the common type of them and the new one.
  EXPECT_TRUE(
      (std::is_same_v<ext::AL::ReplaceAll<LongValueLists::ADown, -1, 7L>,
                      ext::AL::ReplaceAt<LongValueLists::ADownLong, AVec<1>,
                                         7L>>));
}
