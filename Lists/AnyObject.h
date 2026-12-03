#pragma once

#include "AnyPtr.h"

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

namespace ext {
namespace poly {
namespace impl {
//--------------------------------------------------------------------------------
// Ownership kinds
//--------------------------------------------------------------------------------

// The lifecycle operations of an owned object. The erased this of every
// operation is the storage of the object, not the object itself.

// An AnyObject of this kind never moves its object, so the address of the
// object is stable for its whole lifetime, even in the buffer.
struct Destructible {
  template<class B>
  struct Interface : B {
    void destroy() noexcept {
      call<0>(this);
    }
  };

  template<class S>
  using Members = AL::List<&S::destroy>;
};

struct Movable : Extends<Destructible> {
  template<class B>
  struct Interface : B {
    // dst is uninitialized storage; this storage is left without an object.
    void relocateTo(void* dst) noexcept {
      call<0>(this, dst);
    }
  };

  template<class S>
  using Members = AL::List<&S::relocateTo>;
};

struct Copyable : Extends<Movable> {
  template<class B>
  struct Interface : B {
    // dst is uninitialized storage.
    void copyTo(void* dst) const {
      call<0>(this, dst);
    }
  };

  template<class S>
  using Members = AL::List<&S::copyTo>;
};

template<class Kind>
concept OwnershipKind =
    std::is_same_v<Kind, Destructible> || std::is_same_v<Kind, Movable> ||
    std::is_same_v<Kind, Copyable>;
//--------------------------------------------------------------------------------
// Storage models
//--------------------------------------------------------------------------------

namespace detail {
template<std::size_t Size, std::size_t Align>
union Storage {
  static_assert(Size >= sizeof(void*),
                "The buffer MUST be able to hold a pointer!");
  static_assert(Align >= alignof(void*) && (Align & (Align - 1)) == 0,
                "The alignment of the buffer MUST be a power of two not less "
                "than the alignment of a pointer!");

  void* heap;
  alignas(Align) std::byte buffer[Size];
};

// The object lives in the buffer of the storage.
template<class T>
struct InSitu {
  static void destroy(void* s) noexcept {
    std::destroy_at(object(s));
  }

  static void relocateTo(void* s, void* dst) noexcept {
    assert(s != dst && "relocation to the same storage");
    T* src = object(s);
    ::new (dst) T(std::move(*src));
    std::destroy_at(src);
  }

  static void copyTo(const void* s, void* dst) {
    assert(s != dst && "copy to the same storage");
    ::new (dst) T(*object(s));
  }

private:
  static T* object(void* s) noexcept {
    return std::launder(static_cast<T*>(s));
  }

  static const T* object(const void* s) noexcept {
    return std::launder(static_cast<const T*>(s));
  }
};

// The storage holds a pointer to the object allocated on the heap.
template<class T>
struct OnHeap {
  static void destroy(void* s) noexcept {
    delete object(s);
  }

  static void relocateTo(void* s, void* dst) noexcept {
    assert(s != dst && "relocation to the same storage");
    ::new (dst) void*(object(s));
  }

  static void copyTo(const void* s, void* dst) {
    assert(s != dst && "copy to the same storage");
    const T& src = *object(s);
    ::new (dst) void*(new T(src));
  }

private:
  static T* object(const void* s) noexcept {
    return static_cast<T*>(*static_cast<void* const*>(s));
  }
};

// Relocation of an object in the buffer moves it, so it MUST NOT throw. An
// object that is never relocated only has to fit.
template<class T, class Kind, std::size_t Size, std::size_t Align>
  requires OwnershipKind<Kind>
constexpr bool fitsInline = sizeof(T) <= Size && alignof(T) <= Align &&
                            (std::is_same_v<Kind, Destructible> ||
                             std::is_nothrow_move_constructible_v<T>);

template<class Kind>
using OpsTable = typename Layout<Kind>::Table;

template<class T, bool inSitu>
using StorageModel = Logic::IfElse<inSitu, InSitu<T>, OnHeap<T>>;

template<class T, class Kind, bool inSitu>
  requires OwnershipKind<Kind>
constexpr const OpsTable<Kind>* opsTable =
    Layout<Kind>::template table<StorageModel<T, inSitu>>;
//--------------------------------------------------------------------------------
// TaggedPtr
//--------------------------------------------------------------------------------

// A pointer to const T with a tag in its low bit.
template<class T>
class TaggedPtr {
  static constexpr std::uintptr_t tagBit = 1;
  static_assert(alignof(T) > tagBit,
                "The low bit of a pointer to T MUST be free for the tag!");

public:
  TaggedPtr() noexcept = default;

