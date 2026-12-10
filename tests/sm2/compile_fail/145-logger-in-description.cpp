// EXPECT: fail
// EXPECT-ERROR: a logger is a parameter of the object
// A logger among the options of the description instead of the parameters of
// the object.
#include "common.h"

static_assert(!isChecked<BasicTable, ext::SM2::Logger::None>);
