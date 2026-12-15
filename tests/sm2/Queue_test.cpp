#include "Lists/SM2/Object.h"

#include <gtest/gtest.h>

#include <string>
#include <utility>
#include <vector>

using ext::SM2::Create;
using ext::SM2::Post;
using ext::SM2::Posted;
using ext::SM2::QueueCapacity;
using ext::SM2::event;
using ext::SM2::state;
using ext::SM2::transition;

namespace TL = ext::TL;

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
struct E1 {
  int n = 0;
};
struct E2 {
  int n = 0;
};
struct Tick {
  int n = 0;
};

void act(S1&, const E1& e, Post<Tick>& post) {
  note("act " + std::to_string(e.n));
  EXPECT_EQ(post.post(Tick{e.n + 10}), Posted::Ok);
}

void on_tick(S1&, const Tick& t) {
  note("tick " + std::to_string(t.n));
}

struct PostInActionTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / act,
                      state<S1> + event<Tick> / on_tick);
  }
};

using WithPost = Description<PostInActionTable>;

TEST(SM2Queue, ProcessDrainsPostedEvent) {
  auto sm = Create<WithPost>();
  sm.start();
  EXPECT_TRUE(sm.process(E1{3}));
  EXPECT_EQ(take(), (Log{"act 3", "tick 13"}));
}

void enter1(S1&, Post<Tick>& post) {
  note("enter1");
  EXPECT_EQ(post.post(Tick{1}), Posted::Ok);
}

struct PostOnEntryTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1>, state<S1> <<= enter1,
                      state<S1> + event<Tick> / on_tick);
  }
};

TEST(SM2Queue, StartDrainsPostedFromOnEntry) {
  auto sm = Create<Description<PostOnEntryTable>>();
  sm.start();
  EXPECT_EQ(take(), (Log{"enter1", "tick 1"}));
}

void chain(S1&, const E1&, Post<Tick, E2>& post) {
  note("chain");
  EXPECT_EQ(post.post(Tick{1}), Posted::Ok);
  EXPECT_EQ(post.post(E2{2}), Posted::Ok);
}

void on_tick_chain(S1&, const Tick& t, Post<E2>& post) {
  note("tick " + std::to_string(t.n));
  EXPECT_EQ(post.post(E2{t.n + 100}), Posted::Ok);
}

void on_e2(S1&, const E2& e) {
  note("e2 " + std::to_string(e.n));
}

struct FifoTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / chain,
                      state<S1> + event<Tick> / on_tick_chain,
                      state<S1> + event<E2> / on_e2);
  }
};

TEST(SM2Queue, DrainIsFifoAndAppendsDuringDrain) {
  auto sm = Create<Description<FifoTable>>();
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"chain", "tick 1", "e2 2", "e2 101"}));
}

bool reject_e1(S1&, const E1&) {
  note("reject");
  return false;
}

void ignore_e1(S1&, const E1&) {
}

void post_only(S1&, const E2&, Post<Tick>& post) {
  note("post_only");
  EXPECT_EQ(post.post(Tick{7}), Posted::Ok);
}

void take_tick(S1&, const Tick& t) {
  note("tick " + std::to_string(t.n));
}

struct BoolAboutOriginalTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1>[reject_e1] / ignore_e1,
                      state<S1> + event<E2> / post_only,
                      state<S1> + event<Tick> / take_tick);
  }
};

TEST(SM2Queue, ProcessBoolIsAboutTheOriginalEvent) {
  auto sm = Create<Description<BoolAboutOriginalTable>>();
  sm.start();
  take();
  EXPECT_FALSE(sm.process(E1{}));
  EXPECT_EQ(take(), (Log{"reject"}));
  EXPECT_TRUE(sm.process(E2{}));
  EXPECT_EQ(take(), (Log{"post_only", "tick 7"}));
}

struct PlainTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> == state<S2>);
  }
};

using Plain = Description<PlainTable>;

TEST(SM2Queue, MachineWithoutPostHasNoQueueBytes) {
  static_assert(
      TL::fast::isEmpty<ext::SM2::detail::LevelOf<Plain>::LocalTypes>);
  static_assert(ext::SM2::detail::LevelOf<Plain>::queueCapacity == 0);
  // The queue is on the call, not in the object. The step flag is
  // the byte the object adds to the node.
  static_assert(sizeof(ext::SM2::Object<Plain>) ==
                sizeof(ext::SM2::Object<WithPost>));
  static_assert(sizeof(ext::SM2::Object<Plain>) ==
                sizeof(ext::SM2::detail::Node<Plain>) +
                    sizeof(ext::SM2::detail::StepFlag));
  static_assert(
      !TL::fast::isEmpty<ext::SM2::detail::LevelOf<WithPost>::LocalTypes>);
  static_assert(ext::SM2::detail::LevelOf<WithPost>::queueCapacity == 8);
  static_assert(sizeof(ext::SM2::Object<WithPost>) ==
                sizeof(ext::SM2::detail::Node<WithPost>) +
                    sizeof(ext::SM2::detail::StepFlag));
}

