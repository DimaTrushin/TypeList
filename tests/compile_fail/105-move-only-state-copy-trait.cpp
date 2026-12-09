// EXPECT: compile
// Generic code that copies a machine when std::is_copy_constructible_v
// allows it and moves it otherwise, on a machine with a move-only state.
#include "common.h"

#include <memory>

struct Owner {
  std::unique_ptr<int> p;
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<Owner>);
  }
};

using M = StateMachine<Table>;

template<class T>
T duplicate_or_move(T& t) {
  if constexpr (std::is_copy_constructible_v<T>)
    return T(t);
  else
    return T(std::move(t));
}

int main() {
  M sm;
  sm.start();
  M other = duplicate_or_move(sm);
  return other.isStarted() ? 0 : 1;
}
