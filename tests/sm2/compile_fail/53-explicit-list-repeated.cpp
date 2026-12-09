// EXPECT: fail
// EXPECT-ERROR: listed in SM2::Data<...> only once
// A type listed twice in the explicit data list.
#include "common.h"

static_assert(!isChecked<BasicTable, ext::SM2::Data<Counter, Name, Counter>>);
