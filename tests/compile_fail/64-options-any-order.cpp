// EXPECT: compile
// The options after the table in any order; a user logger is recognised by its
// Logger::Tag base.
#include "common.h"

namespace SM = ext::SM;

struct MyLogger : SM::Logger::Tag {
  static void on(SM::Logger::Reset) {
  }
};

int main() {
  StateMachine<BasicTable, MyLogger, SM::Data<Name, Counter>> a;
  StateMachine<BasicTable, SM::Data<Name, Counter>, MyLogger> b;
  StateMachine<BasicTable, SM::DeducedData, SM::Logger::None> c;
  StateMachine<BasicTable, SM::Logger::None, SM::DeducedData> d;
  return a.start() && b.start() && c.start() && d.start();
}
