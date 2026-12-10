// EXPECT: compile
// A conversion from an object of the same description with another logger
// copies the state and the data.
#include "Lists/SM2/Cout.h"
#include "common.h"

namespace Logger = ext::SM2::Logger;

int main() {
  auto quiet = Create<Description<BasicTable>>(Counter{1}, Name{"x"});
  quiet.start();
  ext::SM2::Object<Description<BasicTable>, Logger::Cout> loud(quiet);
  return loud.isAt<S1>();
}
