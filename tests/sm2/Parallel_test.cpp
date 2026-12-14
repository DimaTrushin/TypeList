#include "Lists/SM2/Parallel.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using ext::SM2::Create;
using ext::SM2::event;
using ext::SM2::init;
using ext::SM2::Object;
using ext::SM2::parallel;
using ext::SM2::region;
using ext::SM2::state;
using ext::SM2::StateMachine;
using ext::SM2::transition;

namespace {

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

struct On {
  static constexpr const char* name = "On";
};
struct Off {
  static constexpr const char* name = "Off";
};
struct Dim {
  static constexpr const char* name = "Dim";
};
struct Done {
  static constexpr const char* name = "Done";
};

struct Toggle {};
struct Stop {};
struct Finish {};

template<class St>
void enter(St&) {
  note(std::string("enter ") + St::name);
}

template<class St>
void leave(St&) {
  note(std::string("leave ") + St::name);
}

struct SoundTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Toggle> == state<On>,
                      state<On> + event<Toggle> == state<Off>,
                      state<On> + event<Finish> == !state<Done>,
                      state<Off> <<= enter<Off>, state<On> <<= enter<On>,
                      state<Off> >>= leave<Off>, state<On> >>= leave<On>,
                      state<Done> <<= enter<Done>);
  }
};

struct LightTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Toggle> == state<Dim>,
                      state<Dim> + event<Toggle> == state<Off>,
                      state<Dim> + event<Finish> == !state<Done>,
                      state<Off> <<= enter<Off>, state<Dim> <<= enter<Dim>,
                      state<Off> >>= leave<Off>, state<Dim> >>= leave<Dim>,
                      state<Done> <<= enter<Done>);
  }
};

using Sound = StateMachine<SoundTable>;
using Light = StateMachine<LightTable>;

struct Features {
  constexpr auto operator()() const noexcept {
    return parallel(region<Sound>, region<Light>);
  }
};

using PM = StateMachine<Features>;

static_assert(ext::SM2::Checks<Features>::result ==
              ext::SM2::CheckResult::Passed);
static_assert(ext::SM2::detail::LevelOf<PM>::isRegionTable);
static_assert(Object<PM>::acceptsEvent<Toggle>);
static_assert(Object<PM>::acceptsEvent<Finish>);

TEST(SM2Parallel, EventGoesToEveryRegionInOrder) {
  auto sm = Create<PM>();
  sm.start();
  take();
  EXPECT_TRUE(sm.process(Toggle{}));
  EXPECT_EQ(take(), (Log{"leave Off", "enter On", "leave Off", "enter Dim"}));
  EXPECT_TRUE(sm.isAt<On>());
  EXPECT_TRUE(sm.isAt<Dim>());
}

TEST(SM2Parallel, ResultIsTrueIfAnyRegionFired) {
  auto sm = Create<PM>();
  sm.start();
  EXPECT_TRUE(sm.process(Toggle{}));
  EXPECT_TRUE(sm.process(Toggle{}));
  EXPECT_TRUE(sm.isAt<Off>());
  EXPECT_FALSE(sm.isComplete());
}

TEST(SM2Parallel, CompleteWhenAllRegionsFinal) {
  auto sm = Create<PM>();
  sm.start();
  sm.process(Toggle{});
  EXPECT_FALSE(sm.isComplete());
  EXPECT_TRUE(sm.process(Finish{}));
  EXPECT_TRUE(sm.isComplete());
  EXPECT_TRUE(sm.isAt<Done>());
}

TEST(SM2Parallel, FinalRegionStopsReacting) {
  auto sm = Create<PM>();
  sm.start();
  sm.process(Toggle{});
  sm.process(Finish{});
  take();
  EXPECT_FALSE(sm.process(Toggle{}));
  EXPECT_TRUE(take().empty());
}

