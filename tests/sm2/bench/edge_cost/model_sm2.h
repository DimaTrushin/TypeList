#pragma once
// Model (2) on the real node: the object of ext::SM2 on the table of the old
// model.

#include "Lists/SM2/Object.h"
#include "states.h"

namespace edge_cost {

template<class Shape>
struct Sm2Table {
  template<int index>
  using At = Shape::template At<index>;

  template<int index>
  static constexpr auto edge() {
    using ext::SM2::event;
    using ext::SM2::state;
    using Target = Shape::template TargetOf<index>;
    if constexpr (Shape::isGuarded)
      return state<At<index>> + event<Tick>[isEven] / addTick == state<Target>;
    else
      return state<At<index>> + event<Tick> / addTick == state<Target>;
  }

  template<int... indices>
  static constexpr auto make(std::integer_sequence<int, indices...>) {
    using ext::SM2::state;
    return ext::SM2::transition(*state<At<0>>, edge<indices>()...,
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
  ext::SM2::Object<ext::SM2::StateMachine<Sm2Table<Shape>>> machine_;
};

} // namespace edge_cost
