// Every experimental implementation gives the library result.
// clang++ -std=c++23 -fsyntax-only -I../.. check.cpp
#include "exp2.h"

namespace {
namespace TL = ext::TL;
namespace EL = ext::EL;
using TL::List;
template<class A, class B>
constexpr bool same = std::is_same_v<A, B>;

template<int>
struct X {};
using L0 = List<>;
using L1 = List<int>;
using L5 = List<int, char, int, double, char>;
using L8 = List<X<3>, X<1>, X<2>, X<1>, X<0>, X<3>, X<5>, X<1>>;

template<class T>
struct IsInt : std::bool_constant<std::is_same_v<T, int>> {};
template<class T>
struct IsNotX1 : std::bool_constant<!std::is_same_v<T, X<1>>> {};

template<class A, class B>
struct Less;
template<int a, int b>
struct Less<X<a>, X<b>> : std::bool_constant<(a < b)> {};
// Only the first digit counts, so that stability is visible.
template<int a, int b>
struct LessTens : std::bool_constant<(a / 10 < b / 10)> {};
template<class A, class B>
struct LessT;
template<int a, int b>
struct LessT<X<a>, X<b>> : LessTens<a, b> {};

template<class L>
constexpr bool checkAt() {
  return []<size_t... Is>(std::index_sequence<Is...>) {
    return (true && ... &&
            (same<lx::AtBuiltin<L, Is>, TL::fast::At<L, Is>> &&
             same<lx::AtVoid<L, Is>, TL::fast::At<L, Is>> &&
             same<lx::AtInherit<L, Is>, TL::fast::At<L, Is>>));
  }(std::make_index_sequence<TL::fast::Size<L>>{});
}
static_assert(checkAt<L1>() && checkAt<L5>() && checkAt<L8>());

template<class L>
constexpr bool checkPositional() {
  constexpr int n = TL::fast::Size<L>;
  bool ok = same<lx::Reverse<L>, TL::fast::Reverse<L>>;
  ok = ok && same<lx::Head<L, 0>, TL::fast::Head<L, 0>> &&
       same<lx::Head<L, 3>, TL::fast::Head<L, 3>> &&
       same<lx::Head<L, 100>, TL::fast::Head<L, 100>> &&
       same<lx::Tail<L, 0>, TL::fast::Tail<L, 0>> &&
       same<lx::Tail<L, 3>, TL::fast::Tail<L, 3>> &&
       same<lx::Tail<L, 100>, TL::fast::Tail<L, 100>>;
  if constexpr (n > 0) {
    ok = ok && same<lx::Back<L>, TL::fast::Back<L>> &&
         same<lx::PopBack1<L>, TL::fast::PopBack1<L>>;
  }
  if constexpr (n > 2) {
    using IL = EL::List<int, 2, 0, 0, n - 1>;
    ok = ok && same<lx::Slice<L, IL>, TL::fast::Slice<L, IL>>;
  }
  return ok;
}
static_assert(checkPositional<L0>() && checkPositional<L1>() &&
              checkPositional<L5>() && checkPositional<L8>());

template<class L>
constexpr bool checkFilter() {
  return same<lx::Filter<IsInt, L>, TL::fast::Filter<IsInt, L>> &&
         same<lx::FilterCat<IsInt, L>, TL::fast::Filter<IsInt, L>> &&
         same<lx::Filter<IsNotX1, L>, TL::fast::Filter<IsNotX1, L>> &&
         same<lx::FilterCat<IsNotX1, L>, TL::fast::Filter<IsNotX1, L>>;
}
static_assert(checkFilter<L0>() && checkFilter<L1>() && checkFilter<L5>() &&
              checkFilter<L8>());

using LL = List<L5, L0, L8, L1, L0>;
static_assert(same<lx::Join<LL>, TL::fast::Join<LL>>);
static_assert(same<lx::JoinCat<LL>, TL::fast::Join<LL>>);
static_assert(same<lx::Join<List<L0>>, TL::fast::Join<List<L0>>>);
static_assert(same<lx::Join<List<>>, List<>>);

template<class L, class T>
constexpr bool checkSearch() {
  return lx::Contains<L, T> == TL::fast::Contains<L, T> &&
         lx::ContainsStd<L, T> == TL::fast::Contains<L, T> &&
         lx::Count<L, T> == TL::fast::Count<L, T> &&
         lx::IndexOfFirst<L, T> == TL::fast::IndexOfFirst<L, T>;
}
static_assert(checkSearch<L0, int>() && checkSearch<L5, int>() &&
              checkSearch<L5, char>() && checkSearch<L5, float>() &&
              checkSearch<L8, X<1>>() && checkSearch<L8, X<5>>());

template<class L>
constexpr bool checkDuplicates() {
  return lx::hasNoDuplicatesBase<L> == TL::fast::hasNoDuplicates<L> &&
         lx::hasNoDuplicatesFold<L> == TL::fast::hasNoDuplicates<L> &&
         same<lx::NoDuplicates<L>, TL::fast::NoDuplicates<L>> &&
         same<lx::NoDuplicatesBase<L>, TL::fast::NoDuplicates<L>>;
}
static_assert(checkDuplicates<L0>() && checkDuplicates<L1>() &&
              checkDuplicates<L5>() && checkDuplicates<L8>() &&
              checkDuplicates<List<int, char, double>>());

template<class L, class IL>
constexpr bool checkCut() {
  return same<lx::Cut<L, IL>, TL::fast::Cut<L, IL>>;
}
static_assert(checkCut<L8, EL::List<int>>() &&
              checkCut<L8, EL::List<int, 0>>() &&
              checkCut<L8, EL::List<int, 7, 2, 2, 0>>() &&
              checkCut<L8, EL::List<int, -1>>() &&
              checkCut<L0, EL::List<int, 0>>());

template<class L, class R>
constexpr bool checkDiff() {
  return same<lx::Diff<L, R>, TL::fast::Diff<L, R>>;
}
static_assert(checkDiff<L8, List<>>() && checkDiff<L8, List<X<1>>>() &&
              checkDiff<L8, List<X<1>, X<1>, X<3>, X<9>>>() &&
              checkDiff<L8, L8>() &&
              checkDiff<L5, List<char, int, int, int>>() &&
              checkDiff<L0, L5>());

using S = List<X<31>, X<12>, X<35>, X<10>, X<0>, X<38>, X<11>, X<5>, X<33>>;
template<class L>
constexpr bool checkSort() {
  return same<lx::Sort<Less, L>, TL::fast::Sort<Less, L>> &&
         same<lx::Sort<LessT, L>, TL::fast::Sort<LessT, L>> &&
         same<lx::MergeSort<Less, L>, TL::fast::Sort<Less, L>> &&
         same<lx::MergeSort<LessT, L>, TL::fast::Sort<LessT, L>>;
}
static_assert(checkSort<L8>() && checkSort<S>() && checkSort<List<X<1>>>());
static_assert(same<lx::MergeSort<Less, List<>>, List<>>);

template<class A, class B>
using Pair = List<A, B>;
static_assert(same<lx::FoldR0<Pair, L5>, TL::fast::FoldR0<Pair, L5>>);

// exp2.h
static_assert(same<lx::AtMemoBuiltin<L8, 6>, X<5>>);
static_assert(same<lx::ReverseHalves<L8>, TL::Reverse<L8>> &&
              same<lx::ReverseHalves<L0>, L0>);
#ifdef LX_HAS_PACK_INDEXING
template<class L>
constexpr bool checkAtIndex() {
  return []<size_t... Is>(std::index_sequence<Is...>) {
    return (true && ... && same<lx::AtIndex<L, Is>, TL::fast::At<L, Is>>);
  }(std::make_index_sequence<TL::fast::Size<L>>{});
}
static_assert(checkAtIndex<L1>() && checkAtIndex<L5>() && checkAtIndex<L8>());
static_assert(same<lx::AtMemoIndex<L8, 6>, X<5>>);
static_assert(same<lx::ReverseIndex<L8>, TL::Reverse<L8>>);
static_assert(same<lx::HeadIndex<L8, 3>, TL::Head<L8, 3>> &&
              same<lx::HeadIndex<L8, 30>, L8>);
#endif
static_assert(same<lx::TailVoid<L8, 3>, TL::Tail<L8, 3>> &&
              same<lx::TailVoid<L8, 30>, L8> && same<lx::TailVoid<L8, 0>, L0>);

template<class L, class T>
constexpr bool checkContains() {
  return lx::ContainsPlusImpl<L, T>::value == TL::Contains<L, T> &&
         lx::ContainsArrayImpl<L, T>::value == TL::Contains<L, T> &&
         lx::ContainsBaseImpl<L, T>::value == TL::Contains<L, T>;
}
static_assert(checkContains<L5, int>() && checkContains<L5, char>() &&
              checkContains<L5, double>() && checkContains<L5, float>() &&
              checkContains<L0, int>());
} // namespace

int main() {
}
