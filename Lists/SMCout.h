#pragma once

#include "SMBack.h"
#include "SMLogger.h"
#include "TypeName.h"

#include <iostream>
#include <utility>

namespace ext {
namespace SM {
namespace Logger {
//--------------------------------------------------------------------------------
// Cout
//--------------------------------------------------------------------------------

// Prints the notices, the steps of a transition indented. Idle, the state of
// a machine that is not started, has no entry or exit and is shown as
// "(idle)", which no type name can be.
struct Cout : Tag {
  template<class... Args>
  static void on(Construct<Args...>) {
    [[maybe_unused]] const char* separator = "";
    std::cout << "SM(";
    ((std::cout << std::exchange(separator, ", ") << TypeName::brief<Args>()),
     ...);
    std::cout << ")\n";
  }

  static void on(Lifetime lifetime) {
    switch (lifetime) {
    case Lifetime::Copy:
      std::cout << "SM(const SM&)\n";
      break;
    case Lifetime::Move:
      std::cout << "SM(SM&&)\n";
      break;
    case Lifetime::CopyFromOtherLogger:
      std::cout << "SM(const SM<other logger>&)\n";
      break;
    case Lifetime::MoveFromOtherLogger:
      std::cout << "SM(SM<other logger>&&)\n";
      break;
    case Lifetime::CopyAssign:
      std::cout << "op=(const SM&)\n";
      break;
    case Lifetime::MoveAssign:
      std::cout << "op=(SM&&)\n";
      break;
    case Lifetime::Destroy:
      std::cout << "~SM()\n";
      break;
    }
  }

  template<class State>
  static void on(Start<State>) {
    std::cout << "start(" << TypeName::brief<State>() << ")\n";
  }

  template<class Event>
  static void on(Process<Event>) {
    std::cout << "process(" << TypeName::brief<Event>() << ")\n";
  }

  static void on(Reset) {
    std::cout << "reset()\n";
  }

  template<class Source, class Event, class Target>
  static void on(Try<Source, Event, Target>) {
    std::cout << "  Try: " << TypeName::brief<Source>();
    if constexpr (!EXT_IS_SAME(Event, void))
      std::cout << " + " << TypeName::brief<Event>();
    std::cout << " -> " << TypeName::brief<Target>() << '\n';
  }

  static void on(Guard guard) {
    std::cout << "    guard: "
              << (guard == Guard::Passed ? "passed" : "rejected") << '\n';
  }

  static void on(Action) {
    std::cout << "    action\n";
  }

  template<class State>
  static void on(Exit<State>) {
    std::cout << "    Exiting: " << TypeName::brief<State>() << '\n';
  }

  static void on(Exit<Back::IdleState>) {
  }

  template<class State>
  static void on(Enter<State>) {
    std::cout << "    Entering: " << TypeName::brief<State>() << '\n';
  }

  static void on(Enter<Back::IdleState>) {
  }

  template<class Source, class Target>
  static void on(Force<Source, Target>) {
    std::cout << "  Force: " << stateName<Source>() << " -> "
              << stateName<Target>() << '\n';
  }

  static void on(Force<Back::IdleState, Back::IdleState>) {
  }

private:
  template<class State>
  static constexpr auto stateName() noexcept {
    if constexpr (EXT_IS_SAME(State, Back::IdleState))
      return "(idle)";
    else
      return TypeName::brief<State>();
  }
};
} // namespace Logger
} // namespace SM
} // namespace ext
