#include "Lists/SM2/Object.h"

#include <gtest/gtest.h>

#include <string>
#include <utility>
#include <vector>

using ext::SM2::Context;
using ext::SM2::Create;
using ext::SM2::Data;
using ext::SM2::event;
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

} // namespace
