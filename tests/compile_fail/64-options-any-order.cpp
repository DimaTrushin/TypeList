// EXPECT: compile
// The options after the table in any order; a user logger is recognised by its
// Logger::Tag base.
#include "common.h"

namespace SM = ext::SM;

struct MyLogger : SM::Logger::Tag {
  using Base = MyLogger;
  using Next = MyLogger;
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
  StateMachine<BasicTable, MyLogger, SM::Data<Name, Counter>> a;
  StateMachine<BasicTable, SM::Data<Name, Counter>, MyLogger> b;
  StateMachine<BasicTable, SM::DeducedData, SM::Logger::Silent> c;
  StateMachine<BasicTable, SM::Logger::Silent, SM::DeducedData> d;
  return a.start() && b.start() && c.start() && d.start();
}
