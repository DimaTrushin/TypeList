#include "Lists/AnyObject.h"

#include <gtest/gtest.h>
#include <type_traits>

using ext::poly::Copyable;
using ext::poly::Destructible;
using ext::poly::Movable;
using ext::poly::ProtocolConvertibleFrom;

namespace {
namespace detail = ext::poly::impl::detail;

template<class Kind>
using KindLayout = detail::Layout<Kind>;

struct Tracked {
  static inline int alive = 0;

  explicit Tracked(int v) : v(v) {
    ++alive;
  }
  Tracked(const Tracked& other) : v(other.v) {
    ++alive;
  }
  Tracked(Tracked&& other) noexcept : v(other.v) {
    other.v = -1;
    ++alive;
  }
  ~Tracked() {
    --alive;
  }

  int v;
};

struct ThrowingMove {
  ThrowingMove(ThrowingMove&&) noexcept(false);
};

struct alignas(64) OverAligned {};

struct Big {
  char data[64];
};

using SmallStorage = detail::Storage<3 * sizeof(void*), alignof(void*)>;

template<class Model, class Kind>
const detail::OpsTable<Kind>& tableOf() {
  return *KindLayout<Kind>::template table<Model>;
}

void destroy(const detail::OpsTable<Copyable>& ops, void* s) {
  KindLayout<Copyable>::slot<Destructible, 0>(ops)(s);
}

void relocate(const detail::OpsTable<Copyable>& ops, void* s, void* dst) {
  KindLayout<Copyable>::slot<Movable, 0>(ops)(s, dst);
}

void copy(const detail::OpsTable<Copyable>& ops, const void* s, void* dst) {
  KindLayout<Copyable>::slot<Copyable, 0>(ops)(s, dst);
}

} // namespace

TEST(AnyObject, OwnershipKindsNest) {
  static_assert(ProtocolConvertibleFrom<Movable, Copyable>);
  static_assert(ProtocolConvertibleFrom<Destructible, Copyable>);
  static_assert(ProtocolConvertibleFrom<Destructible, Movable>);
  static_assert(!ProtocolConvertibleFrom<Copyable, Movable>);
  static_assert(!ProtocolConvertibleFrom<Movable, Destructible>);

  using DestroyTable = detail::OpsTable<Destructible>;
  using MoveTable = detail::OpsTable<Movable>;
  using CopyTable = detail::OpsTable<Copyable>;
  static_assert(std::is_same_v<ext::Values::TypeAt<MoveTable, 0>, DestroyTable>);
  static_assert(std::is_same_v<ext::Values::TypeAt<CopyTable, 0>, MoveTable>);

  static_assert(ext::poly::hasMatchingVTable<Copyable, detail::InSitu<Tracked>>);
  static_assert(ext::poly::hasMatchingVTable<Copyable, detail::OnHeap<Tracked>>);
}

TEST(AnyObject, FitsInline) {
  constexpr auto size = 3 * sizeof(void*);
  constexpr auto align = alignof(void*);
  static_assert(detail::fitsInline<int, Copyable, size, align>);
  static_assert(detail::fitsInline<Tracked, Movable, size, align>);
  static_assert(!detail::fitsInline<Big, Movable, size, align>);
  static_assert(detail::fitsInline<Big, Movable, sizeof(Big), align>);
  static_assert(!detail::fitsInline<OverAligned, Destructible, 64, align>);
  static_assert(detail::fitsInline<OverAligned, Destructible, 64, 64>);
  static_assert(!detail::fitsInline<ThrowingMove, Movable, size, align>);
  static_assert(detail::fitsInline<ThrowingMove, Destructible, size, align>);

  static_assert(sizeof(SmallStorage) == size);
  static_assert(alignof(detail::Storage<64, 64>) == 64);
}

TEST(AnyObject, NarrowedOpsAreSubtables) {
  using Model = detail::InSitu<Tracked>;
  const auto* copyOps = detail::opsTable<Tracked, Copyable, true>;
  const auto* moveOps = KindLayout<Copyable>::base<Movable>(copyOps);
  const auto* destroyOps = KindLayout<Copyable>::base<Destructible>(copyOps);

  EXPECT_EQ(static_cast<const void*>(moveOps), static_cast<const void*>(copyOps));
  auto narrowedRelocate = KindLayout<Movable>::slot<Movable, 0>(*moveOps);
  auto ownRelocate =
      KindLayout<Movable>::slot<Movable, 0>(tableOf<Model, Movable>());
  EXPECT_EQ(narrowedRelocate, ownRelocate);

  auto narrowedDestroy =
      KindLayout<Destructible>::slot<Destructible, 0>(*destroyOps);
  auto ownDestroy = KindLayout<Destructible>::slot<Destructible, 0>(
      tableOf<Model, Destructible>());
  EXPECT_EQ(narrowedDestroy, ownDestroy);
}

TEST(AnyObject, InSituOps) {
  const auto& ops = *detail::opsTable<Tracked, Copyable, true>;
  SmallStorage a, b, c;
  ::new (a.buffer) Tracked(7);
  ASSERT_EQ(Tracked::alive, 1);

  copy(ops, &a, &b);
  EXPECT_EQ(Tracked::alive, 2);
  EXPECT_EQ(std::launder(reinterpret_cast<Tracked*>(b.buffer))->v, 7);

  relocate(ops, &b, &c);
  EXPECT_EQ(Tracked::alive, 2);
  EXPECT_EQ(std::launder(reinterpret_cast<Tracked*>(c.buffer))->v, 7);

  destroy(ops, &a);
  destroy(ops, &c);
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, OnHeapOps) {
  const auto& ops = *detail::opsTable<Tracked, Copyable, false>;
  SmallStorage a, b, c;
  a.heap = new Tracked(9);
  ASSERT_EQ(Tracked::alive, 1);

  copy(ops, &a, &b);
  EXPECT_EQ(Tracked::alive, 2);
  EXPECT_NE(b.heap, a.heap);
  EXPECT_EQ(static_cast<Tracked*>(b.heap)->v, 9);

  void* moved = b.heap;
  relocate(ops, &b, &c);
  EXPECT_EQ(Tracked::alive, 2);
  EXPECT_EQ(c.heap, moved);

  destroy(ops, &a);
  destroy(ops, &c);
  EXPECT_EQ(Tracked::alive, 0);
}
