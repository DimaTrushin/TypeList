#include "Lists/AnyFunction.h"

#include <gtest/gtest.h>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

using ext::poly::AnyObject;
using ext::poly::AnyPtr;
using ext::poly::AnyRef;
using ext::poly::Callable;
using ext::poly::Function;
using ext::poly::FunctionPtr;
using ext::poly::FunctionRef;
using ext::poly::hasMatchingVTable;
using ext::poly::MoveFunction;
using ext::poly::Overloads;

namespace {

struct Counted {
  Counted() = default;
  Counted(const Counted& o) : copies(o.copies + 1), moves(o.moves) {
  }
  Counted(Counted&& o) noexcept : copies(o.copies), moves(o.moves + 1) {
  }
  int copies = 0;
  int moves = 0;
};

struct Adder {
  int operator()(int x) const {
    return x + k;
  }
  int k = 10;
};

struct Overloaded {
  int operator()(int) const {
    return 1;
  }
  int operator()(double) const {
    return 2;
  }
};

struct NotCallable {};

int twice(int x) {
  return 2 * x;
}

int triple(int x) {
  return 3 * x;
}

int over(int x) {
  return x;
}

double over(double x) {
  return 10 * x;
}

struct Shift {
  int by(int x) const {
    return x + v;
  }
  int by(double) const {
    return -1;
  }
  int add(int x) {
    return v += x;
  }
  int v = 100;
};

struct IName {
  template<class B>
  struct Interface : B {
    std::string name() const {
      return ext::poly::call<0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::name>;
};

struct INamedFn : ext::poly::Extends<Callable<int(int)>, IName> {};

struct NamedFn {
  int operator()(int x) const {
    return x + 1;
  }
  std::string name() const {
    return "inc";
  }
};

template<class F, class... Args>
concept CanCall = requires(F f, Args... args) { f(args...); };

// Counts the alive copies of the captured state.
struct Alive {
  explicit Alive(int& count) : count(&count) {
    ++*this->count;
  }
  Alive(const Alive& o) : count(o.count) {
    ++*count;
  }
  Alive(Alive&& o) noexcept : count(o.count) {
    ++*count;
  }
  ~Alive() {
    --*count;
  }
  int* count;
};

} // namespace

TEST(Callable, MatchingTypes) {
  auto lambda = [](int x) { return x; };
  auto mutableLambda = [n = 0](int x) mutable { return n += x; };
  auto throwing = [](int x) { return x; };
  auto nothrow = [](int x) noexcept { return x; };

  static_assert(hasMatchingVTable<Callable<int(int)>, decltype(lambda)>);
  static_assert(hasMatchingVTable<Callable<int(int) const>, decltype(lambda)>);
  static_assert(hasMatchingVTable<Callable<int(int)>, decltype(mutableLambda)>);
  static_assert(
      !hasMatchingVTable<Callable<int(int) const>, decltype(mutableLambda)>);
  static_assert(hasMatchingVTable<Callable<int(int) noexcept>,
                                  decltype(nothrow)>);
  static_assert(!hasMatchingVTable<Callable<int(int) noexcept>,
                                   decltype(throwing)>);
  static_assert(!hasMatchingVTable<Callable<int(int)>, NotCallable>);
  static_assert(!hasMatchingVTable<Callable<int(std::string)>, Adder>);
  static_assert(hasMatchingVTable<Callable<long(int)>, Adder>);
  static_assert(hasMatchingVTable<Callable<void(int)>, Adder>);
  static_assert(hasMatchingVTable<Callable<int(int)>, int (*)(int)>);
}

TEST(Callable, CallsThroughAnyRef) {
  Adder adder;
  AnyRef<Callable<int(int) const>> f = adder;
  EXPECT_EQ(f(1), 11);
  adder.k = 20;
  EXPECT_EQ(f(1), 21);

  int k = 5;
  auto lambda = [&k](int x) { return x * k; };
  AnyRef<Callable<int(int)>> g = lambda;
  EXPECT_EQ(g(2), 10);
}

TEST(Callable, CallsThroughAnyPtr) {
  static_assert(!CanCall<AnyPtr<Callable<int(int)>>, int>);

  Adder adder;
  AnyPtr<Callable<int(int)>> p = &adder;
  EXPECT_EQ((*p)(1), 11);
  EXPECT_EQ(p->operator()(2), 12);
}

TEST(Callable, MutableState) {
  auto counter = [n = 0]() mutable { return ++n; };
  AnyRef<Callable<int()>> f = counter;
  EXPECT_EQ(f(), 1);
  EXPECT_EQ(f(), 2);
  EXPECT_EQ(counter(), 3);
}

TEST(Callable, Constness) {
  using Mutable = AnyRef<Callable<int(int)>>;
  using Const = AnyRef<Callable<int(int) const>>;
  static_assert(std::is_constructible_v<Mutable, Adder&>);
  static_assert(!std::is_constructible_v<Mutable, const Adder&>);
  static_assert(std::is_constructible_v<Const, const Adder&>);

  static_assert(CanCall<const Mutable, int>);
  static_assert(!CanCall<AnyRef<const Callable<int(int)>>, int>);
  static_assert(CanCall<AnyRef<const Callable<int(int) const>>, int>);

  const Adder adder;
  Const f = adder;
  EXPECT_EQ(f(1), 11);
  AnyRef<const Callable<int(int) const>> cf = f;
  EXPECT_EQ(cf(2), 12);
}

TEST(Callable, Noexcept) {
  auto nothrow = [](int x) noexcept { return x; };
  AnyRef<Callable<int(int) noexcept>> f = nothrow;
  AnyRef<Callable<int(int) const noexcept>> cf = nothrow;
  AnyRef<Callable<int(int)>> g = nothrow;
  static_assert(noexcept(f(1)));
  static_assert(noexcept(cf(1)));
  static_assert(!noexcept(g(1)));
  EXPECT_EQ(f(3), 3);
  EXPECT_EQ(cf(4), 4);
}

TEST(Callable, NoexceptTableHoldsThrowingTable) {
  namespace detail = ext::poly::impl::detail;
  using ext::Values::Tuple;
  static_assert(
      std::is_same_v<detail::Layout<Callable<int(int) noexcept>>::Table,
                     Tuple<detail::Layout<Callable<int(int)>>::Table,
                           int (*)(void*, int) noexcept>>);
  static_assert(
      std::is_same_v<detail::Layout<Callable<int(int) const noexcept>>::Table,
                     Tuple<detail::Layout<Callable<int(int) const>>::Table,
                           int (*)(const void*, int) noexcept>>);

  auto mutableNothrow = [n = 0](int x) mutable noexcept { return n += x; };
  static_assert(hasMatchingVTable<Callable<int(int) noexcept>,
                                  decltype(mutableNothrow)>);
  static_assert(!hasMatchingVTable<Callable<int(int) const noexcept>,
                                   decltype(mutableNothrow)>);
  static_assert(!hasMatchingVTable<Callable<int(int) noexcept>, NotCallable>);
}

TEST(Callable, NoexceptConvertsToThrowing) {
  using NF = Function<int(int) noexcept>;
  static_assert(std::is_convertible_v<NF, Function<int(int)>>);
  static_assert(!std::is_convertible_v<Function<int(int)>, NF>);
  static_assert(std::is_convertible_v<MoveFunction<int(int) noexcept>,
                                      MoveFunction<int(int)>>);
  static_assert(std::is_convertible_v<FunctionRef<int(int) noexcept>,
                                      FunctionRef<int(int)>>);
  static_assert(std::is_convertible_v<FunctionPtr<int(int) noexcept>,
                                      FunctionPtr<int(int)>>);
  static_assert(std::is_convertible_v<FunctionRef<int(int) const noexcept>,
                                      FunctionRef<int(int) const>>);
  // Only noexcept is dropped: the bases of int(int) const noexcept are
  // int(int) const and nothing else.
  static_assert(!std::is_convertible_v<FunctionRef<int(int) const noexcept>,
                                       FunctionRef<int(int) noexcept>>);

  auto times = [k = 2](int x) noexcept { return x * k; };
  NF f = times;
  static_assert(noexcept(f(1)));
  Function<int(int)> g = f;
  EXPECT_EQ(g(3), 6);
  EXPECT_EQ(f(4), 8);

  FunctionRef<int(int) noexcept> r = times;
  FunctionRef<int(int)> rr = r;
  EXPECT_EQ(rr(5), 10);
  FunctionRef<int(int)> fromObject = *f;
  EXPECT_EQ(fromObject(6), 12);

  FunctionPtr<int(int) noexcept> p = &times;
  FunctionPtr<int(int)> pp = p;
  EXPECT_EQ((*pp)(7), 14);
}

TEST(Callable, ReturnConversions) {
  Adder adder;
  AnyRef<Callable<long(int)>> asLong = adder;
  static_assert(std::is_same_v<decltype(asLong(1)), long>);
  EXPECT_EQ(asLong(1), 11L);

  AnyRef<Callable<void(int)>> discard = adder;
  static_assert(std::is_void_v<decltype(discard(1))>);
  discard(1);

  auto pick = [](int& a, int&) -> int& { return a; };
  AnyRef<Callable<int&(int&, int&)>> ref = pick;
  int a = 1;
  int b = 2;
  ref(a, b) = 7;
  EXPECT_EQ(a, 7);
}

TEST(Callable, OverloadIsChosenBySignature) {
  Overloaded o;
  AnyRef<Callable<int(int) const>> byInt = o;
  AnyRef<Callable<int(double) const>> byDouble = o;
  EXPECT_EQ(byInt(0), 1);
  EXPECT_EQ(byDouble(0), 2);
}

TEST(Overloads, CallsEachSignature) {
  using O = Overloads<int(int) const noexcept, int(double) const,
                      std::string(std::string)>;
  struct All {
    int operator()(int) const noexcept {
      return 1;
    }
    int operator()(double) const {
      return 2;
    }
    std::string operator()(std::string s) {
      return s + "!";
    }
  } all;
  static_assert(hasMatchingVTable<Callable<O>, All>);
  static_assert(!hasMatchingVTable<Callable<O>, Overloaded>);

  AnyRef<Callable<O>> r = all;
  static_assert(noexcept(r(0)));
  static_assert(!noexcept(r(0.0)));
  EXPECT_EQ(r(0), 1);
  EXPECT_EQ(r(0.0), 2);
  EXPECT_EQ(r(std::string("hi")), "hi!");

  const Function<O> f = all;
  EXPECT_EQ(f(0), 1);
  EXPECT_EQ(f(0.0), 2);
  static_assert(!std::is_invocable_v<const Function<O>&, std::string>);
}

TEST(Overloads, TableHoldsTablesOfSignatures) {
  namespace detail = ext::poly::impl::detail;
  using ext::Values::Tuple;
  using O = Overloads<int(int), int(double)>;
  static_assert(std::is_same_v<detail::Layout<Callable<O>>::Table,
                               Tuple<Tuple<int (*)(void*, int)>,
                                     Tuple<int (*)(void*, double)>>>);
}

TEST(Overloads, ConvertsToEachSignature) {
  using O = Overloads<int(int) const, int(double) const>;
  using Reordered = Overloads<int(double) const, int(int) const>;
  static_assert(std::is_convertible_v<Function<O>, Function<int(int) const>>);
  static_assert(
      std::is_convertible_v<MoveFunction<O>, MoveFunction<int(int) const>>);
  static_assert(
      std::is_convertible_v<FunctionPtr<O>, FunctionPtr<int(double) const>>);
  // The conversion is nominal: another order of signatures is another
  // protocol.
  static_assert(
      !std::is_convertible_v<FunctionRef<O>, FunctionRef<Reordered>>);

  Overloaded o;
  FunctionRef<O> r = o;
  FunctionRef<int(double) const> byDouble = r;
  EXPECT_EQ(byDouble(0), 2);

  Function<O> f = o;
  Function<int(int) const> byInt = f;
  EXPECT_EQ(byInt(0), 1);
}

TEST(Overloads, ConstOverloadsNonConst) {
  struct ByConstness {
    int operator()(int) {
      return 1;
    }
    int operator()(int) const {
      return 2;
    }
  };
  using O = Overloads<int(int), int(int) const>;
  Function<O> f = ByConstness{};
  const Function<O>& cf = f;
  EXPECT_EQ(f(0), 1);
  EXPECT_EQ(cf(0), 2);
}

TEST(Callable, MoveOnlyArgumentAndResult) {
  auto inc = [](std::unique_ptr<int> p) {
    return std::make_unique<int>(*p + 1);
  };
  AnyRef<Callable<std::unique_ptr<int>(std::unique_ptr<int>)>> f = inc;
  EXPECT_EQ(*f(std::make_unique<int>(41)), 42);
}

TEST(Callable, ArgumentsAreNotCopied) {
  auto byRef = [](const Counted& c) { return c.copies + c.moves; };
  AnyRef<Callable<int(const Counted&)>> f = byRef;
  Counted c;
  EXPECT_EQ(f(c), 0);

  auto byValue = [](Counted c) { return c.copies; };
  AnyRef<Callable<int(Counted)>> g = byValue;
  EXPECT_EQ(g(Counted{}), 0);
}

TEST(Callable, FunctionPointer) {
  int (*fp)(int) = &twice;
  AnyRef<Callable<int(int) const>> f = fp;
  EXPECT_EQ(f(4), 8);
}

TEST(Callable, ExtendedProtocol) {
  NamedFn fn;
  AnyRef<INamedFn> r = fn;
  EXPECT_EQ(r(1), 2);
  EXPECT_EQ(r->name(), "inc");

  AnyRef<Callable<int(int)>> asFn = r;
  EXPECT_EQ(asFn(2), 3);
}

TEST(AnyFunction, Aliases) {
  using ext::poly::Copyable;
  using ext::poly::Movable;
  static_assert(std::is_same_v<Function<int(int)>,
                               AnyObject<Callable<int(int)>, Copyable>>);
  static_assert(std::is_same_v<MoveFunction<int(int)>,
                               AnyObject<Callable<int(int)>, Movable>>);
  static_assert(
      std::is_same_v<FunctionRef<int(int)>, AnyRef<Callable<int(int)>>>);
  static_assert(
      std::is_same_v<FunctionPtr<int(int)>, AnyPtr<Callable<int(int)>>>);
  static_assert(sizeof(Function<int()>) == 5 * sizeof(void*));
  static_assert(sizeof(Function<int(), 64>) == 2 * sizeof(void*) + 64);

  Function<int(int)> f = Adder{};
  FunctionRef<int(int)> r = *f;
  FunctionPtr<int(int)> p = r;
  EXPECT_EQ(f(1), 11);
  EXPECT_EQ(r(2), 12);
  EXPECT_EQ((*p)(3), 13);
}

TEST(BoundFunction, ObjectFromFunctionName) {
  static_assert(std::is_constructible_v<Function<int(int)>, int (&)(int)>);

  Function<int(int)> empty;
  EXPECT_TRUE(empty == nullptr);

  Function<int(int)> f = twice;
  EXPECT_TRUE(f != nullptr);
  EXPECT_EQ(f(3), 6);
  f = triple;
  EXPECT_EQ(f(3), 9);
  f = &twice;
  EXPECT_EQ(f(3), 6);
}

TEST(BoundFunction, Fn) {
  using ext::poly::fn;
  static_assert(std::is_same_v<decltype(fn<twice>), decltype(fn<&twice>)>);
  static_assert(std::is_empty_v<std::remove_reference_t<decltype(fn<twice>)>>);

  FunctionRef<int(int)> r = fn<twice>;
  FunctionRef<int(int) const noexcept> cr = fn<[](int x) noexcept {
    return x + 1;
  }>;
  static_assert(noexcept(cr(4)));
  EXPECT_EQ(r(4), 8);
  EXPECT_EQ(cr(4), 5);
  r = fn<triple>;
  EXPECT_EQ(r(4), 12);

  Function<int(int)> f = fn<twice>;
  EXPECT_EQ(f(5), 10);

  Shift s;
  FunctionRef<int(Shift&, int)> add = fn<&Shift::add>;
  EXPECT_EQ(add(s, 1), 101);
  EXPECT_EQ(s.v, 101);
}

TEST(BoundFunction, FnAsChoosesOverload) {
  using ext::poly::fn;
  using ext::poly::fnAs;
  EXPECT_EQ((&fnAs<int(int), over>), &fn<static_cast<int (*)(int)>(over)>);

  FunctionRef<int(int)> i = fnAs<int(int), over>;
  FunctionRef<double(double)> d = fnAs<double(double), over>;
  EXPECT_EQ(i(2), 2);
  EXPECT_EQ(d(2), 20.0);

  Shift s;
  FunctionRef<int(const Shift&, int)> byInt =
      fnAs<int (Shift::*)(int) const, &Shift::by>;
  FunctionRef<int(const Shift&, double)> byDouble =
      fnAs<int (Shift::*)(double) const, &Shift::by>;
  EXPECT_EQ(byInt(s, 1), 101);
  EXPECT_EQ(byDouble(s, 1.0), -1);
}

TEST(CallableObject, CallsOwnedObject) {
  Function<int(int)> f = [k = 10](int x) { return x + k; };
  EXPECT_TRUE(f);
  EXPECT_EQ(f(1), 11);

  MoveFunction<int(int)> g = Adder{};
  EXPECT_EQ(g(2), 12);

  EXPECT_EQ(Function<int()>([] { return 7; })(), 7);
}

TEST(CallableObject, Empty) {
  static_assert(std::is_nothrow_default_constructible_v<Function<int()>>);
  Function<int()> f;
  EXPECT_FALSE(f);
  f = [] { return 1; };
  EXPECT_EQ(f(), 1);
  f.reset();
  EXPECT_FALSE(f);
}

#ifndef NDEBUG
TEST(CallableObjectDeathTest, CallOfEmptyAsserts) {
  Function<int()> f;
  EXPECT_DEATH((void)f(), "call through an empty AnyObject");
}
#endif

TEST(CallableObject, Constness) {
  static_assert(CanCall<Function<int()>>);
  static_assert(!CanCall<const Function<int()>>);
  static_assert(CanCall<const Function<int() const>>);

  const Function<int(int) const> f = Adder{};
  EXPECT_EQ(f(1), 11);
}

TEST(CallableObject, Noexcept) {
  MoveFunction<int() noexcept> f = []() noexcept { return 1; };
  MoveFunction<int()> g = []() noexcept { return 1; };
  static_assert(noexcept(f()));
  static_assert(!noexcept(g()));
  EXPECT_EQ(f(), 1);
}

TEST(CallableObject, CopiesAreIndependent) {
  Function<int()> a = [n = 0]() mutable { return ++n; };
  EXPECT_EQ(a(), 1);
  Function<int()> b = a;
  EXPECT_EQ(b(), 2);
  EXPECT_EQ(b(), 3);
  EXPECT_EQ(a(), 2);
}

TEST(CallableObject, MoveOnlyState) {
  static_assert(!std::is_copy_constructible_v<MoveFunction<int()>>);
  MoveFunction<int()> f = [p = std::make_unique<int>(5)] { return *p; };
  MoveFunction<int()> g = std::move(f);
  EXPECT_FALSE(f);
  EXPECT_EQ(g(), 5);
}

TEST(CallableObject, StateLifetimeInBufferAndOnHeap) {
  int alive = 0;
  {
    Function<int()> small = [a = Alive(alive)] { return *a.count; };
    struct Big {
      Alive a;
      char pad[64];
    };
    Function<int()> big = [b = Big{Alive(alive), {}}] { return *b.a.count; };
    EXPECT_EQ(alive, 2);
    EXPECT_EQ(small(), 2);

    Function<int()> copy = big;
    EXPECT_EQ(alive, 3);
    big = small;
    EXPECT_EQ(alive, 3);
    EXPECT_EQ(big(), 3);
  }
  EXPECT_EQ(alive, 0);
}

TEST(CallableObject, Reassignment) {
  Function<int(int)> f = [](int x) { return x; };
  f = [](int x) { return -x; };
  EXPECT_EQ(f(3), -3);
  f.emplace<Adder>();
  EXPECT_EQ(f(3), 13);
}

TEST(CallableObject, ReferenceToOwnedObject) {
  Function<int()> f = [n = 0]() mutable { return ++n; };
  AnyRef<Callable<int()>> r = *f;
  EXPECT_EQ(r(), 1);
  EXPECT_EQ(f(), 2);
}

TEST(CallableObject, ExtendedProtocol) {
  AnyObject<INamedFn> named = NamedFn{};
  EXPECT_EQ(named(1), 2);
  EXPECT_EQ(named->name(), "inc");

  MoveFunction<int(int)> fn = std::move(named);
  EXPECT_FALSE(named);
  EXPECT_EQ(fn(4), 5);
}
