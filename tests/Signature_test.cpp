#include "Lists/Signature.h"

#include <gtest/gtest.h>
#include <type_traits>

using ext::Fun::sig;

namespace {

struct A {
  void f() const {
  }
  void f(int) {
  }
};

struct B {
  void f() {
  }
  void f(int) {
  }
};

struct C {
  void f() const {
  }
  void f() {
  }
  void f(int) {
  }
};

void overload(int) {
}
void overload(double) {
}

void free_this(A*, int) {
}
void free_this(const A*, int) {
}

template<class T>
constexpr auto mem_f() {
  return sig<void()>(&T::f);
}

template<class T, class Signature, class = void>
struct CanSigF : std::false_type {};

template<class T, class Signature>
struct CanSigF<T, Signature, std::void_t<decltype(sig<Signature>(&T::f))>>
    : std::true_type {};

struct NoexceptA {
  void f() const noexcept {
  }
  void f(int) noexcept {
  }
};

struct NoexceptB {
  void f() noexcept {
  }
  void f(int) noexcept {
  }
};

struct NoexceptC {
  void f() const noexcept {
  }
  void f() noexcept {
  }
  void f(int) noexcept {
  }
};

struct PtrA {
  void f(int*) const {
  }
  void f(int) {
  }
};

struct PtrB {
  void f(int*) {
  }
  void f(int) {
  }
};

struct PtrC {
  void f(int*) const {
  }
  void f(int*) {
  }
  void f(int) {
  }
};

struct RetA {
  int f() const {
    return 1;
  }
  int f(int) {
    return 0;
  }
};

struct RetB {
  int f() {
    return 1;
  }
  int f(int) {
    return 0;
  }
};

struct RetC {
  int f() const {
    return 1;
  }
  int f() {
    return 2;
  }
  int f(int) {
    return 0;
  }
};

} // namespace

TEST(Signature, SigPrefersNonConstThenConstMember) {
  static_assert(
      std::is_same_v<decltype(sig<void()>(&A::f)), void (A::*)() const>);
  static_assert(std::is_same_v<decltype(sig<void()>(&B::f)), void (B::*)()>);
  static_assert(std::is_same_v<decltype(sig<void()>(&C::f)), void (C::*)()>);

  EXPECT_TRUE(
      (std::is_same_v<decltype(sig<void()>(&A::f)), void (A::*)() const>));
  EXPECT_TRUE((std::is_same_v<decltype(sig<void()>(&B::f)), void (B::*)()>));
  EXPECT_TRUE((std::is_same_v<decltype(sig<void()>(&C::f)), void (C::*)()>));
}

TEST(Signature, SigExactConstMember) {
  static_assert(
      std::is_same_v<decltype(sig<void() const>(&A::f)), void (A::*)() const>);
  static_assert(
      std::is_same_v<decltype(sig<void() const>(&C::f)), void (C::*)() const>);
  EXPECT_TRUE((
      std::is_same_v<decltype(sig<void() const>(&A::f)), void (A::*)() const>));
}

TEST(Signature, SigWorksInClassTemplate) {
  static_assert(std::is_same_v<decltype(mem_f<A>()), void (A::*)() const>);
  static_assert(std::is_same_v<decltype(mem_f<B>()), void (B::*)()>);
  EXPECT_TRUE((std::is_same_v<decltype(mem_f<A>()), void (A::*)() const>));
  EXPECT_TRUE((std::is_same_v<decltype(mem_f<B>()), void (B::*)()>));
}

TEST(Signature, SigFreeFunctionOverload) {
  static_assert(
      std::is_same_v<decltype(sig<void(int)>(&overload)), void (*)(int)>);
  static_assert(
      std::is_same_v<decltype(sig<void(double)>(&overload)), void (*)(double)>);
  EXPECT_TRUE(
      (std::is_same_v<decltype(sig<void(int)>(&overload)), void (*)(int)>));
}

TEST(Signature, SigSelectsFreeFunctionByFirstArg) {
  static_assert(std::is_same_v<decltype(sig<void(A*, int)>(&free_this)),
                               void (*)(A*, int)>);
  static_assert(std::is_same_v<decltype(sig<void(const A*, int)>(&free_this)),
                               void (*)(const A*, int)>);
  EXPECT_TRUE((std::is_same_v<decltype(sig<void(A*, int)>(&free_this)),
                              void (*)(A*, int)>));
}

