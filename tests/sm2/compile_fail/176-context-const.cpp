// EXPECT: fail
// EXPECT-ERROR: MUST NOT be references or cv-qualified
#include "common.h"

static_assert(!isChecked<BasicTable, ext::SM2::Context<const int>>);
