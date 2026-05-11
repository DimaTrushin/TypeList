#include <cstdint>
#include <functional>
#include <iostream>
#include <string_view>

#include "Lists/ListToStream.h"
#include "Lists/Lists.h"
#include "Lists/Loop.h"
#include "Lists/Print.h"
#include "Lists/StringLiteral.h"

namespace NSLibrary {

namespace TL {
using namespace ext::TL;
using F = std::function<void()>;
} // namespace TL

namespace EL {
using namespace ext::EL;
//--------------------------------------------------------------------------------
// TypeOf
//--------------------------------------------------------------------------------

template<class TList>
using TypeOf_t = ext::EL::detail::TypeOfImpl<TList>;

} // namespace EL

namespace AL {
using namespace ext::AL;

//--------------------------------------------------------------------------------
// Find  /// This is not a good thing
//--------------------------------------------------------------------------------

//--------------------------------------------------------------------------------
// Sort  /// This is not a good thing
//--------------------------------------------------------------------------------

} // namespace AL

namespace Loop {
using namespace ext::Loop;
} // namespace Loop

} // namespace NSLibrary

namespace experiments {
//--------------------------------------------------------------------------------
// Wrappers
//--------------------------------------------------------------------------------

template<class T>
struct Type_t {
  using type = T;
};

template<class T, T x>
struct Value_t {
  using value_type = T;
  static constexpr T value = x;
};

template<char x>
struct Char_t : Value_t<char, x> {};

template<bool x>
struct Bool_t : Value_t<bool, x> {};

template<int x>
struct Int_t : Value_t<int, x> {};

template<unsigned int x>
struct UInt_t : Value_t<unsigned int, x> {};

template<float x>
struct Float_t : Value_t<float, x> {};

template<double x>
struct Double_t : Value_t<double, x> {};
//--------------------------------------------------------------------------------
// Checks
//--------------------------------------------------------------------------------

template<class T>
struct isValue_t;

template<class T>
struct isType_t;

template<class T>
struct isVorT_t;
//--------------------------------------------------------------------------------
// TypeOf
//--------------------------------------------------------------------------------

namespace detail {

// checks
template<class T>
struct TypeOf_t;
} // namespace detail

template<class T>
struct TypeOf_t;
//--------------------------------------------------------------------------------
// Extraction
//--------------------------------------------------------------------------------

namespace detail {

// checks
template<class T>
struct value_t;

// checks
template<class T>
struct type_t;
} // namespace detail

template<class T>
constexpr T::value_type value = T::value;

template<class T>
using type = typename T::type;
//--------------------------------------------------------------------------------
// Logic
//--------------------------------------------------------------------------------

namespace detail {

// checks
template<class T>
struct isBool_t;
} // namespace detail

template<class... Ts>
struct And_t;

template<class... Ts>
struct Or_t;

template<class... Ts>
struct Not_t;

template<class... Ts>
struct Imply_t;
//--------------------------------------------------------------------------------
// Comparison
//--------------------------------------------------------------------------------

template<class T, class U>
struct isEqual_t;

template<class T, class U>
struct isLess_t;

template<class T, class U>
struct isNotLess_t;

template<class T, class U>
struct isGreater_t;

template<class T, class U>
struct isNotGreater_t;
} // namespace experiments

