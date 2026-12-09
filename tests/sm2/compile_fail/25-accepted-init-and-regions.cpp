// EXPECT: compile
// init(f) in a table and in a region table, regions with and without an
// initializer, the same region twice.
#include "common.h"

int open_device() {
  return 3;
}

struct Level {
  int value;
  constexpr int operator()() const noexcept {
    return value;
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(init(open_device), *state<S1> + event<E1> == state<S2>);
  }
};

struct Regions {
  constexpr auto operator()() const noexcept {
    return parallel(init([] { return 1; }), region<S1>(Level{2}), region<S2>(),
                    region<S2>(&open_device));
  }
};

static_assert(isParsed<Table> && TL::fast::Size<Lists<Table>::Inits> == 1);
static_assert(Lists<Regions>::isRegionTable && !Lists<Regions>::hasRejected);

int main() {
  return rows<Table>.size + rows<Regions>.size;
}