  TaggedPtr(const T* ptr, bool tag) noexcept
      : bits_(reinterpret_cast<std::uintptr_t>(ptr) | (tag ? tagBit : 0)) {
  }

  const T* ptr() const noexcept {
    return reinterpret_cast<const T*>(bits_ & ~tagBit);
  }

  bool tag() const noexcept {
    return bits_ & tagBit;
  }

  explicit operator bool() const noexcept {
    return bits_ != 0;
  }

private:
  std::uintptr_t bits_ = 0;
};
//--------------------------------------------------------------------------------
// AnyStorage
//--------------------------------------------------------------------------------

template<class Kind>
concept MovableKind = Layout<Kind>::template hasProtocol<Movable>;

template<class Kind>
concept CopyableKind = Layout<Kind>::template hasProtocol<Copyable>;

// An owned object of an erased type with only the lifecycle operations of
// Kind.
template<class Kind, std::size_t Size, std::size_t Align>
  requires OwnershipKind<Kind>
class AnyStorage {
  using KindLayout = Layout<Kind>;
  using Ops = OpsTable<Kind>;
  // The tag is set if the object is in the buffer.
  using TaggedOps = TaggedPtr<Ops>;

  static constexpr bool isMovable = MovableKind<Kind>;
  static constexpr bool isCopyable = CopyableKind<Kind>;

  template<class U>
  static constexpr bool isObjectType =
      std::is_object_v<U> && !std::is_const_v<U> && !std::is_volatile_v<U> &&
      !std::is_array_v<U>;

  template<class U>
  static constexpr bool meetsKind =
      !isCopyable || std::is_copy_constructible_v<U>;

  template<class OtherKind>
  using WithKind = AnyStorage<OtherKind, Size, Align>;

  template<class K2, std::size_t S2, std::size_t A2>
    requires OwnershipKind<K2>
  friend class AnyStorage;

public:
  AnyStorage() noexcept = default;

  template<class U, class... Args>
    requires std::is_constructible_v<U, Args...>
  explicit AnyStorage(std::in_place_type_t<U>, Args&&... args) {
    construct<U>(std::forward<Args>(args)...);
  }

  AnyStorage(const AnyStorage& other)
    requires isCopyable
  {
    copyFrom(other);
  }

  // The copy is made before the own object is destroyed: other may be owned
  // by it, and a throwing copy leaves *this intact.
  AnyStorage& operator=(const AnyStorage& other)
    requires isCopyable
  {
    AnyStorage tmp(other);
    reset();
    relocateFrom(tmp);
    return *this;
  }

  AnyStorage(AnyStorage&& other) noexcept
    requires isMovable
  {
    relocateFrom(other);
  }

  // other is moved out first: it may be owned by the object of *this.
  AnyStorage& operator=(AnyStorage&& other) noexcept
    requires isMovable
  {
    AnyStorage tmp(std::move(other));
    reset();
    relocateFrom(tmp);
    return *this;
  }

  template<class OtherKind>
    requires ProtocolConvertibleFrom<Kind, OtherKind>
  AnyStorage(WithKind<OtherKind>&& other) noexcept {
    relocateFrom(other);
  }

