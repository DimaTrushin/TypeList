#include "Lists/SM2/Object.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using ext::SM2::event;
using ext::SM2::init;
using ext::SM2::Object;
using ext::SM2::state;
using ext::SM2::StateMachine;
using ext::SM2::StateRef;
using ext::SM2::transition;

namespace Logger = ext::SM2::Logger;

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

template<class T>
std::string nameOf() {
  if constexpr (std::is_same_v<T, Logger::Idle>)
    return "idle";
  else
    return T::name;
}

// A state that notes its construction and destruction.
template<class Name>
struct Noted {
  Noted() {
    note("make " + nameOf<Name>());
  }
  Noted(const Noted&) = default;
  ~Noted() {
    note("drop " + nameOf<Name>());
  }
};

struct Calm : Noted<Calm> {
  static constexpr const char* name = "Calm";
};

struct Walk : Noted<Walk> {
  static constexpr const char* name = "Walk";
};

struct Aim : Noted<Aim> {
  static constexpr const char* name = "Aim";
};

struct Fire : Noted<Fire> {
  static constexpr const char* name = "Fire";
};

struct Zoom : Noted<Zoom> {
  static constexpr const char* name = "Zoom";
};

struct Fight {};
struct Flee {};
struct Go {};

template<class St>
void enter(St&) {
  note("enter " + nameOf<St>());
}

template<class St>
void leave(St&) {
  note("leave " + nameOf<St>());
}

struct Ammo {
  int count = 7;
};

void load(Aim&, Ammo& ammo) {
  note("load " + std::to_string(ammo.count));
}

// Combat: Aim -Go-> Fire, with the datum Ammo.
struct CombatTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Aim> + event<Go> == state<Fire>,
                      state<Aim> <<= load, state<Aim> >>= leave<Aim>,
                      state<Fire> <<= enter<Fire>);
  }
};

struct Combat : StateMachine<CombatTable, ext::SM2::Data<Ammo>> {
  static constexpr const char* name = "Combat";
};

std::string where(const StateRef<Combat>& combat) {
  if (!combat.isStarted())
    return "idle";
  return combat.isAt<Aim>() ? "Aim" : "Fire";
}

void arm(StateRef<Combat> combat) {
  note("arm " + where(combat));
}

void disarm(const StateRef<Combat>& combat) {
  note("disarm " + where(combat));
}

void retreat(StateRef<Combat> combat) {
  note("retreat " + where(combat) + " " +
       std::to_string(combat.data<Ammo>().count));
}

// Player: Calm -Fight-> Combat -Flee-> Walk.
struct PlayerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Calm> + event<Fight> == state<Combat>,
                      state<Combat> + event<Flee> / retreat == state<Walk>,
                      state<Combat> <<= arm, state<Combat> >>= disarm,
                      state<Calm> >>= leave<Calm>, state<Walk> <<= enter<Walk>);
  }
};

struct Player : StateMachine<PlayerTable> {
  static constexpr const char* name = "Player";
};

struct Quiet : Logger::Tag {};

static_assert(!std::is_copy_constructible_v<StateRef<Combat>>);
static_assert(!std::is_move_constructible_v<StateRef<Combat>>);
static_assert(!std::is_default_constructible_v<StateRef<Combat>>);
static_assert(sizeof(StateRef<Combat>) == sizeof(void*));
static_assert(!ext::SM2::detail::isLoggedBy<Player, Quiet>);
static_assert(sizeof(Object<Player, Quiet>) == sizeof(Object<Player>));

TEST(SM2Nested, EntryAndExitOrder) {
  Object<Player> sm;
  sm.start();
  EXPECT_EQ(take(), (Log{"make Calm"}));
  EXPECT_TRUE(sm.process(Fight{}));
  EXPECT_EQ(take(),
            (Log{"leave Calm", "drop Calm", "arm idle", "make Aim", "load 7"}));
  EXPECT_TRUE(sm.isAt<Combat>());
  EXPECT_TRUE(sm.process(Flee{}));
  EXPECT_EQ(take(), (Log{"leave Aim", "disarm Aim", "retreat Aim 7", "drop Aim",
                         "make Walk", "enter Walk"}));
  EXPECT_TRUE(sm.isAt<Walk>());
  sm.reset();
  EXPECT_EQ(take(), (Log{"drop Walk"}));
}

TEST(SM2Nested, StateRefQueries) {
  Object<Player> sm;
  sm.start();
  EXPECT_FALSE(sm.stateIf<Combat>());
  sm.process(Fight{});
  take();
  auto combat = sm.stateIf<Combat>();
  static_assert(std::is_same_v<decltype(combat), StateRef<Combat>>);
  static_assert(std::is_same_v<decltype(combat.stateIf<Aim>()), const Aim*>);
  ASSERT_TRUE(combat);
  EXPECT_TRUE(combat.isStarted());
  EXPECT_FALSE(combat.isComplete());
  EXPECT_TRUE(combat.isAt<Aim>());
  EXPECT_FALSE(combat.isAt<Fire>());
  EXPECT_NE(combat.stateIf<Aim>(), nullptr);
  EXPECT_EQ(combat.stateIf<Fire>(), nullptr);
  EXPECT_EQ(combat.data<Ammo>().count, 7);
  const auto& constant = sm;
  EXPECT_TRUE(constant.stateIf<Combat>().isAt<Aim>());
  sm.process(Flee{});
  EXPECT_FALSE(sm.stateIf<Combat>());
  take();
}

static_assert(Object<Player>::acceptsEvent<Go>);

