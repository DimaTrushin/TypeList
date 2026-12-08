#pragma once

#include "Builtins.h"

#include <utility>

namespace ext {
namespace SM {
namespace Logger {
//--------------------------------------------------------------------------------
// Tag, isLogger
//--------------------------------------------------------------------------------

// A logger is a default constructible State Machine option derived from Tag.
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
} // namespace Logger
} // namespace SM
} // namespace ext
