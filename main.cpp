// #include "Lists/ListToStream.h"
// #include "Lists/Lists.h"
// #include "Lists/Print.h"
#include "Lists/StateMachine.h"
#include "test1.h"

#include <cassert>
// #include <cstdint>
#include <iostream>
// #include <string_view>
// #include <variant>
// #include <vector>

namespace SM5 {
using namespace ext;
using namespace ext::Logic;

namespace State0 {
using List1 = TL::List<>;
using Pairs1 = TL::PairSet<List1>;

template<template<class...> class F, class... Ts>
struct TBind {
  template<class... Args>
  using type = F<Ts..., Args...>;
};

template<class T>
struct IsInt_t : TBind<areSame2_t, int>::template type<T> {};

template<class T>
constexpr bool IsInt = IsInt_t<T>::value;

// a -> Wa
template<class T>
struct Pure0 {
  using Extract = T;
};

// a -> Wa
template<class T>
using Pure = Pure0<T>;

// (a->b) -> W(a->b)
template<template<class> class F>
struct Pure1 {
  template<class T>
  using Extract = F<T>;
};

// (a->b->c) -> W(a->b->c)
template<template<class, class> class F>
struct Pure2 {
  template<class T, class U>
  using Extract = F<T, U>;
};

// a -> Wa
template<class T>
using Return0 = Pure0<T>;

// a -> Wa
template<class T>
using Return = Pure<T>;

// (a->b) -> W(a->b)
template<template<class> class F>
using Return1 = Pure1<F>;

// (a->b->c) -> W(a->b->c)
template<template<class, class> class F>
using Return2 = Pure2<F>;

// Wa -> a
template<class WT>
using Join = typename WT::Extract;

// ((b->c)->(a->b)->W(a->c)) -> W(b->c) -> W(a->b) -> W(a->c)

// Compose does not exist
// pure(f.g)
// (b->c) -> (a->b) -> W(a->c)
template<template<class> class F, template<class> class G>
struct PureCompose2 {
  template<class T>
  using Extract = F<G<T>>;
};

// W(a->b) -> Wa -> Wb
template<class WF, class WT>
struct Ap {
  using Extract = WF::template Extract<typename WT::Extract>;
};

// W(a->b) -> Wa -> b
// W(a->Wb) -> Wa -> Wb
template<class WF, class WT>
using EAp = typename Ap<WF, WT>::Extract;

// W((b->c)->(a->b)->(a->c)) -> W(b->c) -> W(a->b) ->W(a->c)
template<class WF, class WT, class WU>
struct Ap2 {
  using Extract =
      WF::template Extract<WT::template Extract, WU::template Extract>;
};

// template<class WF, class WU>
// struct ApCompose : Ap2<PureCompose2, WF, WU> {};

// (a->b) -> Wa -> Wb
template<template<class> class F, class WT>
struct FMap {
  using Extract = F<typename WT::Extract>;
};

// (a->Wb) -> Wa -> Wb
template<template<class> class F, class WT>
struct Bind : F<typename WT::Extract> {};

// (a->Wb) -> Wa -> Wb
template<template<class> class F, class WT>
using Bind10 = Bind<F, WT>;

// (a->b->Wc) -> Wa -> Wb -> Wc
template<template<class, class> class F, class WT, class WU>
struct Bind200 : F<typename WT::Extract, typename WU::Extract> {};

// ((b->c)->(a->b)->W(a->c)) -> W(b->c) -> W(a->b) -> W(a->c)
template<template<template<class> class, template<class> class> class F,
         class WT, class WU>
struct Bind211 : F<WT::template Extract, WU::template Extract> {};

// W(b->c) -> W(a->b) -> W(a->c)
template<class WT, class WU>
struct DotCompose : Bind211<PureCompose2, WT, WU> {};

template<template<class> class... Fs>
struct PureKleisli {};

// (b->Wc) -> (a->Wb) -> W(a->Wc)
template<template<class> class F1, template<class> class... Fs>
struct PureKleisli<F1, Fs...> {
  template<class T>
  using Extract = Bind<F1, typename PureKleisli<Fs...>::template Extract<T>>;
};

// a -> WWa
template<>
struct PureKleisli<> {
  template<class T>
  using Extract = Pure<T>;
};

struct Type1 {
  using Extract = int;
};

// a -> Wa
template<class T>
struct AddConst {
  using Extract = const T;
};

// a -> Wa
template<class T>
struct AddVolatile {
  using Extract = volatile T;
};

// a -> Wa
template<class T>
struct AddLRef {
  using Extract = T&;
};

// a -> Wa
template<class T>
struct AddRRef {
  using Extract = T&&;
};
} // namespace State0

// class Functor f where
//      <$> = fmap :: (a -> b) -> f a -> f b

// class Functor f => Applicative f where
//           pure  :: a -> f a
//      ap = (<*>) :: f (a -> b) -> f a -> f b
// alternatively
// liftA2 :: (a -> b -> c) -> f a -> f b -> f c

// class Applicative m => Monad m where
//   bind = (>>=)  :: m a -> (a -> m b) -> m b
// alt
// join + fmap
// join :: m (m a) -> m a

template<class... Ts>
struct FirstSelector {};

template<class T0, class... Ts>
struct FirstSelector<T0, Ts...> {
  using First = T0;
};

template<class... Ts>
struct SecondSelector {};

template<class T0, class T1, class... Ts>
struct SecondSelector<T0, T1, Ts...> {
  using Second = T1;
};

template<class... Ts>
struct ThirdSelector {};

template<class T0, class T1, class T2, class... Ts>
struct ThirdSelector<T0, T1, T2, Ts...> {
  using Third = T2;
};

template<class... Ts>
struct Tuple : FirstSelector<Ts...>,
               SecondSelector<Ts...>,
               ThirdSelector<Ts...> {};

template<class T>
struct FirstImpl;

template<template<class...> class T, class A, class... Ts>
struct FirstImpl<T<A, Ts...>> {
  using type = A;
};

template<class T>
using First = typename FirstImpl<T>::type;

template<class T>
struct SecondImpl;

template<template<class...> class T, class A, class B, class... Ts>
struct SecondImpl<T<A, B, Ts...>> {
  using type = B;
};

template<class T>
using Second = typename SecondImpl<T>::type;

struct MyState {
  template<class S>
  struct Execute {
    using State = S;      /* some operation on S */
    using Extract = void; /* some result */
  };
};
template<template<class> class TExecute>
struct State {
  template<class S>
  using Execute = TExecute<S>;
};

// St<s, a> -> s -> (a, s)
template<class State, class S>
using runState = Tuple<typename State::template Execute<S>::Extract,
                       typename State::template Execute<S>::State>;

using Result = runState<MyState, int>;

// St<s, s>
struct Get {
  template<class S>
  struct Execute {
    using State = S;
    using Extract = S;
  };
};

//  s -> St<s, _>
template<class S1>
struct Put {
  template<class S>
  struct Execute {
    using State = S1;
    using Extract = Tuple<>;
  };
};

// (s -> s) -> St<s, _>
template<template<class> class F>
struct Modify {
  template<class S>
  struct Execute {
    using State = F<S>;
    using Extract = Tuple<>;
  };
};

// a -> St<s, a>
template<class T>
struct Pure {
  template<class S>
  struct Execute {
    using State = S;
    using Extract = T;
  };
};

template<template<class> class F>
struct Functor {
  template<class T>
  using Execute = F<T>;
};

// (a -> St<s, a>) -> St<s, a> -> St<s, b>
template<template<class> class F, class WS>
struct Bind {
  template<class S>
  struct Execute {
    using Pair = runState<WS, S>;
    using A = Pair::First;
    using S1 = Pair::Second;
    using Pair1 = runState<F<A>, S1>;
    using State = Pair1::Second;
    using Extract = Pair1::First;
  };
};

// // W(a -> St<s, a>) -> St<s, a> -> St<s, b>
// template<class WF, class WS>
// struct BindHelper {
//   template<class S>
//   struct Execute {
//     using Pair = runState<WS, S>;
//     using A = Pair::First;
//     using S1 = Pair::Second;
//     using Pair1 = runState<typename WF::Execute<A>, S1>;
//     using State = Pair1::Second;
//     using Extract = Pair1::First;
//   };
// };

// (>=>) :: Monad m => (a -> m b) -> (b -> m c) -> a -> m c
//                         g >=> f = \x -> g x >>= f
// m >>= f = (id >=> f) m
template<template<class> class F, template<class> class G>
struct Kleisli2 {
  template<class X>
  using Extract = Bind<F, G<X>>;
};

template<template<class> class... Fs>
struct Kleisli;

template<template<class> class F1, template<class> class... Fs>
struct Kleisli<F1, Fs...> : Kleisli2<F1, Kleisli<Fs...>::template Extract> {};

template<>
struct Kleisli<> {
  template<class X>
  using Extract = Pure<X>;
};

template<template<class> class F, class WT>
struct FMapImpl {
  template<class X>
  using Map = Pure<F<X>>;
  using Extract = Bind<Map, WT>;
};

template<template<class> class F, class WT>
using FMap = typename FMapImpl<F, WT>::Extract;

template<class T>
using Identity = T;

template<class WWT>
struct Join : Bind<Identity, WWT> {};

// liftA2 f ma mb = ma >>= (\a -> mb >>= (\b -> pure (f a b)))
template<template<class, class> class F, class WA, class WB>
struct LiftA2Impl {
  template<class A>
  struct Func1Impl {
    template<class B>
    using Func2 = Pure<F<A, B>>;
    using type = Bind<Func2, WB>;
  };
  template<class A>
  using Func1 = typename Func1Impl<A>::type;
  using type = Bind<Func1, WA>;
};

template<template<class, class> class F, class WA, class WB>
using LiftA2 = typename LiftA2Impl<F, WA, WB>::type;

// W(a -> b) -> Wa -> Wb
// wf <*> wx = wf >>= (\f -> f <$> wx)
template<class WF, class WT>
struct ApImpl {
  struct Map {
    template<template<class> class F>
    using Execute = FMap<F, WT>;
  };
  using Extract = Bind<Map::template Execute, WF>;
};

template<class WF, class WT>
using Ap = typename ApImpl<WF, WT>::type;

template<class S>
struct Const {
  template<class T>
  using Extract = S;
};

template<class WT, class WU>
struct Then : Bind<Const<WT>::template Extract, WU> {};

namespace alt {
// instance Applicative (State s) where
//     pure x = State (\s -> (x, s))
//     -- mf :: State s (a -> b)
//     -- mx :: State s a
//     mf <*> mx = State (\s0 ->
//             let (f, s1) = runState mf s0   -- First runState call
//             (x, s2) = runState mx s1   -- Second runState call
//                 in (f x, s2))

// (>=>) :: (a -> State s b) -> (b -> State s c) -> a -> State s c
//     f >=> g = \x -> State (\s0 ->
//         let (y, s1) = runState (f x) s0   -- 1. Run the first function
//         in runState (g y) s1)            -- 2. Run the second function
} // namespace alt

template<class X, class Y>
using Const2 = X;

template<template<class...> class F, class... Ts>
struct Tie {
  template<class... Args>
  using Extract = F<Ts..., Args...>;
};

// get >>= put == pure ()
using Res1 = Bind<Put, Get>;
using Res2 = Pure<Tuple<>>;

using S = void;

template<class T>
using RGet = Get;
template<class T>
using PureS = Pure<S>;

// put s >>= (\_ -> get) == put s >>= (\_ -> pure s)
// put s >> get == put s >> pure s
// using Res11 = Bind<Const<Get>::Extract, Put<S>>;
using Res11 = Then<Get, Put<S>>;
using Res22 = Then<Pure<S>, Put<S>>;

using S1 = int;
using S2 = char;
// put s1 >>= (\_ -> put s2) == put s2
// put s1 >> put s2 == put s2
template<class T>
using PutS2 = Put<S2>;

using Res111 = Bind<Const<Put<S2>>::Extract, Put<S1>>;
using Res222 = Put<S2>;

// f : t -> t -> St<t, a>
template<class T, class U>
struct Func : MyState {};

template<class T>
struct RFuncImpl {
  template<class S1>
  using F = Func<T, S1>;
  using type = Bind<F, Get>;
};

template<class T>
using RFunc = typename RFuncImpl<T>::type;

template<class S1>
using RFunc1 = Func<S1, S1>;

// get >>= (\t -> get >>= (\s' -> f t s')) == get >>= (\s -> f s s)

using Res1111 = Bind<RFunc, Get>;
using Res2222 = Bind<RFunc1, Get>;

// (get >>= put) >>= put == get >>= (put >=> put)
using Res11111 = Bind<Put, Bind<Put, Get>>;
using Res22222 = Bind<Kleisli<Put, Put>::Extract, Get>;

// St<s, a> -> (a -> St<t, b>) -> St<t, b>

void test() {

  using ResV1 = runState<Res11, void>;
  using ResV2 = runState<Res22, void>;
  // PrintI<Res2>;
  std::cout << "areSame2 = " << areSame2<ResV1, ResV2> << '\n';
  // using St1 = First<ResV1>;
  // using St2 = First<ResV2>;
  // using r1 = runState<St1, void>;
  // using r2 = runState<St2, void>;
  // using result1 = First<r1>;
  // using result2 = First<r2>;
  // using result3 = Second<r1>;
  // using result4 = Second<r2>;

  // result1* b1;
  // (void)b1;
  // result2* b2;
  // (void)b2;
  // result3* b3;
  // (void)b3;
  // result4* b4;
  // (void)b4;
  // print<result>();
  // PrintI<First<ResV2>>;
  // print<First<ResV1>, TL::List<>>();
  // print<Second<ResV1>, TL::List<>>();
  // print<First<ResV2>, TL::List<>>();
  // print<Second<ResV2>, TL::List<>>();

  // std::cout << "IsInt = " << IsInt<int> << '\n';
  // std::cout << "IsInt = " << IsInt<char> << '\n';

  // using Type2 = Bind<AddConst, Type1>;
  // using Type3 = Bind<AddVolatile, Type2>;
  // using Type4 = Bind<AddLRef, Type3>;
  // using Type5 = Bind<AddRRef, Type3>;
  // using Type6 =
  //     Bind<PureKleisli<AddLRef, AddVolatile, AddConst>::template Extract,
  //          Type1>;
  // using ResT = EAp<PureKleisli<AddLRef, AddVolatile, AddConst>, Type1>;
  // using ResT1 = EAp<Pure1<AddConst>, Type1>;
}
} // namespace SM5

