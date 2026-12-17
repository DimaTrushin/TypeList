#pragma once

#include "Checks.h"
#include "Core.h"

#include "../Lists.h"
#include "../Signature.h"

#include <cassert>
#include <cstddef>
#include <new>
#include <type_traits>
#include <utility>
#include <variant>

namespace ext {
namespace SM2 {
//------------------------------------------------------------------------------
// QueueStorage: one parameter of Create / Object (Stack or Member)
//------------------------------------------------------------------------------

struct QueueStorage {
  struct Stack {};
  struct Member {};
};

template<class T>
constexpr bool isQueueStorage =
    EXT_IS_SAME(T, QueueStorage::Stack) || EXT_IS_SAME(T, QueueStorage::Member);

namespace detail {
using Logic::IfElse;
using Logic::IfElse_t;
using Values::Type_t;
//------------------------------------------------------------------------------
// Ring buffer of one Local (capacity N events)
//------------------------------------------------------------------------------

template<class Types>
struct RingSlot_t;

template<template<class...> class List, class... Es>
struct RingSlot_t<List<Es...>> : Type_t<std::variant<Es...>> {};

// One slot holds one event or is dead bytes: push constructs it, drop ends it.
template<class Types>
using RingSlot = typename RingSlot_t<Types>::type;

template<class Slot>
union SlotCell {
  SlotCell() noexcept {
  }

  ~SlotCell()
    requires(std::is_trivially_destructible_v<Slot>)
  = default;

  ~SlotCell() {
  }

  Slot slot;
};

template<class Types, int Capacity>
struct FrameSlots {
  using Slot = RingSlot<Types>;

  void* place(unsigned int index) noexcept {
    return &cells[index].slot;
  }

  Slot& at(unsigned int index) noexcept {
    return cells[index].slot;
  }

  SlotCell<Slot> cells[Capacity];
};

template<class Types>
struct SlabSlots {
  using Slot = RingSlot<Types>;

  void* place(unsigned int index) noexcept {
    return bytes + static_cast<std::size_t>(index) * sizeof(Slot);
  }

  Slot& at(unsigned int index) noexcept {
    return *std::launder(static_cast<Slot*>(place(index)));
  }

  std::byte* bytes;
};

template<class Types, int Capacity, class Slots = FrameSlots<Types, Capacity>>
class RingBuffer;

template<template<class...> class List, class... Es, int Capacity, class Slots>
class RingBuffer<List<Es...>, Capacity, Slots> {
  static_assert(Capacity > 0);
  static_assert(sizeof...(Es) > 0);

  using Slot = RingSlot<List<Es...>>;

public:
  using LocalTypes = List<Es...>;
  static constexpr int capacity = Capacity;

  RingBuffer() = default;

  explicit RingBuffer(std::byte* slab) noexcept
    requires(std::is_same_v<Slots, SlabSlots<List<Es...>>>)
      : slots_{slab} {
  }

  RingBuffer(const RingBuffer&) = delete;
  RingBuffer& operator=(const RingBuffer&) = delete;

  ~RingBuffer()
    requires(std::is_trivially_destructible_v<Slot>)
  = default;

  ~RingBuffer() {
    clear();
  }

  template<class E>
  [[nodiscard]] Posted push(E event) noexcept {
    static_assert((EXT_IS_SAME(E, Es) || ...),
                  "The event of post MUST be a Local type of this queue!");
    static_assert(std::is_nothrow_move_constructible_v<E>);
    if (count_ == static_cast<unsigned int>(Capacity)) {
      assert(false && "SM2 queue overflow");
      return Posted::Overflow;
    }
    const unsigned int tail =
        (head_ + count_) % static_cast<unsigned int>(Capacity);
    ::new (slots_.place(tail)) Slot(std::in_place_type<E>, std::move(event));
    ++count_;
    return Posted::Ok;
  }

  [[nodiscard]] bool empty() const noexcept {
    return count_ == 0;
  }

  void clear() noexcept {
    while (count_ != 0)
      dropFront();
  }