TEST(SM2Parallel, StartInOrderResetInReverse) {
  auto sm = Create<PM>();
  sm.start();
  EXPECT_EQ(take(), (Log{"enter Off", "enter Off"}));
  sm.reset();
  EXPECT_EQ(take(), (Log{"leave Off", "leave Off"}));
}

bool g_sound_toggle_throws = false;

void boom_on(On&) {
  note("enter On");
  if (g_sound_toggle_throws)
    throw std::runtime_error("sound");
}

struct SoundThrowOnTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Toggle> == state<On>,
                      state<Off> <<= enter<Off>, state<On> <<= boom_on,
                      state<Off> >>= leave<Off>);
  }
};

struct FeaturesThrow {
  constexpr auto operator()() const noexcept {
    return parallel(region<StateMachine<SoundThrowOnTable>>, region<Light>);
  }
};

TEST(SM2Parallel, RegionThrowsLaterRegionsSkipped) {
  Object<StateMachine<FeaturesThrow>> sm;
  sm.start();
  take();
  g_sound_toggle_throws = true;
  EXPECT_THROW(sm.process(Toggle{}), std::runtime_error);
  g_sound_toggle_throws = false;
  // Sound's on_entry left it Idle: Light is reset too (decision 31).
  EXPECT_EQ(take(), (Log{"leave Off", "enter On", "leave Off"}));
  EXPECT_FALSE(sm.isStarted());
  EXPECT_FALSE(sm.region<0>().isStarted());
  EXPECT_FALSE(sm.region<1>().isStarted());
  EXPECT_FALSE(sm.region<1>().isAt<Dim>());
}

bool g_sound_entry_throws = false;

void enter_off_sound(Off&) {
  note("enter Off sound");
  if (g_sound_entry_throws)
    throw std::runtime_error("sound");
}

struct SoundThrowTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Toggle> == state<On>,
                      state<Off> <<= enter_off_sound, state<On> <<= enter<On>,
                      state<Off> >>= leave<Off>);
  }
};

struct LightStartTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Toggle> == state<Dim>,
                      state<Off> <<= enter<Off>, state<Dim> <<= enter<Dim>,
                      state<Off> >>= leave<Off>);
  }
};

struct FeaturesStartThrow {
  constexpr auto operator()() const noexcept {
    return parallel(region<StateMachine<SoundThrowTable>>,
                    region<StateMachine<LightStartTable>>);
  }
};

TEST(SM2Parallel, StartThrowsResetsStartedRegions) {
  // Throw on the second region: first is started then reset (decision 31).
  struct Boom {
    constexpr auto operator()() const noexcept {
      return parallel(region<StateMachine<LightStartTable>>,
                      region<StateMachine<SoundThrowTable>>);
    }
  };
  Object<StateMachine<Boom>> boom;
  g_sound_entry_throws = true;
  EXPECT_THROW(boom.start(), std::runtime_error);
  g_sound_entry_throws = false;
  EXPECT_FALSE(boom.isStarted());
  EXPECT_EQ(take(), (Log{"enter Off", "enter Off sound", "leave Off"}));
}

TEST(SM2Parallel, IsAtAnyRegion) {
  auto sm = Create<PM>();
  sm.start();
  sm.process(Toggle{});
  EXPECT_TRUE(sm.isAt<On>());
  EXPECT_TRUE(sm.isAt<Dim>());
  EXPECT_FALSE(sm.isAt<Done>());
}

TEST(SM2Parallel, StateIfFirstRegion) {
  auto sm = Create<PM>();
  static_assert(std::is_same_v<decltype(sm.stateIf<Off>()), const Off*>);
  static_assert(
      std::is_same_v<decltype(std::as_const(sm).stateIf<Off>()), const Off*>);
  sm.start();
  EXPECT_NE(sm.stateIf<Off>(), nullptr);
  sm.process(Toggle{});
  EXPECT_NE(sm.stateIf<On>(), nullptr);
  EXPECT_NE(sm.stateIf<Dim>(), nullptr);
}

