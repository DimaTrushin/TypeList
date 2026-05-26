#include <cstdint>
#include <functional>
#include <iostream>
#include <new>
#include <string_view>

#include "Lists/AnyPtr.h"
#include "Lists/ArgDispatcher.h"
#include "Lists/ListToStream.h"
#include "Lists/Lists.h"
#include "Lists/Loop.h"
#include "Lists/Print.h"
#include "Lists/Signature.h"
#include "Lists/StringLiteral.h"

namespace ext0 = ext::EL;
namespace ext1 = ext::TL;
namespace ext2 = ext::Loop;
namespace ext3 = ext::AL;

namespace MapTest {
template<class T, T...>
struct List {};

template<class T, T...>
struct Seq {};

constexpr int quad(int x) {
  return x * x;
}

struct Function_t {
  static constexpr int value(int x) {
    return x * x;
  };
};

constexpr auto Function = Function_t::value;

template<int x>
struct F1 {
  using type = float;
  static constexpr type value = x + x;
};

constexpr int add(int x, int y) {
  return x + y;
}

template<int x, int y>
struct Op1 {
  using type = int;
  static constexpr type value = x + y;
};

struct A {
  constexpr int operator()(int x) const {
    return x + 2;
  }
};
struct B {
  constexpr int operator()(int x, int y) const {
    return x + y;
  }
};

constexpr bool odd(int x) {
  return x % 2;
}

constexpr bool even(int x) {
  return !odd(x);
}

using ext0::Bool_t;

template<bool, class T1, class T2>
struct ChooseImpl {
  using type = T1;
};

template<class T1, class T2>
struct ChooseImpl<false, T1, T2> {
  using type = T2;
};

template<class P, class T1, class T2>
struct Choose : ChooseImpl<P::value, T1, T2>::type {};

template<class P, class T1, class T2>
using ChooseMe = typename Choose<P, T1, T2>::type;

constexpr bool less(int x, int y) {
  return x < y;
}

template<int x, int y>
struct LessT {
  static constexpr bool value = x < y;
};

struct Less {
  constexpr bool operator()(int x, int y) const {
    return x < y;
  }
};

template<class TList1, class TList2>
struct CImpl {};

namespace impl_tl = ext::TL;

template<class T1, class T2, template<class U, U...> class TList, T1... E1s,
         T2... E2s>
struct CImpl<TList<T1, E1s...>, TList<T2, E2s...>> {
  using type = impl_tl::List<ext0::Pair<E1s, E2s>...>;
};

template<class TList1, class TList2>
using C = typename CImpl<TList1, TList2>::type;

void test() {
  std::cout << "MapTest\n";
  struct Void {
    using type = void*;
  };
  using TT = int; // List<int, 1, 2>;
  using RR = ChooseMe<ext0::isList_t<TT>, ext0::TypeOf_t<TT>, Void>;
  std::cout << "sizeof(RR) = " << sizeof(RR) << '\n';
  // ext::Print<RR>;

  using List1 = List<int, 1, 2, 3, 4, 5>;
  using List2 = ext0::MapF<quad, List1>;
  std::cout << "List2.size = " << ext0::Size<List2> << '\n';
  // ext::Print<List2>;
  using List3 = ext0::MapF<Function, List1>;
  std::cout << "List3.size = " << ext0::Size<List3> << '\n';
  // ext::Print<List3>;
  using List4 = ext0::MapT<F1, List1>;
  // TD<List4> x;
  // std::cout << "List4.size = " << ext0::Size<List4> << '\n';
  // ext::Print<List4>;
  std::cout << "FoldL = " << ext0::FoldLF<add, 0, List<int>> << '\n';
  std::cout << "FoldL0 = " << ext0::FoldL0F<add, List<int, 1, 2, 3>> << '\n';
  std::cout << "FoldL0 = "
            << ext0::FoldL0F<[](int x, int y) { return x * y; },
                             List<int, 1, 2, 3>> << '\n';
  std::cout << "FoldL = " << ext0::FoldLT<Op1, 0, List<int, 1, 2, 3>> << '\n';
  std::cout << "FoldL0 = " << ext0::FoldL0T<Op1, List<int, 1, 2, 3>> << '\n';
  std::cout << "FoldL = " << ext0::FoldLC<B, 0, List<int, 1, 2, 3>> << '\n';
  std::cout << "FoldL0 = " << ext0::FoldL0C<B, List<int, 1, 2, 3>> << '\n';
  using List5 = ext0::MapC<A, List<int, 1, 2, 3>>;
  std::cout << "List5.size = " << ext0::Size<List5> << '\n';

  using List6 = List<int, 1, 2, 3, 1, 2, 1, 1, 4, 6>;
  using Inds = ext0::IndicesOf<List6, 1>;
  std::cout << "Inds.size = " << ext0::Size<Inds> << '\n';
  std::cout << "IndexOfFirst = " << ext0::IndexOfFirst<List6, 2> << '\n';
  std::cout << "IndexOfLast = " << ext0::IndexOfLast<List6, 2> << '\n';

  using List7 = ext0::EraseAll<List6, 2>;
  std::cout << "List7.size = " << ext0::Size<List7> << '\n';
  // ext::Print<List7>;
  using List8 = List<int, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10>;
  using List9 = List<int, 2, 3, 6, 9>;
  using List10 = ext0::Diff<List8, List9>;
  std::cout << "List10.size = " << ext0::Size<List10> << '\n';
  using List11 = ext0::NoDuplicates<List6>;
  std::cout << "List11.size = " << ext0::Size<List11> << '\n';
  using List12 = ext0::ReplaceAll<List6, 2, 99>;
  // std::cout << "List12.size = " << ext0::Size<List12> << '\n';
  // ext::Print<List12>;
  using List13 = ext0::PowerSet<List<int, 1, 2>>;
  std::cout << "List13.size = " << ext1::Size<List13> << '\n';
  // ext::Print<List13>;
  using List14 = ext0::PairSet<List<int, 1, 2>>;
  std::cout << "List14.size = " << ext1::Size<List14> << '\n';
  // ext::Print<List14>;
  using List15 = ext0::SymPairSet<List<int, 1, 2, 3>>;
  std::cout << "List15.size = " << ext1::Size<List15> << '\n';
  // ext::Print<List15>;
  using List16 = List<int, 1, 2, 3, 4>;
  std::cout << "max = " << ext0::Max<List16> << '\n';
  std::cout << "min = " << ext0::Min<List16> << '\n';
  std::cout << "sum = " << ext0::Sum<List16> << '\n';
  std::cout << "prod = " << ext0::Prod<List16> << '\n';

  using List17 = ext0::SortF<less, List6>;
  std::cout << "List17.size = " << ext0::Size<List17> << '\n';
  // ext::Print<List17>;
  using List18 = ext0::SortT<LessT, List6>;
  std::cout << "List18.size = " << ext0::Size<List18> << '\n';
  // ext::Print<List18>;
  using List19 = ext0::SortC<Less, List6>;
  std::cout << "List19.size = " << ext0::Size<List19> << '\n';
  // ext::Print<List19>;

  using List20 = ext0::Zip<List<int, 1, 2, 3>, List<float, 1.f, 2.f>>;
  std::cout << "List20.size = " << ext1::Size<List20> << '\n';
  // ext::Print<List20>;
  using List21 = ext0::Enum<List<char, 'a', 'b', 'c'>>;
  std::cout << "List21.size = " << ext1::Size<List21> << '\n';
  // ext::Print<List21>;
}
} // namespace MapTest

namespace GeneralTest {
template<class T, T...>
struct List {};

template<class T, T...>
struct Seq {};

void test() {
  std::cout << "General Test\n";
  using List1 = List<int, 1, 2>;
  std::cout << "isEC = " << ext0::isList<List1> << '\n';
  using List2 = List<int, 3, 4>;
  std::cout << "areSame2 = " << ext0::areSame2Lists<List1, List2> << '\n';
  using List3 = List<int, 5, 6>;
  std::cout << "areSame = " << ext0::areSameLists<List1, List2, List3> << '\n';
  using Type = ext0::TypeOf<List<int>>;
  std::cout << "sizeof(Type) = " << sizeof(Type) << '\n';

  using Seq1 = ext0::Convert<List3, Seq>;
  std::cout << "isEC = " << ext0::isList<Seq1> << '\n';
  // ext::Print<Seq1>;

  using List4 = ext0::Append<List3, 7, 8>;
  std::cout << "isEC = " << ext0::isList<List4> << '\n';
  // ext::Print<List4>;
  using List4a = ext0::PushBack<List3, 7, 8>;
  std::cout << "isEC = " << ext0::isList<List4a> << '\n';
  // ext::Print<List4a>;

  using List5 = ext0::Prepend1<9, List4>;
  std::cout << "isEC = " << ext0::isList<List5> << '\n';
  // ext::Print<List5>;
  using List5a = ext0::PushFront1<9, List4>;
  std::cout << "isEC = " << ext0::isList<List5a> << '\n';
  // ext::Print<List5a>;

  using List6 = ext0::Prepend<List5, 0, 1>;
  std::cout << "isEC = " << ext0::isList<List6> << '\n';
  // ext::Print<List6>;

  using List7 = ext0::Merge2<List1, List2>;
  std::cout << "isEC = " << ext0::isList<List7> << '\n';
  // ext::Print<List7>;
  // ext::Print<List7>;

  using List8 = ext0::Merge<List1, List2, List3>;
  std::cout << "isEC = " << ext0::isList<List8> << '\n';
  // ext::Print<List8>;

  std::cout << "size(List8) = " << ext0::Size<List8> << '\n';
  std::cout << "isEmpty(List8) = " << ext0::isEmpty<List8> << '\n';

  std::cout << "ElementAt = " << ext0::At<List8, 5> << '\n';
  // ext::Print<List8>;
  constexpr int value = ext0::At<List<int, 1, 2>, 1>;
  std::cout << "value = " << value << '\n';
  using List9 = ext0::PopFront1<List8>;
  std::cout << "isEC = " << ext0::isList<List9> << '\n';
  std::cout << "front = " << ext0::Front<List9> << '\n';
  std::cout << "back = " << ext0::Back<List9> << '\n';
  std::cout << "At = " << ext0::At<List1, 1> << '\n';

  using List10 = ext0::Reverse<List<int, 1, 2, 3, 4, 5>>;
  std::cout << "isEC = " << ext0::isList<List10> << '\n';
  // ext::Print<List10>;
  using List11 = ext0::PopBack1<List<int, 1, 2, 3, 4, 5>>;
  std::cout << "isEC = " << ext0::isList<List11> << '\n';
  // ext::Print<List11>;
  using List12 = ext0::PopFront<List<int, 1, 2, 3, 4, 5>, 3>;
  std::cout << "isEC = " << ext0::isList<List12> << '\n';
  // ext::Print<List12>;
  using List13 = ext0::PopBack<List<int, 1, 2, 3, 4, 5>, 3>;
  std::cout << "isEC = " << ext0::isList<List13> << '\n';
  // ext::Print<List13>;
  // ext::Print<List14>;
  std::cout << "element = " << ext0::At<List<int, 1, 2, 3, 4, 5>, 2> << '\n';

  using List15 = ext0::PopFront1<List<int, 1>>;
  std::cout << "isEC = " << ext0::isList<List15> << '\n';

  std::cout << "areSameType = " << ext0::areSameType<1, 2, 3, 4u, 5, 6> << '\n';

  std::cout << "check = " << ext0::isNonEmptyList<List<int, 1>> << '\n';

  using List16 = List<int, 1, 2, 3>;
  // using List17 = ext0::Prepend<List<int, 1>, 'c', 's'>;
  using List18 = ext0::Prepend1<1, List16>;
  std::cout << "List18.size = " << ext0::Size<List18> << '\n';
  // using List19 = ext0::Merge2<List<int, 1>, List18>;

  using List20 = ext0::PopFront<List16, 2>;
  std::cout << "List20.size = " << ext0::Size<List20> << '\n';
  std::cout << "element = " << ext0::At<List16, 2> << '\n';
}
} // namespace GeneralTest

namespace TypeTest {

template<class... Ts>
struct List {};

template<class T>
struct ToRef_t {
  using type = T&;
};
template<class T>
using ToRef = typename ToRef_t<T>::type;

void test() {
  std::cout << "TypeTest\n";
  using List1 = List<int, char, const float&, unsigned int*, char, int>;
  std::cout << "List1.size = " << ext1::Size<List1> << '\n';
  using List2 = ext1::Map<ToRef, List1>;
  std::cout << "List2.size = " << ext1::Size<List2> << '\n';
  // ext::Print<List2>;
  using List3 = ext1::IndicesOf<List1, int>;
  std::cout << "List3.size = " << ext0::Size<List3> << '\n';
  // ext::Print<List3>;
  std::cout << "index = " << ext1::IndexOfFirst<List1, int> << '\n';
  // ext::Print<List3>;
}
} // namespace TypeTest

