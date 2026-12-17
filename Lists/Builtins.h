#pragma once
// The only header that names compiler builtins: the rest of the library uses
// the EXT_ macros and ext::builtin. EXT_NO_BUILTINS selects the standard
// fallbacks everywhere, and the tests MUST pass with it.

#include <cstddef>
#include <type_traits>
#include <utility>

#if defined(__has_builtin) && !defined(EXT_NO_BUILTINS)
#define EXT_HAS_BUILTIN(builtin) __has_builtin(builtin)
#else
#define EXT_HAS_BUILTIN(builtin) 0
#endif

//--------------------------------------------------------------------------------
// EXT_IS_SAME(A, B) EXT_IS_BASE_OF(Base, Derived) EXT_IS_CONVERTIBLE(From, To)
// EXT_IS_EMPTY(T)
//--------------------------------------------------------------------------------
// Macros, not templates: a template costs one more instantiation per query.
// Variadic, so that the arguments MAY contain commas.
// The fallbacks of the base and convertibility tests are traits, not their _v
// variables: gcc with -g spends milliseconds on every instance of a variable
// template whose arguments contain a long list. A trait costs more than a
// variable for the pairs of short types compared by EXT_IS_SAME.

#if EXT_HAS_BUILTIN(__is_same)
#define EXT_IS_SAME(...) __is_same(__VA_ARGS__)
#else
#define EXT_IS_SAME(...) (std::is_same_v<__VA_ARGS__>)
#endif

#if EXT_HAS_BUILTIN(__is_base_of)
#define EXT_IS_BASE_OF(...) __is_base_of(__VA_ARGS__)
#else
#define EXT_IS_BASE_OF(...) (std::is_base_of<__VA_ARGS__>::value)
#endif

#if EXT_HAS_BUILTIN(__is_convertible)
#define EXT_IS_CONVERTIBLE(...) __is_convertible(__VA_ARGS__)
#else
#define EXT_IS_CONVERTIBLE(...) (std::is_convertible<__VA_ARGS__>::value)
#endif

#if EXT_HAS_BUILTIN(__is_empty)
#define EXT_IS_EMPTY(...) __is_empty(__VA_ARGS__)
#else
#define EXT_IS_EMPTY(...) (std::is_empty_v<__VA_ARGS__>)
#endif

//--------------------------------------------------------------------------------
// EXT_HAS_PACK_INDEXING EXT_PACK_INDEXING_BEGIN EXT_PACK_INDEXING_END
//--------------------------------------------------------------------------------
// clang allows args...[i] before C++26 with a warning, which is emitted where
// the indexing is written. The code between BEGIN and END MUST have a fallback
// for EXT_HAS_PACK_INDEXING undefined.

#if defined(__cpp_pack_indexing) && !defined(EXT_NO_BUILTINS)
#define EXT_HAS_PACK_INDEXING
#define EXT_PACK_INDEXING_BEGIN                                                \
  _Pragma("GCC diagnostic push")                                               \
      _Pragma("GCC diagnostic ignored \"-Wc++26-extensions\"")
#define EXT_PACK_INDEXING_END _Pragma("GCC diagnostic pop")
#endif

//--------------------------------------------------------------------------------
// EXT_CONSTEXPR_MEMCPY EXT_CONSTEXPR_MEMCMP EXT_CONSTEXPR_MEMCHR
// EXT_CONSTEXPR_FOLDS(call)
//--------------------------------------------------------------------------------
// Defined only where constant evaluation MAY accept the builtin. clang
// evaluates all three. gcc does not evaluate __builtin_memcpy, and evaluates
// __builtin_memcmp and __builtin_memchr only on string literals and on
// objects with static storage (constexpr variables, template parameter
// objects): not on temporaries, locals or function parameters.
// So every EXT_CONSTEXPR_MEMCMP or EXT_CONSTEXPR_MEMCHR call MUST be guarded
// by EXT_CONSTEXPR_FOLDS(the same call) and have a fallback.
// EXT_CONSTEXPR_FOLDS(call) is true at run time and where constant
// evaluation accepts the call.
// The result of EXT_CONSTEXPR_MEMCHR is void*: compare it with nullptr only.

