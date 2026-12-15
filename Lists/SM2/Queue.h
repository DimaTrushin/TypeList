#pragma once

#include "Core.h"

#include "../Lists.h"
#include "../Signature.h"

#include <array>
#include <cassert>
#include <cstddef>
#include <type_traits>
#include <utility>
#include <variant>

namespace ext {
namespace SM2 {
namespace detail {
using Logic::IfElse;
using Values::Type_t;
//------------------------------------------------------------------------------
// Ring buffer of one Local (capacity N events)
//------------------------------------------------------------------------------

template<class Types, int Capacity>
class RingBuffer;

template<template<class...> class List, class... Es, int Capacity>
class RingBuffer<List<Es...>, Capacity> {
  static_assert(Capacity > 0);
  static_assert(sizeof...(Es) > 0);

public:
  using LocalTypes = List<Es...>;
  static constexpr int capacity = Capacity;

  RingBuffer() = default;
  RingBuffer(const RingBuffer&) = delete;
  RingBuffer& operator=(const RingBuffer&) = delete;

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
    slots_[tail].template emplace<E>(std::move(event));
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
    std::visit(
        [&f](auto& slot) {
          using T = std::remove_cvref_t<decltype(slot)>;
          if constexpr (!EXT_IS_SAME(T, std::monostate))
            f(slot);
        },
        slots_[head_]);
    dropFront();
  }

private:
  void dropFront() noexcept {
    slots_[head_].template emplace<std::monostate>();
    head_ = (head_ + 1) % static_cast<unsigned int>(Capacity);
    --count_;
  }

  using Slot = std::variant<std::monostate, Es...>;
  std::array<Slot, static_cast<std::size_t>(Capacity)> slots_{};
  unsigned int head_ = 0;
  unsigned int count_ = 0;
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
// Frame-local LocalQueue (owns the ring on the call frame)
//------------------------------------------------------------------------------

template<class Level>
constexpr bool hasLocalQueue =
    !TL::fast::isEmpty<typename Level::LocalTypes>;

template<class Level>
  requires(hasLocalQueue<Level>)
class LocalQueue {
  using Ring = RingBuffer<typename Level::LocalTypes, Level::queueCapacity>;

  Ring ring_{};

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

template<class PostT, class... Env>
PostT makePostFrom(Env&... env) noexcept {
  return makePost<PostT>(*localOf(env...).queue);
}
} // namespace detail
} // namespace SM2
} // namespace ext