namespace DiffTest {

template<class T, T... Es>
struct List {};

void test() {
  using List1 = List<int, 1, 2, 1, 4, 2, 5>;
  using List2 = List<int, 1, 3, 4, 4>;
  using List3 = ext0::Diff<List1, List2>;
  std::cout << "List3.size = " << ext0::Size<List3> << '\n';
  // ext::Print<List3>;
}
} // namespace DiffTest

namespace LoopTest {

template<int i>
struct Function {
  void operator()(const char* name) const {
    std::cout << name << "[" << i << "]= " << i << '\n';
  }
};

template<char x>
struct Print {
  void operator()(const char* name) const {
    std::cout << name << " = " << x << '\n';
  }
};

template<class U>
struct PrintT {
  void operator()() const {
    std::cout << "sizeof(type) = " << sizeof(U) << '\n';
  }
};

void test() {
  using ext2::From;
  using ext2::Step;
  using ext2::To;
  ext2::For<From{0}, To{3}>::Do<Function>("value");

  using List1 = ext0::List<char, 'a', 'b', 'c'>;
  using List2 = ext1::List<int, float, char>;
  ext2::ForEach<List1>::Do<Print>("List1");
  ext2::ForEach<List2>::Do<PrintT>();
}
} // namespace LoopTest

namespace AnyListTest {

template<auto...>
struct List {};

template<int x>
struct A {};

void f() {
}

struct Apply {
  constexpr int operator()(int x) const {
    return x * x;
  }
  template<int i>
  constexpr A<i + 1> operator()(const A<i>&) const {
    return A<i + 1>{};
  }
  constexpr auto operator()(decltype(f) x) const {
    return x;
  }
};

template<class T, T U>
struct ApplyTImpl;

template<int x>
struct ApplyTImpl<int, x> {
  static constexpr int value = x * x;
};

template<int i, A<i> x>
struct ApplyTImpl<A<i>, x> {
  static constexpr A<i + 1> value = A<i + 1>{};
};

template<decltype(f)* x>
struct ApplyTImpl<decltype(f)*, x> {
  static constexpr auto value = x;
};

template<auto U>
struct ApplyT {
  static constexpr auto value = ApplyTImpl<decltype(U), U>::value;
};

void test() {

  using List1 = List<2, A<0>{}, f>;
  using List2 = ext3::MapF<Apply{}, List1>;
  std::cout << "List2.size = " << ext3::Size<List2> << '\n';
  using List3 = ext3::MapC<Apply, List1>;
  std::cout << "List3.size = " << ext3::Size<List3> << '\n';
  using List4 = ext3::MapT<ApplyT, List1>;
  std::cout << "List4.size = " << ext3::Size<List4> << '\n';
  // ext::Print<List4>;
}
} // namespace AnyListTest

namespace AnyListTest2 {

template<auto...>
struct List {};

template<auto...>
struct Seq {};

struct A {
  double x{};
};

void test() {
  std::cout << "AnyListTest2\n";
  using List1 = List<1, 'c', A{}>;
  std::cout << "isEC = " << ext3::isList<List1> << '\n';
  using List2 = List<3, 4>;
  std::cout << "areSame2 = " << ext3::areSame2Lists<List1, List2> << '\n';
  using List3 = List<5, 6>;
  std::cout << "areSame = " << ext3::areSameLists<List1, List2, List3> << '\n';
  std::cout << "sizeof(Type) = " << sizeof(ext3::TypeAt<List1, 2>) << '\n';

  using Seq1 = ext3::Convert<List3, Seq>;
  std::cout << "isEC = " << ext3::isList<Seq1> << '\n';
  // ext::Print<Seq1>;

  using List4 = ext3::Append<List3, 'c', nullptr>;
  std::cout << "isEC = " << ext3::isList<List4> << '\n';
  // ext::Print<List4>;
  using List4a = ext3::PushBack<List3, 'a', nullptr>;
  std::cout << "isEC = " << ext3::isList<List4a> << '\n';
  // ext::Print<List4a>;

  using List5 = ext3::Prepend1<'x', List4>;
  std::cout << "isEC = " << ext3::isList<List5> << '\n';
  // ext::Print<List5>;
  using List5a = ext3::PushFront1<9.f, List4>;
  std::cout << "isEC = " << ext3::isList<List5a> << '\n';
  // ext::Print<List5a>;

  using List6 = ext3::Prepend<List5, 0., 'z'>;
  std::cout << "isEC = " << ext3::isList<List6> << '\n';
  // ext::Print<List6>;

  using List7 = ext3::Merge2<List1, List2>;
  std::cout << "isEC = " << ext3::isList<List7> << '\n';
  // ext::Print<List7>;

  using List8 = ext3::Merge<List1, List2, List3>;
  std::cout << "isEC = " << ext3::isList<List8> << '\n';
  // ext::Print<List8>;

  std::cout << "size(List8) = " << ext3::Size<List8> << '\n';
  std::cout << "isEmpty(List8) = " << ext3::isEmpty<List8> << '\n';

  std::cout << "ElementAt = " << ext3::At<List8, 5> << '\n';
  constexpr int value = ext3::At<List<1, 2>, 1>;
  std::cout << "value = " << value << '\n';
  using List9 = ext3::PopFront1<List8>;
  std::cout << "isEC = " << ext3::isList<List9> << '\n';
  std::cout << "front = " << ext3::Front<List9> << '\n';
  std::cout << "back = " << ext3::Back<List9> << '\n';
  std::cout << "At = " << ext3::At<List1, 1> << '\n';

  using List10 = ext3::Reverse<List<1, 2, 3, 4, 5>>;
  std::cout << "isEC = " << ext3::isList<List10> << '\n';
  // ext::Print<List10>;
  using List11 = ext3::PopBack1<List<1, 2, 3, 4, 5>>;
  std::cout << "isEC = " << ext3::isList<List11> << '\n';
  // // ext::Print<List11>;
  using List12 = ext3::PopFront<List<1, 2, 3, 4, 5>, 3>;
  std::cout << "isEC = " << ext3::isList<List12> << '\n';
  // // ext::Print<List12>;
  using List13 = ext3::PopBack<List<1, 2, 3, 4, 5>, 3>;
  std::cout << "isEC = " << ext3::isList<List13> << '\n';
  // // ext::Print<List13>;
  // // ext::Print<List14>;
  std::cout << "element = " << ext3::At<List<1, 2, 3, 4, 5>, 2> << '\n';

  using List15 = ext3::PopFront1<List<1>>;
  std::cout << "isEC = " << ext3::isList<List15> << '\n';

  std::cout << "areSameType = " << ext0::areSameType<1, 2, 3, 4u, 5, 6> << '\n';

  std::cout << "check = " << ext3::isNonEmptyList<List<1>> << '\n';
}
} // namespace AnyListTest2

namespace AnyListTest3 {
template<auto...>
struct List {};

template<auto...>
struct Seq {};

struct A {
  double x{};
};

struct Quad {
  constexpr auto operator()(auto x) const {
    return x * x;
  }
};

constexpr int add(int x, int y) {
  return x + y;
}

void test() {
  std::cout << "AnyListTest3\n";
  // struct Void {
  //   using type = void*;
  // };
  // using TT = int; // List<1, 2>;
  // using RR = ext3::IfElseExt<ext3::isList<TT>, ext3::TypeAt_t<TT, 0>, Void>;
  // std::cout << "sizeof(RR) = " << sizeof(RR) << '\n';
  // // ext::Print<RR>;

  using List1 = List<1, 2, 3, 4, 5>;
  using List2 = ext3::MapC<Quad, List1>;
  std::cout << "List2.size = " << ext3::Size<List2> << '\n';
  // ext::Print<List2>;
  // using List3 = ext3::MapF<Function, List1>;
  // std::cout << "List3.size = " << ext3::Size<List3> << '\n';
  // // ext::Print<List3>;
  // using List4 = ext3::MapT<F1, List1>;
  // std::cout << "List4.size = " << ext3::Size<List4> << '\n';
  // // ext::Print<List4>;
  std::cout << "FoldL = " << ext3::FoldLF<add, 0, List<>> << '\n';
  std::cout << "FoldL0 = " << ext3::FoldL0F<add, List<1, 2, 3>> << '\n';
  std::cout << "FoldL0 = "
            << ext3::FoldL0F<[](int x, int y) { return x * y; },
                             List<1, 2, 3>> << '\n';
  // std::cout << "FoldL = " << ext3::FoldLT<Op1, 0, List< 1, 2, 3>> <<
  // '\n'; std::cout << "FoldL0 = " << ext3::FoldL0T<Op1, List< 1, 2, 3>> <<
  // '\n'; std::cout << "FoldL = " << ext3::FoldLC<B, 0, List< 1, 2, 3>> <<
  // '\n'; std::cout << "FoldL0 = " << ext3::FoldL0C<B, List< 1, 2, 3>> <<
  // '\n'; using List5 = ext3::MapC<A, List< 1, 2, 3>>; std::cout <<
  // "List5.size = " << ext3::Size<List5> << '\n';

  using List6 = List<1, 2, 3, 1, 2, 1, 1, 4, 6>;
  using Inds = ext3::IndicesOf<List6, 1>;
  std::cout << "Inds.size = " << ext3::Size<Inds> << '\n';
  std::cout << "IndexOfFirst = " << ext3::IndexOfFirst<List6, 2> << '\n';
  std::cout << "IndexOfLast = " << ext3::IndexOfLast<List6, 2> << '\n';

  using List7 = ext3::EraseAll<List6, 2>;
  std::cout << "List7.size = " << ext3::Size<List7> << '\n';
  // ext::Print<List7>;
  using List8 = List<0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10>;
  using List9 = List<2, 3, 6, 9>;
  using List10 = ext3::Diff<List8, List9>;
  std::cout << "List10.size = " << ext3::Size<List10> << '\n';
  using List11 = ext3::NoDuplicates<List6>;
  std::cout << "List11.size = " << ext3::Size<List11> << '\n';
  using List12 = ext3::ReplaceAll<List6, 2, 99>;
  std::cout << "List12.size = " << ext3::Size<List12> << '\n';
  // ext::Print<List12>;
  using List13 = ext3::PowerSet<List<1, 2>>;
  std::cout << "List13.size = " << ext1::Size<List13> << '\n';
  // ext::Print<List13>;
  using List14 = ext3::PairSet<List<1, 2>>;
  std::cout << "List14.size = " << ext1::Size<List14> << '\n';
  // ext::Print<List14>;
  using List15 = ext3::SymPairSet<List<1, 2, 3>>;
  std::cout << "List15.size = " << ext1::Size<List15> << '\n';
  // ext::Print<List15>;
  // using List16 = List<1, 2, 3, 4>;
  // std::cout << "max = " << ext3::Max<List16> << '\n';
  // std::cout << "min = " << ext3::Min<List16> << '\n';
  // std::cout << "sum = " << ext3::Sum<List16> << '\n';
  // std::cout << "prod = " << ext3::Prod<List16> << '\n';

  // using List17 = ext3::SortF<less, List6>;
  // std::cout << "List17.size = " << ext3::Size<List17> << '\n';
  // // ext::Print<List17>;
  // using List18 = ext3::SortT<LessT, List6>;
  // std::cout << "List18.size = " << ext3::Size<List18> << '\n';
  // // ext::Print<List18>;
  // using List19 = ext3::SortC<Less, List6>;
  // std::cout << "List19.size = " << ext3::Size<List19> << '\n';
  // // ext::Print<List19>;

  using List20 = ext3::Zip<List<1, 2, 3>, List<1.f, 2.f>>;
  std::cout << "List20.size = " << ext1::Size<List20> << '\n';
  // ext::Print<List20>;
  using List21 = ext3::Enum<List<'a', 'b', 'c'>>;
  std::cout << "List21.size = " << ext1::Size<List21> << '\n';
  // ext::Print<List21>;

  // TO DO
  // Does not work as intended with errors
  // using List22 = ext3::PopBack<int>;
}
} // namespace AnyListTest3