TEST(SM2Parallel, NestedParallel) {
  struct Inner {
    constexpr auto operator()() const noexcept {
      return parallel(region<Sound>, region<Light>);
    }
  };
  struct Outer {
    constexpr auto operator()() const noexcept {
      return parallel(region<StateMachine<Inner>>, region<Sound>);
    }
  };
  Object<StateMachine<Outer>> sm;
  sm.start();
  EXPECT_TRUE(sm.process(Toggle{}));
  EXPECT_TRUE(sm.isAt<On>());
  EXPECT_TRUE(sm.isAt<Dim>());
}

TEST(SM2Parallel, RegionByTypeAndIndex) {
  auto sm = Create<PM>();
  sm.start();
  sm.process(Toggle{});
  EXPECT_TRUE(sm.region<Sound>().isAt<On>());
  EXPECT_TRUE(sm.region<Light>().isAt<Dim>());
  EXPECT_TRUE(sm.region<0>().isAt<On>());
  EXPECT_TRUE(sm.region<1>().isAt<Dim>());
}

TEST(SM2Parallel, SameRegionTwiceByIndex) {
  struct Twin {
    constexpr auto operator()() const noexcept {
      return parallel(region<Sound>, region<Sound>);
    }
  };
  Object<StateMachine<Twin>> sm;
  sm.start();
  sm.process(Toggle{});
  EXPECT_TRUE(sm.region<0>().isAt<On>());
  EXPECT_TRUE(sm.region<1>().isAt<On>());
  EXPECT_TRUE(sm.isAt<On>());
}

struct RegionLog : ext::SM2::Logger::Tag {
  std::vector<int> regions;

  template<class Level, class Event>
  void on(const ext::SM2::Logger::Process<Level, Event>& notice) {
    regions.push_back(notice.region);
  }

  template<class Level, class State>
  void on(const ext::SM2::Logger::Enter<Level, State>& notice) {
    regions.push_back(notice.region);
  }
};

TEST(SM2Parallel, RegionIndexInNotifications) {
  Object<PM, RegionLog> sm;
  sm.start();
  // start() enters Off in each region: region indices 0 and 1.
  EXPECT_EQ(sm.logger().regions, (std::vector<int>{0, 1}));
  sm.logger().regions.clear();
  sm.process(Toggle{});
  // Process at the root (region -1), then enters in regions 0 and 1.
  ASSERT_GE(sm.logger().regions.size(), 3u);
  EXPECT_EQ(sm.logger().regions[0], -1);
}
//------------------------------------------------------------------------------
// Region table as a composite state of a parent
//------------------------------------------------------------------------------

struct Idle {
  static constexpr const char* name = "Idle";
};
struct Next {
  static constexpr const char* name = "Next";
};
struct Go {};

struct BusyTable {
  constexpr auto operator()() const noexcept {
    return parallel(region<Sound>, region<Light>);
  }
};

struct Busy : StateMachine<BusyTable> {};

struct WithBusyTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Busy> == state<Next>, state<Next> <<= enter<Next>);
  }
};

TEST(SM2Parallel, AsCompositeStateCompletesWhenAllRegionsFinal) {
  Object<StateMachine<WithBusyTable>> sm;
  sm.start();
  EXPECT_TRUE(sm.isAt<Busy>());
  EXPECT_TRUE(sm.process(Toggle{}));
  EXPECT_TRUE(sm.isAt<Busy>());
  EXPECT_FALSE(sm.isAt<Next>());
  EXPECT_TRUE(sm.process(Finish{}));
  EXPECT_TRUE(sm.isAt<Next>());
  EXPECT_FALSE(sm.isAt<Busy>());
}

struct ParentEventsTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Idle> + event<Go> == state<Busy>,
                      state<Busy> + event<Stop> == state<Idle>);
  }
};