namespace ExpTest {
namespace exp = experiments;

template<class T>
struct ClearT : std::remove_cv<T> {};

template<class T>
using Clear = typename ClearT<T>::type;

template<class T>
struct ForgetT {
  using type = void;
};

template<class T>
using Forget = ForgetT<T>::type;

template<class T>
constexpr bool isBool = std::is_same_v<Clear<T>, bool>;

template<auto V>
constexpr bool hasTypeBool = isBool<decltype(V)>;

template<class T, class U>
constexpr bool isOfType = std::is_same_v<Clear<T>, Clear<U>>;

template<auto V, class U>
constexpr bool hasTypeOf = isOfType<decltype(V), U>;

template<class T, class Flag = exp::Bool_t<true>>
struct hasBoolValueT : std::false_type {};

template<class T>
struct hasBoolValueT<T, exp::Bool_t<hasTypeBool<T::value>>> : std::true_type {};

template<class T>
constexpr bool hasBoolValue = hasBoolValueT<T>::value;

template<class T, class Flag = exp::Bool_t<true>>
struct hasValueT : exp::Bool_t<false> {};

template<class T>
struct hasValueT<T, exp::Bool_t<(T::value, true)>> : exp::Bool_t<true> {};

template<class T>
constexpr bool hasValue = hasValueT<T>::value;

template<class T, class U>
struct areSame2T : std::is_same<std::remove_cv<T>, std::remove_cv<U>> {};

template<class T, class U>
constexpr bool areSame2 = areSame2T<T, U>::value;

template<class T, class U, class Flag = exp::Bool_t<true>>
struct hasValueOfTypeT : std::false_type {};

template<class T, class U>
struct hasValueOfTypeT<T, U, exp::Bool_t<hasTypeOf<T::value, U>>>
    : std::true_type {};

template<class T, class U>
constexpr bool hasValueOfType = hasValueOfTypeT<T, U>::value;

template<class T, class Flag = void>
struct hasTypeT : std::false_type {};

template<class T>
struct hasTypeT<T, Forget<typename T::type>> : std::true_type {};

template<class T>
constexpr bool hasType = hasTypeT<T>::value;

template<class T, class Flag = void>
struct hasValueTypeT : std::false_type {};

template<class T>
struct hasValueTypeT<T, Forget<typename T::value_type>> : std::true_type {};

template<class T>
constexpr bool hasValueType = hasValueTypeT<T>::value;

template<class T>
struct isValue_t : std::false_type {};

template<template<class U, U> class V, class T, T x>
struct isValue_t<V<T, x>> : std::true_type {};

template<template<auto> class V, auto x>
struct isValue_t<V<x>> : std::true_type {};

template<auto V>
struct A {};

void f(auto x) {
  TD<decltype(x)> y;
}

template<class T>
void g(T x) {
  TD<decltype(x)> y;
}

template<auto V, class T = decltype(V)>
struct B {
  TD<T> x;
};

struct C {};
// void h(C&& c) {
//   g(std::move(c));
// }

void test() {

  // h(C());
  A<true> x;
  // f(1);
  const int z = 1;
  C c;
  // g(std::move(c));
  // B<1> y;
  using Value0 = exp::Value_t<bool, true>;
  std::cout
      << "check = "
      << std::is_same_v<Value0::value_type, decltype(Value0::value)> << '\n';
  std::cout << "check = " << hasTypeBool<Value0::value> << '\n';
  std::cout << "check = " << isBool<decltype(Value0::value)> << '\n';

  std::cout << "check = " << hasValueType<Value0> << '\n';
  std::cout << "check = " << hasValueOfType<Value0, Value0::value_type> << '\n';

  // using Value1 = exp::Bool_t<true>;
  // using Value2 = exp::Int_t<1>;
  // using Type1 = exp::Type_t<bool>;
  // std::cout << "isValue_t = " << isValue_t<Value1>::value << '\n';
  // std::cout << "isValue_t = " << isValue_t<exp::Value_t<int, 1>>::value <<
  // '\n'; std::cout << "hasBoolValue = " << hasBoolValue<Value1> << '\n';
  // std::cout << "hasType = " << hasType<Type1> << '\n';
  // std::cout << "hasValue = " << hasValue<Type1> << '\n';
  // std::cout << "hasValueOfType = "
  //           << hasValueOfType<exp::Value_t<const int, 1>, const int> << '\n';
  // std::cout << "hasValueType = " << hasValueType<Value1> << '\n';
}
} // namespace ExpTest

namespace ext0 = NSLibrary::EL;
namespace ext1 = NSLibrary::TL;
namespace ext2 = NSLibrary::Loop;
namespace ext3 = NSLibrary::AL;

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
  using List14 = ext0::Slice<List<int, 1, 2, 3, 4, 5>, 2, 2>;
  std::cout << "isEC = " << ext0::isList<List14> << '\n';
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
  using List21 = ext0::Slice<List16, 1, 1>;
  std::cout << "List21.size = " << ext0::Size<List21> << '\n';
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
  using List14 = ext3::Slice<List<1, 2, 3, 4, 5>, 2, 2>;
  std::cout << "isEC = " << ext3::isList<List14> << '\n';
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

namespace MetaTest {
namespace exp = experiments;
using namespace ext;

template<class T, T value>
constexpr exp::Value_t<T, value> Value{};

template<auto x>
struct Type_t {
  using type = std::remove_cv_t<decltype(x)>;
};

template<auto x>
using Type = typename Type_t<x>::type;

template<class T, T value>
std::ostream& operator<<(std::ostream& out, exp::Value_t<T, value> x) {
  out << value;
  return out;
}

template<auto x>
struct TypeOf_t {};

void test() {
  std::cout << "MetaTest\n";
  std::cout << Value<int, 2> << '\n';
  std::cout << "123" << '\n';
  // TD<Type<Value<int, 1>>> x;
}
} // namespace MetaTest

namespace ALTest {
using namespace ext;

struct A {
  void f(const int x) const {
    std::cout << "a.f(" << x << ") const\n";
  }
  void f(const int x) {
    std::cout << "a.f(" << x << ")\n";
  }
  void f(int x, int y) const {
    std::cout << "f(" << x << ", " << y << ") const\n";
  }
  void g(char c, int x) {
    std::cout << "a.g(" << c << ", " << x << ")\n";
  }
};

struct B {
  void f(int x) {
    std::cout << "b.f(" << x << ")\n";
  }
  void f(int x, int y) const {
    std::cout << "f(" << x << ", " << y << ") const\n";
  }
  void g(char c, int x) {
    std::cout << "b.g(" << c << ", " << x << ")\n";
  }
  void g(char c, int x) const {
    std::cout << "b.g(" << c << ", " << x << ") const\n";
  }
};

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

template<class signature, class T>
struct D {
  template<class U>
  static constexpr bool check(sig_m<U, signature> f) {
    return false;
  }
  static constexpr bool check(sig_cm<T, signature> f) {
    return true;
  }
};

template<class signature>
struct Sig {
  template<class U>
  static constexpr auto Of(sig_cm<U, signature> f) {
    return static_cast<sig_cm<U, signature>>(f);
  }
  template<class U>
  static constexpr auto Of(sig_m<U, signature> f) {
    return static_cast<sig_m<U, signature>>(f);
  }
};

template<class T, class signature>
struct Sig2 {

