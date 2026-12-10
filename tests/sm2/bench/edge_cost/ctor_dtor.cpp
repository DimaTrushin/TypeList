// What an edge of the flat model adds to the SML model, alone:
//   ctor_dtor KIND build N   N times T{} in place, then ~T
//   ctor_dtor KIND move N    N times what the old machine does: T{} on the
//                            stack, move into place, ~T of both
//   ctor_dtor KIND empty N   the same loop without T
// KIND: Trivial, OpaqueNothrow, OpaqueThrow, LongText, EmptyText.

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>
#include <string_view>
#include <utility>

#include "states.h"

#if defined(__clang__)
#define EDGE_COST_OPAQUE [[gnu::noinline]]
#else
#define EDGE_COST_OPAQUE [[gnu::noipa]]
#endif

namespace {
using edge_cost::State;

template<class Kind>
using Value = State<Kind, 0>;

template<class Kind>
union Storage {
  Storage() noexcept {
  }
  ~Storage() {
  }
  Value<Kind> value;
};

// The loop is inside so that the frame of the function is not counted.
template<class Kind>
EDGE_COST_OPAQUE void build(Storage<Kind>& storage, long n) {
  for (long i = 0; i < n; ++i) {
    Value<Kind>* value = ::new (&storage.value) Value<Kind>{};
    asm volatile("" : : "r"(value) : "memory");
    std::destroy_at(value);
  }
}

template<class Kind>
EDGE_COST_OPAQUE void buildMoved(Storage<Kind>& storage, long n) {
  for (long i = 0; i < n; ++i) {
    Value<Kind> temporary{};
    asm volatile("" : : "r"(&temporary) : "memory");
    Value<Kind>* value =
        ::new (&storage.value) Value<Kind>(std::move(temporary));
    asm volatile("" : : "r"(value) : "memory");
    std::destroy_at(value);
  }
}

template<class Kind>
EDGE_COST_OPAQUE void empty(Storage<Kind>& storage, long n) {
  for (long i = 0; i < n; ++i)
    asm volatile("" : : "r"(&storage) : "memory");
}

template<class Kind>
int run(std::string_view mode, long n) {
  Storage<Kind> storage;
  if (mode == "build")
    build<Kind>(storage, n);
  else if (mode == "move")
    buildMoved<Kind>(storage, n);
  else
    empty<Kind>(storage, n);
  return 0;
}
} // namespace

int main(int argc, char** argv) {
  if (argc != 4) {
    std::fprintf(stderr, "usage: %s KIND build|move|empty N\n", argv[0]);
    return 2;
  }
  const std::string_view kind = argv[1];
  const std::string_view mode = argv[2];
  const long n = std::atol(argv[3]);
  if (kind == "Trivial")
    return run<edge_cost::Trivial>(mode, n);
  if (kind == "OpaqueNothrow")
    return run<edge_cost::OpaqueNothrow>(mode, n);
  if (kind == "OpaqueThrow")
    return run<edge_cost::OpaqueThrow>(mode, n);
  if (kind == "LongText")
    return run<edge_cost::LongText>(mode, n);
  if (kind == "EmptyText")
    return run<edge_cost::EmptyText>(mode, n);
  std::fprintf(stderr, "unknown kind\n");
  return 2;
}