TEST(SM2Nested, ChildGetsTheEventFirst) {
  Object<Player> sm;
  sm.start();
  sm.process(Fight{});
  take();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_EQ(take(), (Log{"leave Aim", "drop Aim", "make Fire", "enter Fire"}));
  EXPECT_TRUE(sm.stateIf<Combat>().isAt<Fire>());
  EXPECT_FALSE(sm.process(Go{}));
  EXPECT_TRUE(take().empty());
}

// Charge: Combat -Go-> Walk, which the child takes first while it can.
struct ChargeTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Combat> + event<Go> == state<Walk>);
  }
};

TEST(SM2Nested, ParentEdgeWhenTheChildDoesNotStep) {
  Object<StateMachine<ChargeTable>> sm;
  sm.start();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_TRUE(sm.stateIf<Combat>().isAt<Fire>());
  take();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_EQ(take(), (Log{"drop Fire", "make Walk"}));
  EXPECT_TRUE(sm.isAt<Walk>());
}

bool g_steady_throws = false;

bool steady(const Aim&) {
  if (g_steady_throws)
    throw std::runtime_error("steady");
  return true;
}

bool g_misfire_throws = false;

void misfire(Fire&) {
  note("misfire");
  if (g_misfire_throws)
    throw std::runtime_error("misfire");
}

// Watch: Aim -Go[steady]-> Fire -Go/misfire-> Aim.
struct WatchTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Aim> + event<Go>[steady] == state<Fire>,
                      state<Fire> + event<Go> / misfire == state<Aim>,
                      state<Aim> >>= leave<Aim>);
  }
};

struct Watch : StateMachine<WatchTable> {};

void stand_down(StateRef<Watch>) {
  note("stand down");
}

struct GuardTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Watch> + event<Flee> == state<Walk>,
                      state<Watch> >>= stand_down);
  }
};

// A child guard that throws leaves every level in its state.
TEST(SM2Nested, ChildGuardThrows) {
  Object<StateMachine<GuardTable>> sm;
  sm.start();
  take();
  g_steady_throws = true;
  EXPECT_THROW(sm.process(Go{}), std::runtime_error);
  g_steady_throws = false;
  EXPECT_TRUE(take().empty());
  EXPECT_TRUE(sm.stateIf<Watch>().isAt<Aim>());
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_TRUE(sm.stateIf<Watch>().isAt<Fire>());
}

// A child action that throws leaves the child Idle: the parent closes the
// composite state by its on_exit and is Idle.
TEST(SM2Nested, ChildActionThrows) {
  Object<StateMachine<GuardTable>> sm;
  sm.start();
  sm.process(Go{});
  take();
  g_misfire_throws = true;
  EXPECT_THROW(sm.process(Go{}), std::runtime_error);
  g_misfire_throws = false;
  EXPECT_EQ(take(), (Log{"misfire", "drop Fire", "stand down"}));
  EXPECT_FALSE(sm.isStarted());
}

// Combat as the initial state, without an on_exit of its own: leaving it
// still exits its child.
struct ArmedTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Combat> + event<Flee> == state<Walk>);
  }
};

TEST(SM2Nested, InitialCompositeAndExitChain) {
  Object<StateMachine<ArmedTable>> sm;
  sm.start();
  EXPECT_EQ(take(), (Log{"make Aim", "load 7"}));
  sm.reset();
  EXPECT_EQ(take(), (Log{"leave Aim", "drop Aim"}));
  EXPECT_FALSE(sm.isStarted());
  sm.start();
  sm.process(Flee{});
  EXPECT_EQ(take(),
            (Log{"make Aim", "load 7", "leave Aim", "drop Aim", "make Walk"}));
}
//------------------------------------------------------------------------------
// A child that throws in its state at its start: the parent stays in it
//------------------------------------------------------------------------------

bool g_primed_throws = false;

bool primed(const Aim&) {
  if (g_primed_throws)
    throw std::runtime_error("primed");
  return false;
}

// Fuse: Aim -Go-> Fire, Aim -[primed]-> Fire, whose guard throws in the
// start, Aim entered.
struct FuseTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Aim> + event<Go> == state<Fire>,
                      state<Aim>[primed] == state<Fire>,
                      state<Aim> <<= enter<Aim>, state<Aim> >>= leave<Aim>);
  }
};

struct Fuse : StateMachine<FuseTable> {
  static constexpr const char* name = "Fuse";
};

void light(StateRef<Fuse>) {
  note("light");
}

void snuff(StateRef<Fuse> fuse) {
  note(fuse.isStarted() ? "snuff Aim" : "snuff idle");
}

// Blast: Calm -Fight-> Fuse -Flee-> Walk.
struct BlastTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Calm> + event<Fight> == state<Fuse>,
                      state<Fuse> + event<Flee> == state<Walk>,
                      state<Fuse> <<= light, state<Fuse> >>= snuff);
  }
};

struct Blast : StateMachine<BlastTable> {
  static constexpr const char* name = "Blast";
};

// Primer: the initial Fuse.
struct PrimerTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Fuse> + event<Flee> == state<Walk>,
                      state<Fuse> >>= snuff);
  }
};

struct Primer : StateMachine<PrimerTable> {};

// Demolition: the initial Primer.
struct DemolitionTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Primer> + event<Fight> == state<Calm>);
  }
};

class SM2NestedLiveChild : public testing::Test {
protected:
  void TearDown() override {
    g_primed_throws = false;
    take();
  }
};

