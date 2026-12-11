// EXPECT: fail
// EXPECT-ERROR: A value made from the source MUST be nothrow move constructible
// The target made from the source is moved in after the source is destroyed,
// and its move may throw.
#include "Lists/SM2/Variant.h"

#include "common.h"

struct Target {
  Target() = default;
  Target(Target&&) noexcept(false) {
  }
};

using Variant = ext::SM2::Variant<ext::Values::Type_t<TL::List<S1, Target>>>;

void replace(Variant& variant) {
  variant.replaceBy<S1, Target>([](S1&) noexcept { return Target{}; });
}