  template<sig_m<T, signature> f, sig_cm<T, signature> g>
  struct HasBoth_t : std::true_type {};

  template<sig_m<T, signature> f, sig_cm<T, signature> g>
  static constexpr bool HasBoth = HasBoth_t<f, g>::value;

  template<sig_cm<T, signature> f>
  struct HasConst_t : std::true_type {};

  template<sig_cm<T, signature> f>
  static constexpr bool HasConst = HasConst_t<f>::value;

  template<sig_m<T, signature> f>
  struct HasNonConst_t : std::true_type {};

  template<sig_m<T, signature> f>
  static constexpr bool HasNonConst = HasNonConst_t<f>::value;

  template<bool flag, auto f>
  struct Check : std::false_type {};

  template<sig_cm<T, signature> f>
  struct Check<true, f> : std::false_type {};

  template<sig_m<T, signature> f>
  struct Check<true, f> : std::true_type {};
};

void function() {

  // std::cout << "has both = "
  //           << Sig2<A, void(int)>::HasBoth<&A::f, &A::f> << '\n';
  // std::cout << Sig2<A, void(int)>::Check<true, &A::f>::value << '\n';
}

template<class signature>
struct SigC {
  template<class U>
  static constexpr auto Of(sig_cm<U, signature> f) {
    return static_cast<sig_cm<U, signature>>(f);
  }
};

template<class T, class signature>
struct E {

  template<class U, U f>
  struct Check : std::false_type {};

  template<sig_cm<T, signature> f>
  struct Check<sig_cm<T, signature>, f> : std::true_type {};

  template<class U, U f>
  static constexpr bool value = Check<U, f>::value;
};

// Надо понять про auto this как работает.

template<class T, class signature>
struct Sig1 {
  static constexpr auto Of(sig_cm<T, signature> f) {
    return static_cast<sig_cm<T, signature>>(f);
  }
  template<class U>
  static constexpr auto Of(sig_m<U, signature> f) {
    return static_cast<sig_m<U, signature>>(f);
  }
};

template<class T>
using Functions = AL::List<Sig1<T, void(int)>::Of(&T::f),
                           Sig1<T, void(char, int)>::Of(&T::g)>;

template<class signature>
struct Z {
  template<class U>
  static void f(signature U::*x) {
    std::cout << "f(U::*)\n";
  }
};

void test() {
  Z<void(int)>::f(&A::f);
  function();
  std::cout << "ALTest\n";
  A a;
  a.f(1);
  a.g('x', 2);
  std::cout << "templates A\n";
  ((a).*(AL::At<Functions<A>, 0>))(1);
  ((a).*(AL::At<Functions<A>, 1>))('a', 3);
  std::cout << "templates B\n";
  B b;
  ((b).*(AL::At<Functions<B>, 0>))(1);
  ((b).*(AL::At<Functions<B>, 1>))('a', 3);

  // Print<std::remove_cv_t<AL::TypeAt<Functions<A>, 0>>>;
  // Print<sig_cm<A, void(const int&)>>;
  // Print<ClassOf<A::g>>;
  // Print<FuncAndSig_t<void(int), A::f>>;
  // std::cout << "check = " << D<void(int)>::check(&B::f) << '\n';
  // SigC<void(int)>::Of(&B::f);
  std::cout << "check = " << D<void(int), A>::check(&A::f) << '\n';
}
} // namespace ALTest

namespace Change1 {
using namespace ext;

template<auto x>
struct Cout {
  void operator()() const {
    std::cout << "x = " << x << '\n';
  }
};

void test() {
  std::cout << "Change1\n";
  using List0 = EL::List<int>;
  using List1 = EL::List<int, 1, 2, 3>;

  std::cout << "List1\n";
  Loop::ForEach<List1>::Do<Cout>();
}
} // namespace Change1

