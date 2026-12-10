// Compiled apart from the benchmarks so that the calls stay opaque.
#include "states.h"

namespace edge_cost {

void opaqueNothrow() noexcept {
  asm volatile("");
}

void opaqueMayThrow() {
  asm volatile("");
}

} // namespace edge_cost
