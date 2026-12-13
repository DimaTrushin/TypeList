// EXPECT: fail
// EXPECT-ERROR: init(f) MUST return the internal data
// init(f) of a region table returns nothing: the result must not be dropped.
#include "Lists/SM2/Parallel.h"
#include "common.h"

void setup(int) {
}

struct Table {
  constexpr auto operator()() const noexcept {
    return parallel(region<Description<BasicTable>>, init(setup));
  }
};

static_assert(!isChecked<Table>);
