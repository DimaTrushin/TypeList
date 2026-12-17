#include "Lists/SM2/Cout.h"
#include "Lists/SM2/Object.h"
#include "Lists/SM2/Parallel.h"

#include <gtest/gtest.h>

#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using ext::SM2::Create;
using ext::SM2::event;
using ext::SM2::parallel;
using ext::SM2::region;
using ext::SM2::state;
using ext::SM2::transition;

namespace Logger = ext::SM2::Logger;

namespace {

template<class Table, class... Options>
using Description = ext::SM2::StateMachine<Table, Options...>;

using Log = std::vector<std::string>;

Log g_log;

void note(std::string entry) {
  g_log.push_back(std::move(entry));
}

Log take() {
  Log out;
  out.swap(g_log);
  return out;
}

template<int n>
struct S {
  int value = 0;
};

template<int n>
struct E {
  int payload = 0;
};

using S1 = S<1>;
using S2 = S<2>;
using S3 = S<3>;
using E1 = E<1>;
using E2 = E<2>;

template<class T>
struct NameOf;

template<int n>
struct NameOf<S<n>> {
  static std::string get() {
    return "S" + std::to_string(n);
  }
};

template<int n>
struct NameOf<E<n>> {
  static std::string get() {
    return "E" + std::to_string(n);
  }
};

template<>
struct NameOf<Logger::Idle> {
  static std::string get() {
    return "idle";
  }
};

template<>
struct NameOf<void> {
  static std::string get() {
    return "-";
  }
};

template<class T>
std::string name() {
  return NameOf<T>::get();
}

template<class St>
void enter(St&) {
  note("enter " + name<St>());
}

template<class St>
void leave(St&) {
  note("exit " + name<St>());
}

template<class St>
bool fail(St&) {
  note("fail " + name<St>());
  return false;
}

template<class St>
void stay(St&) {
  note("stay " + name<St>());
}

struct PingTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>,
                      state<S2> + event<E1> == state<S1>,
                      state<S1> <<= enter<S1>, state<S2> <<= enter<S2>,
                      state<S1> >>= leave<S1>, state<S2> >>= leave<S2>);
  }
};

struct Ping : Description<PingTable> {};
//------------------------------------------------------------------------------
// None
//------------------------------------------------------------------------------

// A logger without hooks.
struct QuietLogger : Logger::Tag {};

static_assert(Logger::isLogger<QuietLogger>);
static_assert(Logger::isLogger<Logger::None>);
static_assert(!Logger::isLogger<int>);
static_assert(!Logger::isOn<Logger::None>);
static_assert(Logger::isOn<QuietLogger>);

static_assert(std::is_same_v<ext::SM2::Object<Ping>::Log, Logger::None>);
static_assert(
    std::is_same_v<ext::SM2::Object<Ping, QuietLogger>::Log, QuietLogger>);

// Without a logger, and with an empty one, the object is the node and the
// flag.
static_assert(sizeof(ext::SM2::Object<Ping>) ==
              sizeof(ext::SM2::Object<Ping, Logger::None>));
static_assert(sizeof(ext::SM2::Object<Ping>) ==
              sizeof(ext::SM2::Object<Ping, QuietLogger>));

TEST(SM2Logger, LoggerWithoutHooksChangesNothing) {
  g_log.clear();
  auto sm = Create<Ping, QuietLogger>();
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<S2>());
  sm.reset();
  EXPECT_EQ(take(), (Log{"enter S1", "exit S1", "enter S2", "exit S2"}));
}
//------------------------------------------------------------------------------
// Hooks
//------------------------------------------------------------------------------

// Hooks of some notices only: the others are skipped.
struct StepLogger : Logger::Tag {
  template<class Level, int n>
  void on(Logger::Enter<Level, S<n>> notice) const {
    note("log enter " + name<S<n>>() + "=" +
         std::to_string(notice.state.value));
  }
  template<class Level, int n>
  static void on(Logger::Exit<Level, S<n>>) {
    note("log exit " + name<S<n>>());
  }
  template<class Level>
  static void on(Logger::Guard<Level> guard) {
    note(guard.result == Logger::GuardResult::Passed ? "log pass"
                                                     : "log reject");
  }
};