  template<class OtherKind>
    requires ProtocolConvertibleFrom<Kind, OtherKind> && CopyableKind<OtherKind>
  AnyStorage(const WithKind<OtherKind>& other) {
    copyFrom(other);
  }

  ~AnyStorage() noexcept {
    reset();
  }

  explicit operator bool() const noexcept {
    return static_cast<bool>(ops_);
  }

  // The object is destroyed after *this becomes empty, so its destructor sees
  // an empty storage.
  void reset() noexcept {
    if (!ops_) {
      return;
    }
    const Ops* table = std::exchange(ops_, {}).ptr();
    KindLayout::template slot<Destructible, 0> (*table)(&storage_);
  }

  // The old object is destroyed first, so args MUST NOT refer to it. *this is
  // left empty if the construction throws.
  template<class U, class... Args>
    requires std::is_constructible_v<U, Args...>
  U& emplace(Args&&... args) {
    reset();
    return *construct<U>(std::forward<Args>(args)...);
  }

  void swap(AnyStorage& other) noexcept
    requires isMovable
  {
    AnyStorage tmp(std::move(other));
    other.relocateFrom(*this);
    relocateFrom(tmp);
  }

  friend void swap(AnyStorage& a, AnyStorage& b) noexcept
    requires isMovable
  {
    a.swap(b);
  }

  // *this MUST hold an object.
  void* objectPtr() noexcept {
    return inSitu() ? static_cast<void*>(storage_.buffer) : storage_.heap;
  }

  // *this MUST hold an object.
  const void* objectPtr() const noexcept {
    return inSitu() ? static_cast<const void*>(storage_.buffer) : storage_.heap;
  }

private:
  template<class U, class... Args>
  U* construct(Args&&... args) {
    static_assert(isObjectType<U>,
                  "The stored type MUST be a non-cv non-array object type!");
    static_assert(meetsKind<U>, "The stored type of a Copyable kind MUST be "
                                "copy constructible!");
    if constexpr (isObjectType<U> && meetsKind<U>) {
      return constructChecked<U>(std::forward<Args>(args)...);
    } else {
      return nullptr;
    }
  }

  template<class U, class... Args>
  U* constructChecked(Args&&... args) {
    constexpr bool inSitu = fitsInline<U, Kind, Size, Align>;
    U* object;
    if constexpr (inSitu) {
      object = ::new (static_cast<void*>(storage_.buffer))
          U(std::forward<Args>(args)...);
    } else {
      object = new U(std::forward<Args>(args)...);
      storage_.heap = object;
    }
    ops_ = TaggedOps(opsTable<U, Kind, inSitu>, inSitu);
    return object;
  }

  // The storage of *this MUST hold no object. *this stays empty if the copy
  // throws.
  template<class OtherKind>
  void copyFrom(const WithKind<OtherKind>& other) {
    if (other.ops_) {
      Layout<OtherKind>::template slot<Copyable, 0> (*other.ops_.ptr())(
          &other.storage_, &storage_);
    }
    ops_ = narrowOps<OtherKind>(other.ops_);
  }

  // The storage of *this MUST hold no object.
  template<class OtherKind>
  void relocateFrom(WithKind<OtherKind>& other) noexcept {
    if (other.ops_) {
      Layout<OtherKind>::template slot<Movable, 0> (*other.ops_.ptr())(
          &other.storage_, &storage_);
    }
    ops_ = narrowOps<OtherKind>(std::exchange(other.ops_, {}));
  }

  // An object that fits the buffer for a wider kind fits it for a narrower
  // one, so the in-situ tag is kept.
  template<class OtherKind>
  static TaggedOps narrowOps(TaggedPtr<OpsTable<OtherKind>> ops) noexcept {
    return TaggedOps(Layout<OtherKind>::template base<Kind>(ops.ptr()),
                     ops.tag());
  }

