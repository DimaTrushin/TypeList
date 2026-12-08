#pragma once

#include "Builtins.h"
#include "TypeName.h"

#include <iostream>
#include <utility>

namespace ext {
namespace SM {
namespace Logger {
//--------------------------------------------------------------------------------
// Tag, isLogger
//--------------------------------------------------------------------------------

// A logger is a default constructible State Machine option derived from Tag.
// For each notice below the machine calls on(notice) of the logger if the
// logger has a matching overload, static or not; other notices cost nothing.
struct Tag {};

template<class T>
constexpr bool isLogger = EXT_IS_BASE_OF(Tag, T);
//--------------------------------------------------------------------------------
// None, isOn
//--------------------------------------------------------------------------------

// The default logger: nothing of the logging is instantiated for it.
struct None : Tag {};

template<class Log>
constexpr bool isOn = !EXT_IS_SAME(Log, None);
//--------------------------------------------------------------------------------
// Notices
//--------------------------------------------------------------------------------

// The constructor from the internal data Args (forwarding references as
// deduced); no Args for the default constructor.
template<class... Args>
struct Construct {};

// The special members and the conversions from a machine with another logger.
enum class Lifetime {
  Copy,
  Move,
  CopyFromOtherLogger,
  MoveFromOtherLogger,
  CopyAssign,
  MoveAssign,
  Destroy
};

template<class State>
struct Start {
  const State& state;
};

template<class Event>
struct Process {
  const Event& event;
};

struct Reset {};

// An edge is tried; Event is void for an anonymous edge.
template<class Source, class Event, class Target>
struct Try {};

enum class Guard { Rejected, Passed };

struct Action {};

template<class State>
struct Exit {
  const State& state;
};

template<class State>
struct Enter {
  const State& state;
};

// start(), reset(), assignment and destruction move to Target without an edge.
template<class Source, class Target>
struct Force {};

// Call sites guard it by isOn<Log>, so that None instantiates nothing. The
// notice is passed as an rvalue: on(N), on(const N&) and on(N&&) match.
template<class Log, class Notice>
void notify(Notice&& notice) {
  if constexpr (requires(Log log, Notice&& n) {
                  log.on(std::forward<Notice>(n));
                })
    Log{}.on(std::forward<Notice>(notice));
}
//--------------------------------------------------------------------------------
// Cout
//--------------------------------------------------------------------------------

// Prints the notices, the steps of a transition indented.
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
    std::cout << "  Try: " << TypeName::brief<Source>() << " -> "
              << TypeName::brief<Target>() << '\n';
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

  template<class State>
  static void on(Enter<State>) {
    std::cout << "    Entering: " << TypeName::brief<State>() << '\n';
  }

  template<class Source, class Target>
  static void on(Force<Source, Target>) {
    std::cout << "  Force: " << TypeName::brief<Source>() << " -> "
              << TypeName::brief<Target>() << '\n';
  }
};
} // namespace Logger
} // namespace SM
} // namespace ext
