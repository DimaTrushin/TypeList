#pragma once

#include "AnyPtr.h"

#include <cstddef>
#include <memory>
#include <new>

namespace ext {
namespace poly {
namespace impl {
//--------------------------------------------------------------------------------
// Ownership kinds
//--------------------------------------------------------------------------------

// The lifecycle operations of an owned object. The erased this of every
// operation is the storage of the object, not the object itself.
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
concept OwnershipKind = std::is_same_v<Kind, Destructible> ||
                        std::is_same_v<Kind, Movable> ||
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
    T* src = object(s);
    ::new (dst) T(std::move(*src));
    std::destroy_at(src);
  }

  static void copyTo(const void* s, void* dst) {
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
    ::new (dst) void*(object(s));
  }

  static void copyTo(const void* s, void* dst) {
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
constexpr bool fitsInline =
    sizeof(T) <= Size && alignof(T) <= Align &&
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
} // namespace detail
} // namespace impl

using impl::Copyable;
using impl::Destructible;
using impl::Movable;
} // namespace poly
} // namespace ext
