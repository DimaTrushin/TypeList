#pragma once
// Model (2): a stand-in for the flat node of SM2 (DESIGN.md §2.3, stage D)
// until Lists/SM2/Node.h exists. The current state lives in a variant with
// a minimal index; an edge runs in the order A1: guard, on_exit, action,
// destroy the source, build the target in place with T{}, on_entry.
// Replace this header by one that wraps the real node (run.sh MODELS).

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <tuple>
#include <type_traits>

#include "states.h"

namespace edge_cost {
namespace flat {

template<class... States>
class Variant {
  template<std::size_t index>
  using At = std::tuple_element_t<index, std::tuple<States...>>;

public:
  static constexpr std::size_t idle = sizeof...(States);
  using Index =
      std::conditional_t<(idle < 256), std::uint8_t, std::uint16_t>;

  Variant() noexcept = default;
  Variant(const Variant&) = delete;
  Variant& operator=(const Variant&) = delete;

  ~Variant() {
    destroy(std::index_sequence_for<States...>{});
  }

  std::size_t index() const noexcept {
    return index_;
  }

  template<std::size_t index>
  At<index>& get() noexcept {
    return *std::launder(static_cast<At<index>*>(storageAddress()));
  }

  // From idle.
  template<std::size_t target>
  At<target>& build() {
    ::new (storageAddress()) At<target>{};
    index_ = Index(target);
    return get<target>();
  }

  template<std::size_t source, std::size_t target>
  At<target>& replace() {
    std::destroy_at(&get<source>());
    if constexpr (!std::is_nothrow_default_constructible_v<At<target>>)
      index_ = Index(idle);
    ::new (storageAddress()) At<target>{};
    index_ = Index(target);
    return get<target>();
  }

private:
  void* storageAddress() noexcept {
    return static_cast<void*>(storage_);
  }

  template<std::size_t... indices>
  void destroy(std::index_sequence<indices...>) noexcept {
    static_cast<void>(
        ((index_ == indices && (std::destroy_at(&get<indices>()), true)) ||
         ...));
    index_ = Index(idle);
  }

  alignas(States...) unsigned char storage_[std::max({sizeof(States)...})];
  Index index_ = Index(idle);
};

template<class Shape, class Indices = typename Shape::Indices>
class Machine;

template<class Shape, int... indices>
class Machine<Shape, std::integer_sequence<int, indices...>> {
  using States = Variant<typename Shape::template At<indices>...>;

public:
  void start() {
    enter(states_.template build<0>());
  }

  // As the old machine (c020242): compares the index with each source.
  bool process(Tick& tick) {
    const int index = int(states_.index());
    bool isFired = false;
    static_cast<void>(
        ((index == indices && (isFired = fire<indices>(tick), true)) ||
         ...));
    return isFired;
  }

private:
  template<int source>
  bool fire(Tick& tick) {
    constexpr int target = (source + 1) % Shape::nStates;
    auto& from = states_.template get<source>();
    if constexpr (Shape::isGuarded) {
      if (!isEven(tick))
        return false;
    }
    leave(from);
    addTick(tick);
    enter(states_.template replace<source, target>());
    return true;
  }

  States states_;
};

} // namespace flat

template<class Shape>
using Machine = flat::Machine<Shape>;

} // namespace edge_cost
