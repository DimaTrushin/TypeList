// 04-parallel — таблица регионов: parallel / region, region<i>().
//
// Диаграмма Features = Sound || Light:
//
//   Sound:  *Off --Toggle--> On --Finish--> !Done
//   Light:  *Off --Toggle--> Dim --Finish--> !Done
//
// Событие идёт в каждый регион по порядку таблицы.
// process() == true, если хоть один регион сработал.
// isComplete() — когда все регионы в final (!state).
//
// Шаги:
//   1) start: оба Off; region<0>/region<1> / region<Sound>
//   2) Toggle: Sound Off->On, Light Off->Dim
//   3) Finish: оба -> Done; isComplete()
//   4) Toggle после complete: false (финал не реагирует)
//   5) reset

#include "Lists/SM2/Parallel.h"

#include <iostream>

using ext::SM2::Create;
using ext::SM2::StateMachine;
using ext::SM2::event;
using ext::SM2::parallel;
using ext::SM2::region;
using ext::SM2::state;
using ext::SM2::transition;

namespace {

struct Off {};
struct On {};
struct Dim {};
struct Done {};

struct Toggle {};
struct Finish {};

struct SoundTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Toggle> == state<On>,
                      state<On> + event<Toggle> == state<Off>,
                      state<On> + event<Finish> == !state<Done>);
  }
};

struct LightTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Toggle> == state<Dim>,
                      state<Dim> + event<Toggle> == state<Off>,
                      state<Dim> + event<Finish> == !state<Done>);
  }
};

using Sound = StateMachine<SoundTable>;
using Light = StateMachine<LightTable>;

struct Features {
  constexpr auto operator()() const noexcept {
    return parallel(region<Sound>, region<Light>);
  }
};

using PM = StateMachine<Features>;

} // namespace

int main() {
  std::cout << "=== 04-parallel ===\n";

  auto sm = Create<PM>();

  std::cout << "1) start\n";
  sm.start();
  std::cout << "   region<0> Off=" << sm.region<0>().isAt<Off>()
            << " region<1> Off=" << sm.region<1>().isAt<Off>() << '\n';
  std::cout << "   region<Sound> Off="
            << sm.region<Sound>().isAt<Off>() << '\n';

  std::cout << "2) Toggle\n";
  const bool toggled = sm.process(Toggle{});
  std::cout << "   process=" << toggled
            << " On=" << sm.isAt<On>()
            << " Dim=" << sm.isAt<Dim>()
            << " complete=" << sm.isComplete() << '\n';

  std::cout << "3) Finish (оба в final Done)\n";
  (void)sm.process(Finish{});
  std::cout << "   complete=" << sm.isComplete()
            << " Done=" << sm.isAt<Done>()
            << " region<0> complete="
            << sm.region<0>().isComplete() << '\n';

  std::cout << "4) Toggle after complete\n";
  std::cout << "   process=" << sm.process(Toggle{}) << '\n';

  std::cout << "5) reset\n";
  sm.reset();
  std::cout << "   isStarted=" << sm.isStarted() << '\n';
}
