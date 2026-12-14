// 03-nested — составной ребёнок и StateRef (без step-методов).
//
// Диаграмма:
//
//   Player:
//     *Calm --Fight--> Combat --Flee / retreat--> Walk
//
//   Combat (ребёнок, Data<Ammo>):
//     *Aim --Go--> Fire
//
// StateRef<Combat> — указатель-обёртка на узел ребёнка: isAt / stateIf /
// data / isStarted / isComplete. Нет start/process/reset — только через
// Object родителя (флаг «вызов в ходу» на корне).
//
// Шаги:
//   1) start -> Calm
//   2) Fight -> Combat, ребёнок стартует в Aim; StateRef queries
//   3) Go уходит сначала ребёнку: Aim -> Fire
//   4) Flee: action видит StateRef, выход из Combat -> Walk
//   5) reset

#include "Lists/SM2/Object.h"

#include <iostream>
#include <string>

using ext::SM2::Data;
using ext::SM2::Object;
using ext::SM2::StateMachine;
using ext::SM2::StateRef;
using ext::SM2::event;
using ext::SM2::state;
using ext::SM2::transition;

namespace {

struct Calm {};
struct Walk {};
struct Aim {};
struct Fire {};

struct Fight {};
struct Flee {};
struct Go {};

struct Ammo {
  int count = 7;
};

void load(Aim&, Ammo& ammo) {
  std::cout << "  load ammo=" << ammo.count << '\n';
}

struct CombatTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Aim> + event<Go> == state<Fire>,
                      state<Aim> <<= load);
  }
};

struct Combat : StateMachine<CombatTable, Data<Ammo>> {};

std::string where(const StateRef<Combat>& combat) {
  if (!combat.isStarted())
    return "idle";
  if (combat.isAt<Aim>())
    return "Aim";
  if (combat.isAt<Fire>())
    return "Fire";
  return "?";
}

void arm(StateRef<Combat> combat) {
  std::cout << "  arm, child=" << where(combat) << '\n';
}

void disarm(const StateRef<Combat>& combat) {
  std::cout << "  disarm, child=" << where(combat) << '\n';
}

void retreat(StateRef<Combat> combat) {
  std::cout << "  retreat from " << where(combat)
            << " ammo=" << combat.data<Ammo>().count << '\n';
}

struct PlayerTable {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<Calm> + event<Fight> == state<Combat>,
        state<Combat> + event<Flee> / retreat == state<Walk>,
        state<Combat> <<= arm,
        state<Combat> >>= disarm);
  }
};

struct Player : StateMachine<PlayerTable> {};

// Copy и move у StateRef удалены: из lvalue другую переменную не
// получить. prvalue в auto и в параметр можно (elision / const&):
// auto combat = sm.stateIf<Combat>().
void show_combat(const char* tag, const StateRef<Combat>& combat) {
  std::cout << "  [" << tag << "] started=" << combat.isStarted()
            << " complete=" << combat.isComplete()
            << " at=" << where(combat);
  if (combat.isStarted())
    std::cout << " ammo=" << combat.data<Ammo>().count;
  std::cout << '\n';
}

} // namespace

int main() {
  std::cout << "=== 03-nested ===\n";

  Object<Player> sm;

  std::cout << "1) start\n";
  sm.start();
  std::cout << "   isAt<Calm>=" << sm.isAt<Calm>() << '\n';

  std::cout << "2) Fight -> Combat\n";
  (void)sm.process(Fight{});
  show_combat("after Fight", sm.stateIf<Combat>());
  std::cout << "   stateIf<Aim>="
            << (sm.stateIf<Combat>().stateIf<Aim>() != nullptr) << '\n';

  std::cout << "3) Go (ребёнок: Aim -> Fire)\n";
  (void)sm.process(Go{});
  show_combat("after Go", sm.stateIf<Combat>());

  std::cout << "4) Flee -> Walk\n";
  (void)sm.process(Flee{});
  std::cout << "   isAt<Walk>=" << sm.isAt<Walk>()
            << " stateIf<Combat>="
            << static_cast<bool>(sm.stateIf<Combat>()) << '\n';

  std::cout << "5) reset\n";
  sm.reset();
  std::cout << "   isStarted=" << sm.isStarted() << '\n';
}
