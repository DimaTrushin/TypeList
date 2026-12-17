#include "Lists/SM2/Object.h"
#include "Lists/SM2/Parallel.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using ext::SM2::Create;
using ext::SM2::event;
using ext::SM2::parallel;
using ext::SM2::Post;
using ext::SM2::Posted;
using ext::SM2::QueueCapacity;
using ext::SM2::region;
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
    return transition(*state<ParentLeaf> + event<Go> / parentAct ==
                          state<EntryChild>,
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
  EXPECT_EQ(take(), (Log{"parent", "enter1", "tick 1", "parent-tock"}));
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

struct SilentLog : ext::SM2::Logger::Tag {};

TEST(SM2Queue, StorageTagIsOneParameter) {
  using ext::SM2::QueueStorage;
  using ext::SM2::detail::LoggerOf;
  using ext::SM2::detail::QueueMemberStorage;
  using ext::SM2::detail::StorageOf;
  static_assert(std::is_same_v<StorageOf<>, QueueStorage::Stack>);
  static_assert(
      std::is_same_v<StorageOf<QueueStorage::Stack>, QueueStorage::Stack>);
  static_assert(
      std::is_same_v<StorageOf<QueueStorage::Member>, QueueStorage::Member>);
  static_assert(std::is_same_v<StorageOf<SilentLog, QueueStorage::Member>,
                               QueueStorage::Member>);
  static_assert(
      std::is_same_v<LoggerOf<WithPost, QueueStorage::Member, SilentLog>,
                     SilentLog>);
  static_assert(
      std::is_empty_v<QueueMemberStorage<WithPost, QueueStorage::Member>>);
  static_assert(
      std::is_empty_v<QueueMemberStorage<WithPost, QueueStorage::Stack>>);
  auto sm = Create<WithPost, QueueStorage::Member>();
  sm.start();
  EXPECT_TRUE(sm.process(E1{1}));
  EXPECT_EQ(take(), (Log{"act 1", "tick 11"}));
}

struct Host {};

void layHost(Host&, const E2&, Post<E2>& post) {
  EXPECT_EQ(post.post(E2{}), Posted::Ok);
}

struct LoudTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Host> + event<E2> / layHost,
                      state<Host> + event<E1> == state<WithPost>);
  }
};

struct QuietTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<WithPost>);
  }
};

using Loud = Description<LoudTable>;
using Quiet = Description<QuietTable>;

struct Narrow {};
struct Broad {};

struct TinyEv {
  char c = 0;
};

struct WideEv {
  alignas(64) int n = 0;
};

void postTiny(Narrow&, const E1&, Post<TinyEv>& post) {
  EXPECT_EQ(post.post(TinyEv{}), Posted::Ok);
}

void takeTiny(Narrow&, const TinyEv&) {
}

void postWide(Broad&, const E1&, Post<WideEv>& post) {
  EXPECT_EQ(post.post(WideEv{}), Posted::Ok);
}

void takeWide(Broad&, const WideEv&) {
}

struct BroadTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Broad> + event<E1> / postWide,
                      state<Broad> + event<WideEv> / takeWide);
  }
};

using BroadMachine = Description<BroadTable, QueueCapacity<1>>;

struct NarrowTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Narrow> + event<E1> / postTiny,
                      state<Narrow> + event<TinyEv> / takeTiny,
                      state<Narrow> + event<E2> == state<BroadMachine>);
  }
};

using NarrowHost = Description<NarrowTable, QueueCapacity<1>>;

struct Zone {};

void postZone(Zone&, const E1&, Post<Tick>& post) {
  EXPECT_EQ(post.post(Tick{}), Posted::Ok);
}

void takeZone(Zone&, const Tick&) {
}

struct ZoneTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Zone> + event<E1> / postZone,
                      state<Zone> + event<Tick> / takeZone);
  }
};

using Zone1 = Description<ZoneTable, QueueCapacity<1>>;
using Zone2 = Description<ZoneTable, QueueCapacity<2>>;

struct Zones {
  constexpr auto operator()() const noexcept {
    return parallel(region<Zone1>, region<Zone2>);
  }
};

using ZoneMachine = Description<Zones>;

template<class T>
constexpr bool namesOffset = requires { sizeof(T::Offset); };

template<class Machine>
constexpr std::size_t memberRingBytes() {
  using Level = ext::SM2::detail::LevelOf<Machine>;
  return Level::queueCapacity *
         sizeof(ext::SM2::detail::RingSlot<typename Level::LocalTypes>);
}

