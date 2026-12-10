// EXPECT: fail
// EXPECT-ERROR: The type T MUST be in the tuple!
// Get<T> of a type that is not in the Tuple.
#include "Lists/Tuple.h"

int main() {
  ext::Values::Tuple<int, char> t(1, 'a');
  ext::Values::Get<double>(t);
}