TEST_F(SM2NestedLiveChild, TransitionKeepsComposite) {
  Object<Blast> sm;
  sm.start();
  take();
  g_primed_throws = true;
  EXPECT_THROW(sm.process(Fight{}), std::runtime_error);
  g_primed_throws = false;
  EXPECT_EQ(take(), (Log{"drop Calm", "light", "make Aim", "enter Aim"}));
  EXPECT_TRUE(sm.stateIf<Fuse>().isAt<Aim>());
  EXPECT_TRUE(sm.process(Flee{}));
  EXPECT_EQ(take(), (Log{"leave Aim", "snuff Aim", "drop Aim", "make Walk"}));
}

TEST_F(SM2NestedLiveChild, StartKeepsComposite) {
  Object<Primer> sm;
  g_primed_throws = true;
  EXPECT_THROW(sm.start(), std::runtime_error);
  g_primed_throws = false;
  EXPECT_EQ(take(), (Log{"make Aim", "enter Aim"}));
  EXPECT_TRUE(sm.stateIf<Fuse>().isAt<Aim>());
  sm.reset();
  EXPECT_EQ(take(), (Log{"leave Aim", "snuff Aim", "drop Aim"}));
}

TEST_F(SM2NestedLiveChild, StartKeepsEveryLevel) {
  Object<StateMachine<DemolitionTable>> sm;
  g_primed_throws = true;
  EXPECT_THROW(sm.start(), std::runtime_error);
  g_primed_throws = false;
  EXPECT_EQ(take(), (Log{"make Aim", "enter Aim"}));
  EXPECT_TRUE(sm.stateIf<Primer>().stateIf<Fuse>().isAt<Aim>());
  EXPECT_TRUE(sm.process(Fight{}));
  EXPECT_EQ(take(), (Log{"leave Aim", "snuff Aim", "drop Aim", "make Calm"}));
}
//------------------------------------------------------------------------------
// Compensation: three levels, Player > Combat > Scope
//------------------------------------------------------------------------------

bool g_zoom_in_throws = false;
bool g_zoom_out_throws = false;

void zoom_in(Zoom&) {
  note("zoom in");
  if (g_zoom_in_throws)
    throw std::runtime_error("zoom in");
}

void zoom_out(Zoom&) {
  note("zoom out");
  if (g_zoom_out_throws)
    throw std::runtime_error("zoom out");
}

struct ScopeTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Zoom> + event<Go> == state<Zoom>,
                      state<Zoom> <<= zoom_in, state<Zoom> >>= zoom_out);
  }
};

struct Scope : StateMachine<ScopeTable> {
  static constexpr const char* name = "Scope";
};

std::string where(const StateRef<Scope>& scope) {
  return scope.isStarted() ? "Zoom" : "idle";
}

void aim(StateRef<Scope> scope) {
  note("aim " + where(scope));
}

// The on_exit of each level is noexcept(isNothrow): a flag guard closes
// the level if it is, a catch otherwise.
bool g_lower_throws = false;

template<bool isNothrow>
void lower(StateRef<Scope> scope) noexcept(isNothrow) {
  note("lower " + where(scope));
  if constexpr (!isNothrow) {
    if (g_lower_throws)
      throw std::runtime_error("lower");
  }
}

template<bool isNothrow>
struct DeepCombatTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Scope> + event<Go> == state<Fire>,
                      state<Scope> <<= aim, state<Scope> >>= lower<isNothrow>);
  }
};

template<bool isNothrow>
struct DeepCombat : StateMachine<DeepCombatTable<isNothrow>> {
  static constexpr const char* name = "Combat";
};

template<bool isNothrow>
std::string where(const StateRef<DeepCombat<isNothrow>>& combat) {
  if (!combat.isStarted())
    return "idle";
  return combat.template isAt<Scope>() ? "Scope" : "Fire";
}

template<bool isNothrow>
void arm_deep(StateRef<DeepCombat<isNothrow>> combat) {
  note("arm " + where(combat));
}

template<bool isNothrow>
void disarm_deep(StateRef<DeepCombat<isNothrow>> combat) noexcept(isNothrow) {
  note("disarm " + where(combat));
}

template<bool isNothrow>
void retreat_deep(StateRef<DeepCombat<isNothrow>>) {
  note("retreat");
}

bool g_ready = false;

bool ready(Calm&) {
  return g_ready;
}

template<bool isNothrow>
struct DeepPlayerTable {
  using Combat = DeepCombat<isNothrow>;
  constexpr auto operator()() const noexcept {
    return transition(*state<Calm> + event<Fight> == state<Combat>,
                      state<Calm>[ready] == state<Combat>,
                      state<Combat> + event<Flee> / retreat_deep<isNothrow> ==
                          state<Walk>,
                      state<Combat> <<= arm_deep<isNothrow>,
                      state<Combat> >>= disarm_deep<isNothrow>);
  }
};

template<bool isNothrow>
struct DeepPlayer : StateMachine<DeepPlayerTable<isNothrow>> {
  static constexpr const char* name = "Player";
};

static_assert(!ext::SM2::detail::isNothrowEnterInitial<Scope, void>);
static_assert(!ext::SM2::detail::isNothrowExitCurrent<Scope, void>);

template<ext::SM2::detail::ChildStep step>
constexpr bool isAskedStep =
    requires { ext::SM2::detail::isNothrowStep<step, Scope, void>; };

static_assert(isAskedStep<ext::SM2::detail::ChildStep::Start> &&
              isAskedStep<ext::SM2::detail::ChildStep::Exit> &&
              !isAskedStep<ext::SM2::detail::ChildStep::Process> &&
              !isAskedStep<ext::SM2::detail::ChildStep::Close>);

template<class T>
class SM2NestedThrow : public testing::Test {
protected:
  void TearDown() override {
    g_zoom_in_throws = false;
    g_zoom_out_throws = false;
    g_lower_throws = false;
    g_ready = false;
    take();
  }
};