TEST(SM2Queue, BufferBytesAndOffsets) {
  using ext::SM2::detail::LevelOf;
  using ext::SM2::detail::localBytes;
  using ext::SM2::detail::Offset;
  using ext::SM2::detail::Size;
  using CapOnly = Description<PlainTable, QueueCapacity<4>>;
  using One = Description<Overflow1Table, QueueCapacity<1>>;
  using PostLevel = LevelOf<WithPost>;
  using HostLevel = LevelOf<NarrowHost>;
  using BroadLevel = LevelOf<BroadMachine>;
  using BroadSlot = ext::SM2::detail::RingSlot<typename BroadLevel::LocalTypes>;
  constexpr std::size_t hole = Offset<NarrowHost, BroadMachine>;

  static_assert(Size<LevelOf<Plain>> == 0);
  static_assert(Size<LevelOf<CapOnly>> == 0);
  static_assert(PostLevel::queueCapacity == 8);
  static_assert(Size<PostLevel> == memberRingBytes<WithPost>());
  static_assert(
      ext::SM2::detail::segmentAlign<PostLevel> ==
      alignof(ext::SM2::detail::RingSlot<typename PostLevel::LocalTypes>));
  static_assert(LevelOf<One>::queueCapacity == 1);
  static_assert(Size<LevelOf<One>> == memberRingBytes<One>());

  static_assert(Offset<Loud, WithPost> != Offset<Quiet, WithPost>);
  static_assert(Offset<Quiet, WithPost> == 0);
  static_assert(Size<LevelOf<Quiet>> == Size<PostLevel>);
  static_assert(!namesOffset<WithPost>);

  static_assert(localBytes<HostLevel> % alignof(BroadSlot) != 0);
  static_assert(hole % alignof(BroadSlot) == 0);
  static_assert(hole > localBytes<HostLevel>);
  static_assert(Size<HostLevel> == hole + Size<BroadLevel>);

  static_assert(Size<LevelOf<ZoneMachine>> ==
                Size<LevelOf<Zone1>> + Size<LevelOf<Zone2>>);
  static_assert(Offset<ZoneMachine, Zone1> == 0);
  static_assert(Offset<ZoneMachine, Zone2> == Size<LevelOf<Zone1>>);
}

TEST(SM2Queue, MemberSlabBytes) {
  using ext::SM2::QueueStorage;
  using ext::SM2::detail::LevelOf;
  using ext::SM2::detail::Size;
  static_assert(sizeof(ext::SM2::Object<Plain>) ==
                sizeof(ext::SM2::Object<WithPost>));
  static_assert(sizeof(ext::SM2::Object<WithPost, QueueStorage::Stack>) ==
                sizeof(ext::SM2::Object<WithPost>));
  static_assert(sizeof(ext::SM2::Object<Plain, QueueStorage::Member>) ==
                sizeof(ext::SM2::Object<Plain>));
  static_assert(Size<LevelOf<Quiet>> > 0);
  static_assert(TL::fast::isEmpty<LevelOf<Quiet>::LocalTypes>);
  static_assert(sizeof(ext::SM2::Object<Quiet, QueueStorage::Member>) >
                sizeof(ext::SM2::Object<Quiet>));
  static_assert(sizeof(ext::SM2::Object<WithPost, QueueStorage::Member>) >=
                Size<LevelOf<WithPost>>);
  static_assert(sizeof(ext::SM2::Object<Quiet, QueueStorage::Member>) >=
                Size<LevelOf<Quiet>>);
}

TEST(SM2Queue, MemberHandleOpensChildRing) {
  using ext::SM2::QueueStorage;
  using ext::SM2::detail::LevelOf;
  using ext::SM2::detail::MemberSlabKind;
  using ext::SM2::detail::QueueMemberStorage;
  QueueMemberStorage<LevelOf<Quiet>, QueueStorage::Member,
                     MemberSlabKind::Bytes>
      slab;
  auto root = slab.root();
  auto child = root.template child<Quiet, WithPost>();
  EXPECT_TRUE(child.queue().empty());
  EXPECT_EQ(child.queue().push(Tick{3}), Posted::Ok);
  EXPECT_FALSE(child.queue().empty());
}

TEST(SM2Queue, MemberChildPostUsesObjectSlab) {
  auto sm = Create<Quiet, ext::SM2::QueueStorage::Member>();
  sm.start();
  take();
  EXPECT_TRUE(sm.process(E1{4}));
  EXPECT_EQ(take(), (Log{"act 4", "tick 14"}));
}