  bool inSitu() const noexcept {
    return ops_.tag();
  }

  TaggedOps ops_;
  Storage<Size, Align> storage_;
};
} // namespace detail
} // namespace impl

using impl::Copyable;
using impl::Destructible;
using impl::Movable;
using impl::OwnershipKind;
//--------------------------------------------------------------------------------
// AnyObject
//--------------------------------------------------------------------------------

template<class P, class Kind = Movable, std::size_t Size = 3 * sizeof(void*),
         std::size_t Align = alignof(void*)>
  requires Protocol<P> && OwnershipKind<Kind>
class AnyObject;

namespace impl::detail {
template<class T>
struct isAnyObjectImpl : Values::Bool_t<false> {};

template<class P, class Kind, std::size_t Size, std::size_t Align>
struct isAnyObjectImpl<AnyObject<P, Kind, Size, Align>> : Values::Bool_t<true> {
};

template<class T>
struct isInPlaceTypeImpl : Values::Bool_t<false> {};

template<class T>
struct isInPlaceTypeImpl<std::in_place_type_t<T>> : Values::Bool_t<true> {};

template<class T>
concept StorableValue = !isAnyObjectImpl<std::remove_cvref_t<T>>::value &&
                        !isInPlaceTypeImpl<std::remove_cvref_t<T>>::value;

// Separate concepts, so that a failed conversion names the failed part.
template<class To, class From>
concept SameOrBaseProtocol =
    std::is_same_v<To, From> || ProtocolConvertibleFrom<To, From>;

template<class To, class From>
concept SameOrNarrowerKind =
    std::is_same_v<To, From> || ProtocolConvertibleFrom<To, From>;

template<class P, class Kind, class OtherP, class OtherKind>
concept ChangesProtocolOrKind =
    !std::is_same_v<P, OtherP> || !std::is_same_v<Kind, OtherKind>;

template<class P, class Kind, class OtherP, class OtherKind>
concept NarrowingConversion =
    SameOrBaseProtocol<P, OtherP> && SameOrNarrowerKind<Kind, OtherKind> &&
    ChangesProtocolOrKind<P, Kind, OtherP, OtherKind>;
} // namespace impl::detail

template<class P, class Kind, std::size_t Size, std::size_t Align>
  requires Protocol<P> && OwnershipKind<Kind>
class AnyObject {
  static_assert(!std::is_const_v<P>,
                "The protocol of AnyObject MUST NOT be const: the constness of "
                "the object is the constness of AnyObject!");

  using TableType = typename impl::detail::Layout<P>::Table;
  using KindLayout = impl::detail::Layout<Kind>;
  using Ops = impl::detail::OpsTable<Kind>;
  using Storage = impl::detail::Storage<Size, Align>;

  static constexpr std::uintptr_t inSituBit = 1;
  static_assert(alignof(Ops) > inSituBit,
                "The low bit of the address of an ops table MUST be free!");

  static constexpr bool isMovable = KindLayout::template hasProtocol<Movable>;
  static constexpr bool isCopyable = KindLayout::template hasProtocol<Copyable>;

  template<class U>
  static constexpr bool isObjectType =
      std::is_object_v<U> && !std::is_const_v<U> && !std::is_volatile_v<U> &&
      !std::is_array_v<U>;

  template<class U>
  static constexpr bool meetsKind =
      !isCopyable || std::is_copy_constructible_v<U>;

  template<class OtherP, class OtherKind>
  using Source = AnyObject<OtherP, OtherKind, Size, Align>;

  template<class P2, class K2, std::size_t S2, std::size_t A2>
    requires Protocol<P2> && OwnershipKind<K2>
  friend class AnyObject;

public:
  AnyObject() noexcept = default;

  template<class T>
    requires impl::detail::StorableValue<T> &&
             std::is_constructible_v<std::remove_cvref_t<T>, T>
  AnyObject(T&& value) {
    construct<std::remove_cvref_t<T>>(std::forward<T>(value));
  }

