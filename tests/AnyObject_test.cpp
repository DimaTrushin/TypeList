#include "Lists/AnyObject.h"

#include <cstdint>
#include <gtest/gtest.h>
#include <memory>
#include <type_traits>
#include <utility>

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
  static inline const void* last = nullptr;

  explicit Tracked(int v) : v(v) {
    ++alive;
    last = this;
  }
  Tracked(const Tracked& other) : v(other.v) {
    ++alive;
    last = this;
  }
  Tracked(Tracked&& other) noexcept : v(other.v) {
    other.v = -1;
    ++alive;
    last = this;
  }
  ~Tracked() {
    --alive;
  }

  int value() const {
    return v;
  }

  void add(int d) {
    v += d;
  }

  int v;
};

struct IValue {
  template<class B>
  struct Interface : B {
    int value() const {
      return ext::poly::call<0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::value>;
};

using Object = ext::poly::AnyObject<IValue>;

struct ICounter {
  template<class B>
  struct Interface : B {
    int value() const {
      return ext::poly::call<0>(this);
    }
    void add(int d) {
      ext::poly::call<1>(this, d);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::value, &T::add>;
};

using Counter = ext::poly::AnyObject<ICounter>;

template<class O>
concept CanAdd = requires(O& o) { o->add(1); };

using CopyCounter = ext::poly::AnyObject<ICounter, Copyable>;

struct IAdder : ext::poly::Extends<IValue> {
  template<class B>
  struct Interface : B {
    void add(int d) {
      ext::poly::call<0>(this, d);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::add>;
};

struct IDoubler : ext::poly::Extends<IValue> {
  template<class B>
  struct Interface : B {
    int doubled() const {
      return ext::poly::call<0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::doubled>;
};

struct IBoth : ext::poly::Extends<IAdder, IDoubler> {};

struct BothTracked : Tracked {
  using Tracked::Tracked;
  int doubled() const {
    return 2 * v;
  }
};

using PinnedCounter = ext::poly::AnyObject<ICounter, Destructible>;

struct SelfRef : Tracked {
  explicit SelfRef(int v) : Tracked(v), self(this) {
  }
  SelfRef(SelfRef&&) = delete;

  int value() const {
    return self == this ? v : -1;
  }

  const SelfRef* self;
};

PinnedCounter makePinned(int v) {
  return PinnedCounter(std::in_place_type<SelfRef>, v);
}

struct ThrowingCtor : Tracked {
  explicit ThrowingCtor(int v) : Tracked(v) {
    throw 1;
  }
};

template<class O>
concept CanTakePtrOfTemporary = requires { std::declval<O>().ptr(); };

template<class O>
concept CanTakeAddressOfTemporary = requires { &std::declval<O>(); };

template<class O>
concept CanDereferenceTemporary = requires { *std::declval<O>(); };

struct BigTracked : Tracked {
  using Tracked::Tracked;
  char pad[64] = {};
};

struct ThrowingTracked : Tracked {
  using Tracked::Tracked;
  ThrowingTracked(ThrowingTracked&& other) noexcept(false)
      : Tracked(std::move(other)) {
  }
};

struct PinnedTracked : Tracked {
  using Tracked::Tracked;
  PinnedTracked(PinnedTracked&&) = delete;
};

struct Parent : Tracked {
  static inline Parent* lastParent = nullptr;

  Parent(int v, int childValue) : Tracked(v), child(Tracked(childValue)) {
    lastParent = this;
  }

  Object child;
};

struct CopyParent : Tracked {
  static inline CopyParent* lastParent = nullptr;

  CopyParent(int v, int childValue) : Tracked(v), child(Tracked(childValue)) {
    lastParent = this;
  }

  CopyCounter child;
};

struct ThrowingCopy : Tracked {
  using Tracked::Tracked;
  ThrowingCopy(const ThrowingCopy& other) : Tracked(other) {
    throw 1;
  }
  ThrowingCopy(ThrowingCopy&&) noexcept = default;
};

template<class O>
bool isInside(const void* p, const O& o) {
  auto addr = reinterpret_cast<std::uintptr_t>(p);
  auto begin = reinterpret_cast<std::uintptr_t>(std::addressof(o));
  return begin <= addr && addr < begin + sizeof(o);
}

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

template<class Kind>
using StorageOf = detail::AnyStorage<Kind, 3 * sizeof(void*), alignof(void*)>;

using MoveStorage = StorageOf<Movable>;
using CopyStorage = StorageOf<Copyable>;
using PinnedStorage = StorageOf<Destructible>;

template<class S>
int valueOf(const S& s) {
  return static_cast<const Tracked*>(s.objectPtr())->v;
}

struct StorageParent : Tracked {
  static inline StorageParent* lastParent = nullptr;

