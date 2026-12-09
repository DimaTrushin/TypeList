// EXPECT: compile
// The accepted shapes of factories in every place of a factory: a function, a
// function pointer, a capture-less lambda, a function object with a constant
// and one with a static operator().
#include "common.h"

struct MakeS3 {
  int value;
  constexpr S3 operator()() const noexcept {
    return S3{value};
  }
};

struct MakeS2 {
  static S2 operator()() {
    return S2{7};
  }
};

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>(make<1>) + event<E1> == state<S2>(&make<2>),
                      state<S2> + event<E1> == state<S3>([] { return S3{3}; }),
                      state<S3> + event<E2> == state<S1>, state<S3>(MakeS3{4}),
                      !state<S2>(MakeS2{}));
  }
};

static_assert(isAccepted<Table>);

int main() {
  return rows<Table>.size;
}