using Forms = testing::Types<std::true_type, std::false_type>;
TYPED_TEST_SUITE(SM2NestedThrow, Forms);

// A throw in the start of a child closes every level above it by its
// on_exit, in the reverse order, and leaves each Idle.
TYPED_TEST(SM2NestedThrow, EntryOnThreeLevels) {
  Object<DeepPlayer<TypeParam::value>> sm;
  sm.start();
  take();
  g_zoom_in_throws = true;
  EXPECT_THROW(sm.process(Fight{}), std::runtime_error);
  EXPECT_EQ(take(), (Log{"drop Calm", "arm idle", "aim idle", "make Zoom",
                         "zoom in", "drop Zoom", "lower idle", "disarm idle"}));
  EXPECT_FALSE(sm.isStarted());
}

TYPED_TEST(SM2NestedThrow, EntryByAnonymousEdge) {
  Object<DeepPlayer<TypeParam::value>> sm;
  g_ready = true;
  g_zoom_in_throws = true;
  EXPECT_THROW(sm.start(), std::runtime_error);
  EXPECT_EQ(take(),
            (Log{"make Calm", "drop Calm", "arm idle", "aim idle", "make Zoom",
                 "zoom in", "drop Zoom", "lower idle", "disarm idle"}));
  EXPECT_FALSE(sm.isStarted());
}

// A throw in the exit of a child still calls the on_exit of each level
// above it; the action and the target are skipped.
TYPED_TEST(SM2NestedThrow, ExitOnThreeLevels) {
  Object<DeepPlayer<TypeParam::value>> sm;
  sm.start();
  sm.process(Fight{});
  EXPECT_TRUE(sm.template stateIf<DeepCombat<TypeParam::value>>()
                  .template stateIf<Scope>()
                  .template isAt<Zoom>());
  take();
  g_zoom_out_throws = true;
  EXPECT_THROW(sm.process(Flee{}), std::runtime_error);
  EXPECT_EQ(take(),
            (Log{"zoom out", "drop Zoom", "lower idle", "disarm idle"}));
  EXPECT_FALSE(sm.isStarted());
}

// A child step that throws after its guard leaves the child Idle: each
// level above it closes by its on_exit and is Idle.
TYPED_TEST(SM2NestedThrow, ChildStepOnThreeLevels) {
  Object<DeepPlayer<TypeParam::value>> sm;
  sm.start();
  sm.process(Fight{});
  take();
  g_zoom_out_throws = true;
  EXPECT_THROW(sm.process(Go{}), std::runtime_error);
  EXPECT_EQ(take(),
            (Log{"zoom out", "drop Zoom", "lower idle", "disarm idle"}));
  EXPECT_FALSE(sm.isStarted());
}

// An on_exit that throws while a level closes replaces the exception; the
// levels above it still close.
TEST(SM2NestedThrowInClose, LevelsAboveStillClose) {
  Object<DeepPlayer<false>> sm;
  sm.start();
  sm.process(Fight{});
  take();
  g_zoom_out_throws = true;
  g_lower_throws = true;
  try {
    sm.process(Go{});
    ADD_FAILURE();
  } catch (const std::runtime_error& error) {
    EXPECT_STREQ(error.what(), "lower");
  }
  g_zoom_out_throws = false;
  g_lower_throws = false;
  EXPECT_EQ(take(),
            (Log{"zoom out", "drop Zoom", "lower idle", "disarm idle"}));
  EXPECT_FALSE(sm.isStarted());
}

// Entering Combat, the child start throws and the compensating on_exit
// throws too: that on_exit replaces the original, and the machine is Idle.
TEST(SM2NestedThrowInClose, EnterCompensationReplacesException) {
  Object<DeepPlayer<false>> sm;
  sm.start();
  take();
  g_zoom_in_throws = true;
  g_lower_throws = true;
  try {
    sm.process(Fight{});
    ADD_FAILURE();
  } catch (const std::runtime_error& error) {
    EXPECT_STREQ(error.what(), "lower");
  }
  g_zoom_in_throws = false;
  g_lower_throws = false;
  EXPECT_EQ(take(), (Log{"drop Calm", "arm idle", "aim idle", "make Zoom",
                         "zoom in", "drop Zoom", "lower idle", "disarm idle"}));
  EXPECT_FALSE(sm.isStarted());
}

TYPED_TEST(SM2NestedThrow, ResetOnThreeLevels) {
  Object<DeepPlayer<TypeParam::value>> sm;
  sm.start();
  sm.process(Fight{});
  take();
  g_zoom_out_throws = true;
  EXPECT_THROW(sm.reset(), std::runtime_error);
  EXPECT_EQ(take(),
            (Log{"zoom out", "drop Zoom", "lower idle", "disarm idle"}));
  EXPECT_FALSE(sm.isStarted());
  g_zoom_out_throws = false;
  sm.start();
  sm.process(Fight{});
  sm.reset();
  EXPECT_EQ(take(), (Log{"make Calm", "drop Calm", "arm idle", "aim idle",
                         "make Zoom", "zoom in", "zoom out", "lower Zoom",
                         "disarm Scope", "drop Zoom"}));
}

// The same exit chain in the destructor: the throw is swallowed and every
// level still closes.
TYPED_TEST(SM2NestedThrow, DestructorSwallowsExitChain) {
  {
    Object<DeepPlayer<TypeParam::value>> sm;
    sm.start();
    sm.process(Fight{});
    take();
    g_zoom_out_throws = true;
  }
  g_zoom_out_throws = false;
  EXPECT_EQ(take(),
            (Log{"zoom out", "drop Zoom", "lower idle", "disarm idle"}));
}
//------------------------------------------------------------------------------
// Logging
//------------------------------------------------------------------------------