namespace Overload {

template<class T>
struct sig_t {};

template<class R, class... Args>
struct sig_t<R(Args...)> {
  template<class T>
  using member = R (T::*)(Args...);
  template<class T>
  using const_member = R (T::*)(Args...) const;
};

template<class T, class Sig>
using sig_m = typename sig_t<Sig>::template member<T>;

template<class T, class Sig>
using sig_cm = typename sig_t<Sig>::template const_member<T>;

template<int P>
struct priority : priority<P + 1> {};

template<>
struct priority<10> {};

// Priority 1: Const version
template<typename Ret, typename... Args, typename Class>
auto auto_resolve(Ret (Class::*mem)(Args...) const, priority<1>) {
  return mem;
}

// Priority 2: Non-const version
template<typename Ret, typename... Args, typename Class>
auto auto_resolve(Ret (Class::*mem)(Args...), priority<0>) {
  return mem;
}

// A const-qualified function type means the user is trying to disambiguate
// a member function pointer.
template<class Fun> // Fun = R(As...) const
struct Sig {
  template<class T>
  constexpr Fun T::*operator()(Fun T::*t) const
      /* nolint */ volatile noexcept {
    return t;
  }
  // template<class F, class T>
  // constexpr F T::*operator()(F T::*t) const /* nolint */ volatile noexcept {
  //   return t;
  // }
};

// // A function type with no arguments means the user is trying to disambiguate
// // a member function pointer.
// template <class R>
// struct Sig<R()> : Sig<R() const> {
//     using Fun = R();
//     using Sig<R() const>::operator();

//     template <class T>
//     constexpr Fun T::* operator()(Fun T::* t) const noexcept {
//         return t;
//     }
// };

template<class R, class... As>
struct SigImpl : Sig<R(As...) const> {
  using Fun = R(As...);
  using Sig<R(As...) const>::operator();

  template<class T>
  constexpr Fun T::*operator()(Fun T::*t) const noexcept {
    return t;
  }
  // constexpr Fun* operator()(Fun* t) const noexcept {
  //   return t;
  // }
  // template<class F>
  // constexpr F* operator()(F* t) const noexcept {
  //   return t;
  // }
};

template<class R, class... As>
struct Sig<R(As...)> : SigImpl<R, As...> {};

template<class sign>
inline constexpr Sig<sign> const sig = {};

template<class signature, class T>
struct Sig4 {

  template<class U>
  static constexpr auto Of(sig_cm<U, signature> f) {
    return static_cast<sig_cm<U, signature>>(f);
  }

  static constexpr auto Of(sig_m<T, signature> f) {
    return static_cast<sig_m<T, signature>>(f);
  }
};

struct A {
  void f(int) const {
    std::cout << "A::f(int) const\n";
  }
  void f(int) {
    std::cout << "A::f(int)\n";
  }
  void f(int, double) {
    std::cout << "A::f(int, double)\n";
  }
};

void test() {
  // auto f1 = sig<void(int)>(&A::f);
  // auto f2 = sig<void(int) const>(&A::f);
  auto f3 = Sig4<void(int), A>::Of(&A::f);
  auto f4 = Sig4<void(int), A>::Of(&A::f);

  auto f = auto_resolve<void, int>(&A::f, priority<1>{});
  A a;
  (a.*f)(1);
}
} // namespace Overload

namespace String {

using namespace ext;

template<std::pair p>
struct A {};

using Values::Str_t;
using Values::str_v;
using Values::StringLiteral;
using Values::ToStringLiteral;
using Values::toStringLiteral;
using Values::detail::FixedString;
using Values::detail::to_string;

static_assert(to_string(0.123456789).view() == "0.123456789");
static_assert(to_string(123.456).view() == "123.456");
static_assert(to_string(0.1234567891).view() == "0.1234567891");
static_assert(to_string(123.456).view() == "123.456");
static_assert(to_string(0.0001).view() == "0.0001");
static_assert(to_string(0.00000000000001).view() == "0.00000000000001");

static_assert(to_string(123.456f).view() == "123.456");
static_assert(to_string(0.00001f).view() == "0.00001");

template<class T>
struct Forget_t {
  using type = void;
};

template<class T>
using Forget = Forget_t<T>::type;

template<template<auto> class T>
struct ForgetT_t {
  using type = void;
};

template<template<auto> class T>
using ForgetT = ForgetT_t<T>::type;

template<class T, class U>
constexpr bool isOfType = Logic::areSame2<T, U>;

template<auto V, class U>
constexpr bool hasTypeOf = isOfType<Values::TypeOf<V>, U>;

using Values::Bool_t;
using Values::Int_t;
using Values::detail::ClassType;
using Values::detail::ClassValue;

template<class T, class Flag = Bool_t<true>>
struct hasValue_t : Bool_t<false> {};

template<class T>
struct hasValue_t<T, Bool_t<(T::value, true)>> : Bool_t<true> {};

template<class T>
constexpr bool hasValue = hasValue_t<T>::value;

template<class T, class U, class Flag = Bool_t<true>>
struct hasValueOfTypeT : Bool_t<false> {};

template<class T, class U>
struct hasValueOfTypeT<T, U, Bool_t<hasTypeOf<T::value, U>>> : Bool_t<true> {};

template<class T, class U>
constexpr bool hasValueOfType = hasValueOfTypeT<T, U>::value;

template<class T, class Flag = void>
struct hasType_t : Bool_t<false> {};

template<class T>
struct hasType_t<T, Forget<typename T::type>> : Bool_t<true> {};

template<class T>
constexpr bool hasType = hasType_t<T>::value;

template<class T, class Flag = void>
struct hasTType_t : Bool_t<false> {};

template<class T>
struct hasTType_t<T, ForgetT<T::template type>> : Bool_t<true> {};

template<class T>
constexpr bool hasTType = hasTType_t<T>::value;

template<class T, class Flag = Bool_t<true>>
struct hasOperator_t : Bool_t<false> {};

template<class T>
struct hasOperator_t<T, Bool_t<(&T::operator(), true)>> : Bool_t<true> {};

template<class T>
constexpr bool hasOperator = hasOperator_t<T>::value;

template<class signature>
struct RemoveConstThis_t {};

template<class R, class... Args>
struct RemoveConstThis_t<R(Args...) const> {
  using type = R(Args...);
};

template<class R, class... Args>
struct RemoveConstThis_t<R(Args...)> {
  using type = R(Args...);
};

template<class signature>
using RemoveConstThis = typename RemoveConstThis_t<signature>::type;

template<class signature>
struct AddConstThis_t {};

template<class R, class... Args>
struct AddConstThis_t<R(Args...) const> {
  using type = R(Args...) const;
};

template<class R, class... Args>
struct AddConstThis_t<R(Args...)> {
  using type = R(Args...) const;
};

template<class signature>
using AddConstThis = typename AddConstThis_t<signature>::type;

template<class signature>
struct Sig {
  template<class T>
  constexpr const AddConstThis<signature> T::*
  operator()(AddConstThis<signature> T::*f) const volatile noexcept {
    return static_cast<AddConstThis<signature> T::*>(f);
  }
  template<class T>
  constexpr RemoveConstThis<signature> T::*
  operator()(RemoveConstThis<signature> T::*f) const noexcept {
    return static_cast<RemoveConstThis<signature> T::*>(f);
  }
  constexpr const RemoveConstThis<signature>*
  operator()(RemoveConstThis<signature>* f) const noexcept {
    return static_cast<RemoveConstThis<signature>*>(f);
  }
};

template<class signature>
constexpr Sig<signature> sig = {};

template<class signature, class F, class = void>
struct hasSigAs_t : Bool_t<false> {};

template<class signature, class F>
struct hasSigAs_t<
    signature, F,
    std::enable_if_t<(sig<signature>(&F::operator()), !Logic::False<F>)>>
    : Bool_t<true> {};

template<class signature, class F>
constexpr bool hasSigAs = hasSigAs_t<signature, F>::value;

template<class F, class T, class = void, class = void>
struct Apply_t {
  static_assert(Logic::False<F>, "UPS");
};

template<class F, class T>
struct Apply_t<F, T, std::enable_if_t<hasOperator<F>>,
               std::enable_if_t<hasValue<T>>> {
  using type = Values::Value_t<Values::TypeOf<F()(T::value)>, F()(T::value)>;
};

template<class F, class T>
struct Apply_t<F, T, std::enable_if_t<hasValue<F>>,
               std::enable_if_t<hasValue<T>>> {
  using type =
      Values::Value_t<Values::TypeOf<F::value(T::value)>, F::value(T::value)>;
};

template<class F, class T>
struct Apply_t<F, T, std::enable_if_t<hasTType<F>>,
               std::enable_if_t<hasValue<T>>> {
  using type =
      Values::Value_t<Values::TypeOf<F::template type<T::value>::value>,
                      F::template type<T::value>::value>;
};

template<class F, class T>
struct Apply_t<F, T, std::enable_if_t<hasType<F>>,
               std::enable_if_t<hasType<T>>> {
  using type = typename F::template type<T::type>::type;
};

template<class F, class T>
using Apply = typename Apply_t<F, T>::type;

struct D {
  static constexpr int value = 42;
};

struct FuncF {
  static constexpr int value(int v) {
    return 2 * v;
  }
};

struct FuncO {
  static constexpr int operator()(int v) noexcept {
    return FuncF::value(v);
  }
};

struct FuncT {
  template<int v>
  using type = Int_t<FuncF::value(v)>;
};

struct FuncOST {
  template<class T>
  static constexpr T operator()(T v) noexcept {
    return 2 * v;
  }
};

struct FuncOT {
  template<class T>
  constexpr T operator()(T v) noexcept {
    return 2 * v;
  }
  template<class T>
  constexpr T operator()(T v) const noexcept {
    return 2 * v;
  }
};

template<auto...>
struct MList {};

void test() {
  using Str1 = Str_t<"abc">;
  using Str2 = Str_t<"123">;
  std::cout << Str1::value << '\n';
  A<{1, 2.}> x;
  std::cout << str_v<"123">() << '\n';
  auto v = Str1::value + Str2::value;
  std::cout << "v = " << v << '\n';
  auto str = str_v<"abc"> + str_v<"123">;
  std::cout << "str = " << str() << '\n';
  using List = AL::List<1, 2, 3>;
  using List1 = AL::MapT<Values::ToStringLiteral_t, List>;
  StringLiteral txt = AL::FoldL0T<AL::detail::JoinWithComma, List1>;
  std::cout << "[" << txt << "]\n";

  std::cout << List{} << '\n';
  std::cout << EL::List<int, 1, 2, 3>{} << '\n';

  std::cout << "hasValue = " << hasValue<Str1> << '\n';
  std::cout << "hasValueOfType = "
            << hasValueOfType<Str1, Str1::value_type> << '\n';
  std::cout << "hasType = " << hasType<Str1> << '\n';
  std::cout << Str1::value << '\n';

  using R1 = Apply<FuncF, D>;
  using R2 = Apply<FuncO, D>;
  using R3 = Apply<FuncT, D>;
  std::cout << "R1 = " << R1::value << '\n';
  std::cout << "R2 = " << R2::value << '\n';
  std::cout << "R3 = " << R3::value << '\n';
  std::cout << "hasSigAs = " << hasSigAs<int(int), FuncO> << '\n';
  // Print<List1>;

  std::cout << "sig = " << sig<int(int)>(&FuncOST::operator()) << '\n';
  std::cout << "FuncOST(1) = " << FuncOST{}(1) << '\n';

  std::cout << "toStrLit = " << toStringLiteral<1.23>() << '\n';
  std::cout << "toStrLit = " << toStringLiteral<1.25>() << '\n';
  std::cout << "toStrLit = " << toStringLiteral<123.456>() << '\n';
  std::cout << "to_string = " << to_string(1.23).view() << '\n';
  std::cout << "to_string = " << to_string(0. / 0.).view() << '\n';
  std::cout << "to_string_constexpr = " << to_string(0.1f + 0.2f).view()
            << '\n';
  std::cout << "to_string_constexpr = " << to_string(123.456f).view() << '\n';
  std::cout << "to_string_constexpr = " << to_string(1.23f).view() << '\n';
  static_assert(to_string(123.456).view() == "123.456");
  static_assert(to_string(123.456f).view() == "123.456");
  std::cout << to_string(0.00).view() << '\n';
  std::cout << "int = "
            << toStringLiteral<std::numeric_limits<int64_t>::min()>() << '\n';
  std::cout << "int = " << std::numeric_limits<int64_t>::min() << '\n';
  static_assert(to_string(123.4567f).view() == "123.4567");
  static_assert(to_string(123.45678f).view() == "123.45678");
  std::cout << "sizeof() = " << 8 * sizeof(uint64_t) << '\n';

  StringLiteral str1 = "123abc456";
  std::cout << "str = " << str1.map([](char c) { return c + 1; }) << '\n';

  using MList1 = MList<1, 2, 3>;
  std::cout << MList1{} << '\n';
}
} // namespace String