namespace Overload {

using ALTest::sig_cm;
using ALTest::sig_m;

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

namespace StaticConst {

using namespace ext;
using namespace ext::Values;

template<bool condition, class T1, class T2>
struct IfElseImpl {
  using type = T2;
};

template<class T1, class T2>
struct IfElseImpl<true, T1, T2> {
  using type = T1;
};

template<bool condition, class T1, class T2>
struct IfElse_w : IfElseImpl<condition, T1, T2> {};

template<bool condition, class T1, class T2>
using IfElse_u = typename IfElse_w<condition, T1, T2>::type;

template<bool condition, class T1, class T2>
struct IfElse_t : IfElse_w<condition, Type_t<T1>, Type_t<T2>>::type {};

template<bool condition, class T1, class T2>
using IfElse = typename IfElse_t<condition, T1, T2>::type;

using List1 = EL::List<int, 1, 2, 3>;
using T1 =
    Logic::IfElse_u<EL::isList<List1>, EL::TypeOf_t<List1>, Type_t<double>>;
using T2 =
    Logic::IfElse_u<EL::isList<float>, EL::TypeOf_t<float>, Type_t<double>>;

using T3 = Logic::And_w<Bool_t<true>>;

using List2 = EL::PopFront<List1>;
constexpr bool flag =
    Logic::Imply_u<EL::isList_t<List2>,
                   Logic::isLess_w<EL::Front_t<List2>, Values::Int_t<2>>>;

constexpr bool flag1 = EL::isList<int>;

// using T4 = Logic::detail::AndImpl<void, Bool_t<true>>;
// TD<T4::value> x;

void test() {
  using List0 = EL::MakeList_u<Int_t<0>, Int_t<3>>;
  // TD<List0> x;
  // Print<List0>;

  using List1 = EL::List<int, 2, 1, 5, 1, 2, 1, 5>;
  std::cout << "flag = " << flag << '\n';
  auto x = int_v<1> + (int_v<2> << int_v<2>);
  std::cout << x() << '\n';
  int y = int_v<1>() + 2; // int_v<1> -> 1
  std::cout << y << '\n';
  std::cout << "ind = " << EL::IndexOfFirst<List1, 3> << '\n';
  using Inds = EL::IndicesOf<List1, 1>;
  using List2 = EL::EraseFirst<List1, 1>;
  using List3 = EL::NoDuplicates<List1>;
  using List4 = EL::ReplaceFirst<List1, 4, 3>;
  using List5 = EL::SortF<[](int x, int y) { return x < y; }, List1>;
  using List6 = EL::Reverse<List1>;

  using TList1 = TL::List<int, double, int, char, const int, int&>;
  using TList2 = TL::IndicesOf<TList1, int>;

  using Power0 = EL::PowerSet<List0>;
  using List7 = EL::Split<EL::List<int>>;
  using Pairs0 = EL::SymPairSet<List0>;
  using TList3 = TL::List<int, char>;
  using Power1 = TL::SymPairSet<TList3>;
  using Head0 = EL::Tail<List0, 3>;
  // Print<Head0>;

  // Print<TList2>;
  // Print<List2>;
  // Print<Inds>;
}
} // namespace StaticConst

namespace Conversion {

using namespace ext;

using Values::Bool_t;
using Values::Char_t;
using Values::Double_t;
using Values::Float_t;
using Values::Int_t;

using TList0 = TL::List<Bool_t<true>, Char_t<'x'>, Int_t<1>>;
using AList0 = AL::FromTList<TList0, AL::List>;
using EList0 = EL::List<int, 1, 2, 3>;
using AList1 = AL::FromEList<EList0, AL::List>;
using TList1 = TL::List<Int_t<1>, Int_t<0>, Int_t<2>>;
using EList1 = EL::FromTList0<TList1, EL::List>;

using TList2 = TL::FromEList<EList1, TL::List>;
using TList3 = TL::FromAList<AList1, TL::List>;
// Print<TList3>;

using EList2 = EL::FromAList0<AList1, EL::List>;
using EList3 = EL::FromTList0<TList1, EL::List>;
using EList4 = EL::FromAList<AList1, EL::List, int>;
using EList5 = EL::FromTList<TList1, EL::List, int>;
using EList6 = EL::FromAList<AL::List<>, EL::List, int>;
using EList7 = EL::FromTList<TL::List<>, EL::List, int>;
// Print<EList7>;

void test() {
}
} // namespace Conversion

namespace Arguments {

using namespace ext;

template<int x>
struct From {};

template<int x>
struct To {};

template<int x>
struct Step {};

template<int from, int to, int step>
struct ForLoopImpl {
  using type = EL::List<int, from, to, step>;
};

template<class T, template<int> class U>
struct isOfKind_t : Logic::Bool_t<false> {};

template<int x, template<int> class U>
struct isOfKind_t<U<x>, U> : Logic::Bool_t<true> {};

template<class T>
struct ValueOf_t {};

template<int x, template<int> class F>
struct ValueOf_t<F<x>> {
  static constexpr int value = x;
};

template<class T>
constexpr int ValueOf = ValueOf_t<T>::value;

template<class List, template<class> class isArg, class Val>
struct Find_t {
  using SList = TL::Filter<isArg, List>;
  using type =
      Logic::IfElse_u<TL::isEmpty<SList>, TL::Type_t<Val>, TL::Front_t<SList>>;
};

template<class List, template<class> class isArg, class Val>
using Find = typename Find_t<List, isArg, Val>::type;

template<class List, class isArg, class Val>
struct FindC_t {
  using SList = TL::Filter<isArg::template type, List>;
  using type =
      Logic::IfElse_u<TL::isEmpty<SList>, TL::Type_t<Val>, TL::Front_t<SList>>;
};

template<class List, class isArg, class Val>
using FindC = typename FindC_t<List, isArg, Val>::type;

template<class PList, class DList>
struct Finder {};

struct isFromC {
  template<class T>
  using type = isOfKind_t<T, From>;
};

struct isToC {
  template<class T>
  using type = isOfKind_t<T, To>;
};

struct isStepC {
  template<class T>
  using type = isOfKind_t<T, Step>;
};

template<class TList, class RList>
struct Substitute_t {};

template<template<class...> class TList, class... Ts, class RList>
struct Substitute_t<TList<Ts...>, RList> {
  using type = typename RList::template type<Ts::value...>::type;
};

template<class TList, class RList>
using Substitute = typename Substitute_t<TList, RList>::type;

template<class... Ts>
struct ForLoop_t {
private:
  using ArgList = TL::List<Ts...>;
  using ListPred = TL::List<isFromC, isToC, isStepC>;
  using ListDef = TL::List<From<0>, To<0>, Step<1>>;
  using ListPredDef = TL::Zip<ListPred, ListDef>;

