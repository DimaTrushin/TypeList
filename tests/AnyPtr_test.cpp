#include "Lists/AnyPtr.h"
#include "Lists/Signature.h"

#include <gtest/gtest.h>
#include <memory>
#include <type_traits>
#include <utility>

using ext::Fun::sig;
using ext::poly::AnyPtr;
using ext::poly::AnyRef;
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

struct Pad {
  long pad = 111;
  virtual ~Pad() = default;
};

struct Base2 {
  int g() const {
    return v;
  }
  int v = 42;
};

struct Derived : Pad, Base2 {};

int baseG(const Base2& b) {
  return b.v + 1;
}

struct FreeG {
  template<class B>
  struct Interface : B {
    int g() const {
      return ext::poly::call<0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<&baseG>;
};

struct Counted {
  Counted() = default;
  Counted(const Counted& o) : v(o.v), copies(o.copies + 1) {
  }
  Counted(Counted&& o) noexcept : v(o.v), moves(o.moves + 1) {
    o.v = -1;
  }
  int v = 1;
  int copies = 0;
  int moves = 0;
};

int byCref(const Counted& c) {
  return c.copies + c.moves;
}

int byRef(Counted& c) {
  return ++c.v;
}

int byRref(Counted&& c) {
  return c.v;
}

template<auto F>
struct FreeRef {
  template<class B>
  struct Interface : B {
    int g() const {
      return ext::poly::call<0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<F>;
};

struct RefQualObj {
  int g() const& {
    return 5;
  }
  int h() & noexcept {
    return ++h_;
  }
  int h_ = 0;
};

struct RefQual {
  template<class B>
  struct Interface : B {
    int g() const {
      return ext::poly::call<0>(this);
    }
    int h() noexcept {
      return ext::poly::call<1>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::g, &T::h>;
};

struct NamesObj {
  int Layer() const {
    return v;
  }
  void Holder(int x) {
    v = x;
  }
  int v = 1;
};

// Names that the library could use internally MUST stay usable in Interface.
struct Names {
  template<class B>
  struct Interface : B {
    using Root = int;
    using Protocol = int;
    using Traits = int;
    int Layer() const {
      return ext::poly::call<0>(this);
    }
    void Holder(int x) {
      ext::poly::call<1>(this, x);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::Layer, &T::Holder>;
};

struct LFoo {};
struct LBar : ext::poly::Extends<LFoo> {};
struct LBaz : ext::poly::Extends<LFoo> {};
struct LQux : ext::poly::Extends<LBar, LBaz> {};
struct LTop : ext::poly::Extends<LQux, LFoo> {};

struct QObj {
  int foo() const {
    return v;
  }
  void bar(int x) {
    v = x;
  }
  void baz() {
    v += 100;
  }
  int qux() const {
    return -v;
  }
  int v = 1;
};

struct PFoo {
  template<class B>
  struct Interface : B {
    int foo() const {
      return ext::poly::call<0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::foo>;
};

struct PBar : ext::poly::Extends<PFoo> {
  template<class B>
  struct Interface : B {
    void bar(int x) {
      ext::poly::call<0>(this, x);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::bar>;
};

struct PBaz : ext::poly::Extends<PFoo> {
  template<class B>
  struct Interface : B {
    void baz() {
      ext::poly::call<0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::baz>;
};

struct PQux : ext::poly::Extends<PBar, PBaz> {
  template<class B>
  struct Interface : B {
    int qux() const {
      return ext::poly::call<0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::qux>;
};

struct PQuxAgg : ext::poly::Extends<PBar, PBaz> {};

struct PConstQux : ext::poly::Extends<PFoo> {
  template<class B>
  struct Interface : B {
    int qux() const {
      return ext::poly::call<0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::qux>;
};

struct BadFooObj {
  long foo() const {
    return 0;
  }
  void bar(int) {
  }
};

struct DrawObj {
  int draw() {
    return 1;
  }
  int draw(int x) {
    return x;
  }
  int other() {
    return 3;
  }
};

struct PDraw {
  template<class B>
  struct Interface : B {
    int draw() {
      return ext::poly::call<0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<static_cast<int (T::*)()>(&T::draw)>;
};

struct PDrawInt {
  template<class B>
  struct Interface : B {
    int draw(int x) {
      return ext::poly::call<0>(this, x);
    }
  };