namespace Access {

class Target {
private:
  int hidden_field = 42;
};

int Target::*extracted_field_ptr;

template<typename Tag, int Target::*MemberPtr>
struct FieldRobber {
  // A friend function definition inside a template can use its template
  // parameters
  friend void rob_field() {
    extracted_field_ptr = MemberPtr;
  }
};

void rob_field();

template struct FieldRobber<struct DummyTag, &Target::hidden_field>;

void test() {
  Target my_object;
  rob_field();

  std::cout << "Private field value: " << my_object.*extracted_field_ptr
            << "\n"; // Prints 42

  my_object.*extracted_field_ptr = 99;
  std::cout << "New field value: " << my_object.*extracted_field_ptr << "\n";
}
} // namespace Access

namespace ext {
namespace Access {

template<class Tag, typename Tag::type mptr>
struct OpenAccess {
  friend constexpr typename Tag::type member(Tag) {
    return mptr;
  }
};

#if defined(_MSC_VER)
//#pragma warning(push)
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnon-template-friend"
#endif

template<class TTag, class MType>
struct Tag {
  using type = MType;
  constexpr friend type member(TTag);
};
#if defined(_MSC_VER)
//#pragma warning(pop)
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif
} // namespace Access
} // namespace ext
namespace Access1 {

template<class A>
struct Host_t {
  static_assert(false, "UPS!");
};

template<class R, class T>
struct Host_t<R T::*> {
  using type = T;
};

template<class A>
using Host = typename Host_t<A>::type;

template<auto ptr>
using Hostp = Host<decltype(ptr)>;

template<class A>
struct Type_t {
  static_assert(false, "UPS!");
};

template<class R, class T>
struct Type_t<R T::*> {
  using type = R;
};

template<class A>
using Type = typename Type_t<A>::type;

template<auto ptr>
using Typep = Type<decltype(ptr)>;

// the original solution

template<class Tag, typename Tag::type M>
struct Rob {
  friend constexpr typename Tag::type member(Tag) {
    return M;
  }
};

#if defined(_MSC_VER)
//#pragma warning(push)
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnon-template-friend"
#endif

template<class Tag, class Member>
struct TagBase {
  using type = Member;
  constexpr friend type member(Tag);
};

#if defined(_MSC_VER)
//#pragma warning(pop)
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif
class A {
public:
  constexpr A() = default;

private:
  void f() const {
    std::cout << "A::f() const\n";
  }
  int x = 42;
};

// struct A_x : TagBase<A_x, int A::*> {};
// template struct Rob<A_x, &A::x>;

struct A_f : TagBase<A_f, void (A::*)() const> {};
template struct Rob<A_f, &A::f>;

} // namespace Access1
namespace ext {
namespace Access {
struct A_x : Tag<A_x, int Access1::A::*> {};
template struct OpenAccess<A_x, &Access1::A::x>;
} // namespace Access
} // namespace ext
namespace Access1 {
using ext::Access::A_x;

template<class T>
class Unsafe;

template<>
class Unsafe<A> {
  using A_x = ext::Access::A_x;