TEST(Signature, SigNoexceptPrefersNonConstThenConstMember) {
  static_assert(std::is_same_v<decltype(sig<void() noexcept>(&NoexceptA::f)),
                               void (NoexceptA::*)() const noexcept>);
  static_assert(std::is_same_v<decltype(sig<void() noexcept>(&NoexceptB::f)),
                               void (NoexceptB::*)() noexcept>);
  static_assert(std::is_same_v<decltype(sig<void() noexcept>(&NoexceptC::f)),
                               void (NoexceptC::*)() noexcept>);
  EXPECT_TRUE((std::is_same_v<decltype(sig<void() noexcept>(&NoexceptA::f)),
                              void (NoexceptA::*)() const noexcept>));
  EXPECT_TRUE((std::is_same_v<decltype(sig<void() noexcept>(&NoexceptB::f)),
                              void (NoexceptB::*)() noexcept>));
}

TEST(Signature, SigNoexceptExactConstMember) {
  static_assert(
      std::is_same_v<decltype(sig<void() const noexcept>(&NoexceptA::f)),
                     void (NoexceptA::*)() const noexcept>);
  static_assert(
      std::is_same_v<decltype(sig<void() const noexcept>(&NoexceptC::f)),
                     void (NoexceptC::*)() const noexcept>);
  EXPECT_TRUE(
      (std::is_same_v<decltype(sig<void() const noexcept>(&NoexceptA::f)),
                      void (NoexceptA::*)() const noexcept>));
}

TEST(Signature, SigMemberWithArguments) {
  static_assert(std::is_same_v<decltype(sig<void(int*)>(&PtrA::f)),
                               void (PtrA::*)(int*) const>);
  static_assert(std::is_same_v<decltype(sig<void(int*)>(&PtrB::f)),
                               void (PtrB::*)(int*)>);
  static_assert(std::is_same_v<decltype(sig<void(int*)>(&PtrC::f)),
                               void (PtrC::*)(int*)>);
  static_assert(std::is_same_v<decltype(sig<void(int*) const>(&PtrC::f)),
                               void (PtrC::*)(int*) const>);
  EXPECT_TRUE((std::is_same_v<decltype(sig<void(int*)>(&PtrA::f)),
                              void (PtrA::*)(int*) const>));
  EXPECT_TRUE((std::is_same_v<decltype(sig<void(int*)>(&PtrB::f)),
                              void (PtrB::*)(int*)>));
}

TEST(Signature, SigNonVoidReturn) {
  static_assert(
      std::is_same_v<decltype(sig<int()>(&RetA::f)), int (RetA::*)() const>);
  static_assert(
      std::is_same_v<decltype(sig<int()>(&RetB::f)), int (RetB::*)()>);
  static_assert(
      std::is_same_v<decltype(sig<int()>(&RetC::f)), int (RetC::*)()>);
  static_assert(std::is_same_v<decltype(sig<int() const>(&RetC::f)),
                               int (RetC::*)() const>);
  EXPECT_TRUE(
      (std::is_same_v<decltype(sig<int()>(&RetA::f)), int (RetA::*)() const>));
  EXPECT_TRUE(
      (std::is_same_v<decltype(sig<int()>(&RetB::f)), int (RetB::*)()>));
}

TEST(Signature, SigConstDoesNotMatchNonConstOnly) {
  EXPECT_TRUE((CanSigF<A, void()>::value));
  EXPECT_TRUE((CanSigF<A, void() const>::value));
  EXPECT_TRUE((CanSigF<B, void()>::value));
  EXPECT_FALSE((CanSigF<B, void() const>::value));
  EXPECT_TRUE((CanSigF<C, void() const>::value));
  EXPECT_FALSE((CanSigF<A, void(double)>::value));
  EXPECT_FALSE((CanSigF<NoexceptB, void() const noexcept>::value));
}

TEST(Signature, SigArgumentMustBeFunctionType) {
  EXPECT_TRUE(std::is_function_v<void()>);
  EXPECT_TRUE(std::is_function_v<void() const>);
  EXPECT_TRUE(std::is_function_v<void() noexcept>);
  EXPECT_FALSE(std::is_function_v<int>);
  EXPECT_FALSE(std::is_function_v<void (*)()>);
}

using ext::Fun::ArgsOf;
using ext::Fun::ArgsOf_u;
using ext::Fun::ArgsOfF;
using ext::Fun::hasUniqueCallOperator;
using ext::Fun::hasUniqueCallOperatorF;
using ext::Fun::hasUniqueCallSignature;
using ext::Fun::hasUniqueCallSignature_u;
using ext::Fun::hasUniqueCallSignatureF;
using ext::Fun::isFreeFunction;
using ext::Fun::isFreeFunction_u;
using ext::Fun::isFreeFunctionF;
using ext::Fun::isNullaryCallable;
using ext::Fun::isNullaryCallableF;
using ext::Fun::ReturnOf;
using ext::Fun::ReturnOf_u;
using ext::Fun::ReturnOfF;
using ext::Fun::SigOf;
using ext::Fun::SigOf_u;
using ext::Fun::SigOfF;
using ext::TL::List;
using ext::Values::Type_t;

