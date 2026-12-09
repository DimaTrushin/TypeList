// EXPECT: fail
// EXPECT-ERROR: MUST be in the SM2::Data<...> list
// A data type of a signature is missing in the explicit data list.
#include "common.h"

static_assert(!isChecked<BasicTable, ext::SM2::Data<Counter>>);