  // Calls f with a mutable lvalue of the front event, then drops it.
  template<class F>
  void consume(F f) {
    assert(count_ != 0);
    std::visit([&f](auto& event) { f(event); }, slots_.at(head_));
    dropFront();
  }

private:
  void dropFront() noexcept {
    slots_.at(head_).~Slot();
    head_ = (head_ + 1) % static_cast<unsigned int>(Capacity);
    --count_;
  }

  Slots slots_;
  unsigned int head_ = 0;
  unsigned int count_ = 0;
};
//------------------------------------------------------------------------------
// Bytes and offsets of a Member slab. Stack does not allocate this layout.
//------------------------------------------------------------------------------

constexpr std::size_t alignUp(std::size_t n, std::size_t alignment) noexcept {
  if (alignment <= 1)
    return n;
  return (n + alignment - 1) & ~(alignment - 1);
}

template<class Level>
constexpr std::size_t sizeOfLevel() noexcept;

template<class Level>
constexpr std::size_t segmentAlignOf() noexcept;

// Only the slots: the indices of a ring live on the frame of its call.
template<class Level>
constexpr std::size_t localBytesOf() noexcept {
  if constexpr (TL::fast::isEmpty<typename Level::LocalTypes>)
    return 0;
  else
    return sizeof(FrameSlots<typename Level::LocalTypes, Level::queueCapacity>);
}

template<class Level>
constexpr std::size_t localAlignOf() noexcept {
  if constexpr (TL::fast::isEmpty<typename Level::LocalTypes>)
    return 1;
  else
    return alignof(RingSlot<typename Level::LocalTypes>);
}

template<class Child>
constexpr std::size_t alignOfChild() noexcept {
  constexpr std::size_t bytes = sizeOfLevel<LevelOf<Child>>();
  if constexpr (bytes == 0)
    return 1;
  else
    return segmentAlignOf<LevelOf<Child>>();
}

template<class List>
struct MaxChildBytes {
  static constexpr std::size_t value = 0;
};

template<template<class...> class List, class C, class... Cs>
struct MaxChildBytes<List<C, Cs...>> {
  static constexpr std::size_t head = sizeOfLevel<LevelOf<C>>();
  static constexpr std::size_t tail = MaxChildBytes<List<Cs...>>::value;
  static constexpr std::size_t value = head > tail ? head : tail;
};

template<class List>
struct MaxChildAlign {
  static constexpr std::size_t value = 1;
};

template<template<class...> class List, class C, class... Cs>
struct MaxChildAlign<List<C, Cs...>> {
  static constexpr std::size_t head = alignOfChild<C>();
  static constexpr std::size_t tail = MaxChildAlign<List<Cs...>>::value;
  static constexpr std::size_t value = head > tail ? head : tail;
};

// Child is a template argument so a zero-size region skips its align.
template<class Region, std::size_t Cursor, std::size_t ChildBytes>
constexpr std::size_t advanceRegion() noexcept {
  if constexpr (ChildBytes == 0)
    return Cursor;
  else
    return alignUp(Cursor, segmentAlignOf<LevelOf<Region>>()) + ChildBytes;
}

template<std::size_t Cursor>
constexpr std::size_t regionSumFrom() noexcept {
  return Cursor;
}

template<std::size_t Cursor, class Region, class... Rest>
constexpr std::size_t regionSumFrom() noexcept {
  constexpr std::size_t child = sizeOfLevel<LevelOf<Region>>();
  constexpr std::size_t next = advanceRegion<Region, Cursor, child>();
  if constexpr (sizeof...(Rest) == 0)
    return next;
  else
    return regionSumFrom<next, Rest...>();
}

template<class Regions>
struct RegionBytes {
  static constexpr std::size_t value = 0;
};

template<template<class...> class List, class... Regions>
struct RegionBytes<List<Regions...>> {
  static constexpr std::size_t value = regionSumFrom<0, Regions...>();
};

template<class Level>
constexpr std::size_t childPartOf() noexcept {
  if constexpr (TL::fast::isEmpty<typename Level::Composites>)
    return 0;
  else if constexpr (Level::isRegionTable)
    return RegionBytes<typename Level::Regions>::value;
  else
    return MaxChildBytes<typename Level::Composites>::value;
}

template<class Level>
constexpr std::size_t childAlignOf() noexcept {
  if constexpr (TL::fast::isEmpty<typename Level::Composites>)
    return 1;
  else if constexpr (Level::isRegionTable)
    return MaxChildAlign<typename Level::Regions>::value;
  else
    return MaxChildAlign<typename Level::Composites>::value;
}

template<class Level>
constexpr std::size_t segmentAlignOf() noexcept {
  if constexpr (TL::fast::isEmpty<typename Level::LocalTypes>) {
    if constexpr (TL::fast::isEmpty<typename Level::Composites>)
      return 1;
    else
      return childAlignOf<Level>();
  } else if constexpr (TL::fast::isEmpty<typename Level::Composites>) {
    return localAlignOf<Level>();
  } else {
    constexpr std::size_t local = localAlignOf<Level>();
    constexpr std::size_t children = childAlignOf<Level>();
    return local > children ? local : children;
  }
}

template<class Level>
constexpr std::size_t sizeOfLevel() noexcept {
  if constexpr (TL::fast::isEmpty<typename Level::LocalTypes> &&
                TL::fast::isEmpty<typename Level::Composites>)
    return 0;
  else {
    constexpr std::size_t local = localBytesOf<Level>();
    constexpr std::size_t part = childPartOf<Level>();
    if constexpr (part == 0)
      return local;
    else
      return alignUp(local, childAlignOf<Level>()) + part;
  }
}

template<class Target, std::size_t Cursor>
constexpr std::size_t regionOffsetFrom() noexcept {
  static_assert(sizeof(Target) == 0, "not a region of this table");
  return Cursor;
}

template<class Target, std::size_t Cursor, class Region, class... Rest>
constexpr std::size_t regionOffsetFrom() noexcept {
  constexpr std::size_t child = sizeOfLevel<LevelOf<Region>>();
  constexpr std::size_t next = advanceRegion<Region, Cursor, child>();
  if constexpr (EXT_IS_SAME(Region, Target)) {
    if constexpr (child == 0)
      return Cursor;
    else
      return alignUp(Cursor, segmentAlignOf<LevelOf<Region>>());
  } else {
    return regionOffsetFrom<Target, next, Rest...>();
  }
}

template<class Child>
constexpr std::size_t regionOffsetPack() noexcept {
  return 0;
}

template<class Child, class First, class... Rest>
constexpr std::size_t regionOffsetPack() noexcept {
  return regionOffsetFrom<Child, 0, First, Rest...>();
}

template<class Child, class Regions>
struct AddRegionOffset {
  static constexpr std::size_t value = 0;
};

template<class Child, template<class...> class List, class... Regions>
struct AddRegionOffset<Child, List<Regions...>> {
  static constexpr std::size_t value = regionOffsetPack<Child, Regions...>();
};

template<class Parent, class Child>
constexpr std::size_t offsetOfParent() noexcept {
  using ParentLevel = LevelOf<Parent>;
  constexpr std::size_t base =
      alignUp(localBytesOf<ParentLevel>(), childAlignOf<ParentLevel>());
  if constexpr (ParentLevel::isRegionTable)
    return base + AddRegionOffset<Child, typename ParentLevel::Regions>::value;
  else
    return base;
}

template<class Level>
constexpr std::size_t localBytes = localBytesOf<Level>();

template<class Level>
constexpr std::size_t childPart = childPartOf<Level>();

template<class Level>
constexpr std::size_t segmentAlign = segmentAlignOf<Level>();

template<class Level>
constexpr std::size_t Size = sizeOfLevel<Level>();

template<class Parent, class Child>
constexpr std::size_t Offset = offsetOfParent<Parent, Child>();

// Size is walked only for Member. A Stack object does not ask for it.
template<class Level, class Storage>
struct MemberBytes {
  static constexpr std::size_t value = 0;
};

template<class Level>
struct MemberBytes<Level, QueueStorage::Member> {
  static constexpr std::size_t value = Size<Level>;
};
//------------------------------------------------------------------------------
// LocalAccess: optional Env pack element (I-DRAFT §11 Q1 a)
//------------------------------------------------------------------------------

template<class Q>
struct LocalAccess {
  Q* queue;
};

template<class T>
constexpr bool isLocalAccess = false;

template<class Q>
constexpr bool isLocalAccess<LocalAccess<Q>> = true;

template<class... Env>
constexpr bool hasLocalAccess =
    (isLocalAccess<std::remove_cvref_t<Env>> || ...);

template<class Q, class... Rest>
LocalAccess<Q>& localOf(LocalAccess<Q>& local, Rest&...) noexcept {
  static_assert(!(isLocalAccess<std::remove_cvref_t<Rest>> || ...),
                "The pack has one LocalAccess");
  return local;
}

template<class First, class... Rest>
  requires(!isLocalAccess<std::remove_cvref_t<First>>)
auto& localOf(First&, Rest&... rest) noexcept {
  return localOf(rest...);
}
//------------------------------------------------------------------------------
// SegmentAccess: Member slab. The segment of the level in the object bytes
// and the ring of the level on the frame (null when the level has no ring).
//------------------------------------------------------------------------------

struct SegmentAccess {
  std::byte* segment;
  void* ring;
};

template<class T>
constexpr bool isSegmentAccess = false;

template<>
inline constexpr bool isSegmentAccess<SegmentAccess> = true;

template<class... Env>
constexpr bool hasSegmentAccess =
    (isSegmentAccess<std::remove_cvref_t<Env>> || ...);

template<class... Env>
constexpr bool hasQueueHandle =
    hasLocalAccess<Env...> || hasSegmentAccess<Env...>;

template<class... Ts>
constexpr bool firstIsSegment = false;

template<class First, class... Rest>
constexpr bool firstIsSegment<First, Rest...> =
    isSegmentAccess<std::remove_cvref_t<First>>;

template<class... Rest>
SegmentAccess& segmentOf(SegmentAccess& local, Rest&...) noexcept {
  static_assert(!(isSegmentAccess<std::remove_cvref_t<Rest>> || ...),
                "The pack has one SegmentAccess");
  return local;
}

template<class First, class... Rest>
  requires(!isSegmentAccess<std::remove_cvref_t<First>>)
auto& segmentOf(First&, Rest&... rest) noexcept {
  return segmentOf(rest...);
}
//------------------------------------------------------------------------------
// Frame-local LocalQueue (owns the ring on the call frame)
//------------------------------------------------------------------------------

template<class Level>
constexpr bool hasLocalQueue =
    !TL::fast::isEmpty<typename Level::LocalTypes>;

template<class Level>
  requires(hasLocalQueue<Level>)
class LocalQueue {
  using Ring = RingBuffer<typename Level::LocalTypes, Level::queueCapacity>;

