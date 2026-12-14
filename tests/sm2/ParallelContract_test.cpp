#include "Lists/SM2/Parallel.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using ext::SM2::Create;
using ext::SM2::event;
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

struct On {};
struct Off {
  static constexpr const char* name = "Off";
};

struct Toggle {};
struct Stop {};

template<class St>
void enter(St&) {
  note(std::string("enter ") + St::name);
}

template<class St>
void leave(St&) {
  note(std::string("leave ") + St::name);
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

void leave_plain_rollback(Off&) {
  note("leave plain");
}

void leave_boom_rollback(Off&) {
  note("leave boom");
  throw std::runtime_error("exit");
}

struct PlainRollbackTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Stop> == state<On>,
                      state<Off> <<= enter<Off>,
                      state<Off> >>= leave_plain_rollback);
  }
};

struct BoomRollbackTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Stop> == state<On>,
                      state<Off> <<= enter<Off>,
                      state<Off> >>= leave_boom_rollback);
  }
};

// Process idles the table. A sibling on_exit that throws during the
// reverse walk does not stop the regions still to be reset.
TEST(SM2Parallel, ProcessRollbackContinuesAfterExitThrow) {
  struct Mix {
    constexpr auto operator()() const noexcept {
      return parallel(region<StateMachine<PlainRollbackTable>>,
                      region<StateMachine<SoundThrowOnTable>>,
                      region<StateMachine<BoomRollbackTable>>);
    }
  };
  Object<StateMachine<Mix>> sm;
  sm.start();
  EXPECT_EQ(take(), (Log{"enter Off", "enter Off", "enter Off"}));
  g_sound_toggle_throws = true;
  try {
    sm.process(Toggle{});
    ADD_FAILURE();
  } catch (const std::runtime_error& error) {
    EXPECT_STREQ(error.what(), "exit");
  }
  g_sound_toggle_throws = false;
  EXPECT_EQ(take(),
            (Log{"leave Off", "enter On", "leave boom", "leave plain"}));
  EXPECT_FALSE(sm.isStarted());
  EXPECT_FALSE(sm.region<0>().isStarted());
  EXPECT_FALSE(sm.region<1>().isStarted());
  EXPECT_FALSE(sm.region<2>().isStarted());
}

int g_region_alive = 0;
bool g_region_b_throws = false;

struct RegionCensus {
  bool owns = true;

  RegionCensus() {
    ++g_region_alive;
  }
  RegionCensus(const RegionCensus& other) : owns(other.owns) {
    if (owns)
      ++g_region_alive;
  }
  RegionCensus(RegionCensus&& other) noexcept : owns(other.owns) {
    other.owns = false;
  }
  ~RegionCensus() {
    if (owns) {
      note("drop");
      --g_region_alive;
    }
  }
};

RegionCensus makeRegionA() {
  note("A");
  return RegionCensus{};
}

RegionCensus makeRegionB() {
  note("B");
  if (g_region_b_throws)
    throw std::runtime_error("region");
  return RegionCensus{};
}

struct RegionCensusTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off>);
  }
};

using RegionCensusMachine =
    StateMachine<RegionCensusTable, ext::SM2::Data<RegionCensus>>;

struct RegionBuildFeatures {
  constexpr auto operator()() const noexcept {
    return parallel(region<RegionCensusMachine>(makeRegionA),
                    region<RegionCensusMachine>(makeRegionB));
  }
};

using RegionBuild = StateMachine<RegionBuildFeatures>;

struct RegionHostTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Off> + event<Toggle> == state<RegionBuild>);
  }
};

// Region i throws while Create builds the table: regions 0..i-1 are
// destroyed and nothing live remains.
TEST(SM2Parallel, RegionConstructionThrowLeavesNoLiveRegion) {
  g_region_alive = 0;
  g_region_b_throws = true;
  take();
  EXPECT_THROW(Create<RegionBuild>(), std::runtime_error);
  g_region_b_throws = false;
  EXPECT_EQ(g_region_alive, 0);
  EXPECT_EQ(take(), (Log{"A", "B", "drop"}));
}

// The same throw while a parent enters the table: the parent is Idle.
TEST(SM2Parallel, RegionConstructionThrowIdlesParent) {
  Object<StateMachine<RegionHostTable>> host;
  host.start();
  take();
  g_region_alive = 0;
  g_region_b_throws = true;
  EXPECT_THROW(host.process(Toggle{}), std::runtime_error);
  g_region_b_throws = false;
  EXPECT_FALSE(host.isStarted());
  EXPECT_FALSE(host.isAt<RegionBuild>());
  EXPECT_EQ(g_region_alive, 0);
  EXPECT_EQ(take(), (Log{"A", "B", "drop"}));
}

} // namespace
