// EXPECT: fail
// EXPECT-ERROR: nested machine MUST be a datum or a context type
// The child asks for Device, and the parent has neither that datum nor
// that context type.
#include "common.h"

struct Device {
  int id = 0;
};

void see(Device&) {
}

struct KidTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>, state<S1> <<= see);
  }
};

struct Kid : Description<KidTable, ext::SM2::Context<Device>> {};

struct MomTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Kid>);
  }
};

static_assert(!isChecked<MomTable>);