  Ring ring_;

public:
  [[nodiscard]] LocalAccess<Ring> access() noexcept {
    return {&ring_};
  }

  Ring& queue() noexcept {
    return ring_;
  }
};

template<class Level>
constexpr std::size_t frameRingBytesOf() noexcept {
  if constexpr (!hasLocalQueue<Level>)
    return 0;
  else
    return sizeof(
        RingBuffer<typename Level::LocalTypes, Level::queueCapacity>);
}

template<class Level>
constexpr std::size_t frameRingBytes = frameRingBytesOf<Level>();

template<class E>
struct PostWriter {
  Posted (*write)(void*, E) noexcept = nullptr;
};

template<class Q, class E>
Posted writeEvent(void* queue, E event) noexcept {
  return static_cast<Q*>(queue)->push(std::move(event));
}
} // namespace detail
//------------------------------------------------------------------------------
// Post<Es...>: void* + writer per event (decision 61)
//------------------------------------------------------------------------------

template<class... Es>
class Post : detail::PostWriter<Es>... {
public:
  Post() = default;

  template<class Q>
  explicit Post(Q& queue) noexcept
      : detail::PostWriter<Es>{&detail::writeEvent<Q, Es>}..., queue_(&queue) {
  }

  template<class E>
  [[nodiscard]] Posted post(E event) noexcept {
    static_assert((EXT_IS_SAME(E, Es) || ...),
                  "post(e) MUST name an event listed in Post<Es...>!");
    return static_cast<detail::PostWriter<E>&>(*this).write(queue_,
                                                            std::move(event));
  }

private:
  void* queue_ = nullptr;
};
//------------------------------------------------------------------------------
// Post in a function signature
//------------------------------------------------------------------------------

namespace detail {
template<class Params>
struct PostParamOf_t : Type_t<void> {};

template<template<class...> class List>
struct PostParamOf_t<List<>> : Type_t<void> {};

template<template<class...> class List, class First, class... Rest>
struct PostParamOf_t<List<First, Rest...>>
    : IfElse<isPost<std::remove_cvref_t<First>>,
             Type_t<std::remove_cvref_t<First>>,
             PostParamOf_t<List<Rest...>>> {};

template<class Fn>
using PostParamOf =
    typename PostParamOf_t<Fun::ArgsOf<typename Fn::value_type>>::type;

template<class Fn>
constexpr bool takesPost = !EXT_IS_SAME(PostParamOf<Fn>, void);

template<class Params>
constexpr int postCount = 0;

template<template<class...> class List, class... Ps>
constexpr int postCount<List<Ps...>> =
    (0 + ... + int(isPost<std::remove_cvref_t<Ps>>));

template<class PostT, class Q>
PostT makePost(Q& queue) noexcept {
  return PostT{queue};
}

template<class Level>
using SlabRing = RingBuffer<typename Level::LocalTypes, Level::queueCapacity,
                            SlabSlots<typename Level::LocalTypes>>;

template<class Level>
SlabRing<Level>& ringOf(SegmentAccess access) noexcept {
  return *static_cast<SlabRing<Level>*>(access.ring);
}

template<class Level, class... Env>
auto& levelQueue(Env&... env) noexcept {
  if constexpr (hasSegmentAccess<Env...>)
    return ringOf<Level>(segmentOf(env...));
  else
    return *localOf(env...).queue;
}

template<class Level, class PostT, class... Env>
PostT makePostFrom(Env&... env) noexcept {
  return makePost<PostT>(levelQueue<Level>(env...));
}
//------------------------------------------------------------------------------
// Member handle. The ring of the level lives on the frame while the handle
// does; its events live in the slab. Stack does not use these types.
//------------------------------------------------------------------------------

struct NoRing {
  explicit NoRing(std::byte*) noexcept {
  }
};

template<class Level>
using RingOrNone =
    typename IfElse_t<hasLocalQueue<Level>, SlabRing<Level>, NoRing>::type;

template<class Level>
class LocalAt {
public:
  explicit LocalAt(std::byte* segment) noexcept
      : segment_(segment), ring_(segment) {
  }

