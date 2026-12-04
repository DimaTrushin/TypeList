#pragma once
// Experimental implementations of TL algorithms. Each one MUST give the same
// result as the library version on valid input; check.cpp verifies that.

#include "Lists/Lists.h"

#include <array>
#include <cstddef>
#include <type_traits>
#include <utility>

namespace lx {
using std::size_t;

template<class T>
struct Box {
  using type = T;
};

//------------------------------------------------------------------------------
// At
//------------------------------------------------------------------------------
// builtin: __type_pack_element (clang, gcc >= 14).
template<class L, int I>
struct AtBuiltinImpl;
template<template<class...> class L, class... Ts, int I>
struct AtBuiltinImpl<L<Ts...>, I> {
  using type = __type_pack_element<I, Ts...>;
};
template<class L, int I>
using AtBuiltin = typename AtBuiltinImpl<L, I>::type;

// C++26 pack indexing (an extension with a warning in C++23). gcc has it from
// 15 on; without it the variants that use it fail to compile.
#if defined(__clang__) || __GNUC__ >= 15
#define LX_HAS_PACK_INDEXING
#endif
template<class L, int I>
struct AtIndexImpl;
#ifdef LX_HAS_PACK_INDEXING
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc++26-extensions"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wc++26-extensions"
template<template<class...> class L, class... Ts, int I>
struct AtIndexImpl<L<Ts...>, I> {
  using type = Ts...[I];
};
#pragma GCC diagnostic pop
#pragma clang diagnostic pop
#endif
template<class L, int I>
using AtIndex = typename AtIndexImpl<L, I>::type;

// Portable: I leading void* parameters swallow the first I elements.
template<size_t>
using VoidPtr = const void*;
template<class Seq>
struct Picker;
template<size_t... Is>
struct Picker<std::index_sequence<Is...>> {
  template<class T>
  static Box<T> pick(VoidPtr<Is>..., Box<T>*, ...);
};
template<class L, int I>
struct AtVoidImpl;
template<template<class...> class L, class... Ts, int I>
struct AtVoidImpl<L<Ts...>, I> {
  using type = typename decltype(Picker<std::make_index_sequence<I>>::pick(
      static_cast<Box<Ts>*>(nullptr)...))::type;
};
template<class L, int I>
using AtVoid = typename AtVoidImpl<L, I>::type;

// Portable: base lookup by index, without instantiating L<...>.
template<size_t I, class T>
struct Indexed {};
template<class Seq, class... Ts>
struct IndexedAll;
template<size_t... Is, class... Ts>
struct IndexedAll<std::index_sequence<Is...>, Ts...> : Indexed<Is, Ts>... {};
template<size_t I, class T>
Box<T> pickIndexed(const Indexed<I, T>&);
template<class L, int I>
struct AtInheritImpl;
template<template<class...> class L, class... Ts, int I>
struct AtInheritImpl<L<Ts...>, I> {
  using type = typename decltype(pickIndexed<I>(
      IndexedAll<std::index_sequence_for<Ts...>, Ts...>{}))::type;
};
template<class L, int I>
using AtInherit = typename AtInheritImpl<L, I>::type;

//------------------------------------------------------------------------------
// Slice and everything positional: Reverse, Head, Tail, Back, PopBack1
//------------------------------------------------------------------------------
template<class L, class IL>
struct SliceImpl;
template<template<class...> class L, class... Ts,
         template<class U, U...> class IL, int... Is>
struct SliceImpl<L<Ts...>, IL<int, Is...>> {
  using type = L<__type_pack_element<Is, Ts...>...>;
};
template<class L, class IL>
using Slice = typename SliceImpl<L, IL>::type;

template<class L, class Seq, size_t offset, bool reversed>
struct PickRange;
template<template<class...> class L, class... Ts, size_t... Is, size_t offset>
struct PickRange<L<Ts...>, std::index_sequence<Is...>, offset, false> {
  using type = L<__type_pack_element<offset + Is, Ts...>...>;
};
template<template<class...> class L, class... Ts, size_t... Is, size_t offset>
struct PickRange<L<Ts...>, std::index_sequence<Is...>, offset, true> {
  using type = L<__type_pack_element<sizeof...(Ts) - 1 - Is, Ts...>...>;
};

template<class L>
using Reverse =
    typename PickRange<L, std::make_index_sequence<ext::TL::fast::Size<L>>, 0,
                       true>::type;

template<class L, int n>
using Head = typename PickRange<
    L,
    std::make_index_sequence<(n < ext::TL::fast::Size<L> ? n
                                                         : ext::TL::fast::Size<L>)>,
    0, false>::type;

template<class L, int n>
using Tail = typename PickRange<
    L,
    std::make_index_sequence<(n < ext::TL::fast::Size<L> ? n
                                                         : ext::TL::fast::Size<L>)>,
    (n < ext::TL::fast::Size<L> ? ext::TL::fast::Size<L> - n : 0), false>::type;

template<class L>
using PopBack1 = Head<L, ext::TL::fast::Size<L> - 1>;

template<class L>
using Back = AtBuiltin<L, ext::TL::fast::Size<L> - 1>;

//------------------------------------------------------------------------------
// Picking by a constexpr array of indices: the common tail of Filter, Cut,
// NoDuplicates, Diff, Sort.
//------------------------------------------------------------------------------
template<class L, auto& indices, class Seq>
struct PickByArrayImpl;
template<template<class...> class L, class... Ts, auto& indices, size_t... Ks>
struct PickByArrayImpl<L<Ts...>, indices, std::index_sequence<Ks...>> {
  using type = L<__type_pack_element<indices[Ks], Ts...>...>;
};
template<class L, auto& indices>
using PickByArray =
    typename PickByArrayImpl<L, indices,
                             std::make_index_sequence<indices.size()>>::type;

template<size_t n, size_t count>
constexpr std::array<size_t, count> keptIndices(const bool (&keep)[n + 1]) {
  std::array<size_t, count> result{};
  size_t k = 0;
  for (size_t i = 0; i < n; ++i) {
    if (keep[i]) {
      result[k++] = i;
    }
  }
  return result;
}

template<class L, auto& keep, size_t count>
struct KeepImpl {
  static constexpr auto indices =
      keptIndices<ext::TL::fast::Size<L>, count>(keep);
  using type = PickByArray<L, indices>;
};

//------------------------------------------------------------------------------
// Filter
//------------------------------------------------------------------------------
template<template<class> class P, class L>
struct FilterImpl;
template<template<class> class P, template<class...> class L, class... Ts>
struct FilterImpl<P, L<Ts...>> {
  static constexpr bool keep[] = {bool(P<Ts>::value)..., false};
  static constexpr size_t count = (0 + ... + size_t(bool(P<Ts>::value)));
  using type = typename KeepImpl<L<Ts...>, keep, count>::type;
};
template<template<class> class P, class L>
using Filter = typename FilterImpl<P, L>::type;

// Variant: concatenation by a balanced tree instead of a left fold.
template<class... Ls>
struct Cat;
template<class A>
struct Cat<A> {
  using type = A;
};
template<template<class...> class L, class... As, class... Bs>
struct Cat<L<As...>, L<Bs...>> {
  using type = L<As..., Bs...>;
};
template<template<class...> class L, class... As, class... Bs, class... Cs,
         class... Ds, class... Rest>
struct Cat<L<As...>, L<Bs...>, L<Cs...>, L<Ds...>, Rest...> {
  using type =
      typename Cat<L<As..., Bs..., Cs..., Ds...>, Rest...>::type;
};
template<template<class...> class L, class... As, class... Bs, class... Cs>
struct Cat<L<As...>, L<Bs...>, L<Cs...>> {
  using type = L<As..., Bs..., Cs...>;
};

template<template<class> class P, class L>
struct FilterCatImpl;
template<template<class> class P, template<class...> class L, class... Ts>
struct FilterCatImpl<P, L<Ts...>> {
  using type =
      typename Cat<L<>, std::conditional_t<P<Ts>::value, L<Ts>, L<>>...>::type;
};
template<template<class> class P, class L>
using FilterCat = typename FilterCatImpl<P, L>::type;

//------------------------------------------------------------------------------
// Join (a list of lists of the same template)
//------------------------------------------------------------------------------
template<class Outer>
struct JoinImpl;
template<template<class...> class L, class... Ls>
struct JoinImpl<L<Ls...>> {
  static constexpr size_t sizes[] = {size_t(ext::TL::fast::Size<Ls>)..., 0};
  static constexpr size_t total = (0 + ... + size_t(ext::TL::fast::Size<Ls>));
  struct Pos {
    std::array<size_t, total> outer{};
    std::array<size_t, total> inner{};
  };
  static constexpr Pos pos = [] {
    Pos p{};
    size_t k = 0;
    for (size_t o = 0; o < sizeof...(Ls); ++o) {
      for (size_t i = 0; i < sizes[o]; ++i, ++k) {
        p.outer[k] = o;
        p.inner[k] = i;
      }
    }
    return p;
  }();
  template<class Seq>
  struct Build;
  template<size_t... Ks>
  struct Build<std::index_sequence<Ks...>> {
    using type = L<AtBuiltin<__type_pack_element<pos.outer[Ks], Ls...>,
                             int(pos.inner[Ks])>...>;
  };
  using type = typename Build<std::make_index_sequence<total>>::type;
};
template<template<class...> class L>
struct JoinImpl<L<>> {
  using type = L<>;
};
template<class Outer>
using Join = typename JoinImpl<Outer>::type;

template<class Outer>
struct JoinCatImpl;
template<template<class...> class L, class... Ls>
struct JoinCatImpl<L<Ls...>> {
  using type = typename Cat<L<>, Ls...>::type;
};
template<class Outer>
using JoinCat = typename JoinCatImpl<Outer>::type;

//------------------------------------------------------------------------------
// Contains, Count, IndexOfFirst
//------------------------------------------------------------------------------
template<class L, class T>
struct ContainsImpl;
template<template<class...> class L, class... Ts, class T>
struct ContainsImpl<L<Ts...>, T>
    : std::bool_constant<(false || ... || __is_same(T, Ts))> {};
template<class L, class T>
constexpr bool Contains = ContainsImpl<L, T>::value;

template<class L, class T>
struct ContainsStdImpl;
template<template<class...> class L, class... Ts, class T>
struct ContainsStdImpl<L<Ts...>, T>
    : std::bool_constant<(false || ... || std::is_same_v<T, Ts>)> {};
template<class L, class T>
constexpr bool ContainsStd = ContainsStdImpl<L, T>::value;

template<class L, class T>
struct CountImpl;
template<template<class...> class L, class... Ts, class T>
struct CountImpl<L<Ts...>, T>
    : std::integral_constant<int, (0 + ... + int(__is_same(T, Ts)))> {};
template<class L, class T>
constexpr int Count = CountImpl<L, T>::value;

template<class L, class T>
struct IndexOfFirstImpl;
template<template<class...> class L, class... Ts, class T>
struct IndexOfFirstImpl<L<Ts...>, T> {
  static constexpr bool same[] = {__is_same(T, Ts)..., false};
  static constexpr int value = [] {
    for (int i = 0; i < int(sizeof...(Ts)); ++i) {
      if (same[i]) {
        return i;
      }
    }
    return -1;
  }();
};
template<class L, class T>
constexpr int IndexOfFirst = IndexOfFirstImpl<L, T>::value;

//------------------------------------------------------------------------------
// hasNoDuplicates, NoDuplicates
//------------------------------------------------------------------------------
// Box<T> is an ambiguous base of the set exactly when T occurs twice, and an
// ambiguous base is not convertible.
template<class Seq, class... Ts>
struct BoxSet;
template<size_t... Is, class... Ts>
struct BoxSet<std::index_sequence<Is...>, Ts...> : Indexed<Is, Box<Ts>>... {};
template<size_t I, class T>
struct Indexed<I, Box<T>> : Box<T> {};

template<class L>
struct HasNoDuplicatesBaseImpl;
template<template<class...> class L, class... Ts>
struct HasNoDuplicatesBaseImpl<L<Ts...>> {
  using Set = BoxSet<std::index_sequence_for<Ts...>, Ts...>;
  static constexpr bool value =
      (true && ... && std::is_convertible_v<Set*, Box<Ts>*>);
};
template<class L>
constexpr bool hasNoDuplicatesBase = HasNoDuplicatesBaseImpl<L>::value;

template<class L>
struct HasNoDuplicatesFoldImpl;
template<template<class...> class L, class... Ts>
struct HasNoDuplicatesFoldImpl<L<Ts...>> {
  template<class T>
  static constexpr int count = (0 + ... + int(__is_same(T, Ts)));
  static constexpr bool value = (true && ... && (count<Ts> == 1));
};
template<class L>
constexpr bool hasNoDuplicatesFold = HasNoDuplicatesFoldImpl<L>::value;

// The first occurrence of every element is kept.
template<class L, class Seq>
struct NoDuplicatesImplHelper;
template<template<class...> class L, class... Ts, size_t... Is>
struct NoDuplicatesImplHelper<L<Ts...>, std::index_sequence<Is...>> {
  template<size_t I, class T>
  static constexpr bool isFirst = (true && ... && (Is >= I || !__is_same(T, Ts)));
  static constexpr bool keep[] = {isFirst<Is, Ts>..., false};
  static constexpr size_t count = (0 + ... + size_t(isFirst<Is, Ts>));
  using type = typename KeepImpl<L<Ts...>, keep, count>::type;
};
template<class L>
using NoDuplicates =
    typename NoDuplicatesImplHelper<L, std::make_index_sequence<
                                           ext::TL::fast::Size<L>>>::type;

// Same, but the "seen" test is the base-class trick on a growing set.
template<class... Ts>
struct Seen : Box<Ts>... {};
template<class Acc, class T>
struct NoDupBaseStep;
template<template<class...> class L, class... As, class T>
struct NoDupBaseStep<L<As...>, T> {
  using type = std::conditional_t<std::is_base_of_v<Box<T>, Seen<As...>>,
                                  L<As...>, L<As..., T>>;
};
template<class Acc, class T>
using NoDupBaseStep_t = typename NoDupBaseStep<Acc, T>::type;
template<class L>
using NoDuplicatesBase =
    ext::TL::fast::FoldL<NoDupBaseStep_t, ext::TL::fast::EmptyLike<L>, L>;

//------------------------------------------------------------------------------
// Cut: removes the given indices.
//------------------------------------------------------------------------------
template<class L, class IL>
struct CutImpl;
template<template<class...> class L, class... Ts,
         template<class U, U...> class IL, int... Is>
struct CutImpl<L<Ts...>, IL<int, Is...>> {
  static constexpr auto keepArray = [] {
    std::array<bool, sizeof...(Ts) + 1> k{};
    for (auto& x : k) {
      x = true;
    }
    for (int i : {Is..., -1}) {
      if (0 <= i && i < int(sizeof...(Ts))) {
        k[i] = false;
      }
    }
    k[sizeof...(Ts)] = false;
    return k;
  }();
  static constexpr size_t count = [] {
    size_t c = 0;
    for (size_t i = 0; i < sizeof...(Ts); ++i) {
      c += keepArray[i];
    }
    return c;
  }();
  static constexpr auto indices = [] {
    std::array<size_t, count> r{};
    size_t k = 0;
    for (size_t i = 0; i < sizeof...(Ts); ++i) {
      if (keepArray[i]) {
        r[k++] = i;
      }
    }
    return r;
  }();
  using type = PickByArray<L<Ts...>, indices>;
};
template<class L, class IL>
using Cut = typename CutImpl<L, IL>::type;

//------------------------------------------------------------------------------
// Diff: removes from L as many first occurrences of each type as R has.
//------------------------------------------------------------------------------
template<class L, class R, class Seq>
struct DiffHelper;
template<template<class...> class L, class... Ts, class... Rs, size_t... Is>
struct DiffHelper<L<Ts...>, L<Rs...>, std::index_sequence<Is...>> {
  template<size_t I, class T>
  static constexpr bool keep1 =
      (0 + ... + int(Is < I && __is_same(T, Ts))) >=
      (0 + ... + int(__is_same(T, Rs)));
  static constexpr bool keep[] = {keep1<Is, Ts>..., false};
  static constexpr size_t count = (0 + ... + size_t(keep1<Is, Ts>));
  using type = typename KeepImpl<L<Ts...>, keep, count>::type;
};
template<class L, class R>
using Diff = typename DiffHelper<L, R,
                                 std::make_index_sequence<
                                     ext::TL::fast::Size<L>>>::type;

//------------------------------------------------------------------------------
// Sort: stable, by rank, P<A, B>::value means A goes before B.
//------------------------------------------------------------------------------
template<template<class, class> class P, class L, class Seq>
struct SortHelper;
template<template<class, class> class P, template<class...> class L,
         class... Ts, size_t... Is>
struct SortHelper<P, L<Ts...>, std::index_sequence<Is...>> {
  template<size_t I, class T>
  static constexpr size_t rank =
      (0 + ... + size_t(P<Ts, T>::value || (Is < I && !P<T, Ts>::value)));
  static constexpr std::array<size_t, sizeof...(Ts)> ranks = {rank<Is, Ts>...};
  static constexpr auto order = [] {
    std::array<size_t, sizeof...(Ts)> r{};
    for (size_t i = 0; i < sizeof...(Ts); ++i) {
      r[ranks[i]] = i;
    }
    return r;
  }();
  using type = PickByArray<L<Ts...>, order>;
};
template<template<class, class> class P, class L>
using Sort =
    typename SortHelper<P, L, std::make_index_sequence<
                                  ext::TL::fast::Size<L>>>::type;

// Merge sort: N log^2 N small instantiations instead of N^2 predicates.
template<template<class, class> class P, class X, class B, int lo, int hi>
struct CountBefore;  // the number of elements of sorted B that go before X
template<template<class, class> class P, class X, template<class...> class L,
         class... Bs, int lo, int hi>
struct CountBefore<P, X, L<Bs...>, lo, hi> {
  static constexpr int mid = (lo + hi) / 2;
  static constexpr int value =
      std::conditional_t<P<__type_pack_element<mid, Bs...>, X>::value,
                         CountBefore<P, X, L<Bs...>, mid + 1, hi>,
                         CountBefore<P, X, L<Bs...>, lo, mid>>::value;
};
template<template<class, class> class P, class X, template<class...> class L,
         class... Bs, int lo>
struct CountBefore<P, X, L<Bs...>, lo, lo> {
  static constexpr int value = lo;
};

// The number of elements of sorted A that do not go after Y: ties stay in A.
template<template<class, class> class P, class Y, class A, int lo, int hi>
struct CountNotAfter;
template<template<class, class> class P, class Y, template<class...> class L,
         class... As, int lo, int hi>
struct CountNotAfter<P, Y, L<As...>, lo, hi> {
  static constexpr int mid = (lo + hi) / 2;
  static constexpr int value =
      std::conditional_t<!P<Y, __type_pack_element<mid, As...>>::value,
                         CountNotAfter<P, Y, L<As...>, mid + 1, hi>,
                         CountNotAfter<P, Y, L<As...>, lo, mid>>::value;
};
template<template<class, class> class P, class Y, template<class...> class L,
         class... As, int lo>
struct CountNotAfter<P, Y, L<As...>, lo, lo> {
  static constexpr int value = lo;
};

template<template<class, class> class P, class A, class B, class SA, class SB>
struct MergeSorted;
template<template<class, class> class P, template<class...> class L,
         class... As, class... Bs, size_t... Ia, size_t... Ib>
struct MergeSorted<P, L<As...>, L<Bs...>, std::index_sequence<Ia...>,
                   std::index_sequence<Ib...>> {
  static constexpr size_t na = sizeof...(As);
  static constexpr size_t nb = sizeof...(Bs);
  static constexpr std::array<size_t, na + 1> posA = {
      (Ia + size_t(CountBefore<P, As, L<Bs...>, 0, int(nb)>::value))..., 0};
  static constexpr std::array<size_t, nb + 1> posB = {
      (Ib + size_t(CountNotAfter<P, Bs, L<As...>, 0, int(na)>::value))..., 0};
  static constexpr auto order = [] {
    std::array<size_t, na + nb> r{};
    for (size_t i = 0; i < na; ++i) {
      r[posA[i]] = i;
    }
    for (size_t j = 0; j < nb; ++j) {
      r[posB[j]] = na + j;
    }
    return r;
  }();
  using type = PickByArray<L<As..., Bs...>, order>;
};

template<template<class, class> class P, class L, size_t n = ext::TL::fast::Size<L>>
struct MergeSortImpl {
  using Left = typename MergeSortImpl<P, Head<L, int(n / 2)>>::type;
  using Right = typename MergeSortImpl<P, Tail<L, int(n - n / 2)>>::type;
  using type = typename MergeSorted<P, Left, Right,
                                    std::make_index_sequence<n / 2>,
                                    std::make_index_sequence<n - n / 2>>::type;
};
template<template<class, class> class P, class L>
struct MergeSortImpl<P, L, 0> {
  using type = L;
};
template<template<class, class> class P, class L>
struct MergeSortImpl<P, L, 1> {
  using type = L;
};
template<template<class, class> class P, class L>
using MergeSort = typename MergeSortImpl<P, L>::type;

//------------------------------------------------------------------------------
// FoldR0, Prepend: the library goes through PopBack1 and Back.
//------------------------------------------------------------------------------
template<template<class, class> class Op, class L>
using FoldR0 = ext::TL::fast::FoldR<Op, PopBack1<L>, Back<L>>;
} // namespace lx