  StorageParent(int v, int childValue)
      : Tracked(v), child(std::in_place_type<Tracked>, childValue) {
    lastParent = this;
  }

  CopyStorage child;
};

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
  static_assert(
      std::is_same_v<ext::Values::TypeAt<MoveTable, 0>, DestroyTable>);
  static_assert(std::is_same_v<ext::Values::TypeAt<CopyTable, 0>, MoveTable>);

  static_assert(
      ext::poly::hasMatchingVTable<Copyable, detail::InSitu<Tracked>>);
  static_assert(
      ext::poly::hasMatchingVTable<Copyable, detail::OnHeap<Tracked>>);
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

  EXPECT_EQ(static_cast<const void*>(moveOps),
            static_cast<const void*>(copyOps));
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

TEST(AnyObject, Traits) {
  static_assert(sizeof(Object) == 5 * sizeof(void*));
  static_assert(sizeof(ext::poly::AnyObject<IValue, Movable, 64>) ==
                2 * sizeof(void*) + 64);
  static_assert(alignof(ext::poly::AnyObject<IValue, Movable, 64, 64>) == 64);

  static_assert(std::is_nothrow_default_constructible_v<Object>);
  static_assert(std::is_nothrow_move_constructible_v<Object>);
  static_assert(std::is_nothrow_move_assignable_v<Object>);
  static_assert(!std::is_copy_constructible_v<Object>);
  static_assert(!std::is_copy_assignable_v<Object>);

  static_assert(std::is_constructible_v<Object, Tracked>);
  static_assert(std::is_constructible_v<Object, const Tracked&>);
  static_assert(std::is_convertible_v<Tracked, Object>);
}

TEST(AnyObject, Empty) {
  Object o;
  EXPECT_FALSE(o);
  o.reset();
  EXPECT_FALSE(o);

  Object moved(std::move(o));
  EXPECT_FALSE(moved);
}

TEST(AnyObject, CompareWithNullptr) {
  Object o;
  EXPECT_TRUE(o == nullptr);
  EXPECT_TRUE(nullptr == o);
  EXPECT_FALSE(o != nullptr);

  o = Tracked(1);
  EXPECT_TRUE(o != nullptr);
  EXPECT_TRUE(nullptr != o);
  EXPECT_FALSE(o == nullptr);

  o.reset();
  EXPECT_TRUE(o == nullptr);

  const Object c = Tracked(2);
  EXPECT_TRUE(c != nullptr);
}

TEST(AnyObject, SmallObjectIsInSitu) {
  {
    Object o = Tracked(1);
    EXPECT_TRUE(o);
    EXPECT_EQ(Tracked::alive, 1);
    EXPECT_TRUE(isInside(Tracked::last, o));
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, LargeOrThrowingObjectIsOnHeap) {
  {
    Object big(std::in_place_type<BigTracked>, 1);
    EXPECT_FALSE(isInside(Tracked::last, big));
    Object throwing(std::in_place_type<ThrowingTracked>, 2);
    EXPECT_FALSE(isInside(Tracked::last, throwing));
    Object pinned(std::in_place_type<PinnedTracked>, 3);
    EXPECT_FALSE(isInside(Tracked::last, pinned));
    EXPECT_EQ(Tracked::alive, 3);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, MoveConstruction) {
  {
    Object a = Tracked(1);
    Object b(std::move(a));
    EXPECT_FALSE(a);
    EXPECT_TRUE(b);
    EXPECT_EQ(Tracked::alive, 1);
    EXPECT_TRUE(isInside(Tracked::last, b));

    Object heapA(std::in_place_type<PinnedTracked>, 2);
    const void* heapObject = Tracked::last;
    Object heapB(std::move(heapA));
    EXPECT_FALSE(heapA);
    EXPECT_EQ(Tracked::last, heapObject);
    EXPECT_EQ(Tracked::alive, 2);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, MoveAssignment) {
  {
    Object a = Tracked(1);
    Object b(std::in_place_type<BigTracked>, 2);
    EXPECT_EQ(Tracked::alive, 2);

    b = std::move(a);
    EXPECT_FALSE(a);
    EXPECT_TRUE(b);
    EXPECT_EQ(Tracked::alive, 1);

    b = Object();
    EXPECT_FALSE(b);
    EXPECT_EQ(Tracked::alive, 0);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, SelfMoveAssignment) {
  {
    Object a = Tracked(1);
    Object& alias = a;
    a = std::move(alias);
    EXPECT_TRUE(a);
    EXPECT_EQ(Tracked::alive, 1);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, MoveAssignmentFromOwnedObject) {
  {
    Object a(std::in_place_type<Parent>, 1, 2);
    EXPECT_EQ(Tracked::alive, 2);
    a = std::move(Parent::lastParent->child);
    EXPECT_TRUE(a);
    EXPECT_EQ(Tracked::alive, 1);
    EXPECT_TRUE(isInside(Tracked::last, a));
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, Calls) {
  {
    Counter small = Tracked(1);
    small->add(2);
    EXPECT_EQ(small->value(), 3);

    Counter big(std::in_place_type<BigTracked>, 10);
    big->add(5);
    EXPECT_EQ(big->value(), 15);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, ConstCalls) {
  static_assert(CanAdd<Counter>);
  static_assert(!CanAdd<const Counter>);

  const Counter c = Tracked(4);
  EXPECT_EQ(c->value(), 4);

  const Object o = Tracked(5);
  EXPECT_EQ(o->value(), 5);
}

TEST(AnyObject, CallsFollowTheMovedObject) {
  {
    Counter a = Tracked(1);
    Counter b(std::move(a));
    b->add(1);
    EXPECT_EQ(b->value(), 2);

    Counter heapA(std::in_place_type<BigTracked>, 7);
    Counter heapB(std::move(heapA));
    heapB->add(1);
    EXPECT_EQ(heapB->value(), 8);

    a = std::move(heapB);
    EXPECT_EQ(a->value(), 8);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, CopyableTraits) {
  static_assert(std::is_copy_constructible_v<CopyCounter>);
  static_assert(std::is_copy_assignable_v<CopyCounter>);
  static_assert(std::is_nothrow_move_constructible_v<CopyCounter>);
  static_assert(std::is_nothrow_move_assignable_v<CopyCounter>);
  static_assert(sizeof(CopyCounter) == sizeof(Counter));
}

TEST(AnyObject, CopyConstruction) {
  {
    CopyCounter a = Tracked(1);
    CopyCounter b(a);
    EXPECT_EQ(Tracked::alive, 2);
    EXPECT_TRUE(isInside(Tracked::last, b));
    b->add(1);
    EXPECT_EQ(a->value(), 1);
    EXPECT_EQ(b->value(), 2);

    CopyCounter heapA(std::in_place_type<BigTracked>, 5);
    CopyCounter heapB(heapA);
    EXPECT_EQ(Tracked::alive, 4);
    EXPECT_FALSE(isInside(Tracked::last, heapB));
    heapB->add(1);
    EXPECT_EQ(heapA->value(), 5);
    EXPECT_EQ(heapB->value(), 6);

    CopyCounter empty;
    CopyCounter emptyCopy(empty);
    EXPECT_FALSE(emptyCopy);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, CopyAssignment) {
  {
    CopyCounter a = Tracked(1);
    CopyCounter b(std::in_place_type<BigTracked>, 2);
    b = a;
    EXPECT_EQ(Tracked::alive, 2);
    EXPECT_EQ(b->value(), 1);

    a = CopyCounter();
    EXPECT_FALSE(a);
    EXPECT_EQ(Tracked::alive, 1);

    b = a;
    EXPECT_FALSE(b);
    EXPECT_EQ(Tracked::alive, 0);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, SelfCopyAssignment) {
  {
    CopyCounter a = Tracked(3);
    const CopyCounter& alias = a;
    a = alias;
    EXPECT_EQ(a->value(), 3);
    EXPECT_EQ(Tracked::alive, 1);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, CopyAssignmentFromOwnedObject) {
  {
    CopyCounter a(std::in_place_type<CopyParent>, 1, 2);
    EXPECT_EQ(Tracked::alive, 2);
    a = CopyParent::lastParent->child;
    EXPECT_EQ(a->value(), 2);
    EXPECT_EQ(Tracked::alive, 1);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, CopyAssignmentStrongGuarantee) {
  {
    CopyCounter a = Tracked(1);
    CopyCounter b(std::in_place_type<ThrowingCopy>, 2);
    EXPECT_THROW(a = b, int);
    EXPECT_EQ(a->value(), 1);
    EXPECT_EQ(b->value(), 2);
    EXPECT_EQ(Tracked::alive, 2);

    EXPECT_THROW(CopyCounter c(b), int);
    EXPECT_EQ(Tracked::alive, 2);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, KindNarrowingTraits) {
  using PinnedCounter = ext::poly::AnyObject<ICounter, Destructible>;
  static_assert(std::is_convertible_v<CopyCounter&&, Counter>);
  static_assert(std::is_convertible_v<const CopyCounter&, Counter>);
  static_assert(std::is_convertible_v<CopyCounter&&, PinnedCounter>);
  static_assert(std::is_convertible_v<Counter&&, PinnedCounter>);
  static_assert(!std::is_convertible_v<const Counter&, PinnedCounter>);
  static_assert(!std::is_convertible_v<Counter&&, CopyCounter>);
  static_assert(!std::is_convertible_v<PinnedCounter&&, Counter>);
  static_assert(
      !std::is_convertible_v<CopyCounter&&,
                             ext::poly::AnyObject<ICounter, Movable, 64>>);
  static_assert(std::is_nothrow_constructible_v<Counter, CopyCounter&&>);
}

TEST(AnyObject, MoveNarrowing) {
  {
    CopyCounter small = Tracked(1);
    Counter a(std::move(small));
    EXPECT_FALSE(small);
    EXPECT_EQ(Tracked::alive, 1);
    EXPECT_TRUE(isInside(Tracked::last, a));
    a->add(1);
    EXPECT_EQ(a->value(), 2);

    CopyCounter big(std::in_place_type<BigTracked>, 5);
    const void* heapObject = Tracked::last;
    Counter b(std::move(big));
    EXPECT_EQ(Tracked::last, heapObject);
    EXPECT_EQ(b->value(), 5);

    Counter moved(std::move(a));
    EXPECT_EQ(moved->value(), 2);
    EXPECT_TRUE(isInside(Tracked::last, moved));

    CopyCounter empty;
    Counter fromEmpty(std::move(empty));
    EXPECT_FALSE(fromEmpty);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, CopyNarrowing) {
  {
    const CopyCounter source = Tracked(3);
    Counter copy(source);
    EXPECT_EQ(Tracked::alive, 2);
    copy->add(1);
    EXPECT_EQ(source->value(), 3);
    EXPECT_EQ(copy->value(), 4);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, AssignmentFromWiderKind) {
  {
    CopyCounter source = Tracked(1);
    Counter target(std::in_place_type<BigTracked>, 2);
    target = source;
    EXPECT_EQ(Tracked::alive, 2);
    EXPECT_EQ(target->value(), 1);

    target = std::move(source);
    EXPECT_FALSE(source);
    EXPECT_EQ(Tracked::alive, 1);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, NarrowingToDestructible) {
  {
    Counter small = Tracked(1);
    ext::poly::AnyObject<ICounter, Destructible> pinned(std::move(small));
    EXPECT_FALSE(small);
    EXPECT_TRUE(isInside(Tracked::last, pinned));
    pinned->add(1);
    EXPECT_EQ(pinned->value(), 2);
    EXPECT_EQ(Tracked::alive, 1);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, PtrTraits) {
  using ext::poly::AnyPtr;
  static_assert(std::is_same_v<decltype(std::declval<Counter&>().ptr()),
                               AnyPtr<ICounter>>);
  static_assert(std::is_same_v<decltype(std::declval<const Counter&>().ptr()),
                               AnyPtr<const ICounter>>);
  static_assert(
      std::is_same_v<decltype(&std::declval<Counter&>()), AnyPtr<ICounter>>);
  static_assert(std::is_same_v<decltype(&std::declval<const Counter&>()),
                               AnyPtr<const ICounter>>);

  static_assert(!CanTakePtrOfTemporary<Counter>);
  static_assert(!CanTakePtrOfTemporary<const Counter>);
  static_assert(!CanTakeAddressOfTemporary<Counter>);
  static_assert(!CanTakeAddressOfTemporary<const Counter>);
  static_assert(!std::is_constructible_v<AnyPtr<ICounter>, const Counter&>);
  static_assert(
      !std::is_constructible_v<ext::poly::AnyRef<ICounter>, Counter&>);
  static_assert(!std::is_constructible_v<ext::poly::AnyRef<ICounter>, Counter>);
}

TEST(AnyObject, PtrSharesTheObject) {
  {
    Counter small = Tracked(1);
    ext::poly::AnyPtr<ICounter> p = &small;
    p->add(1);
    EXPECT_EQ(small->value(), 2);
    EXPECT_TRUE(isInside(Tracked::last, small));

    Counter big(std::in_place_type<BigTracked>, 5);
    big.ptr()->add(1);
    EXPECT_EQ(big->value(), 6);

    const Counter& cbig = big;
    ext::poly::AnyPtr<const ICounter> cp = &cbig;
    EXPECT_EQ(cp->value(), 6);
    EXPECT_EQ(Tracked::alive, 2);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, PtrOfEmpty) {
  Counter empty;
  EXPECT_FALSE(empty.ptr());
  EXPECT_FALSE(&empty);
}

TEST(AnyObject, PtrToBaseProtocol) {
  {
    ext::poly::AnyObject<IAdder> o = Tracked(1);
    o->add(2);
    ext::poly::AnyPtr<IValue> p = &o;
    EXPECT_EQ(p->value(), 3);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, DereferenceTraits) {
  using ext::poly::AnyRef;
  static_assert(
      std::is_same_v<decltype(*std::declval<Counter&>()), AnyRef<ICounter>>);
  static_assert(std::is_same_v<decltype(*std::declval<const Counter&>()),
                               AnyRef<const ICounter>>);
  static_assert(!CanDereferenceTemporary<Counter>);
  static_assert(!CanDereferenceTemporary<const Counter>);
}

TEST(AnyObject, DereferenceSharesTheObject) {
  using ext::poly::AnyRef;
  {
    Counter small = Tracked(1);
    AnyRef<ICounter> r = *small;
    r->add(1);
    EXPECT_EQ(small->value(), 2);

    Counter big(std::in_place_type<BigTracked>, 5);
    (*big)->add(1);
    EXPECT_EQ(big->value(), 6);

    const Counter& cbig = big;
    AnyRef<const ICounter> cr = *cbig;
    EXPECT_EQ(cr->value(), 6);

    ext::poly::AnyPtr<ICounter> p = *small;
    EXPECT_EQ(p->value(), 2);

    ext::poly::AnyObject<IAdder> adder = Tracked(3);
    AnyRef<IValue> value = *adder;
    EXPECT_EQ(value->value(), 3);
    EXPECT_EQ(Tracked::alive, 3);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

#ifndef NDEBUG
TEST(AnyObjectDeathTest, DereferenceOfEmptyAsserts) {
  Counter empty;
  EXPECT_DEATH((void)*empty, "dereference of an empty AnyObject");
}
#endif

TEST(AnyObject, ProtocolUpcastTraits) {
  using ext::poly::AnyObject;
  using Adder = AnyObject<IAdder>;
  using CopyAdder = AnyObject<IAdder, Copyable>;
  static_assert(std::is_convertible_v<Adder&&, Object>);
  static_assert(std::is_nothrow_constructible_v<Object, Adder&&>);
  static_assert(
      std::is_convertible_v<const CopyAdder&, AnyObject<IValue, Copyable>>);
  static_assert(std::is_convertible_v<const CopyAdder&, Object>);
  static_assert(std::is_convertible_v<CopyAdder&&, Object>);
  static_assert(std::is_convertible_v<AnyObject<IBoth>&&, Object>);
  static_assert(std::is_convertible_v<AnyObject<IBoth>&&, Adder>);

  static_assert(!std::is_convertible_v<const Adder&, Object>);
  static_assert(!std::is_convertible_v<Object&&, Adder>);
  static_assert(!std::is_convertible_v<Adder&&, CopyCounter>);
  static_assert(!std::is_convertible_v<Adder&&, Counter>);
  static_assert(
      !std::is_convertible_v<Adder&&, AnyObject<IValue, Movable, 64>>);
  static_assert(!std::is_convertible_v<AnyObject<IValue, Destructible>&&,
                                       AnyObject<IValue>>);
}

TEST(AnyObject, MoveUpcast) {
  {
    ext::poly::AnyObject<IAdder> small = Tracked(1);
    small->add(1);
    Object o(std::move(small));
    EXPECT_FALSE(small);
    EXPECT_EQ(o->value(), 2);
    EXPECT_TRUE(isInside(Tracked::last, o));

    ext::poly::AnyObject<IAdder> big(std::in_place_type<BigTracked>, 5);
    const void* heapObject = Tracked::last;
    Object b(std::move(big));
    EXPECT_EQ(Tracked::last, heapObject);
    EXPECT_EQ(b->value(), 5);

    Object moved(std::move(o));
    EXPECT_EQ(moved->value(), 2);
    EXPECT_EQ(Tracked::alive, 2);

    ext::poly::AnyObject<IAdder> empty;
    Object fromEmpty(std::move(empty));
    EXPECT_FALSE(fromEmpty);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, CopyUpcastWithNarrowerKind) {
  {
    const ext::poly::AnyObject<IAdder, Copyable> source = Tracked(3);
    Object copy(source);
    EXPECT_EQ(Tracked::alive, 2);
    EXPECT_EQ(copy->value(), 3);
    EXPECT_EQ(source->value(), 3);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, UpcastThroughDiamond) {
  {
    ext::poly::AnyObject<IBoth> both(std::in_place_type<BothTracked>, 4);
    both->add(1);
    EXPECT_EQ(both->doubled(), 10);

    ext::poly::AnyObject<IDoubler> doubler(std::move(both));
    EXPECT_EQ(doubler->doubled(), 10);
    EXPECT_EQ(doubler->value(), 5);

    Object value(std::move(doubler));
    EXPECT_EQ(value->value(), 5);
    EXPECT_EQ(Tracked::alive, 1);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, AssignmentFromDerivedProtocol) {
  {
    Object target = Tracked(1);
    ext::poly::AnyObject<IAdder> source(std::in_place_type<BigTracked>, 2);
    target = std::move(source);
    EXPECT_FALSE(source);
    EXPECT_EQ(target->value(), 2);
    EXPECT_EQ(Tracked::alive, 1);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, Emplace) {
  {
    Counter o = Tracked(1);
    Tracked& small = o.emplace<Tracked>(2);
    EXPECT_EQ(Tracked::alive, 1);
    EXPECT_EQ(o->value(), 2);
    small.add(1);
    EXPECT_EQ(o->value(), 3);
    EXPECT_TRUE(isInside(&small, o));

    BigTracked& big = o.emplace<BigTracked>(7);
    EXPECT_EQ(Tracked::alive, 1);
    EXPECT_FALSE(isInside(&big, o));
    EXPECT_EQ(o->value(), 7);

    Counter empty;
    empty.emplace<Tracked>(4);
    EXPECT_EQ(empty->value(), 4);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, EmplaceThrowingLeavesEmpty) {
  Counter o = Tracked(1);
  EXPECT_THROW(o.emplace<ThrowingCtor>(2), int);
  EXPECT_FALSE(o);
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, EmplaceIntoDestructible) {
  {
    ext::poly::AnyObject<ICounter, Destructible> pinned;
    PinnedTracked& object = pinned.emplace<PinnedTracked>(5);
    EXPECT_TRUE(isInside(&object, pinned));
    pinned->add(1);
    EXPECT_EQ(object.value(), 6);

    pinned.emplace<Tracked>(8);
    EXPECT_EQ(pinned->value(), 8);
    EXPECT_EQ(Tracked::alive, 1);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, AssignmentFromValue) {
  {
    Counter o;
    o = Tracked(1);
    EXPECT_EQ(o->value(), 1);
    o = BigTracked(2);
    EXPECT_EQ(o->value(), 2);
    const Tracked t(3);
    o = t;
    EXPECT_EQ(o->value(), 3);
    EXPECT_EQ(Tracked::alive, 2);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, Swap) {
  static_assert(std::is_nothrow_swappable_v<Counter>);
  static_assert(std::is_nothrow_swappable_v<CopyCounter>);
  static_assert(
      !std::is_swappable_v<ext::poly::AnyObject<ICounter, Destructible>>);
  {
    Counter small = Tracked(1);
    Counter big(std::in_place_type<BigTracked>, 2);
    Counter empty;

    small.swap(big);
    EXPECT_EQ(small->value(), 2);
    EXPECT_EQ(big->value(), 1);
    EXPECT_TRUE(isInside(Tracked::last, big));

    using std::swap;
    swap(big, empty);
    EXPECT_FALSE(big);
    EXPECT_EQ(empty->value(), 1);

    swap(small, small);
    EXPECT_EQ(small->value(), 2);
    EXPECT_EQ(Tracked::alive, 2);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, PinnedTraits) {
  static_assert(sizeof(PinnedCounter) == sizeof(Counter));
  static_assert(!std::is_move_constructible_v<PinnedCounter>);
  static_assert(!std::is_copy_constructible_v<PinnedCounter>);
  static_assert(!std::is_move_assignable_v<PinnedCounter>);
  static_assert(!std::is_assignable_v<PinnedCounter&, Tracked>);
  static_assert(std::is_constructible_v<PinnedCounter, Tracked>);
  static_assert(std::is_constructible_v<PinnedCounter, Counter&&>);
  static_assert(std::is_constructible_v<PinnedCounter, const CopyCounter&>);

  static_assert(detail::fitsInline<SelfRef, Destructible, 3 * sizeof(void*),
                                   alignof(void*)>);
  static_assert(
      !detail::fitsInline<SelfRef, Movable, 3 * sizeof(void*), alignof(void*)>);
}

TEST(AnyObject, PinnedObjectKeepsItsAddress) {
  {
    PinnedCounter pinned = makePinned(3);
    EXPECT_TRUE(isInside(Tracked::last, pinned));
    EXPECT_EQ(pinned->value(), 3);
    pinned->add(1);

    ext::poly::AnyPtr<ICounter> p = &pinned;
    EXPECT_EQ(p->value(), 4);
    EXPECT_EQ(Tracked::alive, 1);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, PinnedOnHeap) {
  {
    PinnedCounter pinned(std::in_place_type<BigTracked>, 2);
    EXPECT_FALSE(isInside(Tracked::last, pinned));
    EXPECT_EQ(pinned->value(), 2);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, PinnedFromWiderObject) {
  {
    ext::poly::AnyObject<IAdder> source(std::in_place_type<BigTracked>, 1);
    const void* heapObject = Tracked::last;
    ext::poly::AnyObject<IValue, Destructible> pinned(std::move(source));
    EXPECT_EQ(Tracked::last, heapObject);
    EXPECT_EQ(pinned->value(), 1);
    EXPECT_EQ(Tracked::alive, 1);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyObject, Reset) {
  Object a = Tracked(1);
  a.reset();
  EXPECT_FALSE(a);
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyStorage, Traits) {
  static_assert(sizeof(MoveStorage) == 4 * sizeof(void*));
  static_assert(std::is_nothrow_default_constructible_v<MoveStorage>);

  static_assert(std::is_nothrow_move_constructible_v<MoveStorage>);
  static_assert(std::is_nothrow_move_assignable_v<MoveStorage>);
  static_assert(!std::is_copy_constructible_v<MoveStorage>);
  static_assert(std::is_nothrow_swappable_v<MoveStorage>);

  static_assert(std::is_copy_constructible_v<CopyStorage>);
  static_assert(std::is_copy_assignable_v<CopyStorage>);

  static_assert(!std::is_move_constructible_v<PinnedStorage>);
  static_assert(!std::is_copy_constructible_v<PinnedStorage>);
  static_assert(!std::is_swappable_v<PinnedStorage>);

  static_assert(std::is_nothrow_constructible_v<MoveStorage, CopyStorage&&>);
  static_assert(std::is_constructible_v<MoveStorage, const CopyStorage&>);
  static_assert(std::is_constructible_v<PinnedStorage, MoveStorage&&>);
  static_assert(!std::is_constructible_v<PinnedStorage, const MoveStorage&>);
  static_assert(!std::is_constructible_v<CopyStorage, MoveStorage&&>);
  static_assert(
      !std::is_constructible_v<
          MoveStorage, detail::AnyStorage<Copyable, 64, alignof(void*)>&&>);
}

TEST(AnyStorage, Placement) {
  {
    MoveStorage s;
    EXPECT_FALSE(s);
    Tracked& small = s.emplace<Tracked>(1);
    EXPECT_TRUE(s);
    EXPECT_EQ(s.objectPtr(), &small);
    EXPECT_TRUE(isInside(&small, s));

    EXPECT_FALSE(isInside(&s.emplace<BigTracked>(2), s));
    EXPECT_FALSE(isInside(&s.emplace<ThrowingTracked>(3), s));
    EXPECT_FALSE(isInside(&s.emplace<PinnedTracked>(4), s));

    PinnedStorage pinned(std::in_place_type<PinnedTracked>, 5);
    EXPECT_TRUE(isInside(pinned.objectPtr(), pinned));
    EXPECT_EQ(Tracked::alive, 2);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyStorage, Move) {
  {
    MoveStorage a(std::in_place_type<Tracked>, 1);
    MoveStorage b(std::move(a));
    EXPECT_FALSE(a);
    EXPECT_EQ(valueOf(b), 1);
    EXPECT_TRUE(isInside(b.objectPtr(), b));

    MoveStorage heap(std::in_place_type<BigTracked>, 2);
    const void* heapObject = heap.objectPtr();
    a = std::move(heap);
    EXPECT_FALSE(heap);
    EXPECT_EQ(a.objectPtr(), heapObject);

    MoveStorage& alias = a;
    a = std::move(alias);
    EXPECT_EQ(valueOf(a), 2);
    EXPECT_EQ(Tracked::alive, 2);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyStorage, MoveFromOwnedStorage) {
  {
    CopyStorage a(std::in_place_type<StorageParent>, 1, 2);
    EXPECT_EQ(Tracked::alive, 2);
    a = std::move(StorageParent::lastParent->child);
    EXPECT_EQ(valueOf(a), 2);
    EXPECT_EQ(Tracked::alive, 1);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyStorage, Copy) {
  {
    CopyStorage a(std::in_place_type<Tracked>, 1);
    CopyStorage b(a);
    EXPECT_NE(a.objectPtr(), b.objectPtr());
    EXPECT_EQ(valueOf(b), 1);

    CopyStorage heap(std::in_place_type<BigTracked>, 2);
    b = heap;
    EXPECT_EQ(valueOf(b), 2);
    EXPECT_NE(b.objectPtr(), heap.objectPtr());

    const CopyStorage& alias = b;
    b = alias;
    EXPECT_EQ(valueOf(b), 2);
    EXPECT_EQ(Tracked::alive, 3);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyStorage, CopyFromOwnedStorage) {
  {
    CopyStorage a(std::in_place_type<StorageParent>, 1, 2);
    a = StorageParent::lastParent->child;
    EXPECT_EQ(valueOf(a), 2);
    EXPECT_EQ(Tracked::alive, 1);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyStorage, CopyStrongGuarantee) {
  {
    CopyStorage a(std::in_place_type<Tracked>, 1);
    CopyStorage b(std::in_place_type<ThrowingCopy>, 2);
    EXPECT_THROW(a = b, int);
    EXPECT_EQ(valueOf(a), 1);
    EXPECT_EQ(Tracked::alive, 2);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyStorage, KindNarrowing) {
  {
    CopyStorage source(std::in_place_type<Tracked>, 1);
    MoveStorage copy(source);
    EXPECT_EQ(valueOf(copy), 1);
    EXPECT_EQ(Tracked::alive, 2);

    MoveStorage moved(std::move(source));
    EXPECT_FALSE(source);
    MoveStorage again(std::move(moved));
    EXPECT_EQ(valueOf(again), 1);

    PinnedStorage pinned(std::move(again));
    EXPECT_TRUE(isInside(pinned.objectPtr(), pinned));
    EXPECT_EQ(valueOf(pinned), 1);
    EXPECT_EQ(Tracked::alive, 2);
  }
  EXPECT_EQ(Tracked::alive, 0);
}

TEST(AnyStorage, EmplaceAndSwap) {
  {
    MoveStorage a(std::in_place_type<Tracked>, 1);
    EXPECT_THROW(a.emplace<ThrowingCtor>(2), int);
    EXPECT_FALSE(a);
    EXPECT_EQ(Tracked::alive, 0);

    a.emplace<Tracked>(3);
    MoveStorage b(std::in_place_type<BigTracked>, 4);
    swap(a, b);
    EXPECT_EQ(valueOf(a), 4);
    EXPECT_EQ(valueOf(b), 3);
    EXPECT_TRUE(isInside(b.objectPtr(), b));

    MoveStorage empty;
    a.swap(empty);
    EXPECT_FALSE(a);
    EXPECT_EQ(valueOf(empty), 4);
    EXPECT_EQ(Tracked::alive, 2);
  }
  EXPECT_EQ(Tracked::alive, 0);
}
