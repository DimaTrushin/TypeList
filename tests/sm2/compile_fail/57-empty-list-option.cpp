// EXPECT: fail
// EXPECT-ERROR: MUST be SM2::Data<...>, SM2::DeducedData
// A bare TL::List<> after the table is an option of unknown kind.
#include "common.h"

static_assert(!isChecked<BasicTable, TL::List<>>);
