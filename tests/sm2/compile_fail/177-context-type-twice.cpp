// EXPECT: fail
// EXPECT-ERROR: listed in SM2::Context<...> only once
#include "common.h"

static_assert(!isChecked<BasicTable, ext::SM2::Context<int, int>>);