// Assignments exit no state. other holds S2, so its destructor does.
TEST(SM2Logger, CallsOnlyTheHooksOfTheLogger) {
  g_log.clear();
  {
    auto sm = Create<Ping, StepLogger>();
    sm.start();
    EXPECT_TRUE(sm.process(E1{}));
    auto other = Create<Ping, StepLogger>();
    other = std::move(sm);
  }
  EXPECT_EQ(take(), (Log{"log enter S1=0", "enter S1", "log pass",
                         "log exit S1", "exit S1", "log enter S2=0", "enter S2",
                         "log exit S2", "exit S2"}));
}

// The notices refer to the states in the machine and to the event given.
struct AddressLogger : Logger::Tag {
  template<class Level>
  void on(const Logger::Enter<Level, S1>& notice) {
    entered = &notice.state;
  }
  template<class Level>
  void on(const Logger::Process<Level, E1>& notice) {
    processed = &notice.event;
  }

  const S1* entered = nullptr;
  const E1* processed = nullptr;
};

TEST(SM2Logger, NoticesReferToTheStateAndTheEvent) {
  auto sm = Create<Ping, AddressLogger>();
  sm.start();
  EXPECT_EQ(sm.logger().entered, sm.stateIf<S1>());
  const E1 e{7};
  EXPECT_TRUE(sm.process(e));
  EXPECT_EQ(sm.logger().processed, &e);
  take();
}
//------------------------------------------------------------------------------
// A logger with state
//------------------------------------------------------------------------------

struct GuardedTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[fail<S1>] == state<S2>,
                      state<S1> + event<E1> / stay<S1>,
                      state<S1> + event<E2> == state<S2>,
                      state<S2> == state<S3>);
  }
};

struct Guarded : Description<GuardedTable> {};

// Keeps a line per notice. A notice of another level or depth is marked.
struct Recorder : Logger::Tag {
  template<class Level>
  void add(std::string line, unsigned int depth) {
    if (!std::is_same_v<Level, Guarded> || depth != 0)
      line += " (other level)";
    lines.push_back(std::move(line));
  }

  template<class Level, class... Args>
  void on(Logger::Construct<Level, Args...> notice) {
    add<Level>("construct " + std::to_string(sizeof...(Args)), notice.depth);
  }
  template<class Level>
  void on(Logger::Lifetime<Level> notice) {
    const char* const names[] = {"copy",       "move",        "copy other",
                                 "move other", "copy assign", "move assign",
                                 "destroy"};
    if (notice.member == Logger::Special::Destroy)
      note("recorder destroyed");
    add<Level>(names[int(notice.member)], notice.depth);
  }
  template<class Level>
  void on(Logger::Start<Level> notice) {
    add<Level>("start", notice.depth);
  }
  template<class Level, class Event>
  void on(Logger::Process<Level, Event> notice) {
    add<Level>("process " + name<Event>() + " " +
                   std::to_string(notice.event.payload),
               notice.depth);
  }
  template<class Level>
  void on(Logger::Reset<Level> notice) {
    add<Level>("reset", notice.depth);
  }
  template<class Level, class Source, class Event, class Target>
  void on(Logger::Try<Level, Source, Event, Target> notice) {
    add<Level>("try " + name<Source>() + " " + name<Event>() + " " +
                   name<Target>(),
               notice.depth);
  }
  template<class Level>
  void on(Logger::Guard<Level> notice) {
    add<Level>(notice.result == Logger::GuardResult::Passed ? "passed"
                                                            : "rejected",
               notice.depth);
  }
  template<class Level>
  void on(Logger::Action<Level> notice) {
    add<Level>("action", notice.depth);
  }
  template<class Level, class State>
  void on(Logger::Exit<Level, State> notice) {
    add<Level>("exit " + name<State>(), notice.depth);
  }
  template<class Level, class State>
  void on(Logger::Enter<Level, State> notice) {
    add<Level>("enter " + name<State>(), notice.depth);
  }
  template<class Level, class Source, class Target>
  void on(Logger::Force<Level, Source, Target> notice) {
    add<Level>("force " + name<Source>() + " " + name<Target>(), notice.depth);
  }

  Log lines;
};

