// EXPECT: fail
// EXPECT-ERROR: no matching
// The description names the machine: an object of another description does
// not convert, even with the same transitions, states and data.
#include "Lists/SM2/Cout.h"
#include "common.h"

namespace Logger = ext::SM2::Logger;

struct SameTable {
  constexpr auto operator()() const noexcept {
    return BasicTable{}();
  }
};

int main() {
  auto quiet = Create<Description<BasicTable>>(Counter{1}, Name{"x"});
  quiet.start();
  ext::SM2::Object<Description<SameTable>, Logger::Cout> loud(quiet);
  return loud.isAt<S1>();
}
