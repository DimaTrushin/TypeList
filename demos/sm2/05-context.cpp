// 05-context — Context<>: внешние ссылки в start / process / reset.
//
// Диаграмма Player:
//
//   *Idle(open) --Play[allow] / act--> Playing
//
// Context<Device, Stats> не хранятся в объекте: каждый вызов
// start/process/reset передаёт по одной non-const lvalue-ссылке
// на каждый тип, в любом порядке. Data<Counter> — в объекте.
//
// on_exit здесь без внешнего Context. Деструктор started-машины
// зовёт тот же exit, что reset, но внешний Context не передаёт.
// TU компилируется: debug assert'ит, release пропускает этот exit.
// reset(ctx...) до уничтожения вызывает on_exit.
// Data как Context ребёнка — ниже: деструктор этот on_exit
// выполняет.
//
// Шаги:
//   1) Create с Counter; Device/Stats снаружи
//   2) start(device, stats)
//   3) process(Play{0}): guard reject
//   4) process(Play{2}): Idle -> Playing
//   5) reset(device, stats)
//   6) мини-пример: Data родителя закрывает Context ребёнка

#include "Lists/SM2/Object.h"

#include <iostream>

using ext::SM2::Context;
using ext::SM2::Create;
using ext::SM2::Data;
using ext::SM2::StateMachine;
using ext::SM2::event;
using ext::SM2::state;
using ext::SM2::transition;

namespace {

struct Idle {
  int seed = 0;
};
struct Playing {
  int score = 0;
};

struct Play {
  int stake = 0;
};

struct Device {
  int id = 0;
};

struct Stats {
  int n = 0;
};

struct Counter {
  int n = 0;
};

Idle open(const Device& device) {
  std::cout << "  open device=" << device.id << '\n';
  return Idle{device.id};
}

void enter_idle(Idle& s, Device& device, const Stats& stats) {
  std::cout << "  enter Idle seed=" << s.seed
            << " device=" << device.id
            << " stats=" << stats.n << '\n';
}

bool allow(const Idle&, const Play& e, const Device& device,
           Counter& counter) {
  std::cout << "  guard stake=" << e.stake
            << " device=" << device.id
            << " counter=" << counter.n << '\n';
  return e.stake > 0;
}

void act(Idle&, const Play& e, Device& device, Stats& stats,
         Counter& counter) {
  std::cout << "  act stake=" << e.stake << '\n';
  stats.n += device.id;
  ++counter.n;
}

Playing make_playing(const Idle& s, const Play& e,
                     const Device& device) {
  std::cout << "  make Playing device=" << device.id << '\n';
  return Playing{s.seed + e.stake};
}

void leave_idle(const Idle&) {
  std::cout << "  exit Idle\n";
}

void enter_playing(Playing& s, const Device& device) {
  std::cout << "  enter Playing score=" << s.score
            << " device=" << device.id << '\n';
}

void leave_playing(const Playing&) {
  std::cout << "  exit Playing\n";
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<Idle>(open) + event<Play>[allow] / act ==
            state<Playing>(make_playing),
        state<Idle> <<= enter_idle,
        state<Idle> >>= leave_idle,
        state<Playing> <<= enter_playing,
        state<Playing> >>= leave_playing);
  }
};

using Player =
    StateMachine<Table, Context<Device, Stats>, Data<Counter>>;
//------------------------------------------------------------------------------
// Data as context: Data родителя = Context ребёнка на destroy
//------------------------------------------------------------------------------

struct Kid {};

void kid_bye(Kid&, Device& device) {
  std::cout << "  kid_bye device=" << device.id << '\n';
  ++device.id;
}

struct KidTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Kid>, state<Kid> >>= kid_bye);
  }
};

struct KidExit : StateMachine<KidTable, Context<Device>> {};

struct MomTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<KidExit>);
  }
};

using MomExit = StateMachine<MomTable, Data<Device>>;

} // namespace

int main() {
  std::cout << "=== 05-context ===\n";

  Device device{4};
  Stats stats{};
  auto sm = Create<Player>(Counter{7});
  std::cout << "1) data Counter=" << sm.data<Counter>().n << '\n';

  std::cout << "2) start(stats, device) — порядок любой\n";
  sm.start(stats, device);

  device.id = 9;
  std::cout << "3) process Play{0} (guard fail)\n";
  const bool rejected = sm.process(Play{0}, device, stats);
  std::cout << "   process=" << rejected
            << " still Idle=" << sm.isAt<Idle>() << '\n';

  std::cout << "4) process Play{2}\n";
  const bool ok = sm.process(Play{2}, stats, device);
  std::cout << "   process=" << ok
            << " Playing=" << sm.isAt<Playing>()
            << " stats.n=" << stats.n
            << " counter=" << sm.data<Counter>().n << '\n';
  if (const Playing* p = sm.stateIf<Playing>())
    std::cout << "   score=" << p->score << '\n';

  std::cout << "5) reset(device, stats)\n";
  sm.reset(device, stats);
  std::cout << "   isStarted=" << sm.isStarted() << '\n';

  std::cout << "6) Data as context: destroy MomExit\n";
  {
    auto mom = Create<MomExit>(Device{2});
    mom.start();
  }
  std::cout << "   (kid_bye видел Data родителя как Context)\n";
}
