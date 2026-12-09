// EXPECT: fail
// EXPECT-ERROR: MUST NOT be references or cv-qualified
// A reference type in the explicit data list.
#include "common.h"

static_assert(!isChecked<BasicTable, ext::SM2::Data<Counter&, Name>>);