namespace FindFix {
using namespace ext;

using EList1 = EL::List<int, 1, 2, 3, 4>;
using EList2 = EL::Reverse<EList1>;
using EList3 = EL::SortF<[](int x, int y) { return x < y; }, EList2>;

template<int x>
struct isEven_t : Logic::Bool_t<(x % 2 == 0)> {};

struct IsEven {
  constexpr bool operator()(int x) const noexcept {
    return x % 2 == 0;
  }
};

template<auto x>
struct isIntAndEven_t : Logic::Bool_t<false> {};

template<int x>
struct isIntAndEven_t<x> : Logic::Bool_t<x % 2 == 0> {};

struct IsIntAndEven {
  constexpr bool operator()(auto) const noexcept {
    return false;
  }
  constexpr bool operator()(int x) const noexcept {
    return x % 2 == 0;
  }
};

using AList1 = AL::List<1, 2., 4, 3.f, 2, 'c'>;

using TList1 = TL::List<int, const double, const int&, const char>;

template<class T>
struct IsConst : std::is_const<T> {};

template<class T>
struct IsIntegral : std::is_integral<T> {};

using List1 = TL::List<int, double, char, double, short, double, const int&,
                       const double*>;
void test() {
  std::cout << "max = " << EL::Max<EList1> << '\n';
  std::cout << EList3{} << '\n';
  std::cout
      << "index = "
      << EL::IndexOfFirstIfF<EList1, [](int x) { return x % 2 == 0; }> << '\n';
  std::cout << "index = " << EL::IndexOfFirstIfT<EList1, isEven_t> << '\n';
  std::cout << "index = " << EL::IndexOfFirstIfC<EList1, IsEven> << '\n';
  std::cout
      << "index = "
      << EL::IndexOfLastIfF<EList1, [](int x) { return x % 2 == 0; }> << '\n';
  std::cout << "index = " << EL::IndexOfLastIfT<EList1, isEven_t> << '\n';
  std::cout << "index = " << EL::IndexOfLastIfC<EList1, IsEven> << '\n';
  std::cout << "indices = "
            << EL::IndicesOfIfF<EList1, [](int x) { return x % 2 == 0; }>{}
            << '\n';
  std::cout << "indices = " << EL::IndicesOfIfT<EList1, isEven_t>{} << '\n';
  std::cout << "indices = " << EL::IndicesOfIfC<EList1, IsEven>{} << '\n';
  std::cout
      << "filtered = "
      << AL::FilterF<[](auto x) { return std::is_same_v<decltype(x), int>; },
                     AList1>{}
      << '\n';
  std::cout << "indexOfFirstT = "
            << AL::IndexOfFirstIfT<AList1, isIntAndEven_t> << '\n';
  std::cout << "indexOfFirstC = "
            << AL::IndexOfFirstIfC<AList1, IsIntAndEven> << '\n';
  std::cout << "indexOfLastT = "
            << AL::IndexOfLastIfT<AList1, isIntAndEven_t> << '\n';
  std::cout << "indexOfLastC = "
            << AL::IndexOfLastIfC<AList1, IsIntAndEven> << '\n';
  std::cout << "indices = " << AL::IndicesOfIfT<AList1, isIntAndEven_t>{}
            << '\n';
  std::cout << "indices = " << AL::IndicesOfIfC<AList1, IsIntAndEven>{} << '\n';

  std::cout << "index = " << TL::IndexOfFirstIf<TList1, IsConst> << '\n';
  std::cout << "index = " << TL::IndexOfLastIf<TList1, IsConst> << '\n';
  std::cout << "indices = " << TL::IndicesOfIf<TList1, IsConst>{} << '\n';
  std::cout << AList1{} << '\n';
  using SList = AL::MapT<Values::ToStringLiteral_t, AList1>;
  std::cout << AL::List<>{} << '\n';
  std::cout << "indices! = " << TL::IndicesOfIf<List1, IsIntegral>{} << '\n';
}
} // namespace FindFix
namespace Macro {
using namespace ext;
using namespace ext::Values;

#define HAS_MEMBER_OF_TYPE_IMPL(member)                                        \
  namespace detail {                                                           \
  template<class T, class R, class Flag = void>                                \
  struct has_##member##_OfTypeImpl : Bool_t<false> {};                         \
  template<class T, class R>                                                   \
  struct has_##member##_OfTypeImpl<T, R, ForgetV<T::member>>                   \
      : isOfType_t<T::member, R> {};                                           \
  }

#define HAS_MEMBER_OF_TYPE(member)                                             \
  HAS_MEMBER_OF_TYPE_IMPL(member)                                              \
  template<class T, class R>                                                   \
  struct has_##member##_OfType_t : detail::has_##member##_OfTypeImpl<T, R> {}; \
  template<class T, class R>                                                   \
  constexpr bool has_##member##_OfType = has_##member##_OfType_t<T, R>::value; \
  template<class WT, class WR>                                                 \
  struct has_##member##_OfType_w                                               \
      : has_##member##_OfType_t<typename WT::type, typename WR::type> {};      \
  template<class WT, class WR>                                                 \
  constexpr bool has_##member##_OfType_u =                                     \
      has_##member##_OfType_w<WT, WR>::value;

// HAS_MEMBER_OF_TYPE_IMPL(value)
HAS_MEMBER_OF_TYPE(value)

struct A {
  static constexpr int value = 1;
};

struct B {
  static constexpr bool value = true;
};
void test() {
  std::cout << "has_value_OfType = " << has_value_OfType<A, int> << '\n';
  std::cout << "has_value_OfType = " << has_value_OfType<B, int> << '\n';
}
} // namespace Macro

namespace ValuesChecks1 {
using namespace ext;
using Values::Bool_t;
using Values::Type_t;

struct A {
  template<class... Ts>
  using type = TL::List<Ts...>;
};

struct B {
  template<auto... Es>
  using type = AL::List<Es...>;
};

struct C {
  template<class T, T... Es>
  using type = EL::List<T, Es...>;
};

struct D {
  using type = void;
};

using TList1 = TL::List<int, EL::List<int, 1, 2>, double, AL::List<1, 'c'>,
                        List<char, int>, std::vector<int>,
                        TL::List<int, EL::List<int, 1, 2>>>;

template<class T = void>
void f(int x) {
  std::cout << "f(" << x << ")\n";
}

void test() {

  // Print<TList1>;

  std::cout << "hasTType = " << Values::hasListTemplateType<A> << '\n';
  std::cout << "hasTType = " << Values::hasListTemplateType<B> << '\n';
  std::cout << "hasTType = " << Values::hasListTemplateType<C> << '\n';
  std::cout << "hasTType = " << Values::hasListTemplateType<D> << '\n';

  f(1);
  f<double>(1);
}
} // namespace ValuesChecks1

namespace Signature {
using namespace ext;

using poly::AnyPtr;

struct A {
  void f(int*) const {
    std::cout << "A::f() const\n";
  }
};
struct B {
  void f(int*) {
    std::cout << "B::f()\n";
  }
};
struct C {
  void f(int*) const {
    std::cout << "C::f() const\n";
  }
  void f(int*) {
    std::cout << "C::f()\n";
  }
};
struct D {
  void f() const {
    std::cout << "D::f() const\n";
  }
  int g() const {
    std::cout << "D::g() const\n";
    return 0;
  }
  int h() {
    std::cout << "D::h()\n";
    return 0;
  }
};

void f(const A*, int*) {
  std::cout << "f(const A*)\n";
}
void f(B*, int*) {
  std::cout << "f(B*)\n";
}
void f(const C*, int*) {
  std::cout << "f(const C*)\n";
}
void f(C*, int*) {
  std::cout << "f(C*)\n";
}

using Fun::sig;

using AList1 = AL::List<&A::f, &B::f, sig<void(int*)>(&C::f),
                        sig<void(int*) const>(&C::f)>;
using AList2 = AL::List<sig<void(int*)>(&A::f), sig<void(int*)>(&B::f),
                        sig<void(int*)>(&C::f), sig<void(int*) const>(&C::f)>;
using AList3 = AL::List<sig<void(A*, int*)>(&f), sig<void(B*, int*)>(&f),
                        sig<void(C*, int*)>(&f), sig<void(const C*, int*)>(&f)>;

struct FG {
  template<class B>
  struct Interface : B {
    int g() const {
      return poly::call<0>(this);
    }
    void f() const {
      poly::call<1>(this);
    }
    int h() {
      return poly::call<2>(this);
    }
  };

  template<class T>
  using Members = AL::List<sig<int() const>(&T::g), &T::f, sig<int()>(&T::h)>;
};

void test() {
  int x = 1;
  A a;
  B b;
  C c;
  AL::At<AList3, 2>(&c, &x);

  D d;
  const AnyPtr<FG> w3 = &d;
  std::cout << "w3->g()\n";
  if (w3 != nullptr) {
    w3->g();
    w3->f();
    w3->h();
  }
  std::cout << Logic::Equiv<true, true> << " "
            << Logic::Equiv<true, false> << " "
            << Logic::Equiv<false, true> << " "
            << Logic::Equiv<false, false> << '\n';
}
} // namespace Signature

namespace ALIfAllExistsNone {

using namespace ext;

constexpr bool is_even(int x) {
  return x % 2 == 0;
}

template<int x>
struct IsEven : Logic::Bool_t<(x % 2 == 0)> {};

struct isEven {
  constexpr bool operator()(int x) const noexcept {
    return x % 2 == 0;
  }
};

namespace lns = EL;

using List1 = lns::List<int, 1, 2, 3>;
using List2 = lns::List<int, 1, 3, 5>;
using List3 = lns::List<int, 0, 2, 4>;

using ListT1 = TL::List<int, double, const char*, short&>;
using ListT2 = TL::List<int, double, const char>;
using ListT3 = TL::List<int*, double*, const char*>;

void test() {
  std::cout << "ifAllF 1 = " << lns::ifAllF<is_even, List1> << '\n';
  std::cout << "ifAllT 1 = " << lns::ifAllT<IsEven, List1> << '\n';
  std::cout << "ifAllC 1 = " << lns::ifAllC<isEven, List1> << '\n';
  std::cout << "ifAllF 2 = " << lns::ifAllF<is_even, List2> << '\n';
  std::cout << "ifAllT 2 = " << lns::ifAllT<IsEven, List2> << '\n';
  std::cout << "ifAllC 2 = " << lns::ifAllC<isEven, List2> << '\n';
  std::cout << "ifAllF 3 = " << lns::ifAllF<is_even, List3> << '\n';
  std::cout << "ifAllT 3 = " << lns::ifAllT<IsEven, List3> << '\n';
  std::cout << "ifAllC 3 = " << lns::ifAllC<isEven, List3> << '\n';

  std::cout << "ifExistsF 1 = " << lns::ifExistsF<is_even, List1> << '\n';
  std::cout << "ifExistsT 1 = " << lns::ifExistsT<IsEven, List1> << '\n';
  std::cout << "ifExistsC 1 = " << lns::ifExistsC<isEven, List1> << '\n';
  std::cout << "ifExistsF 2 = " << lns::ifExistsF<is_even, List2> << '\n';
  std::cout << "ifExistsT 2 = " << lns::ifExistsT<IsEven, List2> << '\n';
  std::cout << "ifExistsC 2 = " << lns::ifExistsC<isEven, List2> << '\n';
  std::cout << "ifExistsF 3 = " << lns::ifExistsF<is_even, List3> << '\n';
  std::cout << "ifExistsT 3 = " << lns::ifExistsT<IsEven, List3> << '\n';
  std::cout << "ifExistsC 3 = " << lns::ifExistsC<isEven, List3> << '\n';

  std::cout << "ifNoneF 1 = " << lns::ifNoneF<is_even, List1> << '\n';
  std::cout << "ifNoneT 1 = " << lns::ifNoneT<IsEven, List1> << '\n';
  std::cout << "ifNoneC 1 = " << lns::ifNoneC<isEven, List1> << '\n';
  std::cout << "ifNoneF 2 = " << lns::ifNoneF<is_even, List2> << '\n';
  std::cout << "ifNoneT 2 = " << lns::ifNoneT<IsEven, List2> << '\n';
  std::cout << "ifNoneC 2 = " << lns::ifNoneC<isEven, List2> << '\n';
  std::cout << "ifNoneF 3 = " << lns::ifNoneF<is_even, List3> << '\n';
  std::cout << "ifNoneT 3 = " << lns::ifNoneT<IsEven, List3> << '\n';
  std::cout << "ifNoneC 3 = " << lns::ifNoneC<isEven, List3> << '\n';

  std::cout << '\n';
  std::cout << "ifAll 1 = " << TL::ifAll<std::is_pointer, ListT1> << '\n';
  std::cout << "ifAll 2 = " << TL::ifAll<std::is_pointer, ListT2> << '\n';
  std::cout << "ifAll 3 = " << TL::ifAll<std::is_pointer, ListT3> << '\n';
  std::cout << "ifExists 1 = " << TL::ifExists<std::is_pointer, ListT1> << '\n';
  std::cout << "ifExists 2 = " << TL::ifExists<std::is_pointer, ListT2> << '\n';
  std::cout << "ifExists 3 = " << TL::ifExists<std::is_pointer, ListT3> << '\n';
  std::cout << "ifNone 1 = " << TL::ifNone<std::is_pointer, ListT1> << '\n';
  std::cout << "ifNone 2 = " << TL::ifNone<std::is_pointer, ListT2> << '\n';
  std::cout << "ifNone 3 = " << TL::ifNone<std::is_pointer, ListT3> << '\n';
}
} // namespace ALIfAllExistsNone

