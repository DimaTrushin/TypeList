#include "Lists/Callable.h"

#include <gtest/gtest.h>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

using ext::poly::AnyPtr;
using ext::poly::AnyRef;
using ext::poly::Callable;
using ext::poly::hasMatchingVTable;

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
  static_assert(
      !std::is_constructible_v<AnyRef<Callable<int(int)>>, int (&)(int)>);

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