TEST(SM2Logger, LoggerWithStateGetsEveryNotice) {
  g_log.clear();
  auto sm = Create<Guarded, Recorder>();
  sm.start();
  EXPECT_TRUE(sm.process(E1{4}));
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_TRUE(sm.isAt<S3>());
  sm.reset();
  sm.reset();
  sm.start();
  EXPECT_EQ(
      sm.logger().lines,
      (Log{"construct 0",  "start",        "force idle S1", "enter S1",
           "process E1 4", "try S1 E1 S2", "rejected",      "try S1 E1 -",
           "passed",       "action",       "process E2 0",  "try S1 E2 S2",
           "passed",       "exit S1",      "action",        "enter S2",
           "try S2 - S3",  "passed",       "exit S2",       "action",
           "enter S3",     "reset",        "force S3 idle", "exit S3",
           "reset",        "start",        "force idle S1", "enter S1"}));
  EXPECT_EQ(take(), (Log{"fail S1", "stay S1"}));
}

struct ProcessOnly : Logger::Tag {
  template<class Level, class Event>
  static void on(const Logger::Process<Level, Event>& notice) {
    note("log process " + name<Event>() + " " +
         std::to_string(notice.event.payload));
  }
};

struct ExitOnly : Logger::Tag {
  template<class Level, class State>
  static void on(Logger::Exit<Level, State>) {
    note("log exit " + name<State>());
  }
};

struct ForceOnly : Logger::Tag {
  template<class Level, class Source, class Target>
  static void on(Logger::Force<Level, Source, Target>) {
    note("log force " + name<Source>() + " " + name<Target>());
  }
};

// The node gets the logging only for a logger with a hook for one of its
// notices.
static_assert(!ext::SM2::detail::isLoggedBy<Guarded, QuietLogger>);
static_assert(ext::SM2::detail::isLoggedBy<Guarded, ProcessOnly>);
static_assert(ext::SM2::detail::isLoggedBy<Guarded, ExitOnly>);
static_assert(ext::SM2::detail::isLoggedBy<Guarded, ForceOnly>);

// A hook alone gets its notices: Exit also of the states without on_exit.
TEST(SM2Logger, EachKindOfHookAlone) {
  g_log.clear();
  auto processOnly = Create<Guarded, ProcessOnly>();
  processOnly.start();
  EXPECT_TRUE(processOnly.process(E1{3}));
  EXPECT_EQ(take(), (Log{"log process E1 3", "fail S1", "stay S1"}));
  auto exitOnly = Create<Guarded, ExitOnly>();
  exitOnly.start();
  EXPECT_TRUE(exitOnly.process(E2{}));
  exitOnly.reset();
  EXPECT_EQ(take(), (Log{"log exit S1", "log exit S2", "log exit S3"}));
  auto forceOnly = Create<Guarded, ForceOnly>();
  forceOnly.start();
  forceOnly.reset();
  forceOnly.reset();
  EXPECT_EQ(take(), (Log{"log force idle S1", "log force S1 idle"}));
}

TEST(SM2Logger, StartOfARunningMachineForcesTheInitialState) {
  auto sm = Create<Guarded, Recorder>();
  sm.start();
  EXPECT_TRUE(sm.process(E2{}));
  sm.logger().lines.clear();
  sm.start();
  EXPECT_EQ(sm.logger().lines,
            (Log{"start", "force S3 S1", "exit S3", "enter S1"}));
}

TEST(SM2Logger, ProcessOfAnIdleMachineIsNoticed) {
  auto sm = Create<Guarded, Recorder>();
  EXPECT_FALSE(sm.process(E1{2}));
  EXPECT_EQ(sm.logger().lines, (Log{"construct 0", "process E1 2"}));
}

// The copy and the assignment of an object copy its logger, which then gets
// the notice.
TEST(SM2Logger, CopiesAndMovesCarryTheLogger) {
  g_log.clear();
  {
    auto sm = Create<Guarded, Recorder>();
    auto copy = sm;
    EXPECT_EQ(copy.logger().lines, (Log{"construct 0", "copy"}));
    sm.start();
    copy = sm;
    EXPECT_TRUE(copy.isAt<S1>());
    EXPECT_EQ(copy.logger().lines, (Log{"construct 0", "start", "force idle S1",
                                        "enter S1", "copy assign"}));
    auto moved = std::move(copy);
    EXPECT_EQ(moved.logger().lines.back(), "move");
    copy = std::move(moved);
    EXPECT_EQ(copy.logger().lines.back(), "move assign");
    EXPECT_TRUE(copy.isAt<S1>());
  }
  EXPECT_EQ(take(), (Log{"recorder destroyed", "recorder destroyed",
                         "recorder destroyed"}));
}