namespace Graph {
using namespace ext;

namespace v1 {
template<class... Ts>
constexpr TL::List<Ts...> var = {};

template<class T, class U, class C, class A, class D>
struct Edge {
  C cond;
  A act;
};

template<class T>
struct State;

template<class T, class U, class C, class A>
struct StateEventArrow {
  template<class D>
  constexpr Edge<T, U, C, A, D> operator=(State<D>) const noexcept {
    return {cond, act};
  }
  C cond;
  A act;
};

template<class T, class U>
struct StateEvent {
  template<class C, class A>
  constexpr StateEventArrow<T, U, C, A> operator()(C cond,
                                                   A act) const noexcept {
    return {cond, act};
  }
};

template<class T>
struct State {
  template<class U>
  constexpr StateEvent<T, U> operator[](U) const noexcept {
    return StateEvent<T, U>{};
  }
};

template<class T>
constexpr State<T> state = {};
} // namespace v1

inline namespace v2 {

template<class... Ts>
constexpr TL::List<Ts...> var = {};

bool always_true() {
  return true;
}

void do_nothing() {
}

using Values::Value_t;
template<class F, class S, class E, class G, class A, class D, class S1>
struct EdgeT {};

template<class F, class S, class E, class G, class A, class D, class S1>
constexpr EdgeT<F, S, E, G, A, D, S1> edge_t = {};

template<class E>
struct ConvertEdgeImpl {};

template<class F, class S, class E, class G, class A, class D, class S1>
struct ConvertEdgeImpl<EdgeT<F, S, E, G, A, D, S1>> {
  using type = TL::List<F, S, E, G, A, D, S1>;
};

template<class E>
using ConvertEdge = typename ConvertEdgeImpl<E>::type;

template<class F, class S, class E, class G, class A, class D, class S1>
struct Edge {
  G guard;
  A action;
};

template<class E, auto edge>
struct ConvertImpl {};

template<class F, class S, class E, class G, class A, class D, class S1,
         Edge<F, S, E, G, A, D, S1> edge>
struct ConvertImpl<Edge<F, S, E, G, A, D, S1>, edge> {
  using type =
      EdgeT<F, S, E, Value_t<G, edge.guard>, Value_t<A, edge.action>, D, S1>;
  static constexpr auto value =
      edge_t<F, S, E, Value_t<G, edge.guard>, Value_t<A, edge.action>, D, S1>;
  using value_type = std::remove_cv_t<decltype(value)>;
};

template<auto edge>
struct Convert : ConvertImpl<Values::TypeOf<edge>, edge> {};

template<auto edge>
using Convert_t = typename ConvertImpl<Values::TypeOf<edge>, edge>::type;
template<auto edge>
constexpr auto Convert_v = ConvertImpl<Values::TypeOf<edge>, edge>::value;

template<class F, class S>
struct State;

template<class F, class S, class E, class G, class A>
struct StateEventArrow {
  template<class D, class S1>
  constexpr Edge<F, S, E, G, A, D, S1> operator=(State<D, S1>) const noexcept {
    return {guard, action};
  }
  G guard;
  A action;
};

template<class F, class S, class E, class G>
struct StateEventCond {
  template<class A>
  constexpr StateEventArrow<F, S, E, G, A> operator/(A action) const noexcept {
    return {guard, action};
  }
  template<class D, class S1>
  constexpr Edge<F, S, E, G, void (*)(), D, S1>
  operator=(State<D, S1>) const noexcept {
    return {guard, &do_nothing};
  }
  G guard;
};

template<class F, class S, class E>
struct StateEvent {
  template<class G>
  constexpr StateEventCond<F, S, E, G> operator[](G guard) const noexcept {
    return {guard};
  }
  template<class A>
  constexpr StateEventArrow<F, S, E, bool (*)(), A>
  operator/(A action) const noexcept {
    return {&always_true, action};
  }
  template<class D, class S1>
  constexpr Edge<F, S, E, bool (*)(), void (*)(), D, S1>
  operator=(State<D, S1>) const noexcept {
    return {&always_true, &do_nothing};
  }
};

struct Initial;
struct Final;
struct Regular;

template<class F, class S>
struct State {
  constexpr State<F, Initial> operator*() const noexcept {
    return State<F, Initial>{};
  }
  template<class E>
  constexpr StateEvent<F, S, E> operator()(E) const noexcept {
    return StateEvent<F, S, E>{};
  }
  template<class G>
  constexpr StateEventCond<F, S, void, G> operator[](G guard) const noexcept {
    return {guard};
  }
  template<class A>
  constexpr StateEventArrow<F, S, void, bool (*)(), A>
  operator/(A action) const noexcept {
    return {&always_true, action};
  }
  template<class D, class S1>
  constexpr Edge<F, S, void, bool (*)(), void (*)(), D, S1>
  operator=(State<D, S1>) const noexcept {
    return {&always_true, &do_nothing};
  }
};

template<class F, class Status = Regular>
constexpr State<F, Regular> state = {};

template<class Fr, class S>
constexpr State<Fr, Final> F(State<Fr, S>) {
  return State<Fr, Final>{};
}

} // namespace v2

namespace v3 {

template<class F, class In = void, class Out = void> // In and Out non void
struct State {
  In on_entrance;
  Out on_exit;
};

template<class F, class In>
struct State<F, In, void> {
  using Self = State<F, In, void>;
  template<class Out>
  constexpr State<F, In, Out> operator>>(Out on_exit) const noexcept {
    return {on_entrance, on_exit};
  }
  In on_entrance;
};

template<class F, class Out>
struct State<F, void, Out> {
  using Self = State<F, void, Out>;
  template<class In>
  friend State<F, In, Out> operator>>(In on_entrance,
                                      const Self& This) noexcept {
    return {on_entrance, This.on_exit};
  }
  Out on_exit;
};

template<class F>
struct State<F, void, void> {
  using Self = State<F, void, void>;
  template<class Out>
  constexpr State<F, void, Out> operator>>(Out on_exit) const noexcept {
    return {on_exit};
  }
  template<class In>
  friend State<F, In, void> operator>>(In on_entrance, const Self&) noexcept {
    return {on_entrance};
  }
};

template<class F>
State<F> state = {};
} // namespace v3

namespace v4 {
template<class F, class In = void, class Out = void> // In and Out non void
struct State {
  In on_entrance;
  Out on_exit;
};
} // namespace v4

bool is_true() {
  return true;
}

void action(int x) {
  std::cout << x << '\n';
}

struct Node1 {};
struct Node2 {};
struct Event1 {};

template<class... Ts>
struct Tuple;

template<class T>
struct Tuple<T> {
  constexpr Tuple(T value) : data(value) {
  }
  T data;
};

template<class T, class... Ts>
struct Tuple<T, Ts...> : Tuple<Ts...> {
  using Base = Tuple<Ts...>;
  constexpr Tuple(T value, Ts... ts) : Base(ts...), data(value) {
  }
  T data;
};

template<class... Edges>
constexpr Tuple<Edges...> transition(Edges... edges) {
  using T = Tuple<Edges...>;
  return T(edges...);
}

template<class T, class... Ts>
constexpr Tuple<Ts...> DropFirst(const Tuple<T, Ts...>& t) {
  return t;
}
template<class T, class... Ts>
constexpr Tuple<Ts...> DropFirst(Tuple<T, Ts...>&& t) {
  return t;
}

template<int ind>
struct Get {
  template<class T>
  constexpr auto operator()(T&& t) const noexcept {
    return Get<ind - 1>()(DropFirst(t));
  }
};

template<>
struct Get<0> {
  template<class T>
  constexpr auto operator()(T&& t) const noexcept {
    return t.data;
  }
};

template<int ind, class T>
constexpr auto get_t(T&& t) {
  return Get<ind>()(std::forward<T>(t));
}

template<class T>
struct isInitial_t : std::is_same<std::remove_cv_t<T>, Initial> {};
template<class T>
struct isRegular_t : std::is_same<std::remove_cv_t<T>, Regular> {};
template<class T>
struct isFinal_t : std::is_same<std::remove_cv_t<T>, Final> {};

template<class T>
struct hasInitialSource : isInitial_t<TL::At<T, 1>> {};
template<class T>
struct hasInitialTarget : isInitial_t<TL::At<T, 6>> {};

template<class T>
struct hasFinalSource : isFinal_t<TL::At<T, 1>> {};
template<class T>
struct hasFinalTarget : isFinal_t<TL::At<T, 6>> {};

template<class T>
struct Bind {
  template<class List>
  struct isSource : Logic::areSame2_t<T, TL::Front<List>> {};
};

template<template<auto> class F, class Ind, class List, auto t>
struct ApplyIndicesImpl {};

template<template<auto> class F, class List, auto t, int... es>
struct ApplyIndicesImpl<F, EL::List<int, es...>, List, t> {
  static constexpr auto value =
      Tuple<decltype(F<get_t<es>(t)>::value)...>(F<get_t<es>(t)>::value...);
};

template<template<auto> class F, class Ind, class List, auto t>
constexpr auto ApplyIndices = ApplyIndicesImpl<F, Ind, List, t>::value;

template<template<auto> class F, class T, auto t>
struct ApplyImpl {};

template<template<auto> class F, class... Ts, template<class...> class Tuple,
         Tuple<Ts...> t>
struct ApplyImpl<F, Tuple<Ts...>, t> {
  using List = Tuple<Ts...>;
  static constexpr int size = TL::Size<List>;
  using Indices = EL::MakeList<int, 0, size>;
  static constexpr auto value = ApplyIndices<F, Indices, List, t>;
};

template<template<auto> class F, auto t>
struct Apply_t : ApplyImpl<F, decltype(t), t> {};

template<template<auto> class F, auto t>
constexpr auto Apply = Apply_t<F, t>::value;

template<class T, auto list>
struct ConverterImpl {};

template<class... Ts, template<class...> class Tuple, Tuple<Ts...> t>
struct ConverterImpl<Tuple<Ts...>, t> {
  static constexpr auto value = Apply<Convert, t>;
  using value_type = std::remove_cv_t<decltype(value)>;
};

template<auto list>
struct Converter_t : ConverterImpl<std::remove_cv_t<decltype(list)>, list> {};

template<auto list>
constexpr auto Converter = Converter_t<list>::value;

template<class List>
struct Bind1 {
  template<class T>
  using SelectEdges = TL::Filter<Bind<T>::template isSource, List>;
};

// 0 -- Source, 1 -- Source Status, 2 -- Event, 3 -- Guard_t, 4 -- Action_t,
// 5 -- Destination, 6 -- Destination Status
//<class F, class S, class E, class G, class A, class D, class S1>
using TL::Slice;
using TL::Slice_t;
using Values::Bool_t;
using Values::Int_t;

namespace Eds {
template<class List>
using Event = TL::At<List, 0>;
template<class List>
using Guard_t = TL::At<List, 1>;
template<class List>
using GuardType = typename Guard_t<List>::type;
template<class List>
constexpr auto Guard = Guard_t<List>::value;
template<class List>
using Action_t = TL::At<List, 2>;
template<class List>
using ActionType = typename Action_t<List>::type;
template<class List>
constexpr auto Action = Action_t<List>::value;
template<class List>
using Destination = TL::At<List, 3>;

enum class Status { Rejected, Accepted };

template<class Vertex, class EdgeList, class Initials, class Finals,
         bool isCorrect = TL::isNonEmptyList<EdgeList>>
struct VisitorImpl {
  constexpr Status operator()(Vertex&) const noexcept {
    /*process Event on vertex*/
    return Status::Rejected;
  }
  constexpr Status operator()(const Vertex&) const noexcept {
    /*process Event on vertex*/
    return Status::Rejected;
  }
}; // empty set of edges

// template<class EdgeList>
// Status call_first(...) {
// }

template<class Vertex, class EdgeList, class Initials, class Finals>
struct VisitorImpl<Vertex, EdgeList, Initials, Finals, true> {
  // using Base = ;

