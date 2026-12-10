#pragma once
// Model (3): the boost-ext/sml model. All state objects live in a tuple for
// the whole life of the machine; an edge runs guard, on_exit,
// action(source, target), writes the index, on_entry. No state is built or
// destroyed by an edge, so a state entered again keeps its old data.

#include <cstdint>
#include <tuple>
#include <type_traits>

#include "states.h"

namespace edge_cost {
namespace sml {

template<class Shape, class Indices = typename Shape::Indices>
class Machine;

template<class Shape, int... indices>
class Machine<Shape, std::integer_sequence<int, indices...>> {
  static constexpr int idle = Shape::nStates;
  using Index =
      std::conditional_t<(idle < 256), std::uint8_t, std::uint16_t>;

public:
  void start() {
    index_ = 0;
    enter(std::get<0>(states_));
  }

  // The same dispatch as the flat model.
  bool process(Tick& tick) {
    const int index = int(index_);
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
    auto& from = std::get<source>(states_);
    if constexpr (Shape::isGuarded) {
      if (!isEven(tick))
        return false;
    }
    leave(from);
    addTick(tick);
    index_ = Index(target);
    enter(std::get<target>(states_));
    return true;
  }

  std::tuple<typename Shape::template At<indices>...> states_;
  Index index_ = Index(idle);
};

} // namespace sml

template<class Shape>
using Machine = sml::Machine<Shape>;

} // namespace edge_cost
