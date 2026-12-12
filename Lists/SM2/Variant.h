#pragma once

#include "../Logic.h"

#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>
#include <utility>

namespace ext {
namespace SM2 {
//------------------------------------------------------------------------------
// The alternatives of a variant: Alternatives, VariantIndices, IndexFor
//------------------------------------------------------------------------------

namespace detail {
// The indices of some alternatives of a variant, in a dispatch by index.
template<int... indices>
struct VariantIndices {};

template<std::size_t n>
constexpr std::size_t maxOf(const std::size_t (&xs)[n]) noexcept {
  std::size_t max = 0;
  for (std::size_t x : xs) {
    if (max < x) {
      max = x;
    }
  }
  return max;
}

template<class Alts>
struct Alternatives;

template<template<class...> class List, class... Ts>
struct Alternatives<List<Ts...>> {
  static constexpr std::size_t count = sizeof...(Ts);
  static constexpr std::size_t size = maxOf({std::size_t(1), sizeof(Ts)...});
  static constexpr std::size_t alignment =
      maxOf({std::size_t(1), alignof(Ts)...});

  // Idle holds no alternative. It is past the alternatives, so that the index
  // of the alternative at position i is i.
  static constexpr int idle = static_cast<int>(count);

  // idle if T is not an alternative.
  template<class T>
  static constexpr int indexOf =
      Logic::detail::indexOfFirst({EXT_IS_SAME(T, Ts)..., true});

  using Indexer = builtin::PackIndexer<Ts...>;

  template<int index>
  using At = typename Indexer::template at<index>;

  static constexpr bool areTriviallyDestructible =
      Logic::detail::allOf({true, std::is_trivially_destructible_v<Ts>...});
  static constexpr bool areTriviallyCopyable =
      Logic::detail::allOf({true, std::is_trivially_copyable_v<Ts>...});
  static constexpr bool areCopyable =
      Logic::detail::allOf({true, std::is_copy_constructible_v<Ts>...});
  static constexpr bool areMovable =
      Logic::detail::allOf({true, std::is_move_constructible_v<Ts>...});

  struct areNothrowCopyable_t
      : Values::Bool_t<Logic::detail::allOf(
            {true, std::is_nothrow_copy_constructible_v<Ts>...})> {};

  struct areNothrowMovable_t
      : Values::Bool_t<Logic::detail::allOf(
            {true, std::is_nothrow_move_constructible_v<Ts>...})> {};

  template<bool... keeps>
  using IndicesWhere = typename Logic::detail::Kept<
      Logic::detail::MaskOf<keeps...>::value>::template Apply<VariantIndices>;

  // The alternatives that a dispatch destroys: the others need no call.
  struct Destroyed {
    using type = IndicesWhere<!std::is_trivially_destructible_v<Ts>...>;
  };

  // The alternatives that a dispatch copies or moves: the others are copied
  // as bytes.
  struct Transferred {
    using type = IndicesWhere<!std::is_trivially_copyable_v<Ts>...>;
    static constexpr bool hasBytes =
        Logic::detail::anyOf({false, std::is_trivially_copyable_v<Ts>...});
  };
};

template<class Alts, class T>
struct AlternativeIndex {
  static constexpr int value = Alts::template indexOf<T>;
  static_assert(value != Alts::idle,
                "The type MUST be an alternative of the variant");
};

template<class Alts, class Subset>
struct IndicesOf;

template<class Alts, template<class...> class List, class... Ts>
struct IndicesOf<Alts, List<Ts...>> {
  using type = VariantIndices<AlternativeIndex<Alts, Ts>::value...>;
};

// The storage first: it is at least as aligned as the index, unless the index
// is wider, and then the order does not change the size. One struct, so that
// a copy of bytes takes the alternative and the index at once. Not an
// aggregate, so that the class that holds a variant may place members in its
// tail padding.
template<std::size_t size, std::size_t alignment, class Index, Index idle>
struct VariantFields {
  VariantFields() noexcept : index(idle) {
  }

  alignas(alignment) std::byte storage[size];
  Index index;
};

template<std::size_t count>
using IndexFor =
    Logic::IfElse<count <= 0xFF, std::uint8_t,
                  Logic::IfElse<count <= 0xFFFF, std::uint16_t, std::uint32_t>>;

// Destroys the source and leaves the variant Idle unless dismissed: the
// target made from the source has thrown.
template<class V, class From>
class ResetOnThrow {
public:
  explicit ResetOnThrow(V& variant) noexcept : variant_(&variant) {
  }
  ResetOnThrow(const ResetOnThrow&) = delete;
  ResetOnThrow& operator=(const ResetOnThrow&) = delete;
  ~ResetOnThrow() {
    if (variant_) {
      variant_->template reset<From>();
    }
  }