  template<class U, class... Args>
    requires std::is_constructible_v<U, Args...>
  explicit AnyObject(std::in_place_type_t<U>, Args&&... args) {
    construct<U>(std::forward<Args>(args)...);
  }

  AnyObject(const AnyObject& other)
    requires isCopyable
  {
    copyFrom(other);
  }

  // The copy is made before the own object is destroyed: other may be owned
  // by it, and a throwing copy leaves *this intact.
  AnyObject& operator=(const AnyObject& other)
    requires isCopyable
  {
    AnyObject tmp(other);
    reset();
    relocateFrom(tmp);
    return *this;
  }

  AnyObject(AnyObject&& other) noexcept
    requires isMovable
  {
    relocateFrom(other);
  }

  // other is moved out first: it may be owned by the object of *this.
  AnyObject& operator=(AnyObject&& other) noexcept
    requires isMovable
  {
    AnyObject tmp(std::move(other));
    reset();
    relocateFrom(tmp);
    return *this;
  }

  template<class OtherP, class OtherKind>
    requires impl::detail::NarrowingConversion<P, Kind, OtherP, OtherKind>
  AnyObject(Source<OtherP, OtherKind>&& other) noexcept {
    relocateFrom(other);
  }

  template<class OtherP, class OtherKind>
    requires impl::detail::NarrowingConversion<P, Kind, OtherP, OtherKind> &&
             impl::detail::CopyableKind<OtherKind>
  AnyObject(const Source<OtherP, OtherKind>& other) {
    copyFrom(other);
  }

  ~AnyObject() noexcept {
    reset();
  }

  explicit operator bool() const noexcept {
    return ops_ != 0;
  }

  AnyPtr<P> ptr() & noexcept {
    return impl::detail::AnyPtrAccess::make<P>(vtable_,
                                               ops_ ? objectPtr() : nullptr);
  }

  AnyPtr<const P> ptr() const& noexcept {
    return impl::detail::AnyPtrAccess::make<const P>(vtable_, ops_ ? objectPtr()
                                                                   : nullptr);
  }

  // A pointer into a temporary would dangle at the end of the expression.
  void ptr() && = delete;
  void ptr() const&& = delete;

  // Use std::addressof for the address of AnyObject itself.
  AnyPtr<P> operator&() & noexcept {
    return ptr();
  }

  AnyPtr<const P> operator&() const& noexcept {
    return ptr();
  }

  void operator&() && = delete;
  void operator&() const&& = delete;

  impl::View<P> operator->() noexcept {
    assert(ops_ != 0 && "call through an empty AnyObject");
    return impl::View<P>(vtable_, objectPtr());
  }

  impl::View<const P> operator->() const noexcept {
    assert(ops_ != 0 && "call through an empty AnyObject");
    return impl::View<const P>(vtable_, objectPtr());
  }

  // The object is destroyed after *this becomes empty, so its destructor sees
  // an empty AnyObject.
  void reset() noexcept {
    if (!ops_) {
      return;
    }
    const Ops* table = ops();
    vtable_ = nullptr;
    ops_ = 0;
    KindLayout::template slot<Destructible, 0> (*table)(&storage_);
  }

  // The old object is destroyed first, so args MUST NOT refer to it. *this is
  // left empty if the construction throws.
  template<class U, class... Args>
    requires std::is_constructible_v<U, Args...>
  U& emplace(Args&&... args) {
    reset();
    return *construct<U>(std::forward<Args>(args)...);
  }

  void swap(AnyObject& other) noexcept
    requires isMovable
  {
    AnyObject tmp(std::move(other));
    other.relocateFrom(*this);
    relocateFrom(tmp);
  }