struct Recorder : Logger::Tag {
  static std::string at(unsigned int depth) {
    return " " + std::to_string(depth);
  }

  template<class Level>
  void on(Logger::Start<Level> notice) {
    note("@start " + nameOf<Level>() + at(notice.depth));
  }

  template<class Level, class Source, class Target>
  void on(Logger::Force<Level, Source, Target> notice) {
    note("@force " + nameOf<Level>() + " " + nameOf<Source>() + " " +
         nameOf<Target>() + at(notice.depth));
  }

  template<class Level, class State>
  void on(Logger::Enter<Level, State> notice) {
    note("@enter " + nameOf<Level>() + " " + nameOf<State>() +
         at(notice.depth));
  }

  template<class Level, class State>
  void on(Logger::Exit<Level, State> notice) {
    note("@exit " + nameOf<Level>() + " " + nameOf<State>() + at(notice.depth));
  }
};

// Enter and Exit of a composite state show its StateRef.
struct CombatWatcher : Logger::Tag {
  static void on(Logger::Exit<Player, Combat> notice) {
    note("@exit at " + where(notice.state));
  }
};

TEST(SM2NestedLogger, ChildNoticesOneLevelDeeper) {
  Object<Player, Recorder> sm;
  sm.start();
  EXPECT_EQ(take(), (Log{"@start Player 0", "@force Player idle Calm 0",
                         "make Calm", "@enter Player Calm 0"}));
  sm.process(Fight{});
  EXPECT_EQ(take(), (Log{"@exit Player Calm 0", "leave Calm", "drop Calm",
                         "@enter Player Combat 0", "arm idle",
                         "@start Combat 1", "@force Combat idle Aim 1",
                         "make Aim", "@enter Combat Aim 1", "load 7"}));
  sm.process(Flee{});
  EXPECT_EQ(take(), (Log{"@exit Player Combat 0", "@exit Combat Aim 1",
                         "leave Aim", "disarm Aim", "retreat Aim 7", "drop Aim",
                         "make Walk", "@enter Player Walk 0", "enter Walk"}));
}

TEST(SM2NestedLogger, CompositeStateAsStateRef) {
  Object<Player, CombatWatcher> sm;
  sm.start();
  sm.process(Fight{});
  take();
  sm.process(Flee{});
  EXPECT_EQ(take()[0], "@exit at Aim");
}

TEST(SM2NestedLogger, CompensationSendsExit) {
  Object<DeepPlayer<true>, Recorder> sm;
  sm.start();
  take();
  g_zoom_in_throws = true;
  EXPECT_THROW(sm.process(Fight{}), std::runtime_error);
  g_zoom_in_throws = false;
  EXPECT_EQ(take(),
            (Log{"@exit Player Calm 0", "drop Calm", "@enter Player Combat 0",
                 "arm idle", "@start Combat 1", "@force Combat idle Scope 1",
                 "@enter Combat Scope 1", "aim idle", "@start Scope 2",
                 "@force Scope idle Zoom 2", "make Zoom", "@enter Scope Zoom 2",
                 "zoom in", "drop Zoom", "@exit Combat Scope 1", "lower idle",
                 "@exit Player Combat 0", "disarm idle"}));
}

// Sight: Calm -Fight-> Scope, without an on_exit of Scope.
struct SightTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Calm> + event<Fight> == state<Scope>);
  }
};

struct Sight : StateMachine<SightTable> {
  static constexpr const char* name = "Sight";
};

TEST(SM2NestedLogger, ClosingAfterChildStepSendsExit) {
  Object<DeepPlayer<true>, Recorder> sm;
  sm.start();
  sm.process(Fight{});
  take();
  g_zoom_out_throws = true;
  EXPECT_THROW(sm.process(Go{}), std::runtime_error);
  g_zoom_out_throws = false;
  EXPECT_EQ(take(), (Log{"@exit Scope Zoom 2", "zoom out", "drop Zoom",
                         "@exit Combat Scope 1", "lower idle",
                         "@exit Player Combat 0", "disarm idle"}));
  EXPECT_FALSE(sm.isStarted());
}

TEST(SM2NestedLogger, CompensationWithoutOnExitSendsExit) {
  Object<Sight, Recorder> sm;
  sm.start();
  take();
  g_zoom_in_throws = true;
  EXPECT_THROW(sm.process(Fight{}), std::runtime_error);
  g_zoom_in_throws = false;
  EXPECT_EQ(take(),
            (Log{"@exit Sight Calm 0", "drop Calm", "@enter Sight Scope 0",
                 "@start Scope 1", "@force Scope idle Zoom 1", "make Zoom",
                 "@enter Scope Zoom 1", "zoom in", "drop Zoom",
                 "@exit Sight Scope 0"}));
  EXPECT_FALSE(sm.isStarted());
}

struct ExitOfScopeThrows : Logger::Tag {
  static void on(Logger::Exit<Sight, Scope>) {
    throw std::runtime_error("exit notice");
  }
};

// The Exit notice of a compensating close throws: it replaces the original
// and leaves the machine Idle.
TEST(SM2NestedLogger, ExitNoticeDuringCompensationGoesIdle) {
  Object<Sight, ExitOfScopeThrows> sm;
  sm.start();
  take();
  g_zoom_in_throws = true;
  try {
    sm.process(Fight{});
    ADD_FAILURE();
  } catch (const std::runtime_error& error) {
    EXPECT_STREQ(error.what(), "exit notice");
  }
  g_zoom_in_throws = false;
  EXPECT_EQ(take(), (Log{"drop Calm", "make Zoom", "zoom in", "drop Zoom"}));
  EXPECT_FALSE(sm.isStarted());
}

