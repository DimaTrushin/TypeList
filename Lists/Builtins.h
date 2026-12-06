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

//--------------------------------------------------------------------------------
// EXT_HAS_PACK_INDEXING EXT_PACK_INDEXING_BEGIN EXT_PACK_INDEXING_END
//--------------------------------------------------------------------------------
// clang allows args...[i] before C++26 with a warning, which is emitted where
// the indexing is written. The code between BEGIN and END MUST have a fallback
// for EXT_HAS_PACK_INDEXING undefined.

#if defined(__cpp_pack_indexing) && !defined(EXT_NO_BUILTINS)
#define EXT_HAS_PACK_INDEXING
#define EXT_PACK_INDEXING_BEGIN \
  _Pragma("GCC diagnostic push") \
  _Pragma("GCC diagnostic ignored \"-Wc++26-extensions\"")
#define EXT_PACK_INDEXING_END _Pragma("GCC diagnostic pop")
#endif

//--------------------------------------------------------------------------------
// EXT_CONSTEXPR_MEMCPY EXT_CONSTEXPR_MEMCMP EXT_CONSTEXPR_MEMCHR
//--------------------------------------------------------------------------------
// Defined only where constant evaluation accepts the builtin: gcc evaluates
// __builtin_memcmp and __builtin_memchr, but not __builtin_memcpy.
// The result of EXT_CONSTEXPR_MEMCHR is void*: compare it with nullptr only.

#if defined(__clang__) && EXT_HAS_BUILTIN(__builtin_memcpy)
#define EXT_CONSTEXPR_MEMCPY(...) __builtin_memcpy(__VA_ARGS__)
#endif

#if EXT_HAS_BUILTIN(__builtin_memcmp)
#define EXT_CONSTEXPR_MEMCMP(...) __builtin_memcmp(__VA_ARGS__)
#endif

#if EXT_HAS_BUILTIN(__builtin_memchr)
#define EXT_CONSTEXPR_MEMCHR(...) __builtin_memchr(__VA_ARGS__)
#endif

namespace ext {
namespace builtin {
//--------------------------------------------------------------------------------
// PackAt<index, Ts...>
//--------------------------------------------------------------------------------
// The fallback is linear in the size of the pack per use: an algorithm that
// indexes one pack many times SHOULD do it through a class instantiated once
// per pack.

#if EXT_HAS_BUILTIN(__type_pack_element)
template<std::size_t index, class... Ts>
using PackAt = __type_pack_element<index, Ts...>;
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

template<std::size_t index, class... Ts>
struct PackAtImpl {
  using Indexed = IndexedTypes<std::index_sequence_for<Ts...>, Ts...>;
  using type =
      typename decltype(indexedAt<index>(std::declval<const Indexed&>()))::type;
};
} // namespace detail

template<std::size_t index, class... Ts>
using PackAt = typename detail::PackAtImpl<index, Ts...>::type;
#endif
} // namespace builtin
} // namespace ext
