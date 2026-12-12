#include "Lists/SM2/Parallel.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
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
  // Sound threw in on_entry of On; Light never saw Toggle.
  EXPECT_EQ(take(), (Log{"leave Off", "enter On"}));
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
    return transition(*state<Busy> == state<Next>,
                      state<Next> <<= enter<Next>);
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

} // namespace
