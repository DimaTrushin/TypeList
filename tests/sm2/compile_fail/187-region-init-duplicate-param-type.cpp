// EXPECT: fail
// EXPECT-ERROR: MUST NOT take two parameters of the same type
// region<R>(init_r) takes Score twice; both bind to the table's one Score.
#include "Lists/SM2/Parallel.h"
#include "common.h"

struct Score {
  int n = 0;
};

Score makeTwice(Score& a, Score& b) {
  return Score{a.n + b.n};
}

struct ScoredTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>);
  }
};

struct Scored : Description<ScoredTable, ext::SM2::Data<Score>> {};

struct Table {
  constexpr auto operator()() const noexcept {
    return parallel(region<Scored>(makeTwice));
  }
};

int main() {
  auto sm = Create<Description<Table, ext::SM2::Data<Score>>>(Score{7});
  static_cast<void>(sm);
}
