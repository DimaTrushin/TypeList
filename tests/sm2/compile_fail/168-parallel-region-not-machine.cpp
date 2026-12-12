// EXPECT: fail
// EXPECT-ERROR: Every region of a region table MUST be a State Machine
#include "Lists/SM2/Parallel.h"
#include "common.h"

struct NotAMachine {};

struct Table {
  constexpr auto operator()() const noexcept {
    return parallel(region<NotAMachine>, region<Description<BasicTable>>);
  }
};

int main() {
  auto sm = Create<Description<Table>>();
  sm.start();
}