TEST(SM2Parallel, ParentAcceptsRegionEvents) {
  Object<StateMachine<ParentEventsTable>> sm;
  sm.start();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_TRUE(sm.isAt<Busy>());
  EXPECT_TRUE(sm.process(Toggle{}));
  EXPECT_TRUE(sm.stateIf<Busy>().region<Sound>().isAt<On>());
  EXPECT_TRUE(sm.stateIf<Busy>().isAt<On>());
}

TEST(SM2Parallel, ParentExitResetsRegionsInReverse) {
  Object<StateMachine<ParentEventsTable>> sm;
  sm.start();
  sm.process(Go{});
  sm.process(Toggle{});
  take();
  EXPECT_TRUE(sm.process(Stop{}));
  EXPECT_TRUE(sm.isAt<Idle>());
  // Regions reset in reverse declaration order (Light, then Sound).
  EXPECT_EQ(take(), (Log{"leave Dim", "leave On"}));
}

struct FinalBusyTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Idle> + event<Go> == !state<Busy>,
                      state<Idle> <<= enter<Idle>);
  }
};

TEST(SM2Parallel, FinalParallelStateCompletesParent) {
  Object<StateMachine<FinalBusyTable>> sm;
  sm.start();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_TRUE(sm.isAt<Busy>());
  EXPECT_FALSE(sm.isComplete());
  EXPECT_TRUE(sm.process(Toggle{}));
  EXPECT_FALSE(sm.isComplete());
  EXPECT_TRUE(sm.process(Finish{}));
  EXPECT_TRUE(sm.isComplete());
}

struct Volume {
  int level = 0;
};

Volume takeVolume(Volume v) {
  return v;
}

ext::SM2::InitData<Volume> makeBusy() {
  return ext::SM2::InitData<Volume>{Volume{3}};
}

struct LoudTable {
  constexpr auto operator()() const noexcept {
    return parallel(region<Sound>, region<Light>, init(takeVolume));
  }
};

struct Loud : StateMachine<LoudTable, ext::SM2::Data<Volume>> {};

struct WithLoudTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Idle> + event<Go> == state<Loud>(makeBusy),
                      state<Idle> <<= enter<Idle>);
  }
};

TEST(SM2Parallel, ParentFactoryGivesExplicitValuesOfRegionTable) {
  Object<StateMachine<WithLoudTable>> sm;
  sm.start();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_EQ(sm.stateIf<Loud>().data<Volume>().level, 3);
}

struct West {
  static constexpr const char* name = "West";
};
struct East {
  static constexpr const char* name = "East";
};

struct WestTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<West> + event<Stop> == state<West>,
                      state<West> <<= enter<West>, state<West> >>= leave<West>);
  }
};

struct EastTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<East> + event<Stop> == state<East>,
                      state<East> <<= enter<East>, state<East> >>= leave<East>);
  }
};

using WestMachine = StateMachine<WestTable>;
using EastMachine = StateMachine<EastTable>;

// Throw from the middle region: the later region never sees the event, and
// both neighbours are reset in reverse order.
TEST(SM2Parallel, EntryThrowRollsBackOtherRegionsInReverse) {
  struct Boom {
    constexpr auto operator()() const noexcept {
      return parallel(region<WestMachine>,
                      region<StateMachine<SoundThrowOnTable>>,
                      region<EastMachine>);
    }
  };
  Object<StateMachine<Boom>> sm;
  sm.start();
  take();
  g_sound_toggle_throws = true;
  EXPECT_THROW(sm.process(Toggle{}), std::runtime_error);
  g_sound_toggle_throws = false;
  EXPECT_EQ(take(), (Log{"leave Off", "enter On", "leave East", "leave West"}));
  EXPECT_FALSE(sm.isStarted());
  EXPECT_FALSE(sm.region<0>().isStarted());
  EXPECT_FALSE(sm.region<1>().isStarted());
  EXPECT_FALSE(sm.region<2>().isStarted());
}

void boom_leave(Off&) {
  note("leave Off boom");
  throw std::runtime_error("exit");
}