  constexpr Status operator()(Vertex& state) const noexcept {
    /*process Event on vertex*/
    // find accepting guard
    // if no such guard, return Status::Rejected (need to take into account
    // vertex status)
    // if there are several accepting guards, this is an error
    // if there is exactly one accepting guard at position ind
    // if(guard(...)) {// need auto dispatching mechanism to substitute args
    //   // Data: state, {event, SM.data} <-- these ones must be in the Base
    //   auto R = leaveState(...); // event, state, SM.data
    //   auto W = action(...); // event, R, SM.data
    //   enterState<Destination>(...); // event, W, SM.data
    // }
    return Status::Accepted;
  }
  constexpr Status operator()(const Vertex&) const noexcept {
    /*process Event on vertex*/
    return Status::Accepted;
  }
};
} // namespace Eds

namespace Map {}

template<size_t>
struct S {};

template<size_t>
struct E {};

template<>
struct E<2> {
  int x;
};

constexpr bool is_odd(E<2> value) noexcept {
  return value.x % 2;
}

constexpr bool is_even(E<2> value) noexcept {
  return !is_odd(value);
}

// 0 -- Source, 1 -- Source Status, 2 -- Event, 3 -- Guard_t, 4 -- Action_t,
// 5 -- Destination, 6 -- Destination Status
//<class F, class S, class E, class G, class A, class D, class S1>

template<class TList>
using ReduceEdge = Slice<TList, EL::List<int, 2, 3, 4, 5>>;

template<class TList>
using ReduceEdges = TL::Map<ReduceEdge, TList>;

template<class Edges>
struct Bind2 {
  template<class T>
  struct Bind {
    template<class E>
    struct isEventT : Logic::areSame2_t<TL::Front<E>, T> {};
  };
  template<class T>
  using SelectEdges =
      TL::Map<TL::PopFront, TL::Filter<Bind<T>::template isEventT, Edges>>;
};

template<class Edges>
using AllEvents = TL::NoDuplicates<TL::Map<Eds::Event, Edges>>;

template<class Edges>
using AllEventEdges =
    TL::Map<Bind2<Edges>::template SelectEdges, AllEvents<Edges>>;

template<class Edges>
using Array = TL::Zip<AllEvents<Edges>, AllEventEdges<Edges>>;

template<class List, bool isList = TL::isList<List>>
struct KeyImpl {};

template<class List>
struct KeyImpl<List, true> {
  using type = TL::At<List, 0>;
};

template<class List>
struct Key_t : KeyImpl<List> {};

template<class List>
using Key = typename Key_t<List>::type;

template<class List, bool isList = TL::isList<List>>
struct ValueImpl {};

template<class List>
struct ValueImpl<List, true> {
  using type = TL::At<List, 1>;
};

template<class List>
struct Val_t : ValueImpl<List> {};

template<class WList>
struct Val_w : Val_t<typename WList::type> {};

template<class WList>
using Val_u = typename Val_w<WList>::type;

template<class List>
using Val = typename Val_t<List>::type;

template<class S>
struct Bind4 {
  template<class Pair>
  struct isKeyAs : Logic::areSame2_t<S, Key<Pair>> {};
};

using Values::Type_t;
template<class List, class State, class Event>
struct EdgesOf_t {

  template<class List1, class Event1>
  struct EdgeOfState_t {
    static constexpr int ev_ind =
        TL::IndexOfFirstIf<List1, Bind4<Event1>::template isKeyAs>;
    using type = Logic::IfElse_u<ev_ind == -1, Type_t<TL::List<>>,
                                 Val_w<TL::At_t<List1, ev_ind>>>;
  };
  template<class WList1, class WEvent1>
  struct EdgeOfState_w
      : EdgeOfState_t<typename WList1::type, typename WEvent1::type> {};

  static constexpr int st_ind =
      TL::IndexOfFirstIf<List, Bind4<State>::template isKeyAs>;
  using type = Logic::IfElse_u<
      st_ind == -1, Type_t<TL::List<>>,
      EdgeOfState_w<Val_w<TL::At_t<List, st_ind>>, Type_t<Event>>>;
};

template<class List, class State, class Event>
using EdgesOf = typename EdgesOf_t<List, State, Event>::type;

template<class Array>
struct Edges {
  template<class State, class Event>
  struct Keys {
    using Edges = EdgesOf<Array, State, Event>;
    template<class B>
    struct Visitor : B {
      constexpr Eds::Status operator()(State& state) const noexcept {
        // TO DO
        /* for (edge : Edges) {
             if (edge.guard(...)) {           //state, B::event, B::SM.data
               leave_state(...);                    // B::event, B::SM.data
               edge.action(...);                    // B::event, B::SM.data
               enter_state<edge::destination>(...); // B::event, B::SM.data
               return Eds::Status::Accepted;
             }
           }*/
        // Arg -- state, B::event, B::SM.data
        // auto substitution
        return Eds::Status::Accepted;
      }
    };
  };
};
void subtest() {
  static constexpr auto t =
      transition(*state<S<0>> = state<S<1>>,        /**/
                 state<S<1>>(E<1>{}) = state<S<2>>, /**/
                 state<S<2>>(E<2>{}) = state<S<3>>,
                 state<S<3>>(E<2>{})[is_odd] = state<S<1>>,
                 state<S<3>>(E<2>{})[is_even] = state<S<2>>,
                 state<S<2>>(E<3>{}) = F(state<S<5>>), /**/
                 state<S<3>>(E<3>{}) = state<S<5>>);
  static constexpr auto te = Converter<t>;
  using FList = std::remove_cv_t<decltype(te)>;
  using FList1 = TL::Map<std::remove_cv_t, TL::ConvertToList<FList>>;
  // TD<FList> z;
  // using Edge0 = TL::At<FList, 0>;
  // TD<Edge0> z;
  using FullList = TL::Map<ConvertEdge, FList1>;
  // TD<FullList> z;

  using TList = std::remove_cv_t<decltype(t)>;
  using GList = TL::Map<TL::ConvertToList, TList>;

  using GListInitS = TL::Map<TL::Front, TL::Filter<hasInitialSource, GList>>;
  using GListInitT =
      TL::Map<TL::Back,
              TL::Map<TL::PopBack, TL::Filter<hasInitialTarget, GList>>>;
  using ListInit = TL::Merge2<GListInitS, GListInitT>;

  using GListFinalS = TL::Map<TL::Front, TL::Filter<hasFinalSource, GList>>;
  using GListFinalT =
      TL::Map<TL::Back,
              TL::Map<TL::PopBack, TL::Filter<hasFinalTarget, GList>>>;
  using ListFinal = TL::Merge2<GListFinalS, GListFinalT>;

  using ListSources = TL::NoDuplicates<TL::Map<TL::Front, GList>>;
  using ListTargets =
      TL::NoDuplicates<TL::Map<TL::Back, TL::Map<TL::PopBack, GList>>>;
  using Vertices =
      TL::Convert<TL::NoDuplicates<TL::Merge2<ListSources, ListTargets>>,
                  TL::List>;
  using Edges = TL::Map<Bind1<FullList>::template SelectEdges, Vertices>;
  using Edges1 = TL::Map<ReduceEdges, Edges>;
  using EdgesArray = TL::Map<Array, Edges1>;
  using VEArray = TL::Zip<Vertices, EdgesArray>;
  using Edg = EdgesOf<VEArray, S<3>, E<2>>;
  static constexpr int val =
      TL::IndexOfFirstIf<VEArray, Bind4<S<0>>::template isKeyAs>;
  std::cout << "val = " << val << '\n';
  std::cout << "size Edg = " << TL::Size<Edg> << '\n';
  // using SubList = Val_u<TL::At_t<VEArray, val>>;
  // TD<SubList> z;
  // TD<TL::At<Edg, 0>> z;

  // Print<VEArray>;

  // using OutEdges = TL::At<Edges1, 3>;
  // using OutEvents = TL::NoDuplicates<TL::Map<Eds::Event, OutEdges>>;
  // using OutEventEdges =
  //     TL::Map<Bind2<OutEdges>::template SelectEdges, OutEvents>;
  // using ZZZ = Array<OutEdges>;
  // // Print<OutEvents>;

  // std::cout << "Size(OutEdges) = " << TL::Size<OutEdges> << '\n';
  // using OutEdge = TL::At<OutEdges, 0>;
  // using OutGuard_t = Eds::Guard_t<OutEdge>;
  // static constexpr auto OutGuard = OutGuard_t::value;
  // using OutAction_t = Eds::Action_t<OutEdge>;
  // static constexpr auto OutAction = OutAction_t::value;
  // // Print<OutEdges>;
  // static constexpr int out_size = TL::Size<OutEdges>;
  // std::cout << "out size = " << out_size << '\n';
  // std::cout << "guard = " << OutGuard(E<2>{2}) << '\n';
  // OutAction();

  std::cout << "VEArray size = " << TL::Size<VEArray> << '\n';
  static constexpr int ind = 3;
  using Node = TL::At<VEArray, ind>;
  std::cout << "Node(" << ind << ") size = " << TL::Size<Node> << '\n';
  std::cout << "Node(" << ind
            << ") Edges = " << TL::Size<TL::At<Node, 1>> << '\n';
}

void test() {

  static constexpr auto t =
      transition((*state<Node1>)(Event1{}) / action = state<Node2>,
                 F(state<Node2>)(Event1{}) / action = state<Node1>);
  using T = std::remove_cv_t<decltype(t)>;
  // TD<T> z;

  static constexpr auto x0 = state<Node1>(Event1{})[is_true] / action =
                                 state<Node2>;
  using T0 = Convert_t<x0>;
  static constexpr auto t0 = Convert_v<x0>;
  // TD<Values::TypeOf<t0>> z;

  auto x1 = state<Node1>(Event1{}) / action = state<Node2>;
  auto x2 = state<Node1>[is_true] / action = state<Node2>;
  auto x3 = state<Node1> / action = state<Node2>;
  auto x4 = state<Node1> = state<Node2>;
  auto x5 = state<Node1>(Event1{})[is_true] = state<Node2>;
  auto x6 = state<Node1>[is_true] = state<Node2>;
  auto x7 = state<Node1>(Event1{}) = state<Node2>;
  // TD<decltype(x7)> z;

  auto y0 = v3::state<Node1> >> action;
  auto y1 = action >> v3::state<Node1>;
  auto y2 = action >> v3::state<Node1> >> action;
  // TD<decltype(y2)> z;
  subtest();
}
} // namespace Graph

namespace ArgDispatch2 {

using namespace ext;
using namespace Logic;
using Values::Bool_t;
using Values::ForgetT;
using Values::ForgetV;

namespace detail {
template<class T, class Flag = void>
struct hasUniqueOperatorImpl : Bool_t<false> {};

template<class T>
struct hasUniqueOperatorImpl<T, ForgetV<&T::operator()>> : Bool_t<true> {};

} // namespace detail

template<class T>
struct hasUniqueOperator_t : detail::hasUniqueOperatorImpl<T> {};

template<class T>
constexpr bool hasUniqueOperator = hasUniqueOperator_t<T>::value;

template<class WT>
struct hasUniqueOperator_w : hasUniqueOperator_t<typename WT::type> {};

template<class WT>
constexpr bool hasUniqueOperator_u = hasUniqueOperator_w<WT>::value;

template<auto f>
struct hasUniqueOperatorF_t : hasUniqueOperator_t<decltype(f)> {};

template<auto f>
constexpr bool hasUniqueOperatorF = hasUniqueOperatorF_t<f>::value;

template<class WF>
struct hasUniqueOperatorF_w : hasUniqueOperatorF_t<WF::value> {};

template<class WF>
constexpr bool hasUniqueOperatorF_u = hasUniqueOperatorF_w<WF>::value;

namespace detail {
template<class signature, class T, class Flag = void>
struct hasOpSigImpl : Bool_t<false> {};

template<class signature, class T>
struct hasOpSigImpl<signature, T, ForgetV<sig<signature>(&T::operator())>>
    : Bool_t<true> {};
} // namespace detail

template<class signature, class T>
struct hasOpSig_t : detail::hasOpSigImpl<signature, T> {};

template<class signature, class T>
constexpr bool hasOpSig = hasOpSig_t<signature, T>::value;

template<class Wsignature, class WT>
struct hasOpSig_w : hasOpSig_t<typename Wsignature::type, typename WT::type> {};

template<class Wsignature, class WT>
constexpr bool hasOpSig_u = hasOpSig_w<Wsignature, WT>::value;

template<class signature, auto f>
struct hasOpSigF_t : hasOpSig_t<signature, decltype(f)> {};

template<class signature, auto f>
constexpr bool hasOpSigF = hasOpSigF_t<signature, f>::value;

template<class Wsignature, class WF>
struct hasOpSigF_w : hasOpSigF_t<typename Wsignature::type, WF::value> {};

template<class Wsignature, class WF>
constexpr bool hasOpSigF_u = hasOpSigF_w<Wsignature, WF>::value;

using Fun::ArgsOf;
using Fun::ArgsOfF;
using Fun::ReturnOf;
using Fun::ReturnOfF;
using Fun::SigOf;
using Fun::SigOfF;

using Fun::auto_call;
using Fun::Dispatcher;

void f(const int& x, char y) {
  std::cout << "f(" << x << ", " << y << ");\n";
}
void g(int& x, int y) {
  std::cout << "g(" << x << ", " << y << ");\n";
}
void h(float x, double y) {
  std::cout << "h(" << x << ", " << y << ");\n";
}

void func() {
}
void test() {
  std::cout << "has operator() = " << hasUniqueOperatorF<[](int x) {}> << '\n';
  std::cout << "has operator() = "
            << hasOpSigF<void(int), [](int x) {}> << '\n';
  static constexpr auto ptr = &f;
  using T = SigOfF<[]() {}>;
  // TD<T> z;
  int x = 1;
  auto_call(f, 1, 'c', 1.2);
  Dispatcher d(std::move(x), 1.2, 'c');
  d.call(f);
  // TD<decltype(f)> z;
}

} // namespace ArgDispatch2