  LocalAt(const LocalAt&) = delete;
  LocalAt& operator=(const LocalAt&) = delete;

  [[nodiscard]] SegmentAccess access() noexcept {
    if constexpr (hasLocalQueue<Level>)
      return {segment_, &ring_};
    else
      return {segment_, nullptr};
  }

  template<class Parent, class Child>
    requires(EXT_IS_SAME(Level, LevelOf<Parent>))
  LocalAt<LevelOf<Child>> child() noexcept {
    return LocalAt<LevelOf<Child>>(segment_ + Offset<Parent, Child>);
  }

  template<class L = Level>
    requires(hasLocalQueue<L>)
  SlabRing<Level>& queue() noexcept {
    return ring_;
  }

private:
  std::byte* segment_;
  [[no_unique_address]] RingOrNone<Level> ring_;
};

template<class Parent, class Child>
LocalAt<LevelOf<Child>> openChild(SegmentAccess parent) noexcept {
  return LocalAt<LevelOf<Child>>(parent.segment + Offset<Parent, Child>);
}

enum class MemberSlabKind { Empty, Bytes };

template<class Level, class Storage,
         MemberSlabKind Kind = MemberSlabKind::Empty>
struct QueueMemberStorage {};

// Between calls the slab holds no object: neither a copy nor a move of the
// object reads or writes it, and nothing initialises it.
template<class Level>
struct QueueMemberStorage<Level, QueueStorage::Member, MemberSlabKind::Bytes> {
  static_assert(Size<Level> > 0);

  [[nodiscard]] LocalAt<Level> root() noexcept {
    return LocalAt<Level>(storage_);
  }

  alignas(segmentAlign<Level>) std::byte storage_[Size<Level>];
};
} // namespace detail
} // namespace SM2
} // namespace ext