void sigof_free(int, char) {
}
void sigof_free_ne(int) noexcept {
}

struct SigOfMem {
  int g(char) const {
    return 0;
  }
  void h() && {
  }
  void k(int) const volatile&& noexcept {
  }
};

struct SigOfCall {
  double operator()(char) const {
    return 0;
  }
};

TEST(Signature, SigOfFunctionAndPointer) {
  static_assert(std::is_same_v<SigOf<void(int, char)>, List<void, int, char>>);
  static_assert(
      std::is_same_v<SigOf<void (*)(int, char)>, List<void, int, char>>);
  static_assert(
      std::is_same_v<SigOf<void (&)(int, char)>, List<void, int, char>>);
  static_assert(
      std::is_same_v<SigOf<void (*const)(int, char)>, List<void, int, char>>);
  static_assert(std::is_same_v<SigOf<void(int) noexcept>, List<void, int>>);
  static_assert(std::is_same_v<SigOf<void (*)(int) noexcept>, List<void, int>>);
  static_assert(std::is_same_v<SigOfF<sigof_free>, List<void, int, char>>);
  static_assert(std::is_same_v<SigOfF<sigof_free_ne>, List<void, int>>);
  static_assert(std::is_same_v<SigOf_u<Type_t<void(int)>>, List<void, int>>);
  EXPECT_TRUE((std::is_same_v<SigOf<void(int, char)>, List<void, int, char>>));
}

TEST(Signature, SigOfMemberDropsThisAndQualifiers) {
  static_assert(std::is_same_v<SigOf<decltype(&SigOfMem::g)>, List<int, char>>);
  static_assert(std::is_same_v<SigOf<decltype(&SigOfMem::h)>, List<void>>);
  static_assert(std::is_same_v<SigOf<decltype(&SigOfMem::k)>, List<void, int>>);
  EXPECT_TRUE((std::is_same_v<SigOf<decltype(&SigOfMem::g)>, List<int, char>>));
}

TEST(Signature, SigOfUniqueCallOperator) {
  static_assert(std::is_same_v<SigOf<SigOfCall>, List<double, char>>);
  static_assert(std::is_same_v<SigOf<const SigOfCall&>, List<double, char>>);
  static_assert(std::is_same_v<SigOf<SigOfCall&&>, List<double, char>>);
  auto lam = [](int) { return 'a'; };
  static_assert(std::is_same_v<SigOf<decltype(lam)>, List<char, int>>);
  EXPECT_TRUE((std::is_same_v<SigOf<SigOfCall>, List<double, char>>));
}

TEST(Signature, ReturnOfAndArgsOf) {
  static_assert(std::is_same_v<ReturnOf<void(int, char)>, void>);
  static_assert(std::is_same_v<ArgsOf<void(int, char)>, List<int, char>>);
  static_assert(std::is_same_v<ReturnOf<decltype(&SigOfMem::g)>, int>);
  static_assert(std::is_same_v<ArgsOf<decltype(&SigOfMem::g)>, List<char>>);
  static_assert(std::is_same_v<ArgsOf<void()>, List<>>);
  static_assert(std::is_same_v<ReturnOfF<sigof_free>, void>);
  static_assert(std::is_same_v<ArgsOfF<sigof_free>, List<int, char>>);
  static_assert(std::is_same_v<ReturnOf_u<Type_t<void(int)>>, void>);
  static_assert(std::is_same_v<ArgsOf_u<Type_t<void(int)>>, List<int>>);
  EXPECT_TRUE((std::is_same_v<ReturnOf<SigOfCall>, double>));
  EXPECT_TRUE((std::is_same_v<ArgsOf<SigOfCall>, List<char>>));
}

struct NullaryCall {
  void operator()() const {
  }
};

struct UnaryCall {
  void operator()(int) const {
  }
};

struct OverloadedCall {
  void operator()() const {
  }
  void operator()(int) const {
  }
};

struct MemFn {
  void f() {
  }
};

struct LvalueNullary {
  void operator()() & {
  }
};

struct RvalueNullary {
  void operator()() && {
  }
};

void trait_free() {
}
void trait_free_ne() noexcept {
}