  template<class T>
  using Members = ext::AL::List<static_cast<int (T::*)(int)>(&T::draw)>;
};

struct PDrawBoth : ext::poly::Extends<PDraw, PDrawInt> {
  template<class B>
  struct Interface : B {
    int other() {
      return ext::poly::call<0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::other>;
};

template<class...>
struct OwnTypeList {};

// Replaces the Interface of PFoo without slots of its own. Hides MAY be any
// type list.
struct PLoudFoo : ext::poly::Extends<PFoo> {
  using Hides = OwnTypeList<PFoo>;

  template<class B>
  struct Interface : B {
    int foo() const {
      return 10 * ext::poly::call<PFoo, 0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<>;
};

// The protocols hidden by PLoudFoo stay hidden.
struct PLouderFoo : ext::poly::Extends<PLoudFoo> {
  using Hides = ext::TL::List<PLoudFoo>;

  template<class B>
  struct Interface : B {
    int foo() const {
      return 100 * ext::poly::call<PFoo, 0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<>;
};

// PFoo is reached through both PBar and PBaz; its Interface is hidden once.
struct PQuxHidesFoo : ext::poly::Extends<PBar, PBaz> {
  using Hides = ext::TL::List<PFoo>;

  template<class B>
  struct Interface : B {
    int foo() const {
      return -ext::poly::call<PFoo, 0>(this);
    }
    int qux() const {
      return ext::poly::call<PQuxHidesFoo, 0>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::qux>;
};

// Both draw become overloads of one Interface instead of being ambiguous.
struct PDrawOverloads : ext::poly::Extends<PDraw, PDrawInt> {
  using Hides = ext::TL::List<PDraw, PDrawInt>;

  template<class B>
  struct Interface : B {
    int draw() {
      return ext::poly::call<PDraw, 0>(this);
    }
    int draw(int x) {
      return ext::poly::call<PDrawInt, 0>(this, x);
    }
  };

  template<class T>
  using Members = ext::AL::List<>;
};

struct NonMovable {
  explicit NonMovable(int v) : v(v) {
  }
  NonMovable(const NonMovable&) = delete;
  NonMovable(NonMovable&&) = delete;
  int v;
};

struct ReturnsObj {
  std::unique_ptr<int> make() {
    return std::make_unique<int>(v);
  }
  int& ref() {
    return v;
  }
  const int& cref() const {
    return v;
  }
  NonMovable pinned() const {
    return NonMovable(v);
  }
  int v = 4;
};

struct IReturns {
  template<class B>
  struct Interface : B {
    std::unique_ptr<int> make() {
      return ext::poly::call<0>(this);
    }
    int& ref() {
      return ext::poly::call<1>(this);
    }
    const int& cref() const {
      return ext::poly::call<2>(this);
    }
    NonMovable pinned() const {
      return ext::poly::call<3>(this);
    }
  };

  template<class T>
  using Members = ext::AL::List<&T::make, &T::ref, &T::cref, &T::pinned>;
};

template<class P>
constexpr bool canCallDraw = requires(P& p) { p->draw(); };

template<class P>
constexpr bool canCallBar = requires(P& p) { p->bar(1); };

template<class P>
constexpr bool canCallQux = requires(P& p) { p->qux(); };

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
  static_assert(hasMatchingVTable<RefQual, RefQualObj>);
  static_assert(!hasMatchingVTable<RefQual, Obj>);
}

TEST(AnyPtr, NullAndBool) {
  static_assert(!std::is_convertible_v<AnyPtr<FG>, int>);

  AnyPtr<FG> p;
  EXPECT_FALSE(p);
  EXPECT_EQ(p, nullptr);
  EXPECT_FALSE(p != nullptr);
  EXPECT_TRUE(nullptr == p);
  EXPECT_FALSE(nullptr != p);

  AnyPtr<FG> n = nullptr;
  EXPECT_FALSE(n);

  Obj o;
  p = &o;
  EXPECT_TRUE(p);
  EXPECT_NE(p, nullptr);
  EXPECT_TRUE(nullptr != p);

  p.reset();
  EXPECT_FALSE(p);

  p = &o;
  p = nullptr;
  EXPECT_FALSE(p);

  Obj* null = nullptr;
  AnyPtr<FG> fromNull = null;
  EXPECT_FALSE(fromNull);
  EXPECT_EQ(fromNull, nullptr);
}

#ifndef NDEBUG
TEST(AnyPtrDeathTest, CallThroughEmptyAsserts) {
  AnyPtr<FG> p;
  EXPECT_DEATH((void)p->g(), "empty AnyPtr");

  const AnyPtr<FG> cp;
  EXPECT_DEATH((void)cp->g(), "empty AnyPtr");
}
#endif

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
  EXPECT_TRUE(m2);
  EXPECT_EQ(c3->g(), 3);