struct Port {
  int number = 0;
};

void use_port(Port& port) {
  note("port " + std::to_string(port.number));
}

struct PortTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / use_port == state<S2>);
  }
};

struct PortMachine : Description<PortTable> {};

// The arguments as deduced for forwarding references.
struct ArgsLogger : Logger::Tag {
  template<class Level, class... Args>
  void on(Logger::Construct<Level, Args...>) {
    args = Log{(std::is_same_v<Args, Port> ? "Port" : "Port&")...};
  }

  Log args{"none"};
};

TEST(SM2Logger, ConstructGetsTheArgumentsOfCreate) {
  EXPECT_EQ((Create<PortMachine, ArgsLogger>(Port{80}).logger().args),
            (Log{"Port"}));
  Port port{81};
  EXPECT_EQ((Create<PortMachine, ArgsLogger>(port).logger().args),
            (Log{"Port&"}));
  ext::SM2::Object<PortMachine, ArgsLogger> plain;
  EXPECT_EQ(plain.logger().args, Log{});
}
//------------------------------------------------------------------------------
// Conversions
//------------------------------------------------------------------------------

template<class D, class... Params>
using Object = ext::SM2::Object<D, Params...>;

// Only explicit, between objects of one description.
static_assert(
    std::is_constructible_v<Object<Ping, QuietLogger>, Object<Ping>&>);
static_assert(!std::is_convertible_v<Object<Ping>&, Object<Ping, QuietLogger>>);
static_assert(!std::is_constructible_v<Object<Guarded, QuietLogger>,
                                       const Object<Ping>&>);
static_assert(
    std::is_nothrow_constructible_v<Object<Ping, QuietLogger>, Object<Ping>&&>);

// Keeps the special members told.
struct LifetimeLogger : Logger::Tag {
  template<class Level>
  void on(Logger::Lifetime<Level> notice) {
    members.push_back(notice.member);
  }

  std::vector<Logger::Special> members;
};

// The new object gets a logger of its own, which is told of the conversion.
TEST(SM2Conversion, CopyAndMoveKeepTheStateAndTheData) {
  using Members = std::vector<Logger::Special>;
  auto sm = Create<PortMachine>(Port{80});
  sm.start();
  Object<PortMachine, LifetimeLogger> copy(sm);
  EXPECT_TRUE(copy.isAt<S1>());
  EXPECT_TRUE(copy.process(E1{}));
  Object<PortMachine, LifetimeLogger> moved(std::move(sm));
  EXPECT_FALSE(sm.isStarted());
  EXPECT_TRUE(moved.process(E1{}));
  EXPECT_EQ(take(), (Log{"port 80", "port 80"}));
  EXPECT_EQ(copy.logger().members,
            (Members{Logger::Special::CopyFromOtherLogger}));
  EXPECT_EQ(moved.logger().members,
            (Members{Logger::Special::MoveFromOtherLogger}));
  Object<PortMachine> back(std::move(copy));
  EXPECT_TRUE(back.isAt<S2>());
}

struct MoveOnlyState {
  std::unique_ptr<int> p;
};

struct MoveOnlyStateTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<MoveOnlyState>);
  }
};

struct MoveOnly : Description<MoveOnlyStateTable> {};

// A conversion copies only if the states and the data are copyable.
TEST(SM2Conversion, CopyNeedsCopyableStatesAndData) {
  static_assert(!std::is_constructible_v<Object<MoveOnly, QuietLogger>,
                                         const Object<MoveOnly>&>);
  auto sm = Create<MoveOnly>();
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  Object<MoveOnly, QuietLogger> moved(std::move(sm));
  EXPECT_TRUE(moved.isAt<MoveOnlyState>());
}
//------------------------------------------------------------------------------
// Cout
//------------------------------------------------------------------------------

