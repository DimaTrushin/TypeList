// EXPECT: fail
// EXPECT-ERROR: MUST NOT take Post
// The initializer of a region must not post.
#include "Lists/SM2/Parallel.h"
#include "common.h"

ext::SM2::InitData<> bad_region_init(ext::SM2::Post<E1>&) {
  return {};
}

struct RegionTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

using Region = Description<RegionTable>;

struct Table {
  constexpr auto operator()() const noexcept {
    return parallel(region<Region>(bad_region_init));
  }
};

static_assert(!isChecked<Table>);
