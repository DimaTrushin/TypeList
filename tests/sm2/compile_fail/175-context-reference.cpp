// EXPECT: fail
// EXPECT-ERROR: MUST NOT be references or cv-qualified
// A context type is matched decayed, the same way as a datum.
#include "common.h"

static_assert(!isChecked<BasicTable, ext::SM2::Context<int&>>);
