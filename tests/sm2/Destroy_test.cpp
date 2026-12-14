#include "Lists/SM2/Object.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using ext::SM2::Create;
using ext::SM2::event;
using ext::SM2::state;
using ext::SM2::StateRef;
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

struct S1 {};
struct S2 {};
struct E1 {};

void bye(S1&) {
  note("bye");
}

void act(S1&) {
  note("act");
}

struct DoorTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / act == state<S2>,
                      state<S1> >>= bye);
  }
};

using Door = Description<DoorTable>;

struct ThrowReset : Logger::Tag {
  template<class Level>
  void on(Logger::Reset<Level>) {
    note("log reset");
    throw std::runtime_error("reset");
  }
};

struct ThrowForceIdle : Logger::Tag {
  template<class Level, class Source, class Target>
  void on(Logger::Force<Level, Source, Target>) {
    if constexpr (std::is_same_v<Target, Logger::Idle>) {
      note("log force");
      throw std::runtime_error("force");
    }
  }
};

struct ThrowForceInitial : Logger::Tag {
  template<class Level, class Source, class Target>
  void on(Logger::Force<Level, Source, Target>) {
    if constexpr (std::is_same_v<Target, S1> &&
                  !std::is_same_v<Source, Logger::Idle>) {
      note("log force");
      throw std::runtime_error("force");
    }
  }
};

struct ThrowExit : Logger::Tag {
  template<class Level, class State>
  void on(Logger::Exit<Level, State>) {
    note("log exit");
    throw std::runtime_error("exit");
  }
};

TEST(SM2Destroy, ResetHookThrowStillExits) {
  auto sm = Create<Door, ThrowReset>();
  sm.start();
  take();
  EXPECT_THROW(sm.reset(), std::runtime_error);
  EXPECT_FALSE(sm.isStarted());
  EXPECT_EQ(take(), (Log{"log reset", "bye"}));
}

TEST(SM2Destroy, ForceHookThrowStillExits) {
  auto sm = Create<Door, ThrowForceIdle>();
  sm.start();
  take();
  EXPECT_THROW(sm.reset(), std::runtime_error);
  EXPECT_FALSE(sm.isStarted());
  EXPECT_EQ(take(), (Log{"log force", "bye"}));
}

TEST(SM2Destroy, StartForceThrowStillExits) {
  auto sm = Create<Door, ThrowForceInitial>();
  sm.start();
  take();
  EXPECT_THROW(sm.start(), std::runtime_error);
  EXPECT_FALSE(sm.isStarted());
  EXPECT_EQ(take(), (Log{"log force", "bye"}));
}

TEST(SM2Destroy, ExitHookThrowSkipsAction) {
  auto sm = Create<Door, ThrowExit>();
  sm.start();
  take();
  EXPECT_THROW(sm.process(E1{}), std::runtime_error);
  EXPECT_FALSE(sm.isStarted());
  EXPECT_EQ(take(), (Log{"log exit", "bye"}));
}

TEST(SM2Destroy, DestroySwallowsResetHook) {
  {
    auto sm = Create<Door, ThrowReset>();
    sm.start();
    take();
  }
  EXPECT_EQ(take(), (Log{"log reset", "bye"}));
}

TEST(SM2Destroy, DestroySwallowsForceHook) {
  {
    auto sm = Create<Door, ThrowForceIdle>();
    sm.start();
    take();
  }
  EXPECT_EQ(take(), (Log{"log force", "bye"}));
}

TEST(SM2Destroy, DestroySwallowsExitHook) {
  {
    auto sm = Create<Door, ThrowExit>();
    sm.start();
    take();
  }
  EXPECT_EQ(take(), (Log{"log exit", "bye"}));
}

struct In {};

void leaveIn(In&) {
  note("leave in");
}

struct InTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<In>, state<In> >>= leaveIn);
  }
};

struct InMachine : Description<InTable> {};

void leaveOut(const StateRef<InMachine>&) {
  note("leave out");
}

struct OutTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<InMachine>, state<InMachine> >>= leaveOut);
  }
};

using Out = Description<OutTable>;

struct ThrowOutExit : Logger::Tag {
  template<class Level, class State>
  void on(Logger::Exit<Level, State>) {
    if constexpr (std::is_same_v<Level, Out>) {
      note("log exit");
      throw std::runtime_error("exit");
    }
  }
};

TEST(SM2Destroy, ExitHookThrowStillExitsChild) {
  auto sm = Create<Out, ThrowOutExit>();
  sm.start();
  take();
  EXPECT_THROW(sm.reset(), std::runtime_error);
  EXPECT_FALSE(sm.isStarted());
  EXPECT_EQ(take(), (Log{"log exit", "leave in", "leave out"}));
}

TEST(SM2Destroy, DestroySwallowsExitHookOfComposite) {
  {
    auto sm = Create<Out, ThrowOutExit>();
    sm.start();
    take();
  }
  EXPECT_EQ(take(), (Log{"log exit", "leave in", "leave out"}));
}

} // namespace