#if defined(__clang__) && EXT_HAS_BUILTIN(__builtin_memcpy)
#define EXT_CONSTEXPR_MEMCPY(...) __builtin_memcpy(__VA_ARGS__)
#endif

#if defined(__clang__)
#define EXT_CONSTEXPR_FOLDS(...) true
#elif EXT_HAS_BUILTIN(__builtin_constant_p) &&                                 \
    EXT_HAS_BUILTIN(__builtin_is_constant_evaluated)
#define EXT_CONSTEXPR_FOLDS(...)                                               \
  (!__builtin_is_constant_evaluated() || __builtin_constant_p(__VA_ARGS__))
#endif

#if defined(EXT_CONSTEXPR_FOLDS) && EXT_HAS_BUILTIN(__builtin_memcmp)
#define EXT_CONSTEXPR_MEMCMP(...) __builtin_memcmp(__VA_ARGS__)
#endif

#if defined(EXT_CONSTEXPR_FOLDS) && EXT_HAS_BUILTIN(__builtin_memchr)
#define EXT_CONSTEXPR_MEMCHR(...) __builtin_memchr(__VA_ARGS__)
#endif

//--------------------------------------------------------------------------------
// EXT_ADDRESSOF(object)
//--------------------------------------------------------------------------------
// std::addressof without <memory>, which costs a quarter of a second in every
// translation unit.

#if EXT_HAS_BUILTIN(__builtin_addressof)
#define EXT_ADDRESSOF(...) __builtin_addressof(__VA_ARGS__)
#else
#include <memory>
#define EXT_ADDRESSOF(...) std::addressof(__VA_ARGS__)
#endif

