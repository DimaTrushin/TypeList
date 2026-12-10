#pragma once
// The states, the event, the hooks and the table shape shared by the models
// of the edge cost benchmark. A table is a ring: State<Kind, i> goes to
// State<Kind, (i + 1) % n> on Tick; a guarded ring rejects odd ticks.

#include <string>
#include <utility>
#include <vector>

namespace edge_cost {

// Defined in opaque.cpp so that the compiler cannot see their bodies.
void opaqueNothrow() noexcept;
void opaqueMayThrow();

struct Tick {
  int value = 0;
};

struct Counters {
  long entries = 0;
  long exits = 0;
  long sum = 0;
};

// The hooks write here in every model: the old machine has no accessor for
// its data, and a global costs the same in all models.
inline Counters counters;

//------------------------------------------------------------------------------
// Kinds of state data
//------------------------------------------------------------------------------

struct Empty {};

struct Trivial {
  int number = 7;
  double ratio = 1.5;
};

struct OpaqueNothrow : Trivial {
  OpaqueNothrow() noexcept {
    opaqueNothrow();
  }
};

struct OpaqueThrow : Trivial {
  OpaqueThrow() {
    opaqueMayThrow();
  }
};

struct LongText {
  std::string text = "a text longer than the small string buffer";
  std::vector<int> numbers = std::vector<int>(16, 3);
};

struct EmptyText {
  std::string text;
  std::vector<int> numbers;
};

template<class Kind, int index>
struct State : Kind {};

// What on_entry and on_exit read from a state.
template<class Kind>
long touch(const Kind& kind) noexcept {
  if constexpr (requires { kind.text; })
    return long(kind.text.size() + kind.numbers.size());
  else if constexpr (requires { kind.number; })
    return kind.number;
  else
    return 0;
}

//------------------------------------------------------------------------------
// Hooks
//------------------------------------------------------------------------------

inline bool isEven(const Tick& tick) noexcept {
  return (tick.value & 1) == 0;
}

inline void addTick(const Tick& tick) noexcept {
  counters.sum += tick.value;
}

template<class S>
void enter(S& state) noexcept {
  counters.entries += touch(state);
}

template<class S>
void leave(S& state) noexcept {
  counters.exits += touch(state);
}

//------------------------------------------------------------------------------
// Table shape
//------------------------------------------------------------------------------

template<class Kind_, int nStates_, bool isGuarded_>
struct Ring {
  using Kind = Kind_;
  static constexpr int nStates = nStates_;
  static constexpr bool isGuarded = isGuarded_;

  template<int index>
  using At = State<Kind, index>;

  template<int index>
  using TargetOf = State<Kind, (index + 1) % nStates>;

  using Indices = std::make_integer_sequence<int, nStates>;
};

} // namespace edge_cost
