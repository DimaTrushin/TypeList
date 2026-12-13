// EXPECT: fail
// EXPECT-ERROR: MUST NOT be states or events
#include "common.h"

static_assert(!isChecked<BasicTable, ext::SM2::Context<E1>>);
