// EXPECT: compile
// A hook may take the notice by value, by const reference or by rvalue
// reference.
#include "common.h"

namespace SM = ext::SM;

struct ByConstRef : SM::Logger::Tag {
  static void on(const SM::Logger::Reset&) {
  }
};

struct ByRvalueRef : SM::Logger::Tag {
  template<class Event>
  void on(SM::Logger::Process<Event>&&) const {
  }
};

int main() {
  StateMachine<BasicTable, ByConstRef> a;
  StateMachine<BasicTable, ByRvalueRef> b;
  return a.start() && b.start();
}