struct SoundExitThrowTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Toggle> == state<On>,
                      state<Off> <<= enter<Off>, state<Off> >>= boom_leave,
                      state<On> <<= enter<On>);
  }
};

TEST(SM2Parallel, ExitThrowRollsBackOtherRegions) {
  struct Boom {
    constexpr auto operator()() const noexcept {
      return parallel(region<WestMachine>,
                      region<StateMachine<SoundExitThrowTable>>);
    }
  };
  Object<StateMachine<Boom>> sm;
  sm.start();
  take();
  EXPECT_THROW(sm.process(Toggle{}), std::runtime_error);
  EXPECT_EQ(take(), (Log{"leave Off boom", "leave West"}));
  EXPECT_FALSE(sm.isStarted());
  EXPECT_FALSE(sm.region<0>().isStarted());
  EXPECT_FALSE(sm.region<1>().isStarted());
}

bool boom_guard(Off&) {
  note("guard boom");
  throw std::runtime_error("guard");
}

struct SoundGuardThrowTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Toggle>[boom_guard] == state<On>,
                      state<Off> <<= enter<Off>, state<Off> >>= leave<Off>,
                      state<On> <<= enter<On>);
  }
};

// A guard throw leaves the region in its state: the neighbour stays.
TEST(SM2Parallel, GuardThrowLeavesOtherRegions) {
  struct Boom {
    constexpr auto operator()() const noexcept {
      return parallel(region<StateMachine<SoundGuardThrowTable>>,
                      region<EastMachine>);
    }
  };
  Object<StateMachine<Boom>> sm;
  sm.start();
  take();
  EXPECT_THROW(sm.process(Toggle{}), std::runtime_error);
  EXPECT_EQ(take(), (Log{"guard boom"}));
  EXPECT_TRUE(sm.isStarted());
  EXPECT_TRUE(sm.region<0>().isStarted());
  EXPECT_TRUE(sm.region<0>().isAt<Off>());
  EXPECT_TRUE(sm.region<1>().isStarted());
  EXPECT_TRUE(sm.region<1>().isAt<East>());
}

struct ThrownFeatures {
  constexpr auto operator()() const noexcept {
    return parallel(region<WestMachine>,
                    region<StateMachine<SoundThrowOnTable>>);
  }
};

using Thrown = StateMachine<ThrownFeatures>;

void leave_thrown(ext::SM2::StateRef<Thrown> features) {
  note(features.isStarted() ? "leave thrown started" : "leave thrown");
}

struct ParentThrownTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Idle> + event<Go> == state<Thrown>,
                      state<Thrown> >>= leave_thrown,
                      state<Idle> <<= enter<Idle>);
  }
};

// The idle region is not region 0: the parent still exits P.
TEST(SM2Parallel, EntryThrowExitsParentOfRegionTable) {
  Object<StateMachine<ParentThrownTable>> sm;
  sm.start();
  EXPECT_TRUE(sm.process(Go{}));
  take();
  g_sound_toggle_throws = true;
  EXPECT_THROW(sm.process(Toggle{}), std::runtime_error);
  g_sound_toggle_throws = false;
  EXPECT_EQ(take(),
            (Log{"leave Off", "enter On", "leave West", "leave thrown"}));
  EXPECT_FALSE(sm.isStarted());
  EXPECT_FALSE(sm.isAt<Thrown>());
}

struct ExitFeatures {
  constexpr auto operator()() const noexcept {
    return parallel(region<WestMachine>,
                    region<StateMachine<SoundExitThrowTable>>);
  }
};

using ExitThrown = StateMachine<ExitFeatures>;

void leave_exit_thrown(ext::SM2::StateRef<ExitThrown> features) {
  note(features.isStarted() ? "leave exit started" : "leave exit");
}

struct ParentExitThrownTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Idle> + event<Go> == state<ExitThrown>,
                      state<ExitThrown> >>= leave_exit_thrown,
                      state<Idle> <<= enter<Idle>);
  }
};

