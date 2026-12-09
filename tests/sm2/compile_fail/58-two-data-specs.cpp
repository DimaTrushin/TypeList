// EXPECT: fail
// EXPECT-ERROR: at most one data specification
// Two data specifications among the options.
#include "common.h"

namespace SM2 = ext::SM2;

static_assert(!isChecked<BasicTable, SM2::Data<Counter, Name>,
                         SM2::QueueCapacity<4>, SM2::DeducedData>);
