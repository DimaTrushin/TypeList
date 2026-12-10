// EXPECT: fail
// EXPECT-ERROR: at most one logger
// Two loggers among the parameters of the object.
#include "common.h"

struct First : ext::SM2::Logger::Tag {};
struct Second : ext::SM2::Logger::Tag {};

int main() {
  auto sm = Create<Description<BasicTable>, First, Second>();
  sm.start();
}