namespace Cascade {
using namespace ext;
using namespace Logic;
using ArgDispatch2::auto_call;
using ArgDispatch2::Dispatcher;
using Values::Bool_t;
using Values::Int_t;
using Values::Value_t;

bool f(int x) {
  std::cout << "f(" << x << ");\n";
  return x % 2;
}

bool g(char x) {
  std::cout << "g(" << x << ");\n";
  return true;
}
bool h(int x, char y) {
  std::cout << "h(" << x << ", " << y << ");\n";
  return false;
}

using FList = AL::List<f, g, h>;
using TList = TL::FromAList<FList, TL::List>;

namespace detail {
template<class FList, int fsize = AL::Size<FList>,
         bool isCorrect = AL::isList<FList>>
struct CascadeImpl {
  static_assert(AL::isList<FList>,
                "The template argument of cascade MUST be an element list of "
                "functions returning bool!");
};

template<class FList, int fsize>
struct CascadeImpl<FList, fsize, true> {
  template<class... Args>
  static int call(Args&&... args) {
    if (auto_call(AL::Front<FList>, std::forward<Args>(args)...))
      return 0;
    using FList1 = AL::PopFront<FList>;
    int res = CascadeImpl<FList1, AL::Size<FList1>, true>::call(
        std::forward<Args>(args)...);
    return (res == -1 ? -1 : res + 1);
  }
};

template<class FList>
struct CascadeImpl<FList, 1, true> {
  template<class... Args>
  static int call(Args&&... args) {
    return static_cast<int>(
               auto_call(AL::Front<FList>, std::forward<Args>(args)...)) -
           1;
  }
};

template<class FList>
struct CascadeImpl<FList, 0, true> {
  template<class... Args>
  static int call(Args&&...) {
    return -1;
  }
};
} // namespace detail

template<class FList, class... Args>
int cascade_call(Args&&... args) {
  return detail::CascadeImpl<FList>::call(std::forward<Args>(args)...);
}

void test() {
  f(1);
  g('c');
  h(2, 'd');
  // TD<TList> z;
  std::cout << "!\n";
  int res = cascade_call<AL::List<h, f>>(2, 'c');
  std::cout << "res = " << res << '\n';
}
} // namespace Cascade

namespace SliceTest {
using namespace ext;

using List1 = EL::List<int, 0, 1, 2, 3, 4, 5, 6>;
using IList = EL::List<int, 3, 5, 1, 6>;
using List2 = EL::Slice<List1, IList>;

using List3 = AL::List<0, 1, 2, 3, 4, 5, 6>;
using List4 = AL::Slice<List3, IList>;
void test() {
  std::cout << "List2:\n" << List2{} << '\n';
  std::cout << "List4:\n" << List4{} << '\n';
}
} // namespace SliceTest

namespace TypeMap {
using namespace ext;
namespace Logic = ext::Logic;

using Logic::IfElse;
using Logic::IfElse_t;
using Logic::IfElse_u;
using Logic::IfElse_v;
using Logic::IfElse_w;

using Logic::And;
using Logic::And_t;
using Logic::And_u;
using Logic::And_w;

using Logic::Or;
using Logic::Or_t;
using Logic::Or_u;
using Logic::Or_w;

using Logic::Not;
using Logic::Not_t;
using Logic::Not_u;
using Logic::Not_w;

using Logic::Imply;
using Logic::Imply_t;
using Logic::Imply_u;
using Logic::Imply_w;

namespace detail {
using Logic::False;
}

using Logic::areSame2;
using Logic::areSame2_t;
using Logic::areSame2_u;
using Logic::areSame2_w;

using Logic::areSame;
using Logic::areSame_t;
using Logic::areSame_u;
using Logic::areSame_w;

using Logic::Bool_t;
using Logic::Type_t;
using Logic::Value_t;
using Values::Int_t;

using Logic::isEqual_u;
using Logic::isEqual_w;
using Logic::isGreater_u;
using Logic::isGreater_w;
using Logic::isLess_u;
using Logic::isLess_w;
using Logic::isNotGreater_u;
using Logic::isNotGreater_w;
using Logic::isNotLess_u;
using Logic::isNotLess_w;
//--------------------------------------------------------------------------------
// isMappingList
//--------------------------------------------------------------------------------

namespace detail {
template<class TList>
struct isListImpl : Bool_t<false> {};

template<template<class...> class TList, class... Ks, class... Vs>
struct isListImpl<TList<TList<Ks, Vs>...>> : Bool_t<true> {};
} // namespace detail

template<class TList>
struct isList_t : detail::isListImpl<TList> {};

template<class TList>
constexpr bool isList = isList_t<TList>::value;

template<class WList>
struct isList_w : isList_t<typename WList::type> {};

template<class WList>
constexpr bool isList_u = isList_w<WList>::value;

//--------------------------------------------------------------------------------
// EmptyLike
//--------------------------------------------------------------------------------

namespace detail {

template<class TList>
struct EmptyLikeImpl {
  static_assert(isList<TList>,
                "The first argument of EmptyLike MUST be a Map of types!");
};

template<template<class...> class TList, class... Ks, class... Vs>
struct EmptyLikeImpl<TList<TList<Ks, Vs>...>> {
  using type = TList<>;
};
} // namespace detail

template<class TList>
struct EmptyLike_t : detail::EmptyLikeImpl<TList> {};

template<class TList>
using EmptyLike = typename EmptyLike_t<TList>::type;

template<class WList>
struct EmptyLike_w : EmptyLike_t<typename WList::type> {};

template<class WList>
using EmptyLike_u = typename EmptyLike_w<WList>::type;
//--------------------------------------------------------------------------------
// areSame2Lists
//--------------------------------------------------------------------------------

namespace detail {

template<class TList1, class TList2>
struct areSame2ListsImpl : Bool_t<false> {};

template<template<class...> class TList, class... K1s, class... V1s,
         class... K2s, class... V2s>
struct areSame2ListsImpl<TList<TList<K1s, V1s>...>, TList<TList<K2s, V2s>...>>
    : Bool_t<true> {};

} // namespace detail

template<class TList1, class TList2>
struct areSame2Lists_t : detail::areSame2ListsImpl<TList1, TList2> {};

template<class TList1, class TList2>
constexpr bool areSame2Lists = areSame2Lists_t<TList1, TList2>::value;

template<class WList1, class WList2>
struct areSame2Lists_w
    : areSame2Lists_t<typename WList1::type, typename WList2::type> {};

template<class WList1, class WList2>
constexpr bool areSame2Lists_u = areSame2Lists_w<WList1, WList2>::value;
//--------------------------------------------------------------------------------
// areSameLists
//--------------------------------------------------------------------------------

namespace detail {

template<class... Ts>
struct areSameListsImpl : Bool_t<false> {};

template<class TList1, class... TLists>
struct areSameListsImpl<TList1, TLists...> {
  template<class T>
  using isAsFirstOne = areSame2Lists_t<TList1, T>;
  using areAllSame = And_w<isAsFirstOne<TLists>...>;
  using value_type = bool;
  static constexpr value_type value = areAllSame::value;
};

template<template<class...> class TList, class... Ks, class... Vs>
struct areSameListsImpl<TList<TList<Ks, Vs>...>> : Bool_t<true> {};

template<>
struct areSameListsImpl<> : Bool_t<true> {};
} // namespace detail

template<class... TLists>
struct areSameLists_t : detail::areSameListsImpl<TLists...> {};

template<class... TLists>
constexpr bool areSameLists = areSameLists_t<TLists...>::value;

template<class... WLists>
struct areSameLists_w : areSameLists_t<typename WLists::type...> {};

template<class... WLists>
constexpr bool areSameLists_u = areSameLists_w<WLists...>::value;
//--------------------------------------------------------------------------------
// ListTemplate
//--------------------------------------------------------------------------------

using TL::ListTemplate_t;
using TL::ListTemplate_w;
//--------------------------------------------------------------------------------
// Convert
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, template<class...> class TList1>
struct ConvertImpl {
  static_assert(isList<TList>,
                "The first argument of Convert MUST be a map of types!");
};

template<template<class...> class TList, class... Ks, class... Vs,
         template<class...> class TList1>
struct ConvertImpl<TList<TList<Ks, Vs>...>, TList1> {
  using type = TList1<TList1<Ks, Vs>...>;
};
} // namespace detail

template<class TList, template<class...> class TList1>
struct Convert_t : detail::ConvertImpl<TList, TList1> {};

template<class TList, template<class...> class TList1>
using Convert = typename Convert_t<TList, TList1>::type;

template<class WList, class WList1>
struct Convert_w : Convert_t<typename WList::type, WList1::template type> {};

template<class WList, class WList1>
using Convert_u = typename Convert_w<WList, WList1>::type;

template<class TList>
struct ConvertToList_t : Convert_t<TList, TL::List> {};

template<class TList>
using ConvertToList = typename ConvertToList_t<TList>::type;

namespace detail {

struct ListConverter {
  template<class... Ts>
  using type = List<Ts...>;
};
} // namespace detail

template<class WList>
struct ConvertToList_w : Convert_w<WList, detail::ListConverter> {};

template<class WList>
using ConvertToList_u = typename ConvertToList_w<WList>::type;
//--------------------------------------------------------------------------------
// ConvertLike
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class NList>
struct ConvertLikeImpl {
  using type = Convert<TList, ListTemplate_t<NList>::template type>;
};
} // namespace detail

template<class TList, class NList>
struct ConvertLike_t : detail::ConvertLikeImpl<TList, NList> {};

template<class TList, class NList>
using ConvertLike = typename ConvertLike_t<TList, NList>::type;

template<class WList, class WNList>
struct ConvertLike_w
    : ConvertLike_t<typename WList::type, typename WNList::type> {};

template<class WList, class WNList>
using ConvertLike_u = typename ConvertLike_w<WList, WNList>::type;
//--------------------------------------------------------------------------------
// Size
//--------------------------------------------------------------------------------

using TL::Size;
using TL::Size_t;
using TL::Size_u;
using TL::Size_w;
//--------------------------------------------------------------------------------
// isEmpty
//--------------------------------------------------------------------------------

using TL::isEmpty;
using TL::isEmpty_t;
using TL::isEmpty_u;
using TL::isEmpty_w;
using TL::isEmptyList;
using TL::isEmptyList_t;
using TL::isEmptyList_u;
using TL::isEmptyList_w;
using TL::isNonEmptyList;
using TL::isNonEmptyList_t;
using TL::isNonEmptyList_u;
using TL::isNonEmptyList_w;
//--------------------------------------------------------------------------------
// Front
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isNonEmptyList<TList>>
struct FrontImpl {
  static_assert(isList<TList>, "The argument of Front MUST be a type list!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The argument of Front MUST be non-empty!");
};

template<template<class...> class TList, class K1, class... Ks, class V1,
         class... Vs>
struct FrontImpl<TList<TList<K1, V1>, TList<Ks, Vs>...>, true> {
  using type = V1;
};
} // namespace detail

template<class TList>
struct Front_t : detail::FrontImpl<TList> {};

template<class TList>
using Front = typename Front_t<TList>::type;

template<class WList>
struct Front_w : Front_t<typename WList::type> {};

template<class WList>
using Front_u = typename Front_w<WList>::type;
//--------------------------------------------------------------------------------
// Reverse
//--------------------------------------------------------------------------------