TEST(SM2Queue, MemberStartDrainsChildOnEntry) {
  auto sm =
      Create<Description<EntryHostTable>, ext::SM2::QueueStorage::Member>();
  sm.start();
  EXPECT_EQ(take(), (Log{"enter1", "tick 1"}));
}

TEST(SM2Queue, MemberCopyHasItsOwnSlab) {
  using ext::SM2::QueueStorage;
  auto first = Create<WithPost, QueueStorage::Member>();
  first.start();
  auto second = first;
  EXPECT_TRUE(first.process(E1{1}));
  EXPECT_EQ(take(), (Log{"act 1", "tick 11"}));
  second.start();
  EXPECT_TRUE(second.process(E1{2}));
  EXPECT_EQ(take(), (Log{"act 2", "tick 12"}));
}

TEST(SM2Queue, MemberMoveLeavesSourceUsable) {
  using ext::SM2::QueueStorage;
  auto source = Create<WithPost, QueueStorage::Member>();
  source.start();
  auto dest = std::move(source);
  EXPECT_TRUE(dest.process(E1{1}));
  EXPECT_EQ(take(), (Log{"act 1", "tick 11"}));
  source.start();
  EXPECT_TRUE(source.process(E1{2}));
  EXPECT_EQ(take(), (Log{"act 2", "tick 12"}));
}

TEST(SM2Queue, MemberChildCapacityChangesObject) {
  using ext::SM2::QueueStorage;
  using ext::SM2::detail::LevelOf;
  using ext::SM2::detail::Size;
  using SmallHost = Description<SmallHostTable>;
  using LargeHost = Description<LargeHostTable>;
  static_assert(sizeof(ext::SM2::Object<SmallHost>) ==
                sizeof(ext::SM2::Object<LargeHost>));
  static_assert(sizeof(ext::SM2::Object<SmallHost, QueueStorage::Member>) <
                sizeof(ext::SM2::Object<LargeHost, QueueStorage::Member>));
  static_assert(sizeof(ext::SM2::Object<LargeHost, QueueStorage::Member>) >=
                Size<LevelOf<LargeHost>>);
  static_assert(Size<LevelOf<SmallHost>> < Size<LevelOf<LargeHost>>);
}

TEST(SM2Queue, GrandchildSegmentIsOffsetFromChild) {
  using ext::SM2::detail::LevelOf;
  using ext::SM2::detail::localBytes;
  using ext::SM2::detail::Offset;
  using ext::SM2::detail::Size;
  static_assert(localBytes<LevelOf<Mid>> > 0);
  static_assert(Offset<Mid, Grand> ==
                ext::SM2::detail::alignUp(
                    localBytes<LevelOf<Mid>>,
                    ext::SM2::detail::segmentAlign<LevelOf<Grand>>));
  static_assert(Offset<DeepHost, Mid> == 0);
  static_assert(Size<LevelOf<DeepHost>> ==
                Offset<Mid, Grand> + Size<LevelOf<Grand>>);
  auto member = Create<DeepHost, ext::SM2::QueueStorage::Member>();
  member.start();
  take();
  EXPECT_TRUE(member.process(Go{}));
  EXPECT_EQ(take(), (Log{"act", "enter", "pong", "tock"}));
  EXPECT_TRUE(member.stateIf<Mid>().stateIf<Grand>().isAt<Gb>());
}

TEST(SM2Queue, MemberParentRingSurvivesChild) {
  using Parent = Description<ParentAndChildTable>;
  auto sm = Create<Parent, ext::SM2::QueueStorage::Member>();
  sm.start();
  take();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_EQ(take(), (Log{"parent", "enter1", "tick 1", "parent-tock"}));
}

struct Leaf {};

void leafEnter(Leaf&, Post<Pong>& post) {
  note("leaf");
  EXPECT_EQ(post.post(Pong{}), Posted::Ok);
}

void onLeafPong(Leaf&, const Pong&) {
  note("pong");
}

struct LeafTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Leaf>, state<Leaf> <<= leafEnter,
                      state<Leaf> + event<Pong> / onLeafPong);
  }
};

using LeafMachine = Description<LeafTable>;

struct GapTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<LeafMachine>);
  }
};

using Gap = Description<GapTable>;

struct Top {};

void topAct(Top&, const Go&, Post<Tock>& post) {
  note("top");
  EXPECT_EQ(post.post(Tock{}), Posted::Ok);
}

void onTopTock(ext::SM2::StateRef<Gap>) {
  note("tock");
}