TEST(Signature, IsFreeFunction) {
  static_assert(isFreeFunction<void()>);
  static_assert(isFreeFunction<void(int, char)>);
  static_assert(isFreeFunction<void() noexcept>);
  static_assert(isFreeFunction<void (*)()>);
  static_assert(isFreeFunction<void (*)() noexcept>);
  static_assert(isFreeFunction<void (&)()>);
  static_assert(isFreeFunction<void (*&)()>);
  static_assert(isFreeFunction<void (*const)()>);
  static_assert(isFreeFunction_u<Type_t<void()>>);
  static_assert(isFreeFunctionF<trait_free>);
  static_assert(isFreeFunctionF<trait_free_ne>);
  static_assert(!isFreeFunction<void() const>);
  static_assert(!isFreeFunction<int>);
  static_assert(!isFreeFunction<NullaryCall>);
  static_assert(!isFreeFunction<decltype(&MemFn::f)>);
  EXPECT_TRUE(isFreeFunction<void (*)(int)>);
  EXPECT_FALSE(isFreeFunction<SigOfCall>);
}

TEST(Signature, HasUniqueCallOperator) {
  static_assert(hasUniqueCallOperator<SigOfCall>);
  static_assert(hasUniqueCallOperator<NullaryCall>);
  static_assert(hasUniqueCallOperator<const UnaryCall&>);
  static_assert(hasUniqueCallOperator<SigOfCall&&>);
  static_assert(hasUniqueCallOperatorF<[](int) {}>);
  static_assert(!hasUniqueCallOperator<OverloadedCall>);
  static_assert(!hasUniqueCallOperator<decltype([](auto) {})>);
  static_assert(!hasUniqueCallOperator<void()>);
  static_assert(!hasUniqueCallOperator<void (*)()>);
  static_assert(!hasUniqueCallOperator<MemFn>);
  EXPECT_TRUE(hasUniqueCallOperator<SigOfCall>);
  EXPECT_FALSE(hasUniqueCallOperator<OverloadedCall>);
}

TEST(Signature, IsNullaryCallable) {
  static_assert(isNullaryCallable<NullaryCall>);
  static_assert(isNullaryCallable<const NullaryCall&>);
  static_assert(isNullaryCallable<void()>);
  static_assert(isNullaryCallable<void (*)()>);
  static_assert(isNullaryCallable<OverloadedCall>);
  static_assert(isNullaryCallableF<[] {}>);
  static_assert(!isNullaryCallable<UnaryCall>);
  static_assert(!isNullaryCallable<void(int)>);
  static_assert(!isNullaryCallable<int>);
  static_assert(!isNullaryCallable<LvalueNullary>);
  static_assert(isNullaryCallable<LvalueNullary&>);
  static_assert(isNullaryCallable<RvalueNullary>);
  static_assert(!isNullaryCallable<RvalueNullary&>);
  static_assert(isNullaryCallable<LvalueNullary> ==
                std::is_invocable_v<LvalueNullary>);
  static_assert(isNullaryCallable<LvalueNullary&> ==
                std::is_invocable_v<LvalueNullary&>);
  static_assert(isNullaryCallable<RvalueNullary> ==
                std::is_invocable_v<RvalueNullary>);
  static_assert(isNullaryCallable<RvalueNullary&> ==
                std::is_invocable_v<RvalueNullary&>);
  EXPECT_TRUE(isNullaryCallable<NullaryCall>);
  EXPECT_FALSE(isNullaryCallable<UnaryCall>);
}

TEST(Signature, HasUniqueCallSignature) {
  static_assert(hasUniqueCallSignature<void()>);
  static_assert(hasUniqueCallSignature<void (*)(int)>);
  static_assert(hasUniqueCallSignature<void (&)()>);
  static_assert(hasUniqueCallSignature<SigOfCall>);
  static_assert(hasUniqueCallSignature<const SigOfCall&>);
  static_assert(hasUniqueCallSignature_u<Type_t<void()>>);
  static_assert(hasUniqueCallSignatureF<trait_free>);
  static_assert(hasUniqueCallSignatureF<[](int) {}>);
  static_assert(!hasUniqueCallSignature<OverloadedCall>);
  static_assert(!hasUniqueCallSignature<decltype([](auto) {})>);
  static_assert(!hasUniqueCallSignature<decltype(&MemFn::f)>);
  static_assert(!hasUniqueCallSignature<int>);
  EXPECT_TRUE(hasUniqueCallSignature<SigOfCall>);
  EXPECT_FALSE(hasUniqueCallSignature<OverloadedCall>);
}
