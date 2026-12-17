// Compiles with the patched headers only; check_fixes.sh applies the patches
// to a temporary copy. Every case fails to compile with the current library.
#include "Lists/Lists.h"

#include <type_traits>

namespace {
using namespace ext;
template<class A, class B>
constexpr bool same = std::is_same_v<A, B>;

template<int>
struct X {};

// 01-user-list-templates.patch ------------------------------------------------
// Algorithms MUST NOT instantiate the list template: it MAY be declared only,
// final or constrained.
template<class...>
struct Decl;
template<class...>
struct Final final {};
template<class... Ts>
  requires(sizeof...(Ts) != 2)
struct NoPairs {};

template<class A, class B>
struct Less;
template<int a, int b>
struct Less<X<a>, X<b>> : std::bool_constant<(a < b)> {};

template<template<class...> class L>
constexpr bool worksWith() {
  using V = L<X<2>, X<0>, X<1>, X<0>>;
  return same<TL::At<V, 2>, X<1>> && same<TL::Back<V>, X<0>> &&
         same<TL::Reverse<V>, L<X<0>, X<1>, X<0>, X<2>>> &&
         same<TL::Head<V, 2>, L<X<2>, X<0>>> && same<TL::Tail<V, 1>, L<X<0>>> &&
         same<TL::PopBack1<V>, L<X<2>, X<0>, X<1>>> &&
         same<TL::Sort<Less, V>, L<X<0>, X<0>, X<1>, X<2>>> &&
         TL::IndexOfFirst<V, X<0>> == 1 && TL::IndexOfLast<V, X<0>> == 3 &&
         same<TL::Diff<V, L<X<0>>>, L<X<2>, X<1>, X<0>>> &&
         same<TL::EraseFirst1<V, X<0>>, L<X<2>, X<1>, X<0>>> &&
         same<TL::ReplaceFirst<V, X<0>, int>, L<X<2>, int, X<1>, X<0>>> &&
         same<TL::Zip<V, L<int, char>>,
              TL::MakeLike<V, L<X<2>, int>, L<X<0>, char>>>;
}
// Zip makes pairs of the list template by definition, so NoPairs is checked
// without it.
static_assert(worksWith<Decl>());
static_assert(worksWith<Final>());
using NP = NoPairs<X<2>, X<0>, X<1>>;
static_assert(TL::IndexOfFirst<NP, X<0>> == 1);
static_assert(same<TL::Reverse<NP>, NoPairs<X<1>, X<0>, X<2>>>);
static_assert(same<TL::Sort<Less, NP>, NoPairs<X<0>, X<1>, X<2>>>);
static_assert(same<TL::ReplaceAll<NP, X<0>, int>, NoPairs<X<2>, int, X<1>>>);

// A predicate with P<T, T> true is reported by one static_assert: see
// check_fixes.sh, case NON_STRICT_SORT.
#ifdef NON_STRICT_SORT
template<class A, class B>
struct LessEq;
template<int a, int b>
struct LessEq<X<a>, X<b>> : std::bool_constant<(a <= b)> {};
using Sorted = TL::Sort<LessEq, TL::List<X<1>, X<1>>>;
#endif

// 02-long-lists.patch ---------------------------------------------------------
// Lists longer than 2048 (clang's limit for a fold expression) and longer than
// the template depth (And_w in the predicate check).
template<class Seq>
struct LongListImpl;
template<int... is>
struct LongListImpl<std::integer_sequence<int, is...>> {
  using type = TL::List<X<is>...>;
};
using Long = typename LongListImpl<std::make_integer_sequence<int, 2500>>::type;

template<class A, class B>
using Second = B;
template<class A, class B>
using First = A;

static_assert(TL::Contains<Long, X<2499>> && !TL::Contains<Long, int>);
static_assert(TL::Count<Long, X<7>> == 1);
static_assert(TL::CountIf<std::is_class, Long> == 2500);
static_assert(TL::ifAll<std::is_class, Long> &&
              TL::ifExists<std::is_class, Long> &&
              !TL::ifNone<std::is_class, Long>);
static_assert(TL::Size<TL::Filter<std::is_class, Long>> == 2500);
static_assert(same<TL::FoldL<Second, int, Long>, X<2499>>);
static_assert(same<TL::FoldR<First, Long, int>, X<0>>);
static_assert(same<TL::Back<Long>, X<2499>>);
} // namespace

int main() {
}