using TL::Reverse;
using TL::Reverse_t;
using TL::Reverse_u;
using TL::Reverse_w;
//--------------------------------------------------------------------------------
// Back
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = isNonEmptyList<TList>>
struct BackImpl {
  static_assert(isList<TList>, "The argument of Back MUST be a map of types!");
  static_assert(Imply_u<isList_t<TList>, isNonEmptyList_t<TList>>,
                "The argument of Back MUST be non-empty!");
};

template<class TList>
struct BackImpl<TList, true> {
  using type = Front<Reverse<TList>>;
};
} // namespace detail

template<class TList>
struct Back_t : detail::BackImpl<TList> {};

template<class TList>
using Back = typename Back_t<TList>::type;

template<class WList>
struct Back_w : Back_t<typename WList::type> {};

template<class WList>
using Back_u = typename Back_w<WList>::type;
//--------------------------------------------------------------------------------
// PopFront1
//--------------------------------------------------------------------------------

using TL::PopFront1;
using TL::PopFront1_t;
using TL::PopFront1_u;
using TL::PopFront1_w;
//--------------------------------------------------------------------------------
// PopFront
//--------------------------------------------------------------------------------

using TL::PopFront;
using TL::PopFront_t;
using TL::PopFront_u;
using TL::PopFront_w;
//--------------------------------------------------------------------------------
// Keys
//--------------------------------------------------------------------------------

namespace detail {
template<class TList>
struct KeysImpl {
  static_assert(isList<TList>,
                "The first argument of Keys MUST be a map of types!");
};

template<template<class...> class TList, class... Ks, class... Vs>
struct KeysImpl<TList<TList<Ks, Vs>...>> {
  using type = TList<Ks...>;
};
} // namespace detail

template<class TList>
struct Keys_t : detail::KeysImpl<TList> {};

template<class TList>
using Keys = typename Keys_t<TList>::type;

template<class WList>
struct Keys_w : Keys_t<typename WList::type> {};

template<class WList>
using Keys_u = typename Keys_w<WList>::type;
//--------------------------------------------------------------------------------
// Values
//--------------------------------------------------------------------------------

namespace detail {
template<class TList>
struct ValuesImpl {
  static_assert(isList<TList>,
                "The first argument of Values MUST be a map of types!");
};

template<template<class...> class TList, class... Ks, class... Vs>
struct ValuesImpl<TList<TList<Ks, Vs>...>> {
  using type = TList<Vs...>;
};
} // namespace detail

template<class TList>
struct Values_t : detail::ValuesImpl<TList> {};

template<class TList>
using Values = typename Values_t<TList>::type;

template<class WList>
struct Values_w : Values_t<typename WList::type> {};

template<class WList>
using Values_u = typename Values_w<WList>::type;
//--------------------------------------------------------------------------------
// PopBack1
//--------------------------------------------------------------------------------

using TL::PopBack1;
using TL::PopBack1_t;
using TL::PopBack1_u;
using TL::PopBack1_w;
//--------------------------------------------------------------------------------
// PopBack
//--------------------------------------------------------------------------------

using TL::PopBack;
using TL::PopBack_t;
using TL::PopBack_u;
using TL::PopBack_w;
//--------------------------------------------------------------------------------
// Count
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class Key, bool isCorrect = isList<TList>>
struct CountImpl {
  static_assert(isList<TList>,
                "The first argument of Count MUST be a map of types!");
};

template<class TList, class Key>
struct CountImpl<TList, Key, true> : TL::Count_t<Keys<TList>, Key> {};
} // namespace detail

template<class TList, class Key>
struct Count_t : detail::CountImpl<TList, Key> {};

template<class TList, class Key>
constexpr int Count = Count_t<TList, Key>::value;

template<class WList, class WKey>
struct Count_w : Count_t<typename WList::type, typename WKey::type> {};

template<class WList, class WKey>
constexpr int Count_u = Count_w<WList, WKey>::value;
//--------------------------------------------------------------------------------
// Contains
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class Key, bool isCorrect = isList<TList>>
struct ContainsImpl {
  static_assert(isList<TList>,
                "The first argument of Contains MUST be a map of types!");
};

template<class TList, class Key>
struct ContainsImpl<TList, Key, true> : TL::Contains_t<Keys<TList>, Key> {};
} // namespace detail

template<class TList, class Key>
struct Contains_t : detail::ContainsImpl<TList, Key> {};

template<class TList, class Key>
constexpr bool Contains = Contains_t<TList, Key>::value;

template<class WList, class WKey>
struct Contains_w : Contains_t<typename WList::type, typename WKey::type> {};

template<class WList, class WKey>
constexpr bool Contains_u = Contains_w<WList, WKey>::value;
//--------------------------------------------------------------------------------
// At
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, class Key>
struct AtCheckImpl : isList_t<TList> {};

template<class TList, class Key>
constexpr bool AtCheck = AtCheckImpl<TList, Key>::value;

template<class TList, class Key, bool isCorrect = AtCheck<TList, Key>>
struct AtImpl {
  static_assert(isList<TList>,
                "The first argument of At MUST be a map with types!");
};

template<class TList, class Key>
struct AtImpl<TList, Key, true> {
  static constexpr int ind = TL::IndexOfFirst<Keys<TList>, Key>;
  using type =
      IfElse_u<ind == -1, EmptyLike_t<TList>, TL::At_t<Values<TList>, ind>>;
};
} // namespace detail

template<class TList, class Key>
struct At_t : detail::AtImpl<TList, Key> {};

template<class TList, class Key>
using At = typename At_t<TList, Key>::type;

template<class WList, class WIndex>
struct At_w : At_t<typename WList::type, typename WIndex::type> {};

template<class WList, class WIndex>
using At_u = typename At_w<WList, WIndex>::type;
//--------------------------------------------------------------------------------
// Erase
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class Key, bool isCorrect = isList<TList>>
struct EraseImpl {
  static_assert(isList<TList>,
                "First argument of EraseAll MUST be a map of types!");
};

template<class TList, class Key>
struct EraseImpl<TList, Key, true> {
  static constexpr int ind = TL::IndexOfFirst<Keys<TList>, Key>;
  using type = IfElse_u<ind == -1, Type_t<TList>, TL::Erase1At_t<TList, ind>>;
};
} // namespace detail

template<class TList, class Key>
struct Erase_t : detail::EraseImpl<TList, Key> {};

template<class TList, class Key>
using Erase = typename Erase_t<TList, Key>::type;

template<class WList, class WKey>
struct Erase_w : Erase_t<typename WList::type, typename WKey::type> {};

template<class WList, class WKey>
using Erase_u = typename Erase_w<WList, WKey>::type;
//--------------------------------------------------------------------------------
// Append = Push
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class Key, class Value, bool isCorrect = isList<TList>>
struct AppendImpl {
  static_assert(isList<TList>,
                "First argument of EraseAll MUST be a map of types!");
};

template<class TList, class Key, class Value>
struct AppendImpl<TList, Key, Value, true> {
private:
  using Pair0 = TL::List<Key, Value>;
  using Pair1 = TL::ConvertLike<Pair0, TList>;

public:
  using type = IfElse<Contains<TList, Key>, TList, TL::Append<TList, Pair1>>;
};
} // namespace detail

template<class TList, class Key, class Value>
struct Append_t : detail::AppendImpl<TList, Key, Value> {};

template<class TList, class Key, class Value>
using Append = typename Append_t<TList, Key, Value>::type;

template<class TList, class WKey, class WValue>
struct Append_w : Append_t<TList, typename WKey::type, typename WValue::type> {
};

template<class TList, class WKey, class WValue>
using Append_u = typename Append_w<TList, WKey, WValue>::type;

template<class TList, class Key, class Value>
struct Push_t : detail::AppendImpl<TList, Key, Value> {};

template<class TList, class Key, class Value>
using Push = typename Push_t<TList, Key, Value>::type;

template<class TList, class WKey, class WValue>
struct Push_w : Push_t<TList, typename WKey::type, typename WValue::type> {};

template<class TList, class WKey, class WValue>
using Push_u = typename Push_w<TList, WKey, WValue>::type;
//--------------------------------------------------------------------------------
// Set
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class Key, class Value, bool isCorrect = isList<TList>>
struct SetImpl {
  static_assert(isList<TList>,
                "The first argument of EraseAll MUST be a map of types!");
};
template<class TList, class Key, class Value>
struct SetImpl<TList, Key, Value, true> {
  template<class List1, class Key1, class Value1>
  struct SetExisting_t {
    static constexpr int ind = TL::IndexOfFirst<Keys<List1>, Key1>;
    using Head = TL::Head<List1, ind>;
    using Tail = TL::PopFront<List1, ind + 1>;

    using Pair0 = TL::List<Key1, Value1>;
    using Pair1 = TL::ConvertLike<Pair0, List1>;
    using Middle = TL::ConvertLike<TL::List<Pair1>, List1>;
    using type = TL::Merge<Head, Middle, Tail>;
  };
  using type = IfElse_u<Contains<TList, Key>, SetExisting_t<TList, Key, Value>,
                        Append_t<TList, Key, Value>>;
};
} // namespace detail

template<class TList, class Key, class Value>
struct Set_t : detail::SetImpl<TList, Key, Value> {};

template<class TList, class Key, class Value>
using Set = typename Set_t<TList, Key, Value>::type;

template<class WList, class WKey, class WValue>
struct Set_w
    : Set_t<typename WList::type, typename WKey::type, typename WValue::type> {
};

template<class WList, class WKey, class WValue>
using Set_u = typename Set_w<WList, WKey, WValue>::type;
//--------------------------------------------------------------------------------
// Slice
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, class KList,
         bool isCorrect = (isList<TList> && TL::isList<KList>)>
struct SliceImpl {
  static_assert(isList<TList>,
                "The first argument of EraseAll MUST be a map of types!");
  static_assert(TL::isList<KList>,
                "The second argument of EraseAll MUST be a type list!");
};

template<class TList, class KList>
struct SliceImpl<TList, KList, true> {
  using TKList = TL::ConvertLike<KList, TList>;
  template<class Key>
  struct ExtractExisting {
    static constexpr int ind = TL::IndexOfFirst<Keys<TList>, Key>;
    using type = TL::Slice<TList, EL::List<int, ind>>;
  };
  template<class Key>
  struct Extract_t {
    using type = IfElse_u<Contains<TList, Key>, ExtractExisting<Key>,
                          TL::EmptyLike_t<TList>>;
  };
  template<class Key>
  using Extract = typename Extract_t<Key>::type;
  using type = TL::Merge<TL::Map<Extract, TKList>>;
};
} // namespace detail

template<class TList, class KList>
struct Slice_t : detail::SliceImpl<TList, KList> {};

template<class TList, class KList>
using Slice = typename Slice_t<TList, KList>::type;

template<class WList, class WKList>
struct Slice_w : Slice_t<typename WList::type, typename WKList::type> {};

template<class WList, class WKList>
using Slice_u = typename Slice_w<WList, WKList>::type;
//
using List1 = TL::List<int, char, double>;

using Array0 = TL::List<TL::List<int, double>, TL::List<char, short>>;
using Array1 = EmptyLike<Array0>;
void test() {
  std::cout << "isMappingList = " << isList<TL::List<>> << '\n';
  std::cout << "areSame2Lists = " << areSame2Lists<Array0, Array1> << '\n';
  std::cout << "areSameLists = " << areSameLists<Array0, Array1> << '\n';

  using Array2 = Erase<Array0, char>;
  using Array3 = Set<Array0, unsigned int, char>;

  using Array4 = Slice<Array3, TL::List<int, float, char>>;

  using EList = EL::List<int, 4, 1, 3, 6, 3, 4>;
  using EList1 = EL::SortT<Logic::isGreater_t, EList>;
  std::cout << "EList1:\n" << EList1{} << '\n';
  using List2 = TL::List<int, char, short, double, float, void, void*>;
  using List3 = TL::EraseAt<List2, EL::List<int, 0, 5, 5, 0, 3, 6, 10>>;
  using AList1 = AL::List<0, 1, 2, 3, 4, 5>;
  using AList2 = AL::EraseAt<AList1, EL::List<int, 0, 5, 3, 10>>;
  std::cout << "AList2\n" << AList2{} << '\n';
  // TD<List3> z;

  // TD<Array2> z;
  // TD<At<Array0, unsigned int>> z;
}
}; // namespace TypeMap

int main() {
  GeneralTest::test();
  MapTest::test();
  TypeTest::test();
  DiffTest::test();
  LoopTest::test();
  AnyListTest::test();
  AnyListTest2::test();
  AnyListTest3::test();
  String::test();
  FindFix::test();
  Macro::test();
  ValuesChecks1::test();
  Signature::test();
  ALIfAllExistsNone::test();
  Graph::test();
  ArgDispatch2::test();
  Cascade::test();
  SliceTest::test();
  TypeMap::test();
  return 0;
}