TEST(SM2Parallel, ExitThrowExitsParentOfRegionTable) {
  Object<StateMachine<ParentExitThrownTable>> sm;
  sm.start();
  EXPECT_TRUE(sm.process(Go{}));
  take();
  EXPECT_THROW(sm.process(Toggle{}), std::runtime_error);
  EXPECT_EQ(take(), (Log{"leave Off boom", "leave West", "leave exit"}));
  EXPECT_FALSE(sm.isStarted());
  EXPECT_FALSE(sm.isAt<ExitThrown>());
}

int g_volume = -1;

Volume makeVolume(int level) {
  return Volume{level};
}

int readVolume(const Volume& volume) {
  g_volume = volume.level;
  return volume.level;
}

struct Tick {
  int n = 0;
};

Tick makeTick(int n) {
  return Tick{n};
}

void useTick(Tick& tick) {
  note("tick " + std::to_string(tick.n));
}

struct SoundTickTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Toggle> / useTick == state<On>,
                      init(makeTick));
  }
};

struct QuietTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Idle> + event<Stop> == state<Idle>);
  }
};

struct VolTable {
  constexpr auto operator()() const noexcept {
    return parallel(region<StateMachine<SoundTickTable>>(readVolume),
                    region<StateMachine<QuietTable>>, init(makeVolume));
  }
};

using VolMachine = StateMachine<VolTable>;

static_assert(ext::SM2::Checks<VolTable>::result ==
              ext::SM2::CheckResult::Passed);

int makeVolLevel() {
  return 4;
}

struct WithVolTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Idle> + event<Go> ==
                          state<VolMachine>(makeVolLevel),
                      state<Idle> <<= enter<Idle>);
  }
};

// No SM2::Data<>: the result of init(f) is the datum Create and a factory see.
TEST(SM2Parallel, InitWithoutDataOptionIsTheData) {
  g_volume = -1;
  auto root = Create<VolMachine>(6);
  EXPECT_EQ(g_volume, 6);
  root.start();
  take();
  EXPECT_TRUE(root.process(Toggle{}));
  EXPECT_EQ(take(), (Log{"tick 6"}));

  g_volume = -1;
  Object<StateMachine<WithVolTable>> parent;
  parent.start();
  EXPECT_TRUE(parent.process(Go{}));
  EXPECT_EQ(g_volume, 4);
  EXPECT_EQ(parent.stateIf<VolMachine>().data<Volume>().level, 4);
  take();
  EXPECT_TRUE(parent.process(Toggle{}));
  EXPECT_EQ(take(), (Log{"tick 4"}));
}

//------------------------------------------------------------------------------
// Decision 31 / §4.2.4: after a throw the table is Idle (every region Idle).
// These assert the design; they fail on the current start/reset rollback.
//------------------------------------------------------------------------------

bool g_start_guard_throws = false;

bool boom_start_guard(Off&) {
  note("guard boom start");
  if (g_start_guard_throws)
    throw std::runtime_error("guard");
  return true;
}

struct PlainStartTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Toggle> == state<On>,
                      state<Off> <<= enter<Off>, state<On> <<= enter<On>,
                      state<Off> >>= leave<Off>, state<On> >>= leave<On>);
  }
};

struct GuardedStartTable {
  constexpr auto operator()() const noexcept {
    return transition((*state<Off>)[boom_start_guard] == state<On>,
                      state<Off> + event<Toggle> == state<On>,
                      state<Off> <<= enter<Off>, state<On> <<= enter<On>,
                      state<Off> >>= leave<Off>, state<On> >>= leave<On>);
  }
};

