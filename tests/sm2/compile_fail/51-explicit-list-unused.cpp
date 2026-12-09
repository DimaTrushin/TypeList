// EXPECT: compile
// Unused data in the explicit data list, in any order.
#include "common.h"

struct Resource {
  int id = 0;
};

static_assert(isChecked<BasicTable, ext::SM2::Data<Resource, Name, Counter>>);
