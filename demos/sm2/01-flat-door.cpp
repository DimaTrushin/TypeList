// 01-flat-door — плоская дверь: Create, start / process / reset, Cout.
//
// Диаграмма (анонимный переход Opened -> Closed срабатывает сразу):
//
//   *Closed --Push--> Opened == Closed
//      |
//     Lock
//      v
//   Locked
//
// Шаги, которые увидите в Cout:
//   1) Door()                 — объект Idle
//   2) start()                — Force Idle -> Closed
//   3) process(Push)          — Closed -> Opened, затем Opened -> Closed
//   4) process(Lock)          — Closed -> Locked
//   5) start() снова          — Force Locked -> Closed (рестарт)
//   6) reset()                — Force Closed -> Idle
//   7) ~Door()                — деструктор (Idle: без on_exit)

#include "Lists/SM2/Cout.h"
#include "Lists/SM2/Object.h"

#include <iostream>

using ext::SM2::Create;
using ext::SM2::event;
using ext::SM2::state;
using ext::SM2::transition;
namespace Logger = ext::SM2::Logger;

namespace {

struct Closed {};
struct Opened {};
struct Locked {};

struct Push {};
struct Lock {};

struct DoorTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Closed> + event<Push> == state<Opened>,
                      state<Opened> == state<Closed>,
                      state<Closed> + event<Lock> == state<Locked>);
  }
};

struct Door : ext::SM2::StateMachine<DoorTable> {};

} // namespace

int main() {
  std::cout << "=== 01-flat-door ===\n";

  auto door = Create<Door, Logger::Cout>();

  std::cout << "-- start\n";
  door.start();
  std::cout << "isStarted=" << door.isStarted()
            << " isAt<Closed>=" << door.isAt<Closed>() << '\n';

  std::cout << "-- Push (Opened, then anonymous back to Closed)\n";
  (void)door.process(Push{});
  std::cout << "isAt<Closed>=" << door.isAt<Closed>() << '\n';

  std::cout << "-- Lock\n";
  (void)door.process(Lock{});
  std::cout << "isAt<Locked>=" << door.isAt<Locked>() << '\n';

  std::cout << "-- start again (re-enter initial)\n";
  door.start();
  std::cout << "isAt<Closed>=" << door.isAt<Closed>() << '\n';

  std::cout << "-- reset\n";
  door.reset();
  std::cout << "isStarted=" << door.isStarted() << '\n';
}
