// EXPECT: fail
// EXPECT-ERROR: The result of init(f) MUST be in the SM2::Data<...> list
// init(f) of a region table returns a type that is not in the explicit list.
#include "Lists/SM2/Parallel.h"
#include "common.h"

Name setup() {
  return Name{"x"};
}

struct Table {
  constexpr auto operator()() const noexcept {
    return parallel(region<Description<BasicTable>>, init(setup));
  }
};

static_assert(isChecked<Table, ext::SM2::Data<Name>>);
static_assert(!isChecked<Table, ext::SM2::Data<Counter>>);