  template<class T, class AList>
  struct Choose_t {
    template<class TPair>
    using PredOf = TL::At<TPair, 0>;

    template<class TPair>
    using DefOf = TL::At<TPair, 1>;

    using type = ValueOf_t<FindC<AList, PredOf<T>, DefOf<T>>>;
  };

  template<class T>
  using Choose = typename Choose_t<T, ArgList>::type;

  using FinalArgList = TL::Map<Choose, ListPredDef>;

  struct LoopImpl {
    template<int from, int to, int step>
    using type = ForLoopImpl<from, to, step>;
  };

public:
  using type = Substitute<FinalArgList, LoopImpl>;
};

template<class... Ts>
using ForLoop = typename ForLoop_t<Ts...>::type;

void test() {

  using Result = ForLoop<To<10>>;
  // Print<Result>;
}
} // namespace Arguments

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

namespace Lists {

using namespace ext;
using Values::StringLiteral;

template<StringLiteral str>
struct A {};

void test() {
  StringLiteral str = "123";
  std::cout << str.view() << '\n';
  std::string str1{str.view()};
  std::cout << str1 << '\n';
}

} // namespace Lists

namespace ArgDispatch {

using namespace ext;
using namespace Logic;

template<class F>
struct ArgList_t;

template<class R, class... Args>
struct ArgList_t<R (*)(Args...)> {
  using type = TL::List<Args...>;
};

template<class F>
using ArgList = typename ArgList_t<F>::type;

template<class TList>
struct Call_impl {};

template<template<class U, U...> class TList, int... Es>
struct Call_impl<TList<int, Es...>> {
  template<class F, class T>
  static void exec(F f, T&& data) {
    f(std::get<Es>(std::forward<T>(data))...);
  }
};

template<class... Ts>
struct D {
  using DList = TL::List<Ts...>;
  template<class T>
  struct IndexOf : TL::IndexOfFirst_t<DList, T> {};

  template<class F>
  void call(F f) {
    using Args = ArgList<F>;
    using IndList = TL::Map<IndexOf, Args>;
    using IndList1 = EL::FromTList<IndList, EL::List, int>;
    std::cout << "indices = " << IndList1{} << '\n';
    Call_impl<IndList1>::exec(f, data);
  }

  std::tuple<Ts...> data;
};

void f(int x, char y) {
  std::cout << "f(" << x << ", " << y << ");\n";
}
void g(int x, int y) {
  std::cout << "g(" << x << ", " << y << ");\n";
}
void h(float x, double y) {
  std::cout << "h(" << x << ", " << y << ");\n";
}

// Need to add

void test() {

  D<int, double, char, float> d{std::make_tuple(1, 2., 'c', 3.f)};
  d.call(f);
  d.call(g);
  d.call(h);
}
} // namespace ArgDispatch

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

namespace Aliases {

using namespace ext;

using Float1 = Alias<float, struct master>;
using Float2 = Alias<float, struct slave>;
template<size_t N>
using String = Alias<Values::StringLiteral<N>, struct master>;

void test() {
  // does not work because of the static_assert
  // String str = String{Values::StringLiteral("123")};
}
} // namespace Aliases

namespace ValuesChecks {
using namespace ext;

struct A {};

struct B {
  using type = void;
};

struct C {
  static constexpr int value = 1;
};

struct D {
  using value_type = int;
  static constexpr value_type value = 1;
};

void test() {
  static constexpr int v = 1;
  std::cout << "isOfType = " << Values::isOfType<v, int> << '\n';
  std::cout << "isOfType = " << Values::isOfType<v, unsigned int> << '\n';
  std::cout << "hasValue = " << Values::hasValue<A> << '\n';
  std::cout << "hasValue = " << Values::hasValue<C> << '\n';
  std::cout << "hasValueOfType = " << Values::hasValueOfType<C, int> << '\n';
  std::cout << "hasValueOfType = "
            << Values::hasValueOfType<C, const int> << '\n';
  std::cout << "hasValueOfType = " << Values::hasValueOfType<C, short> << '\n';
  std::cout << "hasType = " << Values::hasType<A> << '\n';
  std::cout << "hasType = " << Values::hasType<B> << '\n';
  std::cout << "isValue = " << Values::isValue<C> << '\n';
  std::cout << "isValue = " << Values::isValue<D> << '\n';
  std::cout << "isInt = " << Values::isInt<D> << '\n';
  std::cout << "isUInt = " << Values::isUInt<D> << '\n';
}
} // namespace ValuesChecks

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

namespace v1 {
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
} // namespace v1

namespace v2 {
template<class signature>
struct Sig {};

template<class R, class... Args>
struct Sig<R(Args...) const> {
  using signature = R(Args...) const;
  template<class T>
  using free_signature = R(const T*, Args...);