  AnyPtr<const FG> c4;
  c4 = std::move(m2);
  EXPECT_TRUE(m2);
  EXPECT_EQ(c4->g(), 3);
}

TEST(AnyPtr, TriviallyCopyable) {
  static_assert(std::is_trivially_copyable_v<AnyPtr<FG>>);
  static_assert(std::is_trivially_copyable_v<AnyPtr<const FG>>);
  static_assert(std::is_trivially_copyable_v<AnyPtr<CG>>);
  static_assert(sizeof(AnyPtr<FG>) == 2 * sizeof(void*));
  static_assert(sizeof(AnyPtr<const FG>) == 2 * sizeof(void*));

  Obj o;
  AnyPtr<FG> m = &o;
  AnyPtr<FG> m2 = std::move(m);
  EXPECT_TRUE(m);
  EXPECT_EQ(m2->g(), 3);

  AnyPtr<FG> m3;
  m3 = std::move(m);
  EXPECT_TRUE(m);
  EXPECT_EQ(m3->g(), 3);
}

TEST(AnyPtr, Linearization) {
  namespace detail = ext::poly::impl::detail;
  using ext::TL::List;
  static_assert(std::is_same_v<detail::DirectBases<LFoo>, List<>>);
  static_assert(std::is_same_v<detail::DirectBases<LQux>, List<LBar, LBaz>>);
  static_assert(std::is_same_v<detail::DirectBases<const LBar>, List<LFoo>>);

  static_assert(std::is_same_v<detail::Linear<LFoo>, List<LFoo>>);
  static_assert(std::is_same_v<detail::Linear<LBar>, List<LBar, LFoo>>);
  static_assert(std::is_same_v<detail::Linear<const LBar>, List<LBar, LFoo>>);
  static_assert(
      std::is_same_v<detail::Linear<LQux>, List<LQux, LBar, LFoo, LBaz>>);
  static_assert(
      std::is_same_v<detail::Linear<LTop>, List<LTop, LQux, LBar, LFoo, LBaz>>);
}

TEST(AnyPtr, NestedTableLayout) {
  namespace detail = ext::poly::impl::detail;
  using ext::Values::Get;
  using ext::Values::Tuple;
  using TFoo = detail::Layout<PFoo>::Table;
  using TBar = detail::Layout<PBar>::Table;
  using TBaz = detail::Layout<PBaz>::Table;
  using TQux = detail::Layout<PQux>::Table;

  static_assert(std::is_same_v<TFoo, Tuple<int (*)(const void*)>>);
  static_assert(std::is_same_v<TFoo, detail::InterfaceVTable<PFoo>>);
  static_assert(std::is_same_v<TBar, Tuple<TFoo, void (*)(void*, int)>>);
  static_assert(std::is_same_v<TBaz, Tuple<TFoo, void (*)(void*)>>);
  static_assert(std::is_same_v<TQux, Tuple<TBar, TBaz, int (*)(const void*)>>);
  static_assert(sizeof(TQux) == 5 * sizeof(void*));

  constexpr const TQux& t = detail::Layout<PQux>::value<QObj>;
  QObj o;
  Get<1>(Get<0>(t))(&o, 5);
  EXPECT_EQ(o.v, 5);
  Get<1>(Get<1>(t))(&o);
  EXPECT_EQ(o.v, 105);
  EXPECT_EQ(Get<0>(Get<0>(Get<0>(t)))(&o), 105);
  EXPECT_EQ(Get<0>(Get<0>(Get<1>(t)))(&o), 105);
  EXPECT_EQ(Get<2>(t)(&o), -105);

  // Both copies of the PFoo subtable hold the same wrapper.
  static_assert(Get<0>(Get<0>(Get<0>(t))) == Get<0>(Get<0>(Get<1>(t))));
  static_assert(Get<0>(Get<0>(Get<0>(t))) ==
                Get<0>(detail::Layout<PFoo>::value<QObj>));
}

TEST(AnyPtr, NestedTablePaths) {
  namespace detail = ext::poly::impl::detail;
  using ext::Values::Get;
  using L = detail::Layout<PQux>;
  constexpr const L::Table& t = L::value<QObj>;

  static_assert(L::hasProtocol<PQux> && L::hasProtocol<PBar> &&
                L::hasProtocol<PBaz> && L::hasProtocol<PFoo>);
  static_assert(!L::hasProtocol<FG>);
  static_assert(!detail::Layout<PBar>::hasProtocol<PBaz>);

  // Slots: PFoo is taken through PBar, the first base that reaches it.
  static_assert(&L::slot<PQux, 0>(t) == &Get<2>(t));
  static_assert(&L::slot<PBar, 0>(t) == &Get<1>(Get<0>(t)));
  static_assert(&L::slot<PBaz, 0>(t) == &Get<1>(Get<1>(t)));
  static_assert(&L::slot<PFoo, 0>(t) == &Get<0>(Get<0>(Get<0>(t))));

  // Bases: subobjects of the same table, no separate objects.
  static_assert(L::base<PQux>(&t) == &t);
  static_assert(L::base<PBar>(&t) == &Get<0>(t));
  static_assert(L::base<PBaz>(&t) == &Get<1>(t));
  static_assert(L::base<PFoo>(&t) == &Get<0>(Get<0>(t)));
  static_assert(detail::Layout<PBaz>::base<PFoo>(L::base<PBaz>(&t)) ==
                &Get<0>(Get<1>(t)));
  static_assert(L::base<PFoo>(nullptr) == nullptr);

  QObj o;
  L::slot<PBar, 0>(t)(&o, 7);
  const int foo = L::slot<PFoo, 0>(t)(&o);
  EXPECT_EQ(foo, 7);
}

TEST(AnyPtr, CompositeProtocolCalls) {
  static_assert(sizeof(AnyPtr<PQux>) == 2 * sizeof(void*));
  static_assert(std::is_trivially_copyable_v<AnyPtr<PQux>>);

  QObj o;
  AnyPtr<PQux> p = &o;
  p->bar(5);
  EXPECT_EQ(p->foo(), 5);
  p->baz();
  EXPECT_EQ(p->foo(), 105);
  EXPECT_EQ(p->qux(), -105);

  AnyPtr<PBar> b = &o;
  b->bar(2);
  EXPECT_EQ(b->foo(), 2);
}

TEST(AnyPtr, CompositeProtocolConstness) {
  // PBar::bar is not const, so the object of AnyPtr<PQux> MUST be mutable.
  static_assert(canConstructFrom<AnyPtr<PQux>, QObj>);
  static_assert(!canConstructFrom<AnyPtr<PQux>, const QObj>);
  static_assert(canConstructFrom<AnyPtr<const PQux>, const QObj>);
  static_assert(canConstructFrom<AnyPtr<PConstQux>, const QObj>);

  const QObj k;
  AnyPtr<const PQux> p = &k;
  EXPECT_EQ(p->foo(), 1);
  EXPECT_EQ(p->qux(), -1);
  static_assert(canCallQux<AnyPtr<const PQux>>);
  static_assert(!canCallBar<AnyPtr<const PQux>>);
  static_assert(canCallBar<AnyPtr<PQux>>);
}

TEST(AnyPtr, HasMatchingVTableChecksBases) {
  static_assert(hasMatchingVTable<PQux, QObj>);
  static_assert(hasMatchingVTable<const PQux, QObj>);
  static_assert(hasMatchingVTable<PQuxAgg, QObj>);
  static_assert(hasMatchingVTable<PDrawInt, DrawObj>);
  // BadFooObj::bar matches PBar, BadFooObj::foo does not match PFoo.
  static_assert(!hasMatchingVTable<PBar, BadFooObj>);
  static_assert(!hasMatchingVTable<PFoo, BadFooObj>);
}

TEST(AnyPtr, SameNameInTwoProtocolsIsAmbiguous) {
  static_assert(!canCallDraw<AnyPtr<PDrawBoth>>);
  static_assert(canCallDraw<AnyPtr<PDraw>>);

  DrawObj o;
  AnyPtr<PDrawBoth> p = &o;
  EXPECT_EQ(p->other(), 3);
}

TEST(AnyPtr, HiddenInterfaces) {
  namespace detail = ext::poly::impl::detail;
  using ext::TL::List;
  static_assert(std::is_same_v<detail::Linear<PLoudFoo>, List<PLoudFoo, PFoo>>);
  static_assert(
      std::is_same_v<detail::VisibleProtocols<PLoudFoo>, List<PLoudFoo>>);
  static_assert(std::is_same_v<detail::VisibleProtocols<PLouderFoo>,
                               List<PLouderFoo>>);
  static_assert(std::is_same_v<detail::VisibleProtocols<PQuxHidesFoo>,
                               List<PQuxHidesFoo, PBar, PBaz>>);
  static_assert(std::is_same_v<detail::VisibleProtocols<PQux>,
                               detail::Linear<PQux>>);
  // The slots of the hidden protocols stay in the table.
  static_assert(
      std::is_same_v<detail::Layout<PLoudFoo>::Table,
                     ext::Values::Tuple<detail::Layout<PFoo>::Table>>);
  static_assert(hasMatchingVTable<PLoudFoo, QObj>);
  static_assert(hasMatchingVTable<PQuxHidesFoo, QObj>);
}

TEST(AnyPtr, HidingProtocolReplacesInterface) {
  QObj o;
  o.v = 2;
  AnyPtr<PLoudFoo> loud = &o;
  EXPECT_EQ(loud->foo(), 20);
  AnyPtr<PLouderFoo> louder = &o;
  EXPECT_EQ(louder->foo(), 200);

  const AnyRef<const PLoudFoo> ref = o;
  EXPECT_EQ(ref->foo(), 20);
}

TEST(AnyPtr, HiddenProtocolIsVisibleAfterConversion) {
  QObj o;
  o.v = 2;
  AnyPtr<PLouderFoo> louder = &o;
  AnyPtr<PLoudFoo> loud = louder;
  AnyPtr<PFoo> foo = louder;
  EXPECT_EQ(loud->foo(), 20);
  EXPECT_EQ(foo->foo(), 2);
}

TEST(AnyPtr, HiddenProtocolInDiamond) {
  QObj o;
  AnyPtr<PQuxHidesFoo> p = &o;
  p->bar(5);
  EXPECT_EQ(p->foo(), -5);
  p->baz();
  EXPECT_EQ(p->foo(), -105);
  EXPECT_EQ(p->qux(), -105);
  static_assert(canCallBar<AnyPtr<PQuxHidesFoo>>);
  static_assert(canCallQux<AnyPtr<PQuxHidesFoo>>);

  AnyPtr<PBar> bar = p;
  EXPECT_EQ(bar->foo(), 105);
}

TEST(AnyPtr, HidingMakesOverloads) {
  static_assert(canCallDraw<AnyPtr<PDrawOverloads>>);

  DrawObj o;
  AnyPtr<PDrawOverloads> p = &o;
  EXPECT_EQ(p->draw(), 1);
  EXPECT_EQ(p->draw(7), 7);

  AnyPtr<PDrawInt> drawInt = p;
  EXPECT_EQ(drawInt->draw(8), 8);
}

TEST(AnyPtr, ProtocolConvertibleFromConcept) {
  using ext::poly::ProtocolConvertibleFrom;
  static_assert(ProtocolConvertibleFrom<PFoo, PQux>);
  static_assert(ProtocolConvertibleFrom<PBaz, PQux>);
  static_assert(ProtocolConvertibleFrom<const PFoo, PQux>);
  static_assert(ProtocolConvertibleFrom<const PFoo, const PQux>);
  static_assert(ProtocolConvertibleFrom<const PQux, PQux>);
  static_assert(!ProtocolConvertibleFrom<PFoo, const PQux>);
  static_assert(!ProtocolConvertibleFrom<PQux, PQux>);
  static_assert(!ProtocolConvertibleFrom<PQux, PFoo>);
  static_assert(!ProtocolConvertibleFrom<PBaz, PBar>);
  static_assert(!ProtocolConvertibleFrom<FG, PQux>);
}

TEST(AnyPtr, ConvertsToBaseProtocols) {
  static_assert(std::is_convertible_v<AnyPtr<PQux>, AnyPtr<PFoo>>);
  static_assert(std::is_convertible_v<AnyPtr<const PQux>, AnyPtr<const PBaz>>);
  static_assert(!std::is_convertible_v<AnyPtr<const PQux>, AnyPtr<PFoo>>);
  static_assert(!std::is_convertible_v<AnyPtr<PFoo>, AnyPtr<PBar>>);
  static_assert(!std::is_convertible_v<AnyPtr<PBar>, AnyPtr<PBaz>>);

  QObj o;
  AnyPtr<PQux> q = &o;
  AnyPtr<PBar> bar = q;
  AnyPtr<PBaz> baz = q;
  AnyPtr<PFoo> foo = q;
  AnyPtr<PFoo> fooViaBaz = baz;

  bar->bar(4);
  EXPECT_EQ(foo->foo(), 4);
  baz->baz();
  EXPECT_EQ(fooViaBaz->foo(), 104);
  EXPECT_EQ(bar->foo(), 104);

  AnyPtr<const PFoo> cfoo = q;
  EXPECT_EQ(cfoo->foo(), 104);

  AnyPtr<PFoo> assigned;
  assigned = baz;
  EXPECT_EQ(assigned->foo(), 104);
}

TEST(AnyPtr, ConvertsEmptyToBaseProtocol) {
  AnyPtr<PQux> q;
  AnyPtr<PFoo> foo = q;
  EXPECT_FALSE(foo);

  QObj o;
  AnyPtr<PBaz> baz = &o;
  baz = q;
  EXPECT_FALSE(baz);
}

TEST(AnyPtr, ProtocolWithoutOwnMembers) {
  namespace detail = ext::poly::impl::detail;
  using ext::Values::Tuple;
  static_assert(!detail::HasInterface<PQuxAgg> && !detail::HasMembers<PQuxAgg>);
  static_assert(detail::HasInterface<PQux> && detail::HasMembers<PQux>);
  static_assert(std::is_same_v<detail::Layout<PQuxAgg>::Table,
                               Tuple<detail::Layout<PBar>::Table,
                                     detail::Layout<PBaz>::Table>>);
  static_assert(sizeof(AnyPtr<PQuxAgg>) == 2 * sizeof(void*));
  static_assert(!canConstructFrom<AnyPtr<PQuxAgg>, const QObj>);

  QObj o;
  AnyPtr<PQuxAgg> p = &o;
  p->bar(3);
  p->baz();
  EXPECT_EQ(p->foo(), 103);

  AnyPtr<PBaz> baz = p;
  AnyPtr<PFoo> foo = p;
  baz->baz();
  EXPECT_EQ(foo->foo(), 203);
}

TEST(AnyPtr, InterfaceNamesDoNotClashWithLibrary) {
  NamesObj o;
  const AnyPtr<Names> p = &o;
  p->Holder(7);
  EXPECT_EQ(p->Layer(), 7);
  EXPECT_EQ(o.v, 7);
}

TEST(AnyPtr, AllConstProtocolBindsConstObject) {
  const ConstObj k;
  AnyPtr<CG> p = &k;
  EXPECT_EQ(p->g(), 7);

  ConstObj mut;
  const AnyPtr<CG> cp = &mut;
  EXPECT_EQ(cp->g(), 7);
}

TEST(AnyPtr, VTableConcreteWrappers) {
  using ext::Values::Type_t;
  namespace impl = ext::poly::impl;
  using L = CG::Members<Derived>;
  using LW = Type_t<L>;
  using DW = Type_t<Derived>;

  static_assert(std::is_same_v<impl::VTable_u<LW>, impl::VTable<L>>);
  static_assert(std::is_same_v<std::remove_cv_t<decltype(impl::vTable<L, Derived>)>,
                               impl::VTable<L>>);
  static_assert(hasMatchingVTable<FreeG, Derived>);

  Derived d;
  EXPECT_EQ(ext::Values::Get<0>(impl::vTable<L, Derived>)(&d), 42);
  EXPECT_EQ(ext::Values::Get<0>(impl::vTable_t<L, Derived>::value)(&d), 42);
  EXPECT_EQ(ext::Values::Get<0>(impl::vTable_u<LW, DW>)(&d), 42);
}

TEST(AnyPtr, InheritedMemberFromOffsetBase) {
  Derived d;
  AnyPtr<CG> p = &d;
  EXPECT_EQ(p->g(), 42);

  const Derived& cd = d;
  AnyPtr<const CG> pc = &cd;
  EXPECT_EQ(pc->g(), 42);
}

TEST(AnyPtr, FreeFunctionByReferenceDoesNotCopy) {
  Counted c;

  AnyPtr<FreeRef<&byCref>> cref = &c;
  EXPECT_EQ(cref->g(), 0);

  AnyPtr<FreeRef<&byRef>> ref = &c;
  EXPECT_EQ(ref->g(), 2);
  EXPECT_EQ(c.v, 2);

  AnyPtr<FreeRef<&byRref>> rref = &c;
  EXPECT_EQ(rref->g(), 2);
  EXPECT_EQ(c.v, 2);
}

TEST(AnyPtr, LvalueRefQualifiedMembers) {
  RefQualObj o;
  AnyPtr<RefQual> p = &o;
  EXPECT_EQ(p->g(), 5);
  EXPECT_EQ(p->h(), 1);
  EXPECT_EQ(o.h_, 1);

  const RefQualObj co{};
  AnyPtr<const RefQual> pc = &co;
  EXPECT_EQ(pc->g(), 5);
}

TEST(AnyPtr, FreeFunctionOnOffsetBase) {
  Derived d;
  AnyPtr<FreeG> p = &d;
  EXPECT_EQ(p->g(), 43);
}

TEST(AnyPtr, ReturnTypes) {
  ReturnsObj o;
  AnyPtr<IReturns> p = &o;
  EXPECT_EQ(*p->make(), 4);
  p->ref() = 5;
  EXPECT_EQ(o.v, 5);
  EXPECT_EQ(&p->cref(), &o.v);
  EXPECT_EQ(p->pinned().v, 5);
}

TEST(AnyRef, NeverNull) {
  static_assert(!std::is_default_constructible_v<AnyRef<FG>>);
  static_assert(!std::is_constructible_v<AnyRef<FG>, std::nullptr_t>);
  static_assert(!std::is_constructible_v<AnyRef<FG>, Obj*>);
  static_assert(!std::is_constructible_v<bool, AnyRef<FG>>);
  static_assert(!std::is_constructible_v<AnyRef<FG>, AnyPtr<FG>>);
  static_assert(!std::is_constructible_v<AnyRef<FG>, AnyPtr<FG>&>);
}

TEST(AnyRef, TriviallyCopyable) {
  static_assert(std::is_trivially_copyable_v<AnyRef<FG>>);
  static_assert(std::is_trivially_copyable_v<AnyRef<const FG>>);
  static_assert(sizeof(AnyRef<FG>) == 2 * sizeof(void*));
}

TEST(AnyRef, BindsOnlyLvalues) {
  static_assert(std::is_constructible_v<AnyRef<FG>, Obj&>);
  static_assert(!std::is_constructible_v<AnyRef<FG>, const Obj&>);
  static_assert(std::is_constructible_v<AnyRef<const FG>, const Obj&>);
  static_assert(!std::is_constructible_v<AnyRef<FG>, Obj>);
  static_assert(!std::is_constructible_v<AnyRef<FG>, Obj&&>);
  static_assert(!std::is_constructible_v<AnyRef<const FG>, const Obj&&>);
}

TEST(AnyRef, DispatchesToObject) {
  static_assert(canCallH<AnyRef<FG>>);
  static_assert(canCallH<const AnyRef<FG>>);
  static_assert(!canCallH<AnyRef<const FG>>);

  Obj o;
  AnyRef<FG> r = o;
  EXPECT_EQ(r->g(), 3);
  EXPECT_EQ(r->h(), 1);
  EXPECT_EQ(o.h_, 1);

  const Obj co{};
  AnyRef<const FG> cr = co;
  EXPECT_EQ(cr->g(), 3);
}

TEST(AnyRef, AssignmentRebinds) {
  Obj a;
  Obj b;
  AnyRef<FG> r = a;
  AnyRef<FG> other = b;
  r = other;
  EXPECT_EQ(r->h(), 1);
  EXPECT_EQ(a.h_, 0);
  EXPECT_EQ(b.h_, 1);

  r = a;
  EXPECT_EQ(r->h(), 1);
  EXPECT_EQ(a.h_, 1);
}

TEST(AnyRef, ConvertsToBaseProtocols) {
  static_assert(std::is_convertible_v<AnyRef<FG>, AnyRef<const FG>>);
  static_assert(!std::is_convertible_v<AnyRef<const FG>, AnyRef<FG>>);
  static_assert(std::is_convertible_v<AnyRef<PQux>, AnyRef<PFoo>>);
  static_assert(!std::is_convertible_v<AnyRef<PFoo>, AnyRef<PBar>>);

  QObj o;
  AnyRef<PQux> q = o;
  AnyRef<PBaz> baz = q;
  AnyRef<PFoo> foo = baz;
  baz->baz();
  EXPECT_EQ(foo->foo(), 101);

  AnyRef<const PFoo> cfoo = q;
  EXPECT_EQ(cfoo->foo(), 101);

  QObj o2;
  foo = AnyRef<PBar>(o2);
  EXPECT_EQ(foo->foo(), 1);
}

TEST(AnyRef, ConvertsToAnyPtr) {
  static_assert(std::is_convertible_v<AnyRef<FG>, AnyPtr<FG>>);
  static_assert(std::is_convertible_v<AnyRef<FG>, AnyPtr<const FG>>);
  static_assert(std::is_convertible_v<AnyRef<PQux>, AnyPtr<PFoo>>);
  static_assert(!std::is_convertible_v<AnyRef<const FG>, AnyPtr<FG>>);
  static_assert(!std::is_convertible_v<AnyRef<PFoo>, AnyPtr<PBar>>);

  Obj o;
  AnyRef<FG> r = o;
  AnyPtr<FG> p = r;
  EXPECT_TRUE(p);
  EXPECT_EQ(p->h(), 1);
  EXPECT_EQ(r->h(), 2);

  QObj q;
  AnyPtr<PFoo> foo;
  foo = AnyRef<PQux>(q);
  EXPECT_EQ(foo->foo(), 1);
}

TEST(AnyRef, DereferenceOfAnyPtr) {
  static_assert(std::is_same_v<decltype(*std::declval<AnyPtr<FG>&>()),
                               AnyRef<FG>>);
  static_assert(std::is_same_v<decltype(*std::declval<const AnyPtr<FG>&>()),
                               AnyRef<FG>>);
  static_assert(
      std::is_same_v<decltype(*std::declval<AnyPtr<const FG>&>()),
                     AnyRef<const FG>>);

  Obj o;
  const AnyPtr<FG> p = &o;
  AnyRef<FG> r = *p;
  EXPECT_EQ(r->h(), 1);
  EXPECT_EQ((*p)->h(), 2);
  EXPECT_EQ(o.h_, 2);

  AnyPtr<FG> back = *p;
  EXPECT_EQ(back->h(), 3);

  QObj q;
  AnyPtr<PQux> pq = &q;
  AnyRef<PFoo> foo = *pq;
  AnyRef<const PBaz> cbaz = *pq;
  pq->baz();
  EXPECT_EQ(foo->foo(), 101);
  EXPECT_EQ(cbaz->foo(), 101);
}

#ifndef NDEBUG
TEST(AnyRefDeathTest, DereferenceOfEmptyAnyPtrAsserts) {
  AnyPtr<FG> p;
  EXPECT_DEATH((void)*p, "dereference of an empty AnyPtr");
}
#endif