class CoutCapture {
public:
  CoutCapture() : saved_(std::cout.rdbuf(out_.rdbuf())) {
  }
  CoutCapture(const CoutCapture&) = delete;
  CoutCapture& operator=(const CoutCapture&) = delete;
  ~CoutCapture() {
    std::cout.rdbuf(saved_);
  }

  std::string text() const {
    return out_.str();
  }

private:
  std::ostringstream out_;
  std::streambuf* saved_;
};

static_assert(Logger::isLogger<Logger::Cout>);
static_assert(Logger::isLogger<Logger::CoutFull>);

// Assignments print one line. Destruction of a started object is reset.
TEST(SM2Cout, PrintsTheNotices) {
  CoutCapture capture;
  {
    auto sm = Create<Guarded, Logger::Cout>();
    sm.start();
    sm.process(E1{});
    auto copy = sm;
    sm.process(E2{});
    copy = sm;
  }
  take();
  EXPECT_EQ(capture.text(), "Guarded()\n"
                            "Guarded::start()\n"
                            "  Force: (idle) -> S<1>\n"
                            "    Entering: S<1>\n"
                            "Guarded::process(E<1>)\n"
                            "  Try: S<1> + E<1> -> S<2>\n"
                            "    guard: rejected\n"
                            "  Try: S<1> + E<1> (internal)\n"
                            "    guard: passed\n"
                            "    action\n"
                            "Guarded(const Guarded&)\n"
                            "Guarded::process(E<2>)\n"
                            "  Try: S<1> + E<2> -> S<2>\n"
                            "    guard: passed\n"
                            "    Exiting: S<1>\n"
                            "    action\n"
                            "    Entering: S<2>\n"
                            "  Try: S<2> -> S<3>\n"
                            "    guard: passed\n"
                            "    Exiting: S<2>\n"
                            "    action\n"
                            "    Entering: S<3>\n"
                            "op=(const Guarded&)\n"
                            "Guarded::reset()\n"
                            "  Force: S<3> -> (idle)\n"
                            "    Exiting: S<3>\n"
                            "~Guarded()\n"
                            "Guarded::reset()\n"
                            "  Force: S<3> -> (idle)\n"
                            "    Exiting: S<3>\n"
                            "~Guarded()\n");
}

TEST(SM2Cout, PrintsTheMovesAndTheConversions) {
  auto quiet = Create<Ping>();
  quiet.start();
  CoutCapture capture;
  {
    Object<Ping, Logger::Cout> copy(quiet);
    Object<Ping, Logger::Cout> moved(std::move(quiet));
    auto other = std::move(moved);
    moved = std::move(other);
    EXPECT_TRUE(copy.isAt<S1>());
    EXPECT_TRUE(moved.isAt<S1>());
  }
  take();
  EXPECT_EQ(capture.text(), "Ping(const Ping<other logger>&)\n"
                            "Ping(Ping<other logger>&&)\n"
                            "Ping(Ping&&)\n"
                            "op=(Ping&&)\n"
                            "~Ping()\n"
                            "Ping::reset()\n"
                            "  Force: S<1> -> (idle)\n"
                            "    Exiting: S<1>\n"
                            "~Ping()\n"
                            "Ping::reset()\n"
                            "  Force: S<1> -> (idle)\n"
                            "    Exiting: S<1>\n"
                            "~Ping()\n");
}

TEST(SM2Cout, PrintsTheArgumentsOfCreate) {
  CoutCapture capture;
  {
    auto sm = Create<PortMachine, Logger::Cout>(Port{80});
  }
  EXPECT_EQ(capture.text(), "PortMachine(Port)\n"
                            "~PortMachine()\n");
}

struct InnerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>);
  }
};

struct Inner : Description<InnerTable> {};

struct OuterTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Inner>);
  }
};

struct Outer : Description<OuterTable> {};

TEST(SM2Cout, IndentsANestedLevel) {
  CoutCapture capture;
  {
    auto sm = Create<Outer, Logger::Cout>();
    sm.start();
  }
  EXPECT_EQ(capture.text(), "Outer()\n"
                            "Outer::start()\n"
                            "  Force: (idle) -> Inner\n"
                            "    Entering: Inner\n"
                            "  Inner::start()\n"
                            "    Force: (idle) -> S<1>\n"
                            "      Entering: S<1>\n"
                            "Outer::reset()\n"
                            "  Force: Inner -> (idle)\n"
                            "    Exiting: Inner\n"
                            "      Exiting: S<1>\n"
                            "~Outer()\n");
}