  template<class T>
  constexpr signature T::*operator()(signature T::*f) const noexcept {
    return static_cast<signature T::*>(f);
  }
};

template<class R, class... Args>
struct Sig<R(Args...)> {
  using signature = R(Args...);
  using const_signature = R(Args...) const;
  template<class T>
  using free_signature = R(T*, Args...);
  template<class T>
  using free_const_signature = R(const T*, Args...);

  template<class T>
  constexpr const_signature T::*operator()(const_signature T::*f) const
      volatile noexcept {
    return static_cast<const_signature T::*>(f);
  }

  template<class T>
  constexpr signature T::*operator()(signature T::*f) const noexcept {
    return static_cast<signature T::*>(f);
  }
};

template<class R, class Arg1, class... Args>
struct Sig<R(Arg1, Args...)> {
  using signature = R(Args...);
  using const_signature = R(Args...) const;
  using free_signature = R(Arg1*, Args...);
  using free_const_signature = R(const Arg1*, Args...);

  template<class T>
  constexpr const_signature T::*operator()(const_signature T::*f) const
      volatile noexcept {
    return static_cast<const_signature T::*>(f);
  }

  template<class T>
  constexpr signature T::*operator()(signature T::*f) const noexcept {
    return static_cast<signature T::*>(f);
  }

  constexpr free_const_signature* operator()(free_const_signature* f) const
      volatile noexcept {
    return static_cast<free_const_signature*>(f);
  }

  constexpr free_signature* operator()(free_signature* f) const noexcept {
    return static_cast<free_signature*>(f);
  }
};

template<class R, class Arg1, class... Args>
struct Sig<R(Arg1, Args...) const> {
  using const_signature = R(Args...) const;
  using free_const_signature = R(const Arg1*, Args...);

