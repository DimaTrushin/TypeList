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

} // namespace
