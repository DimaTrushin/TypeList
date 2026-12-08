// EXPECT: fail
// EXPECT-ERROR: MUST be SM::Data<...>, SM::DeducedData or a logger
// A logger without the Logger::Tag base is an option of unknown kind.
#include "common.h"

struct UntaggedLogger {
  static void on(ext::SM::Logger::Reset) {
  }
};

int main() {
  StateMachine<BasicTable, UntaggedLogger> sm;
  return sm.start();
}