  static constexpr auto px = member(A_x{});
  static constexpr auto pf = member(A_f{});

public:
  explicit Unsafe(A& obj) : obj_(&obj) {
  }
  void f() const {
    (obj_->*pf)();
  }
  int& x() const {
    return obj_->*px;
  }

private:
  A* obj_;
};

template<class T>
Unsafe<T> unsafe(T& x) {
  return Unsafe<T>(x);
}

void test() {

  std::cout << "\nAccess1::test()\n";
  constexpr auto x = member(A_x{});
  constexpr auto fptr = member(A_f{});

  A a;
  std::cout << "Runtime value: " << a.*x << "\n";
  (a.*fptr)();

  unsafe(a).f();
  unsafe(a).x() = 2;

  constexpr A ca;
  static_assert(ca.*x == 42, "Extracted successfully!");
}
} // namespace Access1

namespace Access2 {

template<typename Tag>
struct result {
  /* export it ... */
  using type = typename Tag::type;
  static type ptr;
};

template<typename Tag>
typename result<Tag>::type result<Tag>::ptr;

template<typename Tag, typename Tag::type p>
struct rob : result<Tag> {
  /* fill it ... */
  struct filler {
    filler() {
      result<Tag>::ptr = p;
    }
  };
  static filler filler_obj;
};

template<typename Tag, typename Tag::type p>
typename rob<Tag, p>::filler rob<Tag, p>::filler_obj;

class A {
public:
  constexpr A() = default;

private:
  int x = 42;
};

struct A_x {
  using type = int A::*;
};
template struct rob<A_x, &A::x>;

void test() {
  std::cout << "\nAccess2::test()\n";
  auto ptr = result<A_x>::ptr;

  A runtime_object;
  std::cout << "Runtime value: " << runtime_object.*ptr << "\n";

  // constexpr A compile_time_object;
  // static_assert(compile_time_object.*ptr == 42, "Extracted successfully!");
}
} // namespace Access2