  friend void swap(AnyObject& a, AnyObject& b) noexcept
    requires isMovable
  {
    a.swap(b);
  }

private:
  template<class U, class... Args>
  U* construct(Args&&... args) {
    static_assert(isObjectType<U>,
                  "The stored type MUST be a non-cv non-array object type!");
    static_assert(meetsKind<U>, "The stored type of a Copyable "
                                "AnyObject MUST be copy constructible!");
    if constexpr (isObjectType<U> && meetsKind<U>) {
      return constructChecked<U>(std::forward<Args>(args)...);
    } else {
      return nullptr;
    }
  }

  template<class U, class... Args>
  U* constructChecked(Args&&... args) {
    constexpr bool inSitu = impl::detail::fitsInline<U, Kind, Size, Align>;
    const TableType* table = impl::detail::checkedTable<P, U>();
    U* object;
    if constexpr (inSitu) {
      object = ::new (static_cast<void*>(storage_.buffer))
          U(std::forward<Args>(args)...);
    } else {
      object = new U(std::forward<Args>(args)...);
      storage_.heap = object;
    }
    vtable_ = table;
    ops_ = reinterpret_cast<std::uintptr_t>(
               impl::detail::opsTable<U, Kind, inSitu>) |
           (inSitu ? inSituBit : 0);
    return object;
  }

  // The storage of *this MUST hold no object. *this stays empty if the copy
  // throws.
  template<class OtherP, class OtherKind>
  void copyFrom(const Source<OtherP, OtherKind>& other) {
    using OtherLayout = impl::detail::Layout<OtherKind>;
    if (other.ops_) {
      OtherLayout::template slot<Copyable, 0> (*other.ops())(&other.storage_,
                                                             &storage_);
    }
    vtable_ = narrowTable<OtherP>(other.vtable_);
    ops_ = narrowOps<OtherKind>(other.ops_);
  }

  // The storage of *this MUST hold no object.
  template<class OtherP, class OtherKind>
  void relocateFrom(Source<OtherP, OtherKind>& other) noexcept {
    using OtherLayout = impl::detail::Layout<OtherKind>;
    if (other.ops_) {
      OtherLayout::template slot<Movable, 0> (*other.ops())(&other.storage_,
                                                            &storage_);
    }
    vtable_ = narrowTable<OtherP>(std::exchange(other.vtable_, nullptr));
    ops_ = narrowOps<OtherKind>(std::exchange(other.ops_, 0));
  }

  template<class OtherP>
  static const TableType*
  narrowTable(const typename impl::detail::Layout<OtherP>::Table* t) noexcept {
    return impl::detail::Layout<OtherP>::template base<P>(t);
  }

  // An object that fits the buffer for a wider kind fits it for a narrower
  // one, so the in-situ bit is kept.
  template<class OtherKind>
  static std::uintptr_t narrowOps(std::uintptr_t ops) noexcept {
    if constexpr (std::is_same_v<OtherKind, Kind>) {
      return ops;
    } else {
      using OtherOps = impl::detail::OpsTable<OtherKind>;
      const auto* wide = reinterpret_cast<const OtherOps*>(ops & ~inSituBit);
      const Ops* narrow =
          impl::detail::Layout<OtherKind>::template base<Kind>(wide);
      return reinterpret_cast<std::uintptr_t>(narrow) | (ops & inSituBit);
    }
  }

  const Ops* ops() const noexcept {
    return reinterpret_cast<const Ops*>(ops_ & ~inSituBit);
  }

  bool inSitu() const noexcept {
    return ops_ & inSituBit;
  }

  void* objectPtr() noexcept {
    return inSitu() ? static_cast<void*>(storage_.buffer) : storage_.heap;
  }

  const void* objectPtr() const noexcept {
    return inSitu() ? static_cast<const void*>(storage_.buffer) : storage_.heap;
  }

  const TableType* vtable_ = nullptr;
  std::uintptr_t ops_ = 0;
  Storage storage_;
};
} // namespace poly
} // namespace ext
