#include "Lists/SM2/Object.h"
#include "Lists/SM2/Parallel.h"

#include <gtest/gtest.h>

#include <string>
#include <utility>
#include <vector>

using ext::SM2::Context;
using ext::SM2::Create;
using ext::SM2::Data;
using ext::SM2::event;
using ext::SM2::init;
using ext::SM2::parallel;
using ext::SM2::region;
using ext::SM2::state;
using ext::SM2::transition;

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

struct S1 {
  int value = 0;
};
struct S2 {
  int value = 0;
};

struct E1 {
  int payload = 0;
};

struct Device {
  int id = 0;
};

struct Stats {
  int n = 0;
};

struct Counter {
  int n = 0;
};

S1 open(const Device& device) {
  note("open " + std::to_string(device.id));
  return S1{device.id};
}

void enter1(S1& state, Device& device, const Stats& stats) {
  note("enter " + std::to_string(state.value) + " " +
       std::to_string(device.id) + " " + std::to_string(stats.n));
}

bool allow(const S1&, const E1& event, const Device& device, Counter& counter) {
  note("guard " + std::to_string(device.id) + " " + std::to_string(counter.n));
  return event.payload > 0;
}

void act(S1&, const E1& event, Device& device, Stats& stats, Counter& counter) {
  note("act " + std::to_string(event.payload));
  stats.n += device.id;
  ++counter.n;
}

S2 make2(const S1& state, const E1& event, const Device& device) {
  note("make " + std::to_string(device.id));
  return S2{state.value + event.payload};
}

void leave1(const S1&, Device& device, const Stats& stats) {
  note("exit " + std::to_string(device.id) + " " + std::to_string(stats.n));
}

void enter2(S2& state, const Device& device) {
  note("enter2 " + std::to_string(state.value) + " " +
       std::to_string(device.id));
}

void leave2(const S2&, Stats& stats) {
  note("exit2 " + std::to_string(stats.n));
  ++stats.n;
}

struct Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>(open) + event<E1>[allow] / act ==
                          state<S2>(make2),
                      state<S1> <<= enter1, state<S1> >>= leave1,
                      state<S2> <<= enter2, state<S2> >>= leave2);
  }
};

using Player = Description<Table, Context<Device, Stats>, Data<Counter>>;

TEST(SM2Context, CallsTakeTheContextByReferenceInAnyOrder) {
  Device device{4};
  Stats stats;
  auto sm = Create<Player>(Counter{7});
  sm.start(stats, device);
  EXPECT_EQ(take(), (Log{"open 4", "enter 4 4 0"}));

  device.id = 9;
  EXPECT_FALSE(sm.process(E1{0}, device, stats));
  EXPECT_EQ(sm.stateIf<S1>()->value, 4);
  EXPECT_EQ(take(), (Log{"guard 9 7"}));

  EXPECT_TRUE(sm.process(E1{2}, stats, device));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(stats.n, 9);
  EXPECT_EQ(sm.stateIf<S2>()->value, 6);
  EXPECT_EQ(take(),
            (Log{"guard 9 7", "exit 9 0", "act 2", "make 9", "enter2 6 9"}));

  sm.reset(device, stats);
  EXPECT_FALSE(sm.isStarted());
  EXPECT_EQ(stats.n, 10);
  EXPECT_EQ(take(), (Log{"exit2 9"}));
}

void enterBox(Device& device) {
  note("parent " + std::to_string(device.id));
}

void childEnter(S1&, Device& device) {
  note("child " + std::to_string(device.id));
  ++device.id;
}

void childAct(Device& device) {
  note("act " + std::to_string(device.id));
  ++device.id;
}

struct ToyTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / childAct,
                      state<S1> <<= childEnter);
  }
};

struct Toy : Description<ToyTable, Data<Device>> {};

struct BoxTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Toy>, state<Toy> <<= enterBox);
  }
};

using Box = Description<BoxTable, Context<Device>>;

TEST(SM2Context, ParentContextIsNotAChildDatum) {
  Device device{3};
  auto sm = Create<Box>();
  sm.start(device);
  EXPECT_EQ(device.id, 3);
  EXPECT_EQ(take(), (Log{"parent 3", "child 0"}));
  EXPECT_TRUE(sm.process(E1{}, device));
  EXPECT_EQ(device.id, 3);
  EXPECT_EQ(take(), (Log{"act 1"}));
}

struct Tick {
  int n = 0;
};

Tick fromDevice(const Device& device) {
  return Tick{device.id};
}

struct ClockTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>, init(fromDevice));
  }
};

struct Clock : Description<ClockTable, Context<Device>, Data<Tick>> {};

struct HolderTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Clock>);
  }
};

using Holder = Description<HolderTable, Data<Device>>;

TEST(SM2Context, ChildInitTakesTheParentsDatum) {
  auto sm = Create<Holder>(Device{8});
  sm.start();
  EXPECT_EQ(sm.stateIf<Clock>().data<Tick>().n, 8);
}

void born(S1&, Device& device, Stats& stats) {
  note("born " + std::to_string(device.id) + " " + std::to_string(stats.n));
  ++device.id;
  ++stats.n;
}

void see(const E1&, Device& device, const Stats& stats) {
  note("see " + std::to_string(device.id) + " " + std::to_string(stats.n));
}

