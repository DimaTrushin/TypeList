// EXPECT: fail
// EXPECT-ERROR: MUST NOT take an rvalue reference
// region<R>(init_r) takes Tag&&; the foreign-type filter decays it away.
#include "Lists/SM2/Parallel.h"
#include "common.h"

struct Tag {
  int n = 0;
};

Tag takeRvalue(Tag&& tag) {
  return Tag{tag.n};
}

struct TaggedTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>);
  }
};

struct Tagged : Description<TaggedTable, ext::SM2::Data<Tag>> {};

struct Table {
  constexpr auto operator()() const noexcept {
    return parallel(region<Tagged>(takeRvalue));
  }
};

int main() {
  auto sm = Create<Description<Table, ext::SM2::Data<Tag>>>(Tag{3});
  static_cast<void>(sm);
}
