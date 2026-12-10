// EXPECT: fail
// EXPECT-ERROR: after the description MUST be parameters of the object
// A logger without the Logger::Tag base is a parameter of unknown kind.
#include "common.h"

struct UntaggedLogger {
  template<class Level>
  static void on(ext::SM2::Logger::Reset<Level>) {
  }
};

int main() {
  auto sm = Create<Description<BasicTable>, UntaggedLogger>();
  sm.start();
}
