// EXPECT: fail
// EXPECT-ERROR: MUST NOT be states or events
// A state in the explicit data list.
#include "common.h"

static_assert(!isChecked<BasicTable, ext::SM2::Data<Counter, Name, S1>>);
