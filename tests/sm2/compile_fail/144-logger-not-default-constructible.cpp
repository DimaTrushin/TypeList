// EXPECT: fail
// EXPECT-ERROR: A logger MUST be default constructible
// The object builds its logger by the default constructor.
#include "common.h"

struct FileLogger : ext::SM2::Logger::Tag {
  explicit FileLogger(const char* path) : path(path) {
  }
  const char* path;
};

int main() {
  auto sm = Create<Description<BasicTable>, FileLogger>();
  sm.start();
}
