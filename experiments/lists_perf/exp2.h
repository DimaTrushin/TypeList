#pragma once
// Second round: the pack of a list is deduced once per list, not per index.

#include "exp.h"

namespace lx {
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc++26-extensions"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wc++26-extensions"

// Instantiated once per list; every index is then an alias substitution.
template<class L>
struct Indexer;
template<template<class...> class L, class... Ts>
struct Indexer<L<Ts...>> {
#ifdef LX_HAS_PACK_INDEXING
  template<int I>
  using atIndex = Ts...[I];
#endif
  template<int I>
  using atBuiltin = __type_pack_element<I, Ts...>;
};
template<class L, int I>
using AtMemoIndex = typename Indexer<L>::template atIndex<I>;
template<class L, int I>
using AtMemoBuiltin = typename Indexer<L>::template atBuiltin<I>;

template<class L, class Seq>
struct ReverseIndexImpl;
template<class L>
using ReverseIndex =
    typename ReverseIndexImpl<L, std::make_index_sequence<
                                     ext::TL::fast::Size<L>>>::type;

template<class L, class Seq>
struct HeadIndexImpl;
template<class L, int n>
using HeadIndex = typename HeadIndexImpl<
    L, std::make_index_sequence<(n < ext::TL::fast::Size<L>
                                     ? n
                                     : ext::TL::fast::Size<L>)>>::type;

#ifdef LX_HAS_PACK_INDEXING
template<template<class...> class L, class... Ts, size_t... Is>
struct ReverseIndexImpl<L<Ts...>, std::index_sequence<Is...>> {
  using type = L<Ts...[sizeof...(Ts) - 1 - Is]...>;
};
template<template<class...> class L, class... Ts, size_t... Is>
struct HeadIndexImpl<L<Ts...>, std::index_sequence<Is...>> {
  using type = L<Ts...[Is]...>;
};
#endif
#pragma GCC diagnostic pop
#pragma clang diagnostic pop

// Tail: one deduction swallows the head with void* parameters.
template<template<class...> class L, class Seq>
struct TailPicker;
template<template<class...> class L, size_t... Is>
struct TailPicker<L, std::index_sequence<Is...>> {
  template<class... Rest>
  static L<Rest...> pick(VoidPtr<Is>..., Box<Rest>*...);
};
template<class L, size_t skip>
struct TailVoidImpl;
template<template<class...> class L, class... Ts, size_t skip>
struct TailVoidImpl<L<Ts...>, skip> {
  using type = decltype(TailPicker<L, std::make_index_sequence<skip>>::pick(
      static_cast<Box<Ts>*>(nullptr)...));
};
template<class L, int n>
using TailVoid = typename TailVoidImpl<
    L, (n < ext::TL::fast::Size<L> ? ext::TL::fast::Size<L> - n : 0)>::type;

// Reverse by halves: O(N log N) with the O(N) Tail above.
template<class L, size_t n = ext::TL::fast::Size<L>>
struct ReverseHalvesImpl;
template<class L>
using ReverseHalves = typename ReverseHalvesImpl<L>::type;
template<class L, size_t n>
struct ReverseHalvesImpl {
  using type = typename Cat<ReverseHalves<TailVoid<L, int(n - n / 2)>>,
                            ReverseHalves<Head<L, int(n / 2)>>>::type;
};
template<class L>
struct ReverseHalvesImpl<L, 0> {
  using type = L;
};
template<class L>
struct ReverseHalvesImpl<L, 1> {
  using type = L;
};

// Contains: the shape of the fold matters as much as the comparison.
template<class L, class T>
struct ContainsPlusImpl;
template<template<class...> class L, class... Ts, class T>
struct ContainsPlusImpl<L<Ts...>, T>
    : std::bool_constant<(0 + ... + int(__is_same(T, Ts))) != 0> {};

template<class L, class T>
struct ContainsArrayImpl;
template<template<class...> class L, class... Ts, class T>
struct ContainsArrayImpl<L<Ts...>, T> {
  static constexpr bool same[] = {__is_same(T, Ts)..., false};
  static constexpr bool value = [] {
    for (bool s : same) {
      if (s) {
        return true;
      }
    }
    return false;
  }();
};

// The set of bases is built once per list; a query is one builtin. Indexed
// boxes let duplicates in: is_base_of is true for an ambiguous base too.
template<class L>
struct BoxSetOf;
template<template<class...> class L, class... Ts>
struct BoxSetOf<L<Ts...>> {
  using type = BoxSet<std::index_sequence_for<Ts...>, Ts...>;
};
template<class L, class T>
struct ContainsBaseImpl
    : std::bool_constant<__is_base_of(Box<T>, typename BoxSetOf<L>::type)> {};

// Index arrays with the memoized indexer.
template<class L, auto& indices, class Seq>
struct PickByArrayMemoImpl;
template<class L, auto& indices, size_t... Ks>
struct PickByArrayMemoImpl<L, indices, std::index_sequence<Ks...>> {
  using type = ext::TL::fast::MakeLike<
      L, typename Indexer<L>::template atIndex<int(indices[Ks])>...>;
};
} // namespace lx
