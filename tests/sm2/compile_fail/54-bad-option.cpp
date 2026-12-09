// EXPECT: fail
// EXPECT-ERROR: MUST be SM2::Data<...>, SM2::DeducedData
// An option after the table that is neither a data specification nor a logger.
#include "common.h"

static_assert(!isChecked<BasicTable, int>);