struct KinTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / see, state<S1> <<= born);
  }
};

struct Kin : Description<KinTable, Context<Device, Stats>> {};

struct HomeTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Kin>);
  }
};

using Home = Description<HomeTable, Data<Device>, Context<Stats>>;

TEST(SM2Context, ParentSuppliesDataAndContext) {
  Stats stats;
  auto sm = Create<Home>(Device{5});
  sm.start(stats);
  EXPECT_EQ(take(), (Log{"born 5 0"}));
  EXPECT_TRUE(sm.process(E1{}, stats));
  EXPECT_EQ(stats.n, 1);
  EXPECT_EQ(take(), (Log{"see 6 1"}));
}

void lampOn(S1&, Device& device) {
  note("lamp " + std::to_string(device.id));
  ++device.id;
}

struct LampTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>, state<S1> <<= lampOn);
  }
};

struct Lamp : Description<LampTable, Context<Device>> {};

struct RoomTable {
  constexpr auto operator()() const noexcept {
    return parallel(region<Lamp>);
  }
};

using Room = Description<RoomTable, Data<Device>>;

TEST(SM2Context, RegionTakesTheTablesDatum) {
  auto sm = Create<Room>(Device{4});
  sm.start();
  EXPECT_EQ(take(), (Log{"lamp 4"}));
}

void bye(S1&, Device& device) {
  note("bye " + std::to_string(device.id));
  ++device.id;
}

void bye2(S2&, Device& device) {
  note("bye2 " + std::to_string(device.id));
  ++device.id;
}

struct ByeTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>, state<S1> >>= bye,
                      state<S2> >>= bye2);
  }
};

using Bye = Description<ByeTable, Context<Device>>;

TEST(SM2Context, OnExitSeesContext) {
  Device device{3};
  auto sm = Create<Bye>();
  sm.start(device);
  EXPECT_TRUE(sm.process(E1{}, device));
  sm.reset(device);
  EXPECT_EQ(device.id, 5);
  EXPECT_EQ(take(), (Log{"bye 3", "bye2 4"}));
}

TEST(SM2Context, DestroyedIdleDoesNotAssert) {
  Device device{1};
  auto sm = Create<Bye>();
  sm.start(device);
  sm.reset(device);
  EXPECT_EQ(take(), (Log{"bye 1"}));
}

TEST(SM2Context, DestroyedWhileStartedAsserts) {
  Device device{1};
#ifndef NDEBUG
  EXPECT_DEATH(
      {
        auto sm = Create<Bye>();
        sm.start(device);
      },
      "not call that on_exit");
#else
  {
    auto sm = Create<Bye>();
    sm.start(device);
  }
  EXPECT_EQ(take(), (Log{}));
#endif
}

int plainExits = 0;

void plainBye(S1&) {
  ++plainExits;
}

struct PlainTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>, state<S1> >>= plainBye);
  }
};

using Plain = Description<PlainTable, Context<Device>>;

TEST(SM2Context, DestroyedWhileStartedRunsPlainOnExit) {
  Device device{1};
  plainExits = 0;
  {
    auto sm = Create<Plain>();
    sm.start(device);
  }
  EXPECT_EQ(plainExits, 1);
}

void kidBye(S1&, Device& device) {
  note("kid " + std::to_string(device.id));
  ++device.id;
}

struct KidExitTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>, state<S1> >>= kidBye);
  }
};

struct KidExit : Description<KidExitTable, Context<Device>> {};

struct MomExitTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<KidExit>);
  }
};

using MomExit = Description<MomExitTable, Data<Device>>;

TEST(SM2Context, DestroyedParentPassesDataAsContext) {
  {
    auto sm = Create<MomExit>(Device{2});
    sm.start();
  }
  EXPECT_EQ(take(), (Log{"kid 2"}));
}

struct LeafExit : Description<KidExitTable, Context<Device>> {};

Device device8() {
  return Device{8};
}

struct MidHoldTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<LeafExit>, init(device8));
  }
};

struct MidHold : Description<MidHoldTable, Data<Device>> {};

struct TopHoldTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<MidHold>);
  }
};

using TopHold = Description<TopHoldTable>;

// The datum is the middle node's, not the root's. Destruction still
// supplies it, and does not assert.
TEST(SM2Context, DestroyedMiddleDataSuppliesContext) {
  {
    auto sm = Create<TopHold>();
    sm.start();
  }
  EXPECT_EQ(take(), (Log{"kid 8"}));
}

struct NestLeaf : Description<KidExitTable, Context<Device>> {};

struct NestMidTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<NestLeaf>);
  }
};

struct NestMid : Description<NestMidTable, Context<Device>> {};

struct NestTopTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<NestMid>);
  }
};

using NestTop = Description<NestTopTable, Context<Device>>;

// Device is only an external context, including through a middle node.
TEST(SM2Context, DestroyedNestedExternalContextAsserts) {
  Device device{1};
#ifndef NDEBUG
  EXPECT_DEATH(
      {
        auto sm = Create<NestTop>();
        sm.start(device);
      },
      "not call that on_exit");
#else
  {
    auto sm = Create<NestTop>();
    sm.start(device);
  }
  EXPECT_EQ(take(), (Log{}));
#endif
}

} // namespace
