// EXPECT: fail
// EXPECT-ERROR: The type MUST be an alternative of the variant
// The variant is asked for a type that is not one of its alternatives.
#include "Lists/SM2/Variant.h"

#include "common.h"

using Variant = ext::SM2::Variant<ext::Values::Type_t<TL::List<S1, S2>>>;

bool holdsThird(const Variant& variant) {
  return variant.holds<S3>();
}
