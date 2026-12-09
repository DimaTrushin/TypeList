// EXPECT: fail
// EXPECT-ERROR: at most one SM2::Context<...>
// Two contexts among the options, and two queue capacities: only the first
// repeated kind of option is reported.
#include "common.h"

namespace SM2 = ext::SM2;

static_assert(!isChecked<BasicTable, SM2::QueueCapacity<2>, SM2::Context<int>,
                         SM2::Context<Name>, SM2::QueueCapacity<4>>);
