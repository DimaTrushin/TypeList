// EXPECT: compile
// A hook may take the notice by value, by const reference or by rvalue
// reference, and be static or not.
#include "common.h"

namespace Logger = ext::SM2::Logger;

struct ByValue : Logger::Tag {
  template<class Level>
  static void on(Logger::Start<Level>) {
  }
};

struct ByConstRef : Logger::Tag {
  template<class Level>
  static void on(const Logger::Reset<Level>&) {
  }
};

struct ByRvalueRef : Logger::Tag {
  template<class Level, class Event>
  void on(Logger::Process<Level, Event>&&) const {
  }
};

int main() {
  auto a = Create<Description<BasicTable>, ByValue>();
  auto b = Create<Description<BasicTable>, ByConstRef>();
  auto c = Create<Description<BasicTable>, ByRvalueRef>();
  a.start();
  b.reset();
  return c.process(E1{});
}