TEST(SM2NestedLogger, ChildInItsStateSendsNoExit) {
  Object<Blast, Recorder> sm;
  sm.start();
  take();
  g_primed_throws = true;
  EXPECT_THROW(sm.process(Fight{}), std::runtime_error);
  g_primed_throws = false;
  EXPECT_EQ(take(),
            (Log{"@exit Blast Calm 0", "drop Calm", "@enter Blast Fuse 0",
                 "light", "@start Fuse 1", "@force Fuse idle Aim 1", "make Aim",
                 "@enter Fuse Aim 1", "enter Aim"}));
  EXPECT_TRUE(sm.stateIf<Fuse>().isAt<Aim>());
}

// A hook that throws once its flag is set; the notice of a step that has
// changed the level leaves it Idle, without on_entry or on_exit.
bool g_notice_throws = false;

void throwIfSet() {
  if (g_notice_throws) {
    g_notice_throws = false;
    throw std::runtime_error("notice");
  }
}

struct EnterCombatThrows : Logger::Tag {
  static void on(Logger::Enter<Player, Combat>) {
    throwIfSet();
  }
};

struct EnterWalkThrows : Logger::Tag {
  static void on(Logger::Enter<Player, Walk>) {
    throwIfSet();
  }
};

struct ActionThrows : Logger::Tag {
  static void on(Logger::Action<Player>) {
    throwIfSet();
  }
};

TEST(SM2NestedLogger, EnterNoticeOfCompositeThrows) {
  Object<Player, EnterCombatThrows> sm;
  sm.start();
  take();
  g_notice_throws = true;
  EXPECT_THROW(sm.process(Fight{}), std::runtime_error);
  EXPECT_EQ(take(), (Log{"leave Calm", "drop Calm"}));
  EXPECT_FALSE(sm.isStarted());
}

TEST(SM2NestedLogger, EnterNoticeOfStateThrows) {
  Object<Player, EnterWalkThrows> sm;
  sm.start();
  sm.process(Fight{});
  take();
  g_notice_throws = true;
  EXPECT_THROW(sm.process(Flee{}), std::runtime_error);
  EXPECT_EQ(take(), (Log{"leave Aim", "disarm Aim", "retreat Aim 7", "drop Aim",
                         "make Walk", "drop Walk"}));
  EXPECT_FALSE(sm.isStarted());
}

TEST(SM2NestedLogger, ActionNoticeAfterExitThrows) {
  Object<Player, ActionThrows> sm;
  sm.start();
  take();
  g_notice_throws = true;
  EXPECT_THROW(sm.process(Fight{}), std::runtime_error);
  EXPECT_EQ(take(), (Log{"leave Calm", "drop Calm"}));
  EXPECT_FALSE(sm.isStarted());
}

struct EnterZoomThrows : Logger::Tag {
  static void on(Logger::Enter<Scope, Zoom>) {
    throwIfSet();
  }
};

// The notice on the third level leaves it Idle, before the on_entry of
// Zoom; every level above it is closed by its on_exit.
TYPED_TEST(SM2NestedThrow, EnterNoticeOnThreeLevels) {
  Object<DeepPlayer<TypeParam::value>, EnterZoomThrows> sm;
  sm.start();
  take();
  g_notice_throws = true;
  EXPECT_THROW(sm.process(Fight{}), std::runtime_error);
  EXPECT_EQ(take(), (Log{"drop Calm", "arm idle", "aim idle", "make Zoom",
                         "drop Zoom", "lower idle", "disarm idle"}));
  EXPECT_FALSE(sm.isStarted());
}

struct Rearm {
  int count = 0;
};

Ammo supply(const Rearm& rearm) {
  note("supply " + std::to_string(rearm.count));
  return Ammo{rearm.count};
}

Ammo salvage(const Calm&) noexcept {
  note("salvage");
  return Ammo{2};
}

Ammo jam(const Flee&) {
  throw std::runtime_error("jam");
}

// Armory: the factories of Combat give its datum Ammo.
struct ArmoryTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Calm> + event<Rearm> == state<Combat>(supply),
                      state<Calm> + event<Fight> == state<Combat>(salvage),
                      state<Calm> + event<Flee> == state<Combat>(jam));
  }
};

struct Armory : StateMachine<ArmoryTable> {};

TEST(SM2NestedFactory, EdgeFactoryGivesChildDatum) {
  Object<Armory> sm;
  sm.start();
  take();
  EXPECT_TRUE(sm.process(Rearm{5}));
  EXPECT_EQ(take(), (Log{"drop Calm", "supply 5", "make Aim", "load 5"}));
  EXPECT_EQ(sm.stateIf<Combat>().data<Ammo>().count, 5);
}

TEST(SM2NestedFactory, SourceFactoryRunsBeforeTheSourceIsDestroyed) {
  Object<Armory> sm;
  sm.start();
  take();
  EXPECT_TRUE(sm.process(Fight{}));
  EXPECT_EQ(take(), (Log{"salvage", "drop Calm", "make Aim", "load 2"}));
}

TEST(SM2NestedFactory, ThrowingFactoryLeavesIdle) {
  Object<Armory> sm;
  sm.start();
  take();
  EXPECT_THROW(sm.process(Flee{}), std::runtime_error);
  EXPECT_EQ(take(), (Log{"drop Calm"}));
  EXPECT_FALSE(sm.isStarted());
}

struct Label {
  std::string text;
};

Ammo fill(int rounds, const Label& label) {
  note("fill " + label.text);
  return Ammo{rounds};
}