namespace ext {
namespace builtin {
//--------------------------------------------------------------------------------
// PackAt<index, Ts...> PackIndexer<Ts...>::at<index>
// PackIndexer<Ts...>::pick<List, inds...>
//--------------------------------------------------------------------------------
// An algorithm that indexes one pack many times SHOULD do it through
// PackIndexer: clang copies the whole pack in every use of PackAt.
// pick gives List<Ts at inds...>. It MUST be used instead of at for many
// indices: gcc spends the size of the pack on every use of at.
// The fallback splits the pack once into chunks of chunkSize types, so that a
// lookup searches two tables of at most chunkSize and size / chunkSize bases:
// a search is linear in the number of bases.

#if EXT_HAS_BUILTIN(__type_pack_element)
template<std::size_t index, class... Ts>
using PackAt = __type_pack_element<index, Ts...>;

template<class... Ts>
struct PackIndexer {
  template<std::size_t index>
  using at = __type_pack_element<index, Ts...>;

#ifdef EXT_HAS_PACK_INDEXING
  EXT_PACK_INDEXING_BEGIN
  template<template<class...> class List, std::size_t... inds>
  using pick = List<Ts...[inds]...>;
  EXT_PACK_INDEXING_END
#else
  template<template<class...> class List, std::size_t... inds>
  using pick = List<__type_pack_element<inds, Ts...>...>;
#endif
};
#else
namespace detail {
template<std::size_t index, class T>
struct IndexedType {
  using type = T;
};

template<class IndexSeq, class... Ts>
struct IndexedTypes;

template<std::size_t... inds, class... Ts>
struct IndexedTypes<std::index_sequence<inds...>, Ts...>
    : IndexedType<inds, Ts>... {};

template<std::size_t index, class T>
IndexedType<index, T> indexedAt(const IndexedType<index, T>&) noexcept;

// Not specialized on a pack, so that a lookup does not copy one.
template<class Indexed, std::size_t index>
struct IndexedAt {
  using type =
      typename decltype(indexedAt<index>(std::declval<const Indexed&>()))::type;
};

template<class... Ts>
struct Chunk {
  using Indexed = IndexedTypes<std::index_sequence_for<Ts...>, Ts...>;
};

// Every step of the split copies the rest of the pack: a larger chunk makes
// fewer steps.
inline constexpr std::size_t chunkSize = 64;

enum class Peel { chunk, last };

template<std::size_t size>
constexpr Peel peelOf = size <= chunkSize ? Peel::last : Peel::chunk;

// Chunks is a Chunk of the chunks split off so far.
template<Peel peel, class Chunks, class... Ts>
struct ChunksOf;

template<class... Cs, class... Ts>
struct ChunksOf<Peel::last, Chunk<Cs...>, Ts...> {
  using type = Chunk<Cs..., Chunk<Ts...>>;
};

template<class... Cs, class T0, class T1, class T2, class T3, class T4,
         class T5, class T6, class T7, class T8, class T9, class T10, class T11,
         class T12, class T13, class T14, class T15, class T16, class T17,
         class T18, class T19, class T20, class T21, class T22, class T23,
         class T24, class T25, class T26, class T27, class T28, class T29,
         class T30, class T31, class T32, class T33, class T34, class T35,
         class T36, class T37, class T38, class T39, class T40, class T41,
         class T42, class T43, class T44, class T45, class T46, class T47,
         class T48, class T49, class T50, class T51, class T52, class T53,
         class T54, class T55, class T56, class T57, class T58, class T59,
         class T60, class T61, class T62, class T63, class... Ts>
struct ChunksOf<Peel::chunk, Chunk<Cs...>, T0, T1, T2, T3, T4, T5, T6, T7, T8,
                T9, T10, T11, T12, T13, T14, T15, T16, T17, T18, T19, T20, T21,
                T22, T23, T24, T25, T26, T27, T28, T29, T30, T31, T32, T33, T34,
                T35, T36, T37, T38, T39, T40, T41, T42, T43, T44, T45, T46, T47,
                T48, T49, T50, T51, T52, T53, T54, T55, T56, T57, T58, T59, T60,
                T61, T62, T63, Ts...>
    : ChunksOf<peelOf<sizeof...(Ts)>,
               Chunk<Cs..., Chunk<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10,
                                  T11, T12, T13, T14, T15, T16, T17, T18, T19,
                                  T20, T21, T22, T23, T24, T25, T26, T27, T28,
                                  T29, T30, T31, T32, T33, T34, T35, T36, T37,
                                  T38, T39, T40, T41, T42, T43, T44, T45, T46,
                                  T47, T48, T49, T50, T51, T52, T53, T54, T55,
                                  T56, T57, T58, T59, T60, T61, T62, T63>>,
               Ts...> {};

template<class Indexed, std::size_t index>
using ChunkedAt = typename IndexedAt<
    typename IndexedAt<Indexed, index / chunkSize>::type::Indexed,
    index % chunkSize>::type;

// Not a member of PackIndexer, so that an element of the expansion does not
// look the indexer of the whole pack up again.
template<class Indexed, template<class...> class List, std::size_t... inds>
using ChunkedPick = List<ChunkedAt<Indexed, inds>...>;
} // namespace detail

template<class... Ts>
struct PackIndexer {
  using Chunks = typename detail::ChunksOf<detail::peelOf<sizeof...(Ts)>,
                                           detail::Chunk<>, Ts...>::type;
  template<std::size_t index>
  using at = detail::ChunkedAt<typename Chunks::Indexed, index>;

  template<template<class...> class List, std::size_t... inds>
  using pick = detail::ChunkedPick<typename Chunks::Indexed, List, inds...>;
};

template<std::size_t index, class... Ts>
using PackAt = typename PackIndexer<Ts...>::template at<index>;
#endif
} // namespace builtin
} // namespace ext