namespace SM6 {
using namespace ext;
using namespace ext::SM;

template<int x>
struct S {
  S() {
    std::cout << "S<" << x << ">()\n";
  }
  S(const S&) {
    std::cout << "S<" << x << ">(const S&)\n";
  }
  S(S&&) noexcept {
    std::cout << "S<" << x << ">(S&&) noexcept\n";
  }
  S& operator=(const S&) {
    std::cout << "operator=(const S<" << x << ">&)\n";
    return *this;
  }
  S& operator=(S&&) noexcept {
    std::cout << "operator=(S<" << x << ">&&) noexcept\n";
    return *this;
  }
  ~S() {
    std::cout << "~S<" << x << ">()\n";
  }
};

template<int x>
struct E {
  E() {
    std::cout << "E<" << x << ">()\n";
  }
  E(const E&) {
    std::cout << "E<" << x << ">(const E&)\n";
  }
  E(E&&) noexcept {
    std::cout << "E<" << x << ">(E&&) noexcept\n";
  }
  E& operator=(const E&) {
    std::cout << "operator=(const E<" << x << ">&)\n";
    return *this;
  }
  E& operator=(E&&) noexcept {
    std::cout << "operator=(E<" << x << ">&&) noexcept\n";
    return *this;
  }
  ~E() {
    std::cout << "~E<" << x << ">()\n";
  }
};

template<int x>
struct D {
  D() {
    std::cout << "D<" << x << ">()\n";
  }
  D(const D&) {
    std::cout << "D<" << x << ">(const D&)\n";
  }
  D(D&&) noexcept {
    std::cout << "D<" << x << ">(D&&) noexcept\n";
  }
  D& operator=(const D&) {
    std::cout << "operator=(const D<" << x << ">&)\n";
    return *this;
  }
  D& operator=(D&&) noexcept {
    std::cout << "operator=(D<" << x << ">&&) noexcept\n";
    return *this;
  }
  ~D() {
    std::cout << "~D<" << x << ">()\n";
  }
};

static int entry_cnt = 0;
static int exit_cnt = 0;

template<int x>
void on_exit() {
  ++exit_cnt;
  std::cout << "on_exit S<" << x << ">()\n";
}
template<int x>
void on_entry() {
  ++entry_cnt;
  std::cout << "on_entry S<" << x << ">()\n";
}
template<int from, int to, int event>
bool pass() {
  std::cout << "Guard: S<" << from << "> -> S<" << to << "> by E<" << event
            << ">: true\n";
  return true;
}
template<int from, int to, int event>
bool abort() {
  std::cout << "Guard: S<" << from << "> -> S<" << to << "> by E<" << event
            << ">: false\n";
  return false;
}
template<int from, int to, int event>
void action() {
  std::cout << "Action: S<" << from << "> -> S<" << to << "> by E<" << event
            << ">\n";
}

void function(D<0>) {
  std::cout << "funcion: D<0>\n";
}

struct SmTable {
  constexpr auto operator()() const noexcept {
    return SM::transition(
        state<S<0>> <<= on_entry<0>, state<S<0>> >>= on_exit<0>,
        state<S<1>> <<= on_entry<1>, state<S<1>> >>= on_exit<1>, *state<S<0>>,
        state<S<0>> + event<E<0>>[abort<0, 1, 0>] / action<0, 1, 0> ==
            state<S<1>>,
        state<S<0>> + event<E<1>>[pass<0, 1, 1>] / function == state<S<1>>);
  }
};

void test() {
  {
    using SM = SM::StateMachine<SmTable, TL::List<D<0>>>;
    Tuple<D<0>> d;
    SM sm;
    std::cout << "start() ->\n";
    sm.start(d);
    std::cout << "start() <-\n";
    // std::cout << "start() ->\n";
    // sm.start();
    // std::cout << "start() <-\n";
    std::cout << "process() ->\n";
    sm.process(E<0>{}, d);
    std::cout << "process() <-\n";
    std::cout << "process() ->\n";
    sm.process(E<1>{}, d);
    std::cout << "process() <-\n";
    std::cout << "operations ->\n";
    SM sm1;
    std::cout << "start() <-\n";
    sm1.start(d);
    std::cout << "start() ->\n";
    sm1 = std::move(sm);
    std::cout << "operations <-\n";
  }
  std::cout << "entry_cnt = " << entry_cnt << '\n';
  std::cout << "exit_cnt = " << exit_cnt << '\n';
}
} // namespace SM6

namespace TypeList {
using namespace ext;

using List1 = TL::List<>;
using List2 = TL::List<>;
using List3 = TL::Intersect2<List1, List2>;
void test() {
  // print<List3>();
}
} // namespace TypeList

int main() {
  // GeneralTest::test();
  // LoopTest::test();
  // AnyListTest::test();
  // AnyListTest2::test();
  // AnyListTest3::test();
  // String::test();
  // Macro::test();
  // ValuesChecks1::test();
  // Signature::test();
  // ALIfAllExistsNone::test();
  // ArgDispatch2::test();
  // Cascade::test();
  Edges::test();
  // TupleTest::test();
  // TypeName::test();
  StateMachine::test();
  SM2::test();
  SM3::test();
  SM4::test();
  SM5::test();
  Access::test();
  Access1::test();
  Access2::test();
  SM6::test();
  return 0;
}
