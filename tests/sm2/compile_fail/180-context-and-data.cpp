// EXPECT: fail
// EXPECT-ERROR: both internal data and a type of SM2::Context
// Counter is listed as data and as context. Naming it only in Context
// removes it from deduced data, which is not this error.
#include "common.h"

static_assert(!isChecked<BasicTable, ext::SM2::Data<Counter, Name>,
                         ext::SM2::Context<Counter>>);
