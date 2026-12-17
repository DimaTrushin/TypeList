#include "Lists/Builtins.h"

#include <gtest/gtest.h>
#include <type_traits>
#include <utility>

using ext::builtin::PackAt;

namespace {

struct Base {};
struct Derived : Base {};
struct PrivateDerived : private Base {};
struct Left : Base {};
struct Right : Base {};
struct Diamond : Left, Right {};
struct Abstract {
  virtual void f() = 0;
};
struct Incomplete;

template<class A, class B>
struct Pair {};
struct FromPair : Pair<int, char> {};

} // namespace

#if defined(EXT_NO_BUILTINS) &&                                                \
    (EXT_HAS_BUILTIN(__is_same) || EXT_HAS_BUILTIN(__is_base_of) ||            \
     EXT_HAS_BUILTIN(__is_convertible) ||                                      \
     EXT_HAS_BUILTIN(__type_pack_element) || defined(EXT_HAS_PACK_INDEXING))
#error "EXT_NO_BUILTINS MUST turn every builtin off"
#endif

TEST(Builtins, IsSame) {
  static_assert(EXT_IS_SAME(int, int));
  static_assert(!EXT_IS_SAME(int, const int));
  static_assert(!EXT_IS_SAME(int, int&));
  static_assert(!EXT_IS_SAME(int&, int&&));
  static_assert(EXT_IS_SAME(Pair<int, char>, Pair<int, char>));
  static_assert(!EXT_IS_SAME(Pair<int, char>, Pair<char, int>));
  static_assert(EXT_IS_SAME(Incomplete, Incomplete));
  static_assert(EXT_IS_SAME(void, void));
  static_assert(
      (0 + int(EXT_IS_SAME(int, int)) + int(EXT_IS_SAME(int, char))) == 1);
}

TEST(Builtins, IsBaseOf) {
  static_assert(EXT_IS_BASE_OF(Base, Derived));
  static_assert(EXT_IS_BASE_OF(Base, PrivateDerived));
  static_assert(EXT_IS_BASE_OF(Base, Diamond));
  static_assert(EXT_IS_BASE_OF(Base, Base));
  static_assert(!EXT_IS_BASE_OF(Derived, Base));
  static_assert(!EXT_IS_BASE_OF(int, int));
  static_assert(!EXT_IS_BASE_OF(Base, const Derived&));
  static_assert(EXT_IS_BASE_OF(Pair<int, char>, FromPair));
}

TEST(Builtins, IsConvertible) {
  static_assert(EXT_IS_CONVERTIBLE(Derived*, Base*));
  static_assert(!EXT_IS_CONVERTIBLE(Diamond*, Base*));
  static_assert(!EXT_IS_CONVERTIBLE(PrivateDerived*, Base*));
  static_assert(!EXT_IS_CONVERTIBLE(Base*, Derived*));
  static_assert(EXT_IS_CONVERTIBLE(int, double));
  static_assert(EXT_IS_CONVERTIBLE(void, void));
  static_assert(!EXT_IS_CONVERTIBLE(const int&, int&));
  static_assert(EXT_IS_CONVERTIBLE(FromPair, Pair<int, char>));
}

TEST(Builtins, PackAt) {
  static_assert(std::is_same_v<PackAt<0, int>, int>);
  static_assert(std::is_same_v<PackAt<0, int, char, double>, int>);
  static_assert(std::is_same_v<PackAt<1, int, char, double>, char>);
  static_assert(std::is_same_v<PackAt<2, int, char, double>, double>);
  static_assert(std::is_same_v<PackAt<1, int, int, int>, int>);
  static_assert(std::is_same_v<PackAt<0, const int&>, const int&>);
  static_assert(std::is_same_v<PackAt<1, int, int&&>, int&&>);
  static_assert(std::is_same_v<PackAt<0, void, int>, void>);
  static_assert(std::is_same_v<PackAt<0, int(char)>, int(char)>);
  static_assert(std::is_same_v<PackAt<0, int[]>, int[]>);
  static_assert(std::is_same_v<PackAt<0, Abstract>, Abstract>);
  static_assert(std::is_same_v<PackAt<1, int, Incomplete>, Incomplete>);
  static_assert(std::is_same_v<PackAt<0, Pair<int, char>>, Pair<int, char>>);
  static_assert(std::is_same_v<PackAt<int{2}, int, char, double>, double>);
}

TEST(Builtins, PackAtLongPack) {
  using Long = decltype([]<std::size_t... is>(std::index_sequence<is...>) {
    return std::type_identity<
        PackAt<2999, std::integral_constant<int, is>...>>{};
  }(std::make_index_sequence<3000>{}));
  static_assert(std::is_same_v<Long::type, std::integral_constant<int, 2999>>);
}