// Guard throw on the completion after enter: undoStart resets only regions
// whose start() returned, so region 1 stays live today.
TEST(SM2Parallel, StartGuardThrowIdlesAllRegions) {
  struct Mix {
    constexpr auto operator()() const noexcept {
      return parallel(region<StateMachine<PlainStartTable>>,
                      region<StateMachine<GuardedStartTable>>);
    }
  };
  Object<StateMachine<Mix>> sm;
  g_start_guard_throws = true;
  EXPECT_THROW(sm.start(), std::runtime_error);
  g_start_guard_throws = false;
  EXPECT_FALSE(sm.isStarted());
  EXPECT_FALSE(sm.region<0>().isStarted());
  EXPECT_FALSE(sm.region<1>().isStarted());
}

// Re-start clears region 0 then throws from its guard: started stays 0, so
// region 1 keeps the configuration from before start() (decision 77 wants
// start = reset + enter for the whole table).
TEST(SM2Parallel, RestartGuardThrowIdlesAllRegions) {
  struct Mix {
    constexpr auto operator()() const noexcept {
      return parallel(region<StateMachine<GuardedStartTable>>,
                      region<StateMachine<PlainStartTable>>);
    }
  };
  Object<StateMachine<Mix>> sm;
  g_start_guard_throws = false;
  sm.start();
  EXPECT_TRUE(sm.region<0>().isAt<On>());
  EXPECT_TRUE(sm.region<1>().isAt<Off>());
  sm.process(Toggle{});
  EXPECT_TRUE(sm.region<1>().isAt<On>());
  take();
  g_start_guard_throws = true;
  EXPECT_THROW(sm.start(), std::runtime_error);
  g_start_guard_throws = false;
  EXPECT_FALSE(sm.isStarted());
  EXPECT_FALSE(sm.region<0>().isStarted());
  EXPECT_FALSE(sm.region<1>().isStarted());
}

void leave_quiet_on(On&) {
  note("leave quiet");
}

void boom_leave_on(On&) {
  note("leave boom");
  throw std::runtime_error("exit");
}

struct QuietOnTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Toggle> == state<On>,
                      state<Off> <<= enter<Off>, state<On> <<= enter<On>,
                      state<On> >>= leave_quiet_on);
  }
};

struct BoomOnExitTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Toggle> == state<On>,
                      state<Off> <<= enter<Off>, state<On> <<= enter<On>,
                      state<On> >>= boom_leave_on);
  }
};

// Reset order is reverse: Boom throws from on_exit; Quiet must still leave.
TEST(SM2Parallel, ResetExitThrowIdlesAllRegions) {
  struct Mix {
    constexpr auto operator()() const noexcept {
      return parallel(region<StateMachine<QuietOnTable>>,
                      region<StateMachine<BoomOnExitTable>>);
    }
  };
  Object<StateMachine<Mix>> sm;
  sm.start();
  sm.process(Toggle{});
  take();
  EXPECT_THROW(sm.reset(), std::runtime_error);
  EXPECT_EQ(take(), (Log{"leave boom", "leave quiet"}));
  EXPECT_FALSE(sm.isStarted());
  EXPECT_FALSE(sm.region<0>().isStarted());
  EXPECT_FALSE(sm.region<1>().isStarted());
}

struct InitMark {
  int n = 0;
};

InitMark makeInitA() {
  note("A");
  return InitMark{1};
}

InitMark makeInitB() {
  note("B");
  return InitMark{2};
}

struct InitMarkTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off>);
  }
};

using InitMarkMachine =
    StateMachine<InitMarkTable, ext::SM2::Data<InitMark>>;

struct InitOrderFeatures {
  constexpr auto operator()() const noexcept {
    return parallel(region<InitMarkMachine>(makeInitA),
                    region<InitMarkMachine>(makeInitB));
  }
};

// §4.2.3: region initializers run in declaration order (not arg evaluation).
TEST(SM2Parallel, RegionInitializersRunInDeclarationOrder) {
  take();
  auto sm = Create<StateMachine<InitOrderFeatures>>();
  static_cast<void>(sm);
  EXPECT_EQ(take(), (Log{"A", "B"}));
}

} // namespace
