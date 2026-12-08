// EXPECT: fail
// EXPECT-ERROR: MUST be SM::Data<...>, SM::DeducedData or a logger
// A logger without the Logger::Tag base is an option of unknown kind.
#include "common.h"

struct UntaggedLogger {
  using Base = UntaggedLogger;
  using Next = UntaggedLogger;
  template<class T>
  Base operator<<(const T&) const noexcept {
    return Base{};
  }
  template<class... Args>
  Base printCommaSplit() const noexcept {
    return Base{};
  }
};

int main() {
  StateMachine<BasicTable, UntaggedLogger> sm;
  return sm.start();
}