  template<class T>
  constexpr const_signature T::*
  operator()(const_signature T::*f) const noexcept {
    return static_cast<const_signature T::*>(f);
  }
  constexpr free_const_signature*
  operator()(free_const_signature* f) const noexcept {
    return static_cast<free_const_signature*>(f);
  }
};

} // namespace v2

inline namespace v3 {
template<class signature>
struct Sig {};

template<class R, class... Args>
struct Sig<R(Args...) const> {
  using consnt_signature = R(Args...) const;

  template<class T>
  constexpr consnt_signature T::*
  operator()(consnt_signature T::*f) const noexcept {
    return static_cast<consnt_signature T::*>(f);
  }
};

template<class R, class... Args>
struct Sig<R(Args...)> {
  using signature = R(Args...);
  using const_signature = R(Args...) const;

  template<class T>
  constexpr const_signature T::*operator()(const_signature T::*f) const
      volatile noexcept {
    return static_cast<const_signature T::*>(f);
  }

  template<class T>
  constexpr signature T::*operator()(signature T::*f) const noexcept {
    return static_cast<signature T::*>(f);
  }
};

template<class R, class Arg1, class... Args>
struct Sig<R(const Arg1*, Args...)> {
  using const_signature = R(const Arg1*, Args...) const;
  using free_const_signature = R(const Arg1*, Args...);

  template<class T>
  constexpr const_signature T::*
  operator()(const_signature T::*f) const noexcept {
    return static_cast<const_signature T::*>(f);
  }

  constexpr free_const_signature* operator()(free_const_signature* f) const
      volatile noexcept {
    return static_cast<free_const_signature*>(f);
  }
};

template<class R, class Arg1, class... Args>
struct Sig<R(Arg1*, Args...)> {
  using signature = R(Arg1*, Args...);
  using const_signature = R(Arg1*, Args...) const;

  using free_signature = R(Arg1*, Args...);
  using free_const_signature = R(const Arg1*, Args...);

  template<class T>
  constexpr const_signature T::*operator()(const_signature T::*f) const
      volatile noexcept {
    return static_cast<const_signature T::*>(f);
  }

  template<class T>
  constexpr signature T::*operator()(signature T::*f) const noexcept {
    return static_cast<signature T::*>(f);
  }

  constexpr free_const_signature* operator()(free_const_signature* f) const
      volatile noexcept {
    return static_cast<free_const_signature*>(f);
  }

  constexpr free_signature* operator()(free_signature* f) const noexcept {
    return static_cast<free_signature*>(f);
  }
};

template<class R, class Arg1, class... Args>
struct Sig<R(const Arg1&, Args...)> {
  using const_signature = R(const Arg1&, Args...) const;
  using free_const_signature = R(const Arg1&, Args...);

  template<class T>
  constexpr const_signature T::*
  operator()(const_signature T::*f) const noexcept {
    return static_cast<const_signature T::*>(f);
  }

  constexpr free_const_signature* operator()(free_const_signature* f) const
      volatile noexcept {
    return static_cast<free_const_signature*>(f);
  }
};

template<class R, class Arg1, class... Args>
struct Sig<R(Arg1&, Args...)> {
  using signature = R(Arg1&, Args...);
  using const_signature = R(Arg1&, Args...) const;

  using free_signature = R(Arg1&, Args...);
  using free_const_signature = R(const Arg1&, Args...);

  template<class T>
  constexpr const_signature T::*operator()(const_signature T::*f) const
      volatile noexcept {
    return static_cast<const_signature T::*>(f);
  }

  template<class T>
  constexpr signature T::*operator()(signature T::*f) const noexcept {
    return static_cast<signature T::*>(f);
  }

  constexpr free_const_signature* operator()(free_const_signature* f) const
      volatile noexcept {
    return static_cast<free_const_signature*>(f);
  }

  constexpr free_signature* operator()(free_signature* f) const noexcept {
    return static_cast<free_signature*>(f);
  }
};

template<class R, class Arg1, class... Args>
struct Sig<R(Arg1&&, Args...)> {
  using signature = R(Arg1&&, Args...);
  using free_signature = R(Arg1&&, Args...);

  template<class T>
  constexpr signature T::*operator()(signature T::*f) const noexcept {
    return static_cast<signature T::*>(f);
  }

  constexpr free_signature* operator()(free_signature* f) const noexcept {
    return static_cast<free_signature*>(f);
  }
};

template<class F>
struct CasterImpl {};

template<class T, class R, class... Args>
struct CasterImpl<R (T::*)(Args...) const> {
  static constexpr const T* cast(const void* This) {
    return static_cast<const T*>(This);
  }
};

template<class T, class R, class... Args>
struct CasterImpl<R (T::*)(Args...)> {
  static constexpr T* cast(void* This) {
    return static_cast<T*>(This);
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(const Arg1*, Args...)> {
  static constexpr const Arg1* cast(const void* This) {
    return static_cast<const Arg1*>(This);
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(Arg1*, Args...)> {
  static constexpr Arg1* cast(void* This) {
    return static_cast<Arg1*>(This);
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(const Arg1&, Args...)> {
  static constexpr const Arg1& cast(const void* This) {
    return static_cast<const Arg1&>(*static_cast<const Arg1*>(This));
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(Arg1&, Args...)> {
  static constexpr Arg1& cast(void* This) {
    return static_cast<Arg1&>(*static_cast<Arg1*>(This));
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(Arg1&&, Args...)> {
  static constexpr Arg1&& cast(const void* This) {
    return static_cast<Arg1&&>(*static_cast<const Arg1*>(This));
  }
};

template<class F>
constexpr auto cast_this(auto* This) {
  return CasterImpl<F>::cast(This);
}

template<auto f>
constexpr auto cast_this(auto* This) {
  return CasterImpl<Values::TypeOf<f>>::cast(This);
}

template<auto f, class = Values::TypeOf<f>>
struct FunctionPtrImpl {};

template<auto f, class T, class R, class... Args>
struct FunctionPtrImpl<f, R (T::*)(Args...) const> {
  using signature = R(const void*, Args...);
  static constexpr auto value = [](const void* This, Args... args) -> R {
    return cast_this<f>(This)->f(std::forward<Args>(args)...);
  };
};

template<auto f, class T, class R, class... Args>
struct FunctionPtrImpl<f, R (T::*)(Args...)> {
  using signature = R(void*, Args...);
  static constexpr auto value = [](void* This, Args... args) -> R {
    return cast_this<f>(This)->f(std::forward<Args>(args)...);
  };
};

template<auto f, class R, class Arg1, class... Args>
struct FunctionPtrImpl<f, R (*)(const Arg1*, Args...)> {
  using signature = R(const void*, Args...);
  static constexpr auto value = [](const void* This, Args... args) -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
};

template<auto f, class R, class Arg1, class... Args>
struct FunctionPtrImpl<f, R (*)(Arg1*, Args...)> {
  using signature = R(void*, Args...);
  static constexpr auto value = [](void* This, Args... args) -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
};

template<auto f, class R, class Arg1, class... Args>
struct FunctionPtrImpl<f, R (*)(const Arg1&, Args...)> {
  using signature = R(const void*, Args...);
  static constexpr auto value = [](const void* This, Args... args) -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
};

template<auto f, class R, class Arg1, class... Args>
struct FunctionPtrImpl<f, R (*)(Arg1&, Args...)> {
  using signature = R(void*, Args...);
  static constexpr auto value = [](void* This, Args... args) -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
};

template<auto f, class R, class Arg1, class... Args>
struct FunctionPtrImpl<f, R (*)(Arg1&&, Args...)> {
  using signature = R(void*, Args...);
  static constexpr auto value = [](void* This, Args... args) -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
};

template<auto f>
constexpr auto FunctionPtr = &FunctionPtrImpl<f>::function;

template<auto f>
using FunctionSignature = typename FunctionPtrImpl<f>::signature;

template<template<auto> class F, class TList>
struct TlMapImpl {};

template<template<auto> class F, template<auto...> class TList, auto... Es>
struct TlMapImpl<F, TList<Es...>> {
  using type = TL::List<F<Es>...>;
};

template<template<auto> class F, class TList>
using TlMap = typename TlMapImpl<F, TList>::type;

} // namespace v3

template<class signature>
constexpr Sig<signature> sig = {};

template<class TList>
struct VTableImpl {};

template<class TableType, class TList>
struct Init;

template<template<auto...> class TList, auto... fs>
struct VTableImpl<TList<fs...>> {
  using List = TList<fs...>;
  using FuncList = AL::MapT<FunctionPtrImpl, List>;
  using SigList = TL::MapFromAL<Values::TypeOf, FuncList>;
  using TableType = TL::Convert<SigList, std::tuple>;
  static constexpr TableType value = Init<TableType, FuncList>::With();
};

template<class TableType, template<auto...> class TList, auto... fs>
struct Init<TableType, TList<fs...>> {
  static constexpr auto With() {
    return TableType{fs...};
  }
};

template<class TList>
constexpr auto vTable = VTableImpl<TList>::value;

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
struct D {};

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

using AList1 = AL::List<&A::f, &B::f, sig<void(int*)>(&C::f),
                        sig<void(int*) const>(&C::f)>;
using AList2 = AL::List<sig<void(int*)>(&A::f), sig<void(int*)>(&B::f),
                        sig<void(int*)>(&C::f), sig<void(int*) const>(&C::f)>;
using AList3 = AL::List<sig<void(A*, int*)>(&f), sig<void(B*, int*)>(&f),
                        sig<void(C*, int*)>(&f), sig<void(const C*, int*)>(&f)>;

using TList1 = TlMap<FunctionSignature, AList1>;
using TList2 = TlMap<FunctionSignature, AList2>;
using TList3 = TlMap<FunctionSignature, AList3>;

void func(const A*, const int, int, const int&, int&, int&&) {
}

void func1(int) {
}

template<template<auto> class F, class AList, template<class...> class TList,
         bool isCorrect = AL::isList<AList>>
struct MapFromALImpl {
  static_assert(AL::isList<AList>,
                "The second argument of MapFromAL MUST be an element list!");
};

template<template<auto> class F, template<auto...> class AList, auto... Es,
         template<class...> class TList>
struct MapFromALImpl<F, AList<Es...>, TList, true> {
  using type = TList<F<Es>...>;
};

template<template<auto> class F, class AList,
         template<class...> class TList = TL::List>
using MapFromAL = typename MapFromALImpl<F, AList, TList>::type;

void test() {
  std::function<void(int)> f = &func1;
  int x = 1;
  A a;
  B b;
  C c;
  AL::At<AList3, 2>(&c, &x);
  // TD<decltype(cast_this<AL::At<AList1, 3>>(&a))> z;
  // TD<decltype(cast_this<AL::At<AList3, 3>>(&a))> z;
  // Print<TList3>;
  static constexpr auto vtable = vTable<AList1>;
  std::get<0>(vtable)(&a, &x);
  std::get<1>(vtable)(&b, &x);
  std::get<2>(vtable)(&c, &x);
  std::get<3>(vtable)(&c, &x);
}
} // namespace Signature

int main() {
  GeneralTest::test();
  MapTest::test();
  TypeTest::test();
  DiffTest::test();
  LoopTest::test();
  AnyListTest::test();
  AnyListTest2::test();
  AnyListTest3::test();
  ExpTest::test();
  MetaTest::test();
  ALTest::test();
  Change1::test();
  Overload::test();
  StaticConst::test();
  Conversion::test();
  Arguments::test();
  String::test();
  Lists::test();
  ArgDispatch::test();
  FindFix::test();
  Aliases::test();
  ValuesChecks::test();
  Macro::test();
  ValuesChecks1::test();
  Signature::test();
  return 0;
}