// Magazine: Combat with init(fill), whose arguments come from the parent.
struct MagazineTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Aim> + event<Go> == state<Fire>,
                      state<Aim> <<= load, init(fill));
  }
};

struct Magazine : StateMachine<MagazineTable, ext::SM2::Data<Ammo>> {};

ext::SM2::InitData<int, Label> stock() {
  return ext::SM2::InitData<int, Label>{9, Label{"stock"}};
}

// Depot: the initial Magazine is built by the factory of its marker.
struct DepotTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Magazine>(stock) + event<Flee> == state<Calm>);
  }
};

struct Depot : StateMachine<DepotTable> {};

TEST(SM2NestedFactory, MarkerFactoryGivesInitArguments) {
  Object<Depot> sm;
  sm.start();
  EXPECT_EQ(take(), (Log{"fill stock", "make Aim", "load 9"}));
  EXPECT_EQ(sm.stateIf<Magazine>().data<Ammo>().count, 9);
}

// Arsenal: the factory of Magazine is in an entry of its own.
struct ArsenalTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Calm> + event<Go> == state<Magazine>,
                      state<Magazine>(stock));
  }
};

struct Arsenal : StateMachine<ArsenalTable> {};

TEST(SM2NestedFactory, StandaloneFactoryGivesInitArguments) {
  Object<Arsenal> sm;
  sm.start();
  take();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_EQ(take(), (Log{"drop Calm", "fill stock", "make Aim", "load 9"}));
}
//------------------------------------------------------------------------------
// Completion and final composite states
//------------------------------------------------------------------------------

// Mission: Aim -Go-> !Fire, Aim -Flee-> !Zoom.
struct MissionTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Aim> + event<Go> == !state<Fire>,
                      state<Aim> + event<Flee> == !state<Zoom>,
                      state<Fire> <<= enter<Fire>);
  }
};

struct Mission : StateMachine<MissionTable> {};

// Volley: Aim -> !Fire, complete as soon as it starts.
struct VolleyTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Aim> == !state<Fire>);
  }
};

struct Volley : StateMachine<VolleyTable> {};

// Sortie: Calm -Fight-> Mission -> Walk, Calm -Flee-> Volley -> Walk.
struct SortieTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Calm> + event<Fight> == state<Mission>,
                      state<Calm> + event<Flee> == state<Volley>,
                      state<Mission> == state<Walk>,
                      state<Volley> == state<Walk>);
  }
};

TEST(SM2NestedCompletion, CompletionEdgeWaitsForCompleteChildAtEntry) {
  Object<StateMachine<SortieTable>> sm;
  sm.start();
  take();
  EXPECT_TRUE(sm.process(Fight{}));
  EXPECT_EQ(take(), (Log{"drop Calm", "make Aim"}));
  EXPECT_TRUE(sm.isAt<Mission>());
}

TEST(SM2NestedCompletion, CompletionAtEntryOfCompleteChild) {
  Object<StateMachine<SortieTable>> sm;
  sm.start();
  take();
  EXPECT_TRUE(sm.process(Flee{}));
  EXPECT_EQ(take(), (Log{"drop Calm", "make Aim", "drop Aim", "make Fire",
                         "drop Fire", "make Walk"}));
  EXPECT_TRUE(sm.isAt<Walk>());
}

TEST(SM2NestedCompletion, CompletionAfterChildStep) {
  Object<StateMachine<SortieTable>> sm;
  sm.start();
  sm.process(Fight{});
  take();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_EQ(take(), (Log{"drop Aim", "make Fire", "enter Fire", "drop Fire",
                         "make Walk"}));
  EXPECT_TRUE(sm.isAt<Walk>());
}

bool hit(StateRef<Mission> mission) {
  return mission.isAt<Fire>();
}

// Eject: Calm -Fight-> Mission -[hit]-> Walk, Mission -> Calm.
struct EjectTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Calm> + event<Fight> == state<Mission>,
                      state<Mission>[hit] == state<Walk>,
                      state<Mission> == state<Calm>);
  }
};

TEST(SM2NestedCompletion, CompletionGuardsSelectExit) {
  Object<StateMachine<EjectTable>> sm;
  sm.start();
  sm.process(Fight{});
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_TRUE(sm.isAt<Walk>());
  sm.reset();
  sm.start();
  sm.process(Fight{});
  EXPECT_TRUE(sm.process(Flee{}));
  EXPECT_TRUE(sm.isAt<Calm>());
  take();
}

int g_rounds = 0;

bool again(StateRef<Volley> volley) {
  note(volley.isAt<Fire>() ? "again Fire" : "again");
  return --g_rounds > 0;
}

// Repeat: Calm -Fight-> Volley -[again]-> Volley, an anonymous self-loop on
// a composite.
struct RepeatTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Calm> + event<Fight> == state<Volley>,
                      state<Volley>[again] == state<Volley>);
  }
};

TEST(SM2NestedCompletion, CompletionSelfLoopRepeatsWhileGuard) {
  Object<StateMachine<RepeatTable>> sm;
  sm.start();
  take();
  g_rounds = 3;
  EXPECT_TRUE(sm.process(Fight{}));
  EXPECT_EQ(take(), (Log{"drop Calm", "make Aim", "drop Aim", "make Fire",
                         "again Fire", "drop Fire", "make Aim", "drop Aim",
                         "make Fire", "again Fire", "drop Fire", "make Aim",
                         "drop Aim", "make Fire", "again Fire"}));
  EXPECT_TRUE(sm.isAt<Volley>());
}

// Strike: Calm -Fight-> !Mission, Calm -Flee-> !Walk.
struct StrikeTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Calm> + event<Fight> == !state<Mission>,
                      state<Calm> + event<Flee> == !state<Walk>);
  }
};

