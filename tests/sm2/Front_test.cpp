#include "Lists/SM2/Front.h"

#include <gtest/gtest.h>

#include <type_traits>

using ext::SM2::event;
using ext::SM2::init;
using ext::SM2::parallel;
using ext::SM2::region;
using ext::SM2::state;
using ext::SM2::transition;

namespace Core = ext::SM2::Core;
namespace DSL = ext::SM2::DSL;
namespace Values = ext::Values;

namespace {

template<int n>
struct S {
  int value = 0;
};

template<int n>
struct E {};

using S1 = S<1>;
using S2 = S<2>;
using E1 = E<1>;

template<class St>
bool pass(St&) {
  return true;
}

template<class From, class To>
void act(From&, To&) {
}

template<class St>
void stay(St&) {
}

template<class St>
void enter(St&) {
}

template<class St>
void leave(St&) {
}

S1 makeS1() {
  return S1{1};
}

S2 makeS2() {
  return S2{2};
}

template<class St, class Mark = Core::Regular, class Factory = Core::NoFactory>
using At = DSL::State<St, Mark, Factory>;

using Initial1 = At<S1, Core::Initial>;
using Guard1 = decltype(&pass<S1>);
using Act12 = decltype(&act<S1, S2>);
using Stay1 = decltype(&stay<S1>);
using Make1 = decltype(&makeS1);
using Make2 = decltype(&makeS2);
using Core::TAction;
using Core::TGuard;

template<class Expected, class Actual>
constexpr bool is(const Actual&) noexcept {
  return std::is_same_v<Expected, Actual>;
}

template<class T, class U>
constexpr bool areSameTypes(const T&, const U&) noexcept {
  return std::is_same_v<T, U>;
}

template<class St>
concept acceptsFactory = requires(St st) { st(makeS2); };

TEST(SM2Dsl, EventEdgeForms) {
  constexpr auto full =
      *state<S1> + event<E1>[pass<S1>] / act<S1, S2> == state<S2>;
  static_assert(is<DSL::Edge<Initial1, E1, Guard1, Act12, At<S2>>>(full));
  static_assert(full.guard == &pass<S1> && full.action == &act<S1, S2>);
  static_assert(areSameTypes(
      full, state<S2> <= *state<S1> + event<E1>[pass<S1>] / act<S1, S2>));

  constexpr auto guarded = *state<S1> + event<E1>[pass<S1>] == state<S2>;
  static_assert(is<DSL::Edge<Initial1, E1, Guard1, TAction, At<S2>>>(guarded));
  static_assert(guarded.action == &Core::do_nothing);
  static_assert(
      areSameTypes(guarded, state<S2> <= *state<S1> + event<E1>[pass<S1>]));

  constexpr auto acting = *state<S1> + event<E1> / act<S1, S2> == state<S2>;
  static_assert(is<DSL::Edge<Initial1, E1, TGuard, Act12, At<S2>>>(acting));
  static_assert(acting.guard == &Core::always_true);
  static_assert(
      areSameTypes(acting, state<S2> <= *state<S1> + event<E1> / act<S1, S2>));

  constexpr auto bare = *state<S1> + event<E1> == state<S2>;
  static_assert(is<DSL::Edge<Initial1, E1, TGuard, TAction, At<S2>>>(bare));
  static_assert(areSameTypes(bare, state<S2> <= *state<S1> + event<E1>));
}

TEST(SM2Dsl, AnonymousEdgeForms) {
  constexpr auto full = (*state<S1>)[pass<S1>] / act<S1, S2> == state<S2>;
  static_assert(is<DSL::Edge<Initial1, void, Guard1, Act12, At<S2>>>(full));
  static_assert(
      areSameTypes(full, state<S2> <= (*state<S1>)[pass<S1>] / act<S1, S2>));

  constexpr auto guarded = (*state<S1>)[pass<S1>] == state<S2>;
  static_assert(
      is<DSL::Edge<Initial1, void, Guard1, TAction, At<S2>>>(guarded));
  static_assert(areSameTypes(guarded, state<S2> <= (*state<S1>)[pass<S1>]));

  constexpr auto acting = *state<S1> / act<S1, S2> == state<S2>;
  static_assert(is<DSL::Edge<Initial1, void, TGuard, Act12, At<S2>>>(acting));
  static_assert(areSameTypes(acting, state<S2> <= *state<S1> / act<S1, S2>));

  constexpr auto bare = *state<S1> == state<S2>;
  static_assert(is<DSL::Edge<Initial1, void, TGuard, TAction, At<S2>>>(bare));
  static_assert(areSameTypes(bare, state<S2> <= *state<S1>));

  constexpr auto loop = state<S1>[pass<S1>] == state<S1>;
  static_assert(is<DSL::Edge<At<S1>, void, Guard1, TAction, At<S1>>>(loop));
}

TEST(SM2Dsl, InternalEdgeForms) {
  constexpr auto full = state<S1> + event<E1>[pass<S1>] / stay<S1>;
  static_assert(is<DSL::InternalEdge<At<S1>, E1, Guard1, Stay1>>(full));
  static_assert(full.guard == &pass<S1> && full.action == &stay<S1>);

  constexpr auto acting = state<S1> + event<E1> / stay<S1>;
  static_assert(is<DSL::InternalEdge<At<S1>, E1, TGuard, Stay1>>(acting));

  constexpr auto guarded = state<S1> + event<E1>[pass<S1>];
  static_assert(is<DSL::StateEventGuard<At<S1>, E1, Guard1>>(guarded));

  static_assert(is<DSL::StateEvent<At<S1>, E1>>(state<S1> + event<E1>));
}

TEST(SM2Dsl, EntryExitForms) {
  constexpr auto en = enter<S2>;
  constexpr auto ex = leave<S2>;
  using En = decltype(&enter<S2>);
  using Ex = decltype(&leave<S2>);
  using Entry = DSL::StateEntry<At<S2>, En>;
  using Exit = DSL::StateExit<At<S2>, Ex>;
  using Both = DSL::StateEntryExit<At<S2>, En, Ex>;

  static_assert(is<Entry>(state<S2> <<= en));
  static_assert(is<Entry>(en >>= state<S2>));
  static_assert(is<Exit>(state<S2> >>= ex));
  static_assert(is<Exit>(ex <<= state<S2>));
  static_assert(is<Both>(en >>= state<S2> >>= ex));
  static_assert(is<Both>(ex <<= state<S2> <<= en));
  static_assert(is<Both>((state<S2> <<= en) >>= ex));
  static_assert(is<Both>((state<S2> >>= ex) <<= en));
  static_assert(is<Both>((en >>= state<S2>) >>= ex));
  static_assert(is<Both>((ex <<= state<S2>) <<= en));

  constexpr auto both = en >>= state<S2> >>= ex;
  static_assert(both.on_entry == &enter<S2> && both.on_exit == &leave<S2>);
}

TEST(SM2Dsl, Markers) {
  static_assert(is<Initial1>(*state<S1>));
  static_assert(is<At<S1, Core::Final>>(!state<S1>));
  static_assert(is<At<S1>>(state<S1>));
}

TEST(SM2Dsl, EdgeFactory) {
  constexpr auto edge = *state<S1> + event<E1> == state<S2>(makeS2);
  using Target = At<S2, Core::Regular, Make2>;
  static_assert(is<DSL::Edge<Initial1, E1, TGuard, TAction, Target>>(edge));
  static_assert(edge.target.factory == &makeS2);
  static_assert(
      areSameTypes(edge, state<S2>(makeS2) <= *state<S1> + event<E1>));
  static_assert(!acceptsFactory<Target>);
  static_assert(acceptsFactory<At<S2>>);
  EXPECT_EQ(edge.target.factory().value, 2);
}

TEST(SM2Dsl, MarkerFactory) {
  constexpr auto edge = *state<S1>(makeS1) + event<E1> == state<S2>;
  using Source = At<S1, Core::Initial, Make1>;
  static_assert(is<DSL::Edge<Source, E1, TGuard, TAction, At<S2>>>(edge));
  static_assert(is<Source>(*state<S1>(makeS1)));
  static_assert(is<At<S1, Core::Final, Make1>>(!state<S1>(makeS1)));
  EXPECT_EQ(edge.source.factory().value, 1);

  constexpr auto guarded = (*state<S1>(makeS1))[pass<S1>] == state<S2>;
  static_assert(is<DSL::Edge<Source, void, Guard1, TAction, At<S2>>>(guarded));
  constexpr auto acting = *state<S1>(makeS1) / act<S1, S2> == state<S2>;
  static_assert(is<DSL::Edge<Source, void, TGuard, Act12, At<S2>>>(acting));
  constexpr auto internal = *state<S1>(makeS1) + event<E1> / stay<S1>;
  static_assert(is<DSL::InternalEdge<Source, E1, TGuard, Stay1>>(internal));
  static_assert(
      areSameTypes(edge, state<S2> <= *state<S1>(makeS1) + event<E1>));
}

TEST(SM2Dsl, StandaloneFactory) {
  constexpr auto rows =
      transition(*state<S1> + event<E1> == state<S2>, state<S2>(makeS2));
  using Edge = DSL::Edge<Initial1, E1, TGuard, TAction, At<S2>>;
  using Entry = At<S2, Core::Regular, Make2>;
  static_assert(is<Values::Tuple<Edge, Entry>>(rows));
  EXPECT_EQ(Values::Get<1>(rows).factory().value, 2);
}

struct MakeS2 {
  int value;
  constexpr S2 operator()() const noexcept {
    return S2{value};
  }
};

struct MakeS2Static {
  static constexpr S2 operator()() noexcept {
    return S2{5};
  }
};

TEST(SM2Dsl, FactoryShapes) {
  constexpr auto lambda = state<S2>([] { return S2{3}; });
  static_assert(lambda.factory().value == 3);

  constexpr auto functor = state<S2>(MakeS2{4});
  static_assert(is<At<S2, Core::Regular, MakeS2>>(functor));
  static_assert(functor.factory.value == 4);

  constexpr auto staticCall = state<S2>(MakeS2Static{});
  static_assert(staticCall.factory().value == 5);

  constexpr auto pointer = state<S2>(&makeS2);
  static_assert(is<At<S2, Core::Regular, Make2>>(pointer));
  EXPECT_EQ(pointer.factory().value, 2);
}

struct Above {
  int limit;
  constexpr bool operator()(const S1& s) const noexcept {
    return s.value > limit;
  }
};

struct Add {
  int amount;
  constexpr void operator()(S2& s) const noexcept {
    s.value += amount;
  }
};

TEST(SM2Dsl, FunctionObjectsWithConstants) {
  constexpr auto edge = (*state<S1>)[Above{5}] / act<S1, S2> == state<S2>;
  static_assert(edge.guard.limit == 5);
  static_assert(!edge.guard(S1{5}) && edge.guard(S1{6}));

  constexpr auto entry = Add{10} >>= state<S2>;
  static_assert(entry.on_entry.amount == 10);
  S2 s{1};
  entry.on_entry(s);
  EXPECT_EQ(s.value, 11);
}

int openDevice() {
  return 3;
}

template<class Rg>
concept acceptsInit = requires(Rg region) { region(makeS2); };

TEST(SM2Dsl, InitAndRegions) {
  using Open = decltype(&openDevice);
  constexpr auto data = init(openDevice);
  static_assert(is<DSL::Init<Open>>(data));
  static_assert(data.init == &openDevice);

  constexpr auto rows = transition(init(openDevice), *state<S1>);
  static_assert(is<Values::Tuple<DSL::Init<Open>, Initial1>>(rows));

  constexpr auto regions =
      parallel(init(openDevice), region<S1>, region<S2>(makeS2),
               region<S2>([] { return S2{4}; }));
  using First = DSL::Region<S1, Core::NoInit>;
  using Second = DSL::Region<S2, Make2>;
  using Fourth = Values::TypeAt<decltype(regions)::TupleType, 3>;
  static_assert(
      is<DSL::Regions<DSL::Init<Open>, First, Second, Fourth>>(regions));
  static_assert(Values::Get<2>(regions).init == &makeS2);
  static_assert(Values::Get<3>(regions).init().value == 4);
  static_assert(acceptsInit<First> && !acceptsInit<Second>);
  static_assert(DSL::isRegions<std::remove_cv_t<decltype(regions)>>);
  static_assert(!DSL::isRegions<std::remove_cv_t<decltype(rows)>>);
  static_assert(!DSL::hasRejected<std::remove_cv_t<decltype(regions)>>);
}

TEST(SM2Dsl, Transition) {
  constexpr auto edge = *state<S1> + event<E1> == state<S2>;
  constexpr auto entry = state<S2> <<= enter<S2>;
  constexpr auto rows = transition(edge, entry, !state<S2>);
  using Rows =
      Values::Tuple<std::remove_cv_t<decltype(edge)>,
                    std::remove_cv_t<decltype(entry)>, At<S2, Core::Final>>;
  static_assert(is<Rows>(rows));
  static_assert(Values::Get<1>(rows).on_entry == &enter<S2>);
  static_assert(!DSL::hasRejected<Rows>);
  static_assert(is<Values::Tuple<>>(transition()));
}

} // namespace