  void dismiss() noexcept {
    variant_ = nullptr;
  }

private:
  V* variant_;
};

#ifdef __cpp_exceptions
inline constexpr bool areExceptionsOn = true;
#else
inline constexpr bool areExceptionsOn = false;
#endif

// Without exceptions nothing throws.
template<bool isNothrow>
inline constexpr bool mayThrow = !isNothrow && areExceptionsOn;

template<bool isNothrow>
inline constexpr bool isThrowFree = !mayThrow<isNothrow>;

// Stands for a reset on throw where the guarded call does not throw.
template<class V>
struct NoReset {
  explicit NoReset(V&) noexcept {
  }
  void dismiss() noexcept {
  }
};

template<class V, class From, bool isNothrow>
using ResetIfThrows =
    Logic::IfElse<mayThrow<isNothrow>, ResetOnThrow<V, From>, NoReset<V>>;

enum class Transfer { Copy, Move };
} // namespace detail
//------------------------------------------------------------------------------
// MadeBy
//------------------------------------------------------------------------------

// Converts to T by calling make(): emplace<T>(MadeBy<T, Make>{make}) builds
// the alternative from the prvalue make() returns, without a copy or a move.
template<class T, class Make>
struct MadeBy {
  Make& make;

  operator T() const noexcept(noexcept(make())) {
    return make();
  }
};
//------------------------------------------------------------------------------
// Variant
//------------------------------------------------------------------------------

// The variant of the states of a level. WAlternatives::type is the type list
// of the alternatives: the name of the variant is that of WAlternatives, so a
// node passes a short class of its own.
//
// Idle (index idle) holds no alternative; a default constructed variant is
// Idle. There is no valueless state: a construction that throws leaves Idle.
// A moved-from variant is Idle. A dispatch by index (visit, the destructor,
// the copy and the move) compares the index only with the alternatives that
// need a call.
template<class WAlternatives>
class Variant {
  using Alts = detail::Alternatives<typename WAlternatives::type>;

  template<int index>
  using At = typename Alts::template At<index>;

  template<class Subset>
  using IndicesOf = typename detail::IndicesOf<Alts, Subset>::type;

public:
  using Index = detail::IndexFor<Alts::count>;

  static constexpr std::size_t count = Alts::count;
  static constexpr Index idle = Alts::idle;

  template<class T>
  static constexpr Index indexOf = detail::AlternativeIndex<Alts, T>::value;

  Variant() noexcept = default;

  Variant(const Variant&)
    requires(Alts::areTriviallyCopyable && Alts::areCopyable)
  = default;

  Variant(const Variant& other) noexcept(Alts::areNothrowCopyable_t::value)
    requires(!Alts::areTriviallyCopyable && Alts::areCopyable)
  {
    transferFrom<detail::Transfer::Copy>(other);
  }

  Variant(Variant&& other) noexcept(Alts::areNothrowMovable_t::value)
    requires(Alts::areMovable)
  {
    transferFrom<detail::Transfer::Move>(other);
  }

  Variant& operator=(const Variant&)
    requires(Alts::areTriviallyCopyable && Alts::areCopyable)
  = default;

  // Leaves Idle if the copy throws.
  Variant&
  operator=(const Variant& other) noexcept(Alts::areNothrowCopyable_t::value)
    requires(!Alts::areTriviallyCopyable && Alts::areCopyable)
  {
    if (this != &other) {
      destroy();
      if constexpr (detail::mayThrow<Alts::areNothrowCopyable_t::value>) {
        fields_.index = idle;
      }
      transferFrom<detail::Transfer::Copy>(other);
    }
    return *this;
  }

  // Leaves Idle if the move throws.
  Variant& operator=(Variant&& other) noexcept(Alts::areNothrowMovable_t::value)
    requires(Alts::areMovable)
  {
    if (this != &other) {
      destroy();
      if constexpr (detail::mayThrow<Alts::areNothrowMovable_t::value>) {
        fields_.index = idle;
      }
      transferFrom<detail::Transfer::Move>(other);
    }
    return *this;
  }

  ~Variant()
    requires(Alts::areTriviallyDestructible)
  = default;

  ~Variant()
    requires(!Alts::areTriviallyDestructible)
  {
    destroy();
  }

  Index index() const noexcept {
    return fields_.index;
  }

  bool isIdle() const noexcept {
    return fields_.index == idle;
  }

  template<class T>
  bool holds() const noexcept {
    return fields_.index == indexOf<T>;
  }

  // Subset is a type list of alternatives.
  template<class Subset>
  bool holdsAnyOf() const noexcept {
    return isAt(IndicesOf<Subset>{});
  }

  // MUST hold T.
  template<class T>
  T& get() noexcept {
    return *std::launder(static_cast<T*>(static_cast<void*>(fields_.storage)));
  }

  template<class T>
  const T& get() const noexcept {
    return *std::launder(
        static_cast<const T*>(static_cast<const void*>(fields_.storage)));
  }

  // Calls f(alternative) if the variant holds an alternative of Subset, a
  // type list; returns whether it has called f.
  template<class Subset, class F>
  bool visit(F&& f) {
    return visitAt(*this, f, IndicesOf<Subset>{});
  }

  template<class Subset, class F>
  bool visit(F&& f) const {
    return visitAt(*this, f, IndicesOf<Subset>{});
  }