struct TopTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Top> + event<Go> / topAct == state<Gap>,
                      state<Gap> + event<Tock> / onTopTock);
  }
};

using TopMachine = Description<TopTable>;

TEST(SM2Queue, SilentMiddleForwardsMemberSegment) {
  using ext::SM2::detail::LevelOf;
  using ext::SM2::detail::Size;
  static_assert(TL::fast::isEmpty<LevelOf<Gap>::LocalTypes>);
  static_assert(Size<LevelOf<Gap>> > 0);
  static_assert(Size<LevelOf<TopMachine>> > Size<LevelOf<Gap>>);
  auto stacked = Create<TopMachine>();
  stacked.start();
  take();
  EXPECT_TRUE(stacked.process(Go{}));
  EXPECT_EQ(take(), (Log{"top", "leaf", "pong", "tock"}));
  auto member = Create<TopMachine, ext::SM2::QueueStorage::Member>();
  member.start();
  take();
  EXPECT_TRUE(member.process(Go{}));
  EXPECT_EQ(take(), (Log{"top", "leaf", "pong", "tock"}));
}

TEST(SM2Queue, MemberQueueCapacityOption) {
#ifdef NDEBUG
  auto sm = Create<Description<Overflow1Table, QueueCapacity<1>>,
                   ext::SM2::QueueStorage::Member>();
  sm.start();
  EXPECT_TRUE(sm.process(E1{}));
#endif
}

struct LoudTick {
  int n = 0;

  LoudTick() = default;
  explicit LoudTick(int value) noexcept : n(value) {
  }
  LoudTick(const LoudTick&) = delete;
  LoudTick(LoudTick&& other) noexcept : n(other.n) {
    other.n = 0;
  }
  ~LoudTick() {
    if (n != 0)
      note("drop " + std::to_string(n));
  }
};

int g_throws = 0;

void boom(S1&, const E1& event, Post<LoudTick>& post) {
  note("boom " + std::to_string(event.n));
  EXPECT_EQ(post.post(LoudTick{event.n}), Posted::Ok);
  if (g_throws != 0)
    throw std::runtime_error("boom");
}

void onLoud(S1&, const LoudTick& tick) {
  note("tick " + std::to_string(tick.n));
}

struct BoomTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / boom,
                      state<S1> + event<LoudTick> / onLoud);
  }
};

TEST(SM2Queue, MemberThrowDropsPostedEvent) {
  auto sm = Create<Description<BoomTable>, ext::SM2::QueueStorage::Member>();
  sm.start();
  g_throws = 1;
  ASSERT_THROW(sm.process(E1{1}), std::runtime_error);
  ASSERT_EQ(take(), (Log{"boom 1", "drop 1"}));
  g_throws = 0;
  EXPECT_TRUE(sm.process(E1{2}));
  EXPECT_EQ(take(), (Log{"boom 2", "tick 2", "drop 2"}));
}

void enterBoom(S1&, Post<LoudTick>& post) {
  note("enter");
  EXPECT_EQ(post.post(LoudTick{4}), Posted::Ok);
  if (g_throws != 0)
    throw std::runtime_error("enter");
}

struct EnterBoomTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> <<= enterBoom,
                      state<S1> + event<LoudTick> / onLoud);
  }
};

TEST(SM2Queue, MemberStartThrowDropsPostedEvent) {
  using ext::SM2::QueueStorage;
  auto sm = Create<Description<EnterBoomTable>, QueueStorage::Member>();
  g_throws = 1;
  ASSERT_THROW(sm.start(), std::runtime_error);
  ASSERT_EQ(take(), (Log{"enter", "drop 4"}));
  g_throws = 0;
  sm.start();
  EXPECT_EQ(take(), (Log{"enter", "tick 4", "drop 4"}));
}

#ifndef NDEBUG
void copyRunning(S1&, const E1&);

struct CopyDuringTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<S1> + event<E1> / copyRunning);
  }
};

using CopyDuring = Description<CopyDuringTable>;

ext::SM2::Object<CopyDuring, ext::SM2::QueueStorage::Member>* g_running =
    nullptr;

void copyRunning(S1&, const E1&) {
  auto copy = *g_running;
  static_cast<void>(copy);
}

TEST(SM2Queue, MemberCopyDuringStepAborts) {
  using ext::SM2::QueueStorage;
  auto sm = Create<CopyDuring, QueueStorage::Member>();
  g_running = &sm;
  sm.start();
  EXPECT_DEATH((void)sm.process(E1{}), "copy or move while a step runs");
  g_running = nullptr;
}
#endif

} // namespace
