// 02-data — Data<> и Object::data<T>() const: данные живут в объекте.
//
// Диаграмма:
//
//   *Idle --Tick / bump--> Idle   (внутренний переход)
//     |
//    Arm / arm
//     v
//   Armed --Tick / bump--> Armed
//
// Данные Counter объявлены в Data<Counter>. Действия и on_entry
// берут Counter& — библиотека подставляет ссылку на корень.
// Снаружи: sm.data<Counter>() const (только чтение).
//
// Шаги:
//   1) Create(..., Counter{10}) — явный начальный счётчик
//   2) data<Counter>().n == 10 до start
//   3) start: on_entry Idle печатает n
//   4) Tick: bump ++n (внутренний: без exit/entry)
//   5) Arm: Idle -> Armed, action arm ++n
//   6) Tick снова на Armed
//   7) const Object& тоже читает data<Counter>()

#include "Lists/SM2/Object.h"

#include <iostream>

using ext::SM2::Create;
using ext::SM2::Data;
using ext::SM2::event;
using ext::SM2::state;
using ext::SM2::transition;

namespace {

struct Idle {};
struct Armed {};

struct Tick {};
struct Arm {};

struct Counter {
  int n = 0;
};

void enter_idle(Idle&, const Counter& c) {
  std::cout << "  enter Idle, n=" << c.n << '\n';
}

void bump(Counter& c) {
  ++c.n;
  std::cout << "  bump -> n=" << c.n << '\n';
}

void arm(Idle&, const Arm&, Counter& c) {
  ++c.n;
  std::cout << "  arm -> n=" << c.n << '\n';
}

void enter_armed(Armed&, const Counter& c) {
  std::cout << "  enter Armed, n=" << c.n << '\n';
}

struct PanelTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Idle> + event<Tick> / bump,
                      state<Idle> + event<Arm> / arm == state<Armed>,
                      state<Armed> + event<Tick> / bump,
                      state<Idle> <<= enter_idle, state<Armed> <<= enter_armed);
  }
};

using Panel = ext::SM2::StateMachine<PanelTable, Data<Counter>>;

} // namespace

int main() {
  std::cout << "=== 02-data ===\n";

  auto sm = Create<Panel>(Counter{10});
  std::cout << "1) before start: n=" << sm.data<Counter>().n << '\n';

  std::cout << "2) start\n";
  sm.start();

  std::cout << "3) Tick (internal)\n";
  (void)sm.process(Tick{});
  std::cout << "   data n=" << sm.data<Counter>().n << '\n';

  std::cout << "4) Arm\n";
  (void)sm.process(Arm{});
  std::cout << "   isAt<Armed>=" << sm.isAt<Armed>()
            << " n=" << sm.data<Counter>().n << '\n';

  std::cout << "5) Tick on Armed\n";
  (void)sm.process(Tick{});

  const auto& view = sm;
  std::cout << "6) const view: n=" << view.data<Counter>().n << '\n';
}