TEST(SM2Queue, RingBufferOverflow) {
  ext::SM2::detail::RingBuffer<TL::List<Tick>, 1> queue;
  EXPECT_EQ(queue.push(Tick{0}), Posted::Ok);
  EXPECT_FALSE(queue.empty());
#ifdef NDEBUG
  EXPECT_EQ(queue.push(Tick{1}), Posted::Overflow);
#else
  EXPECT_DEATH((void)queue.push(Tick{1}), "queue overflow");
#endif
}

void fill1(S1&, const E1&, Post<Tick>& post) {
  EXPECT_EQ(post.post(Tick{0}), Posted::Ok);
#ifdef NDEBUG
  EXPECT_EQ(post.post(Tick{1}), Posted::Overflow);
#endif
}

void ignore_tick(S1&, const Tick&) {
}

struct Overflow1Table {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / fill1,
                      state<S1> + event<Tick> / ignore_tick);
  }
};

TEST(SM2Queue, QueueCapacityOption) {
  static_assert(
      ext::SM2::detail::LevelOf<
          Description<Overflow1Table, QueueCapacity<1>>>::queueCapacity == 1);
#ifdef NDEBUG
  auto sm = Create<Description<Overflow1Table, QueueCapacity<1>>>();
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
#endif
}

void to_s2(S1&, const E1&, Post<Tick>& post) {
  note("to_s2");
  EXPECT_EQ(post.post(Tick{9}), Posted::Ok);
}

void enter2(S2&) {
  note("enter2");
}

struct MoveAndDrainTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / to_s2 == state<S2>,
                      state<S1> + event<Tick> / take_tick,
                      state<S2> <<= enter2);
  }
};

TEST(SM2Queue, DrainRunsAfterTransition) {
  auto sm = Create<Description<MoveAndDrainTable>>();
  sm.start();
  take();
  EXPECT_TRUE(sm.process(E1{}));
  EXPECT_TRUE(sm.isAt<S2>());
  EXPECT_EQ(take(), (Log{"to_s2", "enter2"}));
}

struct Ca {};
struct Cb {};
struct Go {
  int n = 0;
};
struct Ping {
  int n = 0;
};

void childAct(Ca&, const Go& go, Post<Ping>& post) {
  note("act " + std::to_string(go.n));
  EXPECT_EQ(post.post(Ping{go.n + 1}), Posted::Ok);
}

void onPing(Ca&, const Ping& ping) {
  note("ping " + std::to_string(ping.n));
}

struct ChildTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Ca> + event<Go> / childAct == state<Ca>,
                      state<Ca> + event<Ping> / onPing == state<Cb>);
  }
};

using Child = Description<ChildTable>;

struct ChildHostTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Child>);
  }
};

using ChildHost = Description<ChildHostTable>;

TEST(SM2Queue, ChildPostsFromStackLocalRing) {
  using HostLevel = ext::SM2::detail::LevelOf<ChildHost>;
  using ChildLevel = ext::SM2::detail::LevelOf<Child>;
  static_assert(TL::fast::isEmpty<HostLevel::LocalTypes>);
  static_assert(ext::SM2::detail::hasLocalQueue<ChildLevel>);
  static_assert(ext::SM2::detail::frameRingBytes<HostLevel> == 0);
  static_assert(ext::SM2::detail::frameRingBytes<ChildLevel> > 0);
  auto sm = Create<ChildHost>();
  sm.start();
  take();
  EXPECT_TRUE(sm.process(Go{4}));
  EXPECT_EQ(take(), (Log{"act 4", "ping 5"}));
  EXPECT_TRUE(sm.stateIf<Child>().isAt<Cb>());
}

struct EntryHostTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Description<PostOnEntryTable>>);
  }
};

TEST(SM2Queue, RootStartDrainsChildOnEntry) {
  auto sm = Create<Description<EntryHostTable>>();
  sm.start();
  EXPECT_EQ(take(), (Log{"enter1", "tick 1"}));
}

using SmallChild = Description<PostInActionTable, QueueCapacity<1>>;
using LargeChild = Description<PostInActionTable, QueueCapacity<64>>;

struct SmallHostTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<SmallChild>);
  }
};

struct LargeHostTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<LargeChild>);
  }
};

