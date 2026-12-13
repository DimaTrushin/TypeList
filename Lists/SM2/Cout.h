#pragma once

#include "../TypeName.h"
#include "Logger.h"

#include <iostream>
#include <utility>

namespace ext {
namespace SM2 {
namespace Logger {
//------------------------------------------------------------------------------
// Cout
//------------------------------------------------------------------------------

// How Cout names the types: without namespaces, or in full.
enum class TypeNames { Brief, Full };

// A level is named by its description, "Door()" or "Door::process(Push)";
// Idle is "(idle)", which no type name can be.
template<TypeNames typeNames>
struct CoutLogger : Tag {
  template<class Level, class... Args>
  static void on(Construct<Level, Args...> notice) {
    indent(notice.depth);
    [[maybe_unused]] const char* separator = "";
    std::cout << nameOf<Level>() << '(';
    ((std::cout << std::exchange(separator, ", ") << nameOf<Args>()), ...);
    std::cout << ")\n";
  }

  template<class Level>
  static void on(Lifetime<Level> lifetime) {
    indent(lifetime.depth);
    constexpr auto level = nameOf<Level>();
    switch (lifetime.member) {
    case Special::Copy:
      std::cout << level << "(const " << level << "&)\n";
      break;
    case Special::Move:
      std::cout << level << '(' << level << "&&)\n";
      break;
    case Special::CopyFromOtherLogger:
      std::cout << level << "(const " << level << "<other logger>&)\n";
      break;
    case Special::MoveFromOtherLogger:
      std::cout << level << '(' << level << "<other logger>&&)\n";
      break;
    case Special::CopyAssign:
      std::cout << "op=(const " << level << "&)\n";
      break;
    case Special::MoveAssign:
      std::cout << "op=(" << level << "&&)\n";
      break;
    case Special::Destroy:
      std::cout << '~' << level << "()\n";
      break;
    }
  }

  template<class Level>
  static void on(Start<Level> notice) {
    indent(notice.depth);
    std::cout << nameOf<Level>() << "::start()\n";
  }

  template<class Level, class Event>
  static void on(const Process<Level, Event>& notice) {
    indent(notice.depth);
    std::cout << nameOf<Level>() << "::process(" << nameOf<Event>() << ")\n";
  }

  template<class Level>
  static void on(Reset<Level> notice) {
    indent(notice.depth);
    std::cout << nameOf<Level>() << "::reset()\n";
  }

  template<class Level, class Source, class Event, class Target>
  static void on(Try<Level, Source, Event, Target> notice) {
    indent(notice.depth);
    std::cout << "  Try: " << nameOf<Source>();
    if constexpr (!EXT_IS_SAME(Event, void))
      std::cout << " + " << nameOf<Event>();
    if constexpr (EXT_IS_SAME(Target, void))
      std::cout << " (internal)\n";
    else
      std::cout << " -> " << nameOf<Target>() << '\n';
  }

  template<class Level>
  static void on(Guard<Level> guard) {
    indent(guard.depth);
    std::cout << "    guard: "
              << (guard.result == GuardResult::Passed ? "passed" : "rejected")
              << '\n';
  }

  template<class Level>
  static void on(Action<Level> notice) {
    indent(notice.depth);
    std::cout << "    action\n";
  }

  template<class Level, class State>
  static void on(const Exit<Level, State>& notice) {
    indent(notice.depth);
    std::cout << "    Exiting: " << nameOf<State>() << '\n';
  }

  template<class Level, class State>
  static void on(const Enter<Level, State>& notice) {
    indent(notice.depth);
    std::cout << "    Entering: " << nameOf<State>() << '\n';
  }

  template<class Level, class Source, class Target>
  static void on(Force<Level, Source, Target> notice) {
    indent(notice.depth);
    std::cout << "  Force: " << nameOf<Source>() << " -> " << nameOf<Target>()
              << '\n';
  }

private:
  static void indent(unsigned int depth) {
    while (depth != 0) {
      std::cout << "  ";
      --depth;
    }
  }

  template<class T>
  static constexpr auto nameOf() noexcept {
    if constexpr (EXT_IS_SAME(T, Idle))
      return "(idle)";
    else if constexpr (typeNames == TypeNames::Brief)
      return TypeName::brief<T>();
    else
      return TypeName::full<T>();
  }
};

using Cout = CoutLogger<TypeNames::Brief>;
using CoutFull = CoutLogger<TypeNames::Full>;
} // namespace Logger
} // namespace SM2
} // namespace ext
