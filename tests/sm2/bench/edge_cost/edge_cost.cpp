// The step benchmark of one model, one table and one kind of state:
//   edge_cost step N    N calls of edge_cost_step (one process each)
//   edge_cost empty N   N calls of edge_cost_empty (the same loop, no step)
// Prints the fired steps, the counters of the hooks and sizeof the machine.
// Build: -DEDGE_COST_MODEL_HEADER='"model_old.h"' -DEDGE_COST_KIND=LongText
//        -DEDGE_COST_STATES=8 -DEDGE_COST_GUARDED=0

#include <cstdio>
#include <cstdlib>
#include <cstring>

#include EDGE_COST_MODEL_HEADER

namespace edge_cost {
using Shape = Ring<EDGE_COST_KIND, EDGE_COST_STATES, EDGE_COST_GUARDED != 0>;
using Bench = Machine<Shape>;
} // namespace edge_cost

#if defined(__clang__)
#define EDGE_COST_OPAQUE [[gnu::noinline]]
#else
#define EDGE_COST_OPAQUE [[gnu::noipa]]
#endif

extern "C" {
EDGE_COST_OPAQUE bool edge_cost_step(edge_cost::Bench& machine, int value) {
  edge_cost::Tick tick{value};
  return machine.process(tick);
}

EDGE_COST_OPAQUE bool edge_cost_empty(edge_cost::Bench& machine, int value) {
  asm volatile("" : : "r"(&machine) : "memory");
  return (value & 1) == 0;
}
}

namespace {
template<bool isEmpty>
long run(edge_cost::Bench& machine, long n) {
  long fired = 0;
  for (long i = 0; i < n; ++i) {
    if constexpr (isEmpty)
      fired += edge_cost_empty(machine, int(i));
    else
      fired += edge_cost_step(machine, int(i));
    asm volatile("" : : "r"(&machine) : "memory");
  }
  return fired;
}
} // namespace

int main(int argc, char** argv) {
  if (argc != 3) {
    std::fprintf(stderr, "usage: %s step|empty N\n", argv[0]);
    return 2;
  }
  const bool isEmpty = std::strcmp(argv[1], "empty") == 0;
  const long n = std::atol(argv[2]);
  edge_cost::Bench machine;
  machine.start();
  const long fired = isEmpty ? run<true>(machine, n) : run<false>(machine, n);
  const edge_cost::Counters& counters = edge_cost::counters;
  std::printf("fired=%ld entries=%ld exits=%ld sum=%ld sizeof=%zu\n", fired,
              counters.entries, counters.exits, counters.sum,
              sizeof(edge_cost::Bench));
  return 0;
}
