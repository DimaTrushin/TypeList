#pragma once
// Model (1): the old ext::SM::StateMachine (master e738e2b).

#include "Lists/StateMachine.h"
#include "states.h"

namespace edge_cost {

template<class Shape>
struct OldTable {
  template<int index>
  using At = Shape::template At<index>;

  template<int index>
  static constexpr auto edge() {
    using ext::SM::event;
    using ext::SM::state;
    using Target = Shape::template TargetOf<index>;
    if constexpr (Shape::isGuarded)
      return state<At<index>> + event<Tick>[isEven] / addTick == state<Target>;
    else
      return state<At<index>> + event<Tick> / addTick == state<Target>;
  }

  template<int... indices>
  static constexpr auto make(std::integer_sequence<int, indices...>) {
    using ext::SM::state;
    return ext::SM::transition(*state<At<0>>, edge<indices>()...,
                               (state<At<indices>> <<= enter<At<indices>>)...,
                               (state<At<indices>> >>= leave<At<indices>>)...);
  }

  constexpr auto operator()() const noexcept {
    return make(typename Shape::Indices{});
  }
};

template<class Shape>
class Machine {
public:
  void start() {
    machine_.start();
  }

  bool process(Tick& tick) {
    return machine_.process(tick);
  }

private:
  ext::SM::StateMachine<OldTable<Shape>> machine_;
};

} // namespace edge_cost