struct SpotOff {};
struct SpotOn {};
struct SpotToggle {};

void spotOn(SpotOff&) {
}

struct SpotTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<SpotOff> + event<SpotToggle> == state<SpotOn>,
                      state<SpotOff> <<= spotOn);
  }
};

struct Spot : Description<SpotTable> {};

struct TwinSpotsTable {
  constexpr auto operator()() const noexcept {
    return parallel(region<Spot>, region<Spot>);
  }
};

struct TwinSpots : Description<TwinSpotsTable> {};

TEST(SM2Cout, RegionIndexSuffix) {
  CoutCapture capture;
  {
    auto sm = Create<TwinSpots, Logger::Cout>();
    sm.start();
  }
  // No Start notice on the table (no initial state); regions do. start
  // resets every region, then enters (decision 77). Destroying a started
  // table is that reset (decision 76). #<index> is 0-based (Р2).
  EXPECT_EQ(capture.text(), "TwinSpots()\n"
                            "  Spot#1::reset()\n"
                            "  Spot#0::reset()\n"
                            "  Spot#0::start()\n"
                            "    Force: (idle) -> SpotOff\n"
                            "      Entering: SpotOff\n"
                            "  Spot#1::start()\n"
                            "    Force: (idle) -> SpotOff\n"
                            "      Entering: SpotOff\n"
                            "  Spot#1::reset()\n"
                            "    Force: SpotOff -> (idle)\n"
                            "      Exiting: SpotOff\n"
                            "  Spot#0::reset()\n"
                            "    Force: SpotOff -> (idle)\n"
                            "      Exiting: SpotOff\n"
                            "~TwinSpots()\n");
}

} // namespace

// Outside the anonymous namespace, which the full names would show.
namespace door {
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
} // namespace door

namespace {
TEST(SM2Cout, PrintsARunWithNamespacedTypes) {
  CoutCapture capture;
  {
    auto sm = Create<door::Door, Logger::Cout>();
    sm.start();
    sm.process(door::Push{});
    sm.process(door::Lock{});
    sm.start();
    sm.reset();
  }
  EXPECT_EQ(capture.text(), "Door()\n"
                            "Door::start()\n"
                            "  Force: (idle) -> Closed\n"
                            "    Entering: Closed\n"
                            "Door::process(Push)\n"
                            "  Try: Closed + Push -> Opened\n"
                            "    guard: passed\n"
                            "    Exiting: Closed\n"
                            "    action\n"
                            "    Entering: Opened\n"
                            "  Try: Opened -> Closed\n"
                            "    guard: passed\n"
                            "    Exiting: Opened\n"
                            "    action\n"
                            "    Entering: Closed\n"
                            "Door::process(Lock)\n"
                            "  Try: Closed + Lock -> Locked\n"
                            "    guard: passed\n"
                            "    Exiting: Closed\n"
                            "    action\n"
                            "    Entering: Locked\n"
                            "Door::start()\n"
                            "  Force: Locked -> Closed\n"
                            "    Exiting: Locked\n"
                            "    Entering: Closed\n"
                            "Door::reset()\n"
                            "  Force: Closed -> (idle)\n"
                            "    Exiting: Closed\n"
                            "~Door()\n");
}

TEST(SM2Cout, CoutFullPrintsTheFullNames) {
  CoutCapture capture;
  {
    auto sm = Create<door::Door, Logger::CoutFull>();
    sm.start();
    sm.process(door::Lock{});
  }
  EXPECT_EQ(capture.text(), "door::Door()\n"
                            "door::Door::start()\n"
                            "  Force: (idle) -> door::Closed\n"
                            "    Entering: door::Closed\n"
                            "door::Door::process(door::Lock)\n"
                            "  Try: door::Closed + door::Lock -> door::Locked\n"
                            "    guard: passed\n"
                            "    Exiting: door::Closed\n"
                            "    action\n"
                            "    Entering: door::Locked\n"
                            "door::Door::reset()\n"
                            "  Force: door::Locked -> (idle)\n"
                            "    Exiting: door::Locked\n"
                            "~door::Door()\n");
}
} // namespace
