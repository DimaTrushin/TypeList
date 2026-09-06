#include "Lists/AnyPtr.h"
#include "Lists/Signature.h"

#include <gtest/gtest.h>
#include <type_traits>
#include <utility>

using ext::Fun::sig;
using ext::poly::AnyPtr;
using ext::poly::hasMatchingVTable;
using ext::poly::Protocol;
using ext::poly::ProtocolConstFrom;

namespace {

struct Obj {
  int g() const {
    return g_;
  }
  void f() const {
  }
  int h() {
    return ++h_;
  }
  int g_ = 3;
  int h_ = 0;
};

struct FG {
  template<class B>
  struct Interface : B {
    int g() const {
      return ext::poly::call<0>(this);
    }
    void f() const {
      ext::poly::call<1>(this);
    }
    int h() {
      return ext::poly::call<2>(this);
    }
  };

  template<class T>
  using Members =
      ext::AL::List<sig<int() const>(&T::g), &T::f, sig<int()>(&T::h)>;
};

struct ConstObj {
  int g() const {
    return 7;
  }
};

struct CG {
  template<class B>
  struct Interface : B {
    int g() const {
      return ext::poly::call<0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::g>;
};

union Uni {
  int x;
};

enum class Color { Red };

template<class P, class T>
constexpr bool canConstructFrom = requires(T* p) { P{p}; };

template<class P>
constexpr bool canCallH = requires(P& p) { p->h(); };

template<class P>
constexpr bool canCallG = requires(P& p) { p->g(); };

} // namespace

TEST(AnyPtr, ProtocolConcept) {
  static_assert(Protocol<FG>);
  static_assert(Protocol<const FG>);
  static_assert(!Protocol<volatile FG>);
  static_assert(!Protocol<int>);
  static_assert(!Protocol<FG*>);
  static_assert(!Protocol<FG&>);
  static_assert(!Protocol<FG&&>);
  static_assert(!Protocol<int[3]>);
  static_assert(!Protocol<Uni>);
  static_assert(!Protocol<Color>);
  static_assert(!Protocol<void>);

  static_assert(ProtocolConstFrom<const FG, FG>);
  static_assert(!ProtocolConstFrom<FG, const FG>);
  static_assert(!ProtocolConstFrom<FG, FG>);
  static_assert(!ProtocolConstFrom<const FG, const FG>);
}

TEST(AnyPtr, HasMatchingVTable) {
  static_assert(hasMatchingVTable<FG, Obj>);
  static_assert(hasMatchingVTable<const FG, Obj>);
  static_assert(hasMatchingVTable<CG, ConstObj>);
}

TEST(AnyPtr, NullAndBool) {
  static_assert(!std::is_convertible_v<AnyPtr<FG>, int>);

  AnyPtr<FG> p;
  EXPECT_FALSE(p);
  EXPECT_EQ(p, nullptr);
  EXPECT_FALSE(p != nullptr);

  AnyPtr<FG> n = nullptr;
  EXPECT_FALSE(n);

  Obj o;
  p = &o;
  EXPECT_TRUE(p);
  EXPECT_NE(p, nullptr);

  p.reset();
  EXPECT_FALSE(p);

  p = &o;
  p = nullptr;
  EXPECT_FALSE(p);
}

TEST(AnyPtr, DispatchesToObject) {
  Obj o;
  AnyPtr<FG> p = &o;
  EXPECT_EQ(p->g(), 3);
  p->f();
  EXPECT_EQ(p->h(), 1);
  EXPECT_EQ(o.h_, 1);
  EXPECT_EQ(p->h(), 2);
}

TEST(AnyPtr, ConstHandleAllowsNonConstMethods) {
  Obj o;
  const AnyPtr<FG> p = &o;
  EXPECT_TRUE(canCallH<const AnyPtr<FG>>);
  EXPECT_EQ(p->g(), 3);
  EXPECT_EQ(p->h(), 1);
  EXPECT_EQ(o.h_, 1);
}

TEST(AnyPtr, ConstProtocolHidesNonConstMethods) {
  static_assert(canCallH<AnyPtr<FG>>);
  static_assert(!canCallH<AnyPtr<const FG>>);
  static_assert(!canCallH<const AnyPtr<const FG>>);
  static_assert(canCallG<AnyPtr<const FG>>);

  Obj o;
  AnyPtr<const FG> p = &o;
  EXPECT_EQ(p->g(), 3);

  const Obj co{};
  AnyPtr<const FG> pc = &co;
  EXPECT_EQ(pc->g(), 3);
}

TEST(AnyPtr, ConstructFromPointerCv) {
  static_assert(canConstructFrom<AnyPtr<FG>, Obj>);
  static_assert(!canConstructFrom<AnyPtr<FG>, const Obj>);
  static_assert(canConstructFrom<AnyPtr<const FG>, Obj>);
  static_assert(canConstructFrom<AnyPtr<const FG>, const Obj>);
}

TEST(AnyPtr, ConvertsToConstProtocol) {
  static_assert(std::is_convertible_v<AnyPtr<FG>, AnyPtr<const FG>>);
  static_assert(!std::is_convertible_v<AnyPtr<const FG>, AnyPtr<FG>>);

  Obj o;
  AnyPtr<FG> m = &o;
  AnyPtr<const FG> c = m;
  EXPECT_TRUE(m);
  EXPECT_EQ(c->g(), 3);
  EXPECT_EQ(m->h(), 1);

  AnyPtr<const FG> c2;
  c2 = m;
  EXPECT_TRUE(m);
  EXPECT_EQ(c2->g(), 3);

  AnyPtr<FG> m2 = &o;
  AnyPtr<const FG> c3 = std::move(m2);
  EXPECT_FALSE(m2);
  EXPECT_EQ(c3->g(), 3);
}

TEST(AnyPtr, AllConstProtocolBindsConstObject) {
  const ConstObj k;
  AnyPtr<CG> p = &k;
  EXPECT_EQ(p->g(), 7);

  ConstObj mut;
  const AnyPtr<CG> cp = &mut;
  EXPECT_EQ(cp->g(), 7);
}
