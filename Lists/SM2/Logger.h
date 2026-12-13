#pragma once

#include "../Builtins.h"
#include "Core.h"

namespace ext {
namespace SM2 {
namespace Logger {
//------------------------------------------------------------------------------
// Tag, isLogger, None, isOn
//------------------------------------------------------------------------------

// A logger is a default constructible parameter of an object derived from
// Tag: SM2::Create<D, Log>. The object holds it; its hooks are the members
// on(N), on(const N&) or on(N&&) for the notices N that it wants, static or
// not; the other notices are skipped.
struct Tag {};

template<class T>
constexpr bool isLogger = EXT_IS_BASE_OF(Tag, T);

// The default logger: nothing of the logging is instantiated for it.
struct None : Tag {};

template<class Log>
constexpr bool isOn = !EXT_IS_SAME(Log, None);
//------------------------------------------------------------------------------
// Notices
//------------------------------------------------------------------------------
// The first parameter of a notice is its level: the description of the
// machine whose node or object sends it. depth is the distance of that node
// from the root, 0 at the root. region is the index in the parent region
// table, -1 outside regions (Р2). The references in a notice live only
// during the call of the hook: a logger that keeps a state or an event
// copies it.

// The state of a level that holds none, in Force.
struct Idle {};

// The constructor of the object from the explicit values Args (forwarding
// references as deduced); no Args for the default constructor.
template<class Level, class... Args>
struct Construct {
  unsigned int depth;
  int region;
};

// The special members and the conversions from an object with other
// parameters.
enum class Special {
  Copy,
  Move,
  CopyFromOtherLogger,
  MoveFromOtherLogger,
  CopyAssign,
  MoveAssign,
  Destroy
};

template<class Level>
struct Lifetime {
  Special member;
  unsigned int depth;
  int region;
};

template<class Level>
struct Start {
  unsigned int depth;
  int region;
};

template<class Level, class Event>
struct Process {
  const Event& event;
  unsigned int depth;
  int region;
};

template<class Level>
struct Reset {
  unsigned int depth;
  int region;
};

// An edge is tried; Event is void for an anonymous edge, Target is void for
// an internal edge.
template<class Level, class Source, class Event, class Target>
struct Try {
  unsigned int depth;
  int region;
};

enum class GuardResult { Rejected, Passed };

template<class Level>
struct Guard {
  GuardResult result;
  unsigned int depth;
  int region;
};

template<class Level>
struct Action {
  unsigned int depth;
  int region;
};

// What a notice shows of a state: the state, or the StateRef of a composite
// state.
template<class State>
struct View_t {
  using type = State;
};

template<class State>
  requires detail::isDescription<State>
struct View_t<State> {
  using type = StateRef<State>;
};

template<class State>
using ViewOf = typename View_t<State>::type;

template<class Level, class State>
struct Exit {
  const ViewOf<State>& state;
  unsigned int depth;
  int region;
};

template<class Level, class State>
struct Enter {
  const ViewOf<State>& state;
  unsigned int depth;
  int region;
};

// start() and reset() move from Source to Target without an edge.
template<class Level, class Source, class Target>
struct Force {
  unsigned int depth;
  int region;
};

// An rvalue notice: on(N), on(const N&) and on(N&&) all match.
template<class Log, class Notice>
constexpr bool hasHook = requires(Log& log, Notice&& notice) {
  log.on(static_cast<Notice&&>(notice));
};

template<class Log, class Notice>
constexpr bool isNothrowNotice =
    !hasHook<Log, Notice> || requires(Log& log, Notice&& notice) {
      { log.on(static_cast<Notice&&>(notice)) } noexcept;
    };

template<class Log, class Notice>
void notify(Log& log, Notice&& notice) noexcept(isNothrowNotice<Log, Notice>) {
  if constexpr (hasHook<Log, Notice>)
    log.on(static_cast<Notice&&>(notice));
}
} // namespace Logger

namespace detail {
//------------------------------------------------------------------------------
// Logging
//------------------------------------------------------------------------------

// Nodes keep nothing of it; a node whose notices the logger has no hook
// for gets no Logging at all.
template<class L>
struct Logging {
  using Log = L;

  Log& log;
  unsigned int depth;
  int region;
};

// Builds the notice only if the logger has a hook for it.
template<class Notice, class Log, class... Fields>
void tell(Logging<Log> logging, const Fields&... fields) {
  if constexpr (Logger::hasHook<Log, Notice>)
    logging.log.on(Notice{fields..., logging.depth, logging.region});
}

template<class Log>
Logging<Log> deeper(Logging<Log> logging) noexcept {
  return {logging.log, logging.depth + 1, logging.region};
}

template<class T>
constexpr bool isLogging = false;

template<class Log>
constexpr bool isLogging<Logging<Log>> = true;

template<class... Env>
constexpr bool hasLogging = (isLogging<std::remove_cvref_t<Env>> || ...);

template<class Log, class... Rest>
Logging<Log> loggingOf(Logging<Log> logging, Rest...) noexcept {
  return logging;
}

template<class First, class... Rest>
auto loggingOf(First, Rest... rest) noexcept {
  return loggingOf(rest...);
}

template<class Log>
Logging<Log> inRegion(Logging<Log> logging, int index) noexcept {
  return {logging.log, logging.depth + 1, index};
}
} // namespace detail
} // namespace SM2
} // namespace ext