  // f(alternative) if the variant holds an alternative of Subset, a type
  // list, else false. f is taken by value, so that a small closure is passed
  // in registers to a dispatch that is not inlined.
  template<class Subset, class F>
  bool visitOrDefault(F f) {
    return resultAt(*this, f, IndicesOf<Subset>{});
  }

  template<class Subset, class F>
  bool visitOrDefault(F f) const {
    return resultAt(*this, f, IndicesOf<Subset>{});
  }

  // MUST be Idle. Builds T from args, T{} without them; stays Idle if that
  // throws.
  template<class T, class... Args>
  T& emplace(Args&&... args) noexcept(
      std::is_nothrow_constructible_v<T, Args...>) {
    T& built = build<T>(static_cast<Args&&>(args)...);
    fields_.index = indexOf<T>;
    return built;
  }

  // MUST hold From, and args MUST NOT refer to it. Destroys From, then builds
  // To as emplace does; Idle if that throws.
  template<class From, class To, class... Args>
  To& replace(Args&&... args) noexcept(
      std::is_nothrow_constructible_v<To, Args...>) {
    get<From>().~From();
    if constexpr (detail::mayThrow<
                      std::is_nothrow_constructible_v<To, Args...>>) {
      fields_.index = idle;
    }
    return emplace<To>(static_cast<Args&&>(args)...);
  }

  // MUST hold From. make(From&) returns a value, built in a temporary while
  // From lives; after From is destroyed, To is built from tags... and the
  // moved value. Idle if that throws.
  template<class From, class To, class Make, class... Tags>
  To& replaceBy(Make&& make, Tags... tags) noexcept(
      noexcept(make(std::declval<From&>())) &&
      std::is_nothrow_constructible_v<To, Tags...,
                                      decltype(make(std::declval<From&>()))>) {
    using Made = decltype(make(get<From>()));
    static_assert(std::is_nothrow_move_constructible_v<Made>,
                  "A value made from the source MUST be nothrow move "
                  "constructible: it is moved in after the source is "
                  "destroyed");
    detail::ResetIfThrows<Variant, From, noexcept(make(get<From>()))>
        resetOnThrow(*this);
    Made made = make(get<From>());
    resetOnThrow.dismiss();
    return replace<From, To>(tags..., static_cast<Made&&>(made));
  }

  // MUST hold T.
  template<class T>
  void reset() noexcept {
    get<T>().~T();
    fields_.index = idle;
  }

  void reset() noexcept {
    destroy();
    fields_.index = idle;
  }

private:
  template<class T, class... Args>
  T& build(Args&&... args) noexcept(
      std::is_nothrow_constructible_v<T, Args...>) {
    void* const address = fields_.storage;
    if constexpr (sizeof...(Args) == 0) {
      return *::new (address) T{};
    } else {
      return *::new (address) T(static_cast<Args&&>(args)...);
    }
  }

  template<int... indices>
  bool isAt(detail::VariantIndices<indices...>) const noexcept {
    const int index = fields_.index;
    return ((index == indices) || ...);
  }

  // Self is Variant or const Variant. The fold stops at the held alternative.
  template<class Self, class F, int... indices>
  static bool visitAt(Self& self, F& f, detail::VariantIndices<indices...>) {
    const int index = self.fields_.index;
    return ((index == indices && (f(self.template get<At<indices>>()), true)) ||
            ...);
  }

  // Stops at the held alternative whatever f answers: faster with g++.
  template<class Self, class F, int... indices>
  static bool resultAt(Self& self, [[maybe_unused]] F f,
                       detail::VariantIndices<indices...>) {
    const int index = self.fields_.index;
    bool result = false;
    static_cast<void>(((index == indices &&
                        (result = f(self.template get<At<indices>>()), true)) ||
                       ...));
    return result;
  }

  struct Destroy {
    template<class T>
    void operator()(T& alternative) const noexcept {
      alternative.~T();
    }
  };

  template<detail::Transfer transfer>
  struct TransferTo {
    Variant* target;

    template<class T>
    void operator()(T& alternative) const {
      using Value = std::remove_const_t<T>;
      if constexpr (transfer == detail::Transfer::Copy) {
        target->template build<Value>(alternative);
      } else {
        target->template build<Value>(static_cast<Value&&>(alternative));
        alternative.~T();
      }
    }
  };

  void destroy() noexcept {
    Destroy destroyOne;
    visitAt(*this, destroyOne, typename Alts::Destroyed::type{});
  }

  // MUST hold no alternative. A moved alternative is destroyed in other,
  // which is left Idle.
  template<detail::Transfer transfer, class Other>
  void transferFrom(Other& other) {
    TransferTo<transfer> transferOne{this};
    using Transferred = typename Alts::Transferred;
    if (visitAt(other, transferOne, typename Transferred::type{}) ||
        !Transferred::hasBytes) {
      fields_.index = other.fields_.index;
    } else {
      fields_ = other.fields_;
    }
    if constexpr (transfer == detail::Transfer::Move) {
      other.fields_.index = idle;
    }
  }

  using Fields =
      detail::VariantFields<Alts::size, Alts::alignment, Index, idle>;

  [[no_unique_address]] Fields fields_;
};
} // namespace SM2
} // namespace ext