struct Strike : StateMachine<StrikeTable> {};

TEST(SM2NestedCompletion, FinalCompositeCompletesWithChild) {
  Object<Strike> sm;
  sm.start();
  EXPECT_TRUE(sm.process(Fight{}));
  EXPECT_FALSE(sm.isComplete());
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_TRUE(sm.isComplete());
  EXPECT_TRUE(sm.stateIf<Mission>().isAt<Fire>());
  EXPECT_FALSE(sm.process(Go{}));
  take();
}

TEST(SM2NestedCompletion, FinalSimpleStateUnchanged) {
  Object<Strike> sm;
  sm.start();
  EXPECT_TRUE(sm.process(Flee{}));
  EXPECT_TRUE(sm.isComplete());
  take();
}

// Mission: Go -> Walk; Mission takes Go while it can.
struct PursuitTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Mission> + event<Go> == state<Walk>);
  }
};

TEST(SM2NestedCompletion, CompleteChildPassesEventsToParent) {
  Object<StateMachine<PursuitTable>> sm;
  sm.start();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_TRUE(sm.stateIf<Mission>().isComplete());
  take();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_EQ(take(), (Log{"drop Fire", "make Walk"}));
  EXPECT_TRUE(sm.isAt<Walk>());
}

void shout(StateRef<Combat>) {
  note("shout");
}

// Hold: Combat -Go/shout, an internal edge that the child goes before.
struct HoldTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Combat> + event<Go> / shout);
  }
};

TEST(SM2NestedCompletion, InternalEdgeOfParentNotTriedAfterChild) {
  Object<StateMachine<HoldTable>> sm;
  sm.start();
  take();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_EQ(take(), (Log{"leave Aim", "drop Aim", "make Fire", "enter Fire"}));
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_EQ(take(), (Log{"shout"}));
}

// Campaign: Strike -> Walk, which waits until Strike is in its final Mission.
struct CampaignTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Strike> == state<Walk>);
  }
};

TEST(SM2NestedCompletion, FinalCompositeInGrandparentCompletion) {
  Object<StateMachine<CampaignTable>> sm;
  sm.start();
  EXPECT_TRUE(sm.process(Fight{}));
  EXPECT_TRUE(sm.isAt<Strike>());
  take();
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_EQ(take(), (Log{"drop Aim", "make Fire", "enter Fire", "drop Fire",
                         "make Walk"}));
  EXPECT_TRUE(sm.isAt<Walk>());
}

// Spark: Aim -Go-> !Fire, Aim -[primed]-> !Fire.
struct SparkTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Aim> + event<Go> == !state<Fire>,
                      state<Aim>[primed] == !state<Fire>,
                      state<Aim> <<= enter<Aim>);
  }
};

struct Spark : StateMachine<SparkTable> {};

// Relay: Calm -Fight-> Walk -> Spark -> Calm.
struct RelayTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Calm> + event<Fight> == state<Walk>,
                      state<Walk> == state<Spark>, state<Spark> == state<Calm>);
  }
};

TEST_F(SM2NestedLiveChild, CompletionEntryKeepsComposite) {
  Object<StateMachine<RelayTable>> sm;
  sm.start();
  take();
  g_primed_throws = true;
  EXPECT_THROW(sm.process(Fight{}), std::runtime_error);
  g_primed_throws = false;
  EXPECT_EQ(take(), (Log{"drop Calm", "make Walk", "drop Walk", "make Aim",
                         "enter Aim"}));
  EXPECT_TRUE(sm.stateIf<Spark>().isAt<Aim>());
  EXPECT_TRUE(sm.process(Go{}));
  EXPECT_TRUE(sm.isAt<Calm>());
}

TEST(SM2NestedCompletion, FinalSimpleStateInGrandparentCompletion) {
  Object<StateMachine<CampaignTable>> sm;
  sm.start();
  take();
  EXPECT_TRUE(sm.process(Flee{}));
  EXPECT_EQ(take(), (Log{"drop Calm", "make Walk", "drop Walk", "make Walk"}));
  EXPECT_TRUE(sm.isAt<Walk>());
}

ext::SM2::InitData<int, Label> spare() noexcept {
  return ext::SM2::InitData<int, Label>{3, Label{}};
}

template<auto f>
using FactoryOf = ext::Values::Value_t<decltype(f), f>;

// Combat from salvage builds Ammo, which cannot throw; Magazine from spare
// calls init(fill), which may.
static_assert(ext::SM2::detail::isNothrowBuild<Combat, FactoryOf<&salvage>>);
static_assert(!ext::SM2::detail::isNothrowBuild<Magazine, FactoryOf<&spare>>);

// Charger: Fuse with the datum Ammo, which the factory of Crate gives.
struct Charger : StateMachine<FuseTable, ext::SM2::Data<Ammo>> {};

struct CrateTable {
  constexpr auto operator()() const noexcept {
    return transition(*state<Calm> + event<Rearm> == state<Charger>(supply));
  }
};

TEST_F(SM2NestedLiveChild, FactoryEntryKeepsComposite) {
  Object<StateMachine<CrateTable>> sm;
  sm.start();
  take();
  g_primed_throws = true;
  EXPECT_THROW(sm.process(Rearm{4}), std::runtime_error);
  g_primed_throws = false;
  EXPECT_EQ(take(), (Log{"drop Calm", "supply 4", "make Aim", "enter Aim"}));
  EXPECT_EQ(sm.stateIf<Charger>().data<Ammo>().count, 4);
  EXPECT_TRUE(sm.stateIf<Charger>().isAt<Aim>());
}

} // namespace
