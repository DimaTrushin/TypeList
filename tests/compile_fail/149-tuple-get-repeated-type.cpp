// EXPECT: fail
// EXPECT-ERROR: The type T MUST be in the tuple only once!
// Get<T> of a type that occurs twice in the Tuple.
#include "Lists/Tuple.h"

int main() {
  ext::Values::Tuple<int, char, int> t(1, 'a', 2);
  ext::Values::Get<int>(t);
}