TEST(SM2Queue, ChildCapacityDoesNotChangeObject) {
  using ext::SM2::detail::LevelOf;
  using SmallHost = Description<SmallHostTable>;
  using LargeHost = Description<LargeHostTable>;
  static_assert(sizeof(ext::SM2::Object<SmallHost>) ==
                sizeof(ext::SM2::Object<LargeHost>));
  static_assert(ext::SM2::detail::frameRingBytes<LevelOf<SmallChild>> <
                ext::SM2::detail::frameRingBytes<LevelOf<LargeChild>>);
  static_assert(TL::fast::isEmpty<LevelOf<SmallHost>::LocalTypes>);
}

struct Ga {};
struct Gb {};
struct Ma {};
struct Pong {};
struct Tock {};

void grandEnter(Ga&, Post<Pong>& post) {
  note("enter");
  EXPECT_EQ(post.post(Pong{}), Posted::Ok);
}

void onPong(Ga&, const Pong&) {
  note("pong");
}

struct GrandTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Ga>, state<Ga> <<= grandEnter,
                      state<Ga> + event<Pong> / onPong == state<Gb>);
  }
};

using Grand = Description<GrandTable>;

void midAct(Ma&, const Go&, Post<Tock>& post) {
  note("act");
  EXPECT_EQ(post.post(Tock{}), Posted::Ok);
}

void onTock(ext::SM2::StateRef<Grand>) {
  note("tock");
}

struct MidTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Ma> + event<Go> / midAct == state<Grand>,
                      state<Grand> + event<Tock> / onTock);
  }
};

using Mid = Description<MidTable>;

struct DeepHostTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Mid>);
  }
};

using DeepHost = Description<DeepHostTable>;

TEST(SM2Queue, GrandchildStackLocalQueues) {
  using ext::SM2::detail::LevelOf;
  static_assert(ext::SM2::detail::frameRingBytes<LevelOf<Mid>> > 0);
  static_assert(ext::SM2::detail::frameRingBytes<LevelOf<Grand>> > 0);
  static_assert(ext::SM2::detail::frameRingBytes<LevelOf<DeepHost>> == 0);
  auto sm = Create<DeepHost>();
  sm.start();
  take();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_EQ(take(), (Log{"act", "enter", "pong", "tock"}));
  EXPECT_TRUE(sm.stateIf<Mid>().stateIf<Grand>().isAt<Gb>());
}

struct ParentLeaf {};

void parentAct(ParentLeaf&, const Go&, Post<Tock>& post) {
  note("parent");
  EXPECT_EQ(post.post(Tock{}), Posted::Ok);
}

using EntryChild = Description<PostOnEntryTable>;

void onParentTock(ext::SM2::StateRef<EntryChild>) {
  note("parent-tock");
}

struct ParentAndChildTable {
  constexpr auto operator()() const noexcept {
    return transition(
        *state<ParentLeaf> + event<Go> / parentAct == state<EntryChild>,
        state<EntryChild> + event<Tock> / onParentTock);
  }
};

TEST(SM2Queue, ParentRingSurvivesChildDescent) {
  using Parent = Description<ParentAndChildTable>;
  using ParentLevel = ext::SM2::detail::LevelOf<Parent>;
  using ChildLevel = ext::SM2::detail::LevelOf<EntryChild>;
  static_assert(ext::SM2::detail::hasLocalQueue<ParentLevel>);
  static_assert(ext::SM2::detail::hasLocalQueue<ChildLevel>);
  auto sm = Create<Parent>();
  sm.start();
  take();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_EQ(take(),
            (Log{"parent", "enter1", "tick 1", "parent-tock"}));
}

template<class Machine>
constexpr std::size_t ringBytes() {
  using Level = ext::SM2::detail::LevelOf<Machine>;
  return ext::SM2::detail::frameRingBytes<Level>;
}

TEST(SM2Queue, FrameRingBytesPerLevel) {
  using ext::SM2::detail::LevelOf;
  using CapOnly = Description<PlainTable, QueueCapacity<4>>;
  using One = Description<Overflow1Table, QueueCapacity<1>>;
  using PostLevel = LevelOf<WithPost>;
  static_assert(ringBytes<Plain>() == 0);
  static_assert(ringBytes<CapOnly>() == 0);
  static_assert(PostLevel::queueCapacity == 8);
  static_assert(ringBytes<WithPost>() > 0);
  static_assert(LevelOf<One>::queueCapacity == 1);
  static_assert(ringBytes<One>() > 0);
  static_assert(ringBytes<ChildHost>() == 0);
  static_assert(ringBytes<Child>() > 0);
}

} // namespace
