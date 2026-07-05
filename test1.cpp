#include "test1.h"

// #include "Lists/AnyPtr.h"
// #include "Lists/ArgDispatcher.h"
// #include "Lists/CascadeCall.h"
#include "Lists/ListToStream.h"
// #include "Lists/Lists.h"
#include "Lists/Loop.h"
// #include "Lists/MTList.h"
// #include "Lists/Print.h"
// #include "Lists/SMBack.h"
// #include "Lists/SMConverter.h"
// #include "Lists/Signature.h"
#include "Lists/StateMachine.h"
// #include "Lists/StringLiteral.h"
// #include "Lists/TFunction.h"
// #include "Lists/Tuple.h"

// #include <cassert>
// #include <cstdint>
// #include <iostream>
// #include <string_view>
// #include <variant>
// #include <vector>

// namespace ext0 = ext::EL;
// namespace ext1 = ext::TL;
// namespace ext2 = ext::Loop;
// namespace ext3 = ext::AL;

// namespace GeneralTest {
// template<class T, T...>
// struct List {};

// template<class T, T...>
// struct Seq {};

// void test() {
//   std::cout << "General Test\n";
//   using List1 = List<int, 1, 2>;
//   std::cout << "isEC = " << ext0::isList<List1> << '\n';
//   using List2 = List<int, 3, 4>;
//   std::cout << "areSame2 = " << ext0::areSame2Lists<List1, List2> << '\n';
//   using List3 = List<int, 5, 6>;
//   std::cout << "areSame = " << ext0::areSameLists<List1, List2, List3> << '\n';
//   using Type = ext0::TypeOf<List<int>>;
//   std::cout << "sizeof(Type) = " << sizeof(Type) << '\n';

//   using Seq1 = ext0::Convert<List3, Seq>;
//   std::cout << "isEC = " << ext0::isList<Seq1> << '\n';
//   // ext::Print<Seq1>;

//   using List4 = ext0::Append<List3, 7, 8>;
//   std::cout << "isEC = " << ext0::isList<List4> << '\n';
//   // ext::Print<List4>;
//   using List4a = ext0::PushBack<List3, 7, 8>;
//   std::cout << "isEC = " << ext0::isList<List4a> << '\n';
//   // ext::Print<List4a>;

//   using List5 = ext0::Prepend1<9, List4>;
//   std::cout << "isEC = " << ext0::isList<List5> << '\n';
//   // ext::Print<List5>;
//   using List5a = ext0::PushFront1<9, List4>;
//   std::cout << "isEC = " << ext0::isList<List5a> << '\n';
//   // ext::Print<List5a>;

//   using List6 = ext0::Prepend<List5, 0, 1>;
//   std::cout << "isEC = " << ext0::isList<List6> << '\n';
//   // ext::Print<List6>;

//   using List7 = ext0::Merge2<List1, List2>;
//   std::cout << "isEC = " << ext0::isList<List7> << '\n';
//   // ext::Print<List7>;
//   // ext::Print<List7>;

//   using List8 = ext0::Merge<List1, List2, List3>;
//   std::cout << "isEC = " << ext0::isList<List8> << '\n';
//   // ext::Print<List8>;

//   std::cout << "size(List8) = " << ext0::Size<List8> << '\n';
//   std::cout << "isEmpty(List8) = " << ext0::isEmpty<List8> << '\n';

//   std::cout << "ElementAt = " << ext0::At<List8, 5> << '\n';
//   // ext::Print<List8>;
//   constexpr int value = ext0::At<List<int, 1, 2>, 1>;
//   std::cout << "value = " << value << '\n';
//   using List9 = ext0::PopFront1<List8>;
//   std::cout << "isEC = " << ext0::isList<List9> << '\n';
//   std::cout << "front = " << ext0::Front<List9> << '\n';
//   std::cout << "back = " << ext0::Back<List9> << '\n';
//   std::cout << "At = " << ext0::At<List1, 1> << '\n';

//   using List10 = ext0::Reverse<List<int, 1, 2, 3, 4, 5>>;
//   std::cout << "isEC = " << ext0::isList<List10> << '\n';
//   // ext::Print<List10>;
//   using List11 = ext0::PopBack1<List<int, 1, 2, 3, 4, 5>>;
//   std::cout << "isEC = " << ext0::isList<List11> << '\n';
//   // ext::Print<List11>;
//   using List12 = ext0::PopFront<List<int, 1, 2, 3, 4, 5>, 3>;
//   std::cout << "isEC = " << ext0::isList<List12> << '\n';
//   // ext::Print<List12>;
//   using List13 = ext0::PopBack<List<int, 1, 2, 3, 4, 5>, 3>;
//   std::cout << "isEC = " << ext0::isList<List13> << '\n';
//   // ext::Print<List13>;
//   // ext::Print<List14>;
//   std::cout << "element = " << ext0::At<List<int, 1, 2, 3, 4, 5>, 2> << '\n';

//   using List15 = ext0::PopFront1<List<int, 1>>;
//   std::cout << "isEC = " << ext0::isList<List15> << '\n';

//   std::cout << "areSameType = " << ext0::areSameType<1, 2, 3, 4u, 5, 6> << '\n';

//   std::cout << "check = " << ext0::isNonEmptyList<List<int, 1>> << '\n';

//   using List16 = List<int, 1, 2, 3>;
//   // using List17 = ext0::Prepend<List<int, 1>, 'c', 's'>;
//   using List18 = ext0::Prepend1<1, List16>;
//   std::cout << "List18.size = " << ext0::Size<List18> << '\n';
//   // using List19 = ext0::Merge2<List<int, 1>, List18>;

//   using List20 = ext0::PopFront<List16, 2>;
//   std::cout << "List20.size = " << ext0::Size<List20> << '\n';
//   std::cout << "element = " << ext0::At<List16, 2> << '\n';
// }
// } // namespace GeneralTest

// namespace LoopTest {

// template<int i>
// struct Function {
//   void operator()(const char* name) const {
//     std::cout << name << "[" << i << "]= " << i << '\n';
//   }
// };

// template<char x>
// struct Print {
//   void operator()(const char* name) const {
//     std::cout << name << " = " << x << '\n';
//   }
// };

// template<class U>
// struct PrintT {
//   void operator()() const {
//     std::cout << "sizeof(type) = " << sizeof(U) << '\n';
//   }
// };

// void test() {
//   using ext2::From;
//   using ext2::Step;
//   using ext2::To;
//   ext2::For<From{0}, To{3}>::Do<Function>("value");

//   using List1 = ext0::List<char, 'a', 'b', 'c'>;
//   using List2 = ext1::List<int, float, char>;
//   ext2::ForEach<List1>::Do<Print>("List1");
//   ext2::ForEach<List2>::Do<PrintT>();
// }
// } // namespace LoopTest

// namespace AnyListTest {

// template<auto...>
// struct List {};

// template<int x>
// struct A {};

// void f() {
// }

// struct Apply {
//   constexpr int operator()(int x) const {
//     return x * x;
//   }
//   template<int i>
//   constexpr A<i + 1> operator()(const A<i>&) const {
//     return A<i + 1>{};
//   }
//   constexpr auto operator()(decltype(f) x) const {
//     return x;
//   }
// };

// template<class T, T U>
// struct ApplyTImpl;

// template<int x>
// struct ApplyTImpl<int, x> {
//   static constexpr int value = x * x;
// };

// template<int i, A<i> x>
// struct ApplyTImpl<A<i>, x> {
//   static constexpr A<i + 1> value = A<i + 1>{};
// };

// template<decltype(f)* x>
// struct ApplyTImpl<decltype(f)*, x> {
//   static constexpr auto value = x;
// };

// template<auto U>
// struct ApplyT {
//   static constexpr auto value = ApplyTImpl<decltype(U), U>::value;
// };

// void test() {

//   using List1 = List<2, A<0>{}, f>;
//   using List2 = ext3::MapF<Apply{}, List1>;
//   std::cout << "List2.size = " << ext3::Size<List2> << '\n';
//   using List3 = ext3::MapC<Apply, List1>;
//   std::cout << "List3.size = " << ext3::Size<List3> << '\n';
//   using List4 = ext3::MapT<ApplyT, List1>;
//   std::cout << "List4.size = " << ext3::Size<List4> << '\n';
//   // ext::Print<List4>;
// }
// } // namespace AnyListTest

// namespace AnyListTest2 {
// using namespace ext;

// template<auto...>
// struct List {};

// template<auto...>
// struct Seq {};

// struct A {
//   double x{};
// };

// void test() {
//   std::cout << "AnyListTest2\n";
//   using List1 = List<1, 'c', A{}>;
//   std::cout << "isEC = " << AL::isList<List1> << '\n';
//   using List2 = List<3, 4>;
//   std::cout << "areSame2 = " << AL::areSame2Lists<List1, List2> << '\n';
//   using List3 = List<5, 6>;
//   std::cout << "areSame = " << AL::areSameLists<List1, List2, List3> << '\n';
//   std::cout << "sizeof(Type) = " << sizeof(AL::TypeAt<List1, 2>) << '\n';

//   using Seq1 = ext3::Convert<List3, Seq>;
//   std::cout << "isEC = " << ext3::isList<Seq1> << '\n';
//   // ext::Print<Seq1>;

//   using List4 = ext3::Append<List3, 'c', nullptr>;
//   std::cout << "isEC = " << ext3::isList<List4> << '\n';
//   // ext::Print<List4>;
//   using List4a = ext3::PushBack<List3, 'a', nullptr>;
//   std::cout << "isEC = " << ext3::isList<List4a> << '\n';
//   // ext::Print<List4a>;

//   using List5 = ext3::Prepend1<'x', List4>;
//   std::cout << "isEC = " << ext3::isList<List5> << '\n';
//   // ext::Print<List5>;
//   using List5a = ext3::PushFront1<9.f, List4>;
//   std::cout << "isEC = " << ext3::isList<List5a> << '\n';
//   // ext::Print<List5a>;

//   using List6 = ext3::Prepend<List5, 0., 'z'>;
//   std::cout << "isEC = " << ext3::isList<List6> << '\n';
//   // ext::Print<List6>;

//   using List7 = ext3::Merge2<List1, List2>;
//   std::cout << "isEC = " << ext3::isList<List7> << '\n';
//   // ext::Print<List7>;

//   using List8 = ext3::Merge<List1, List2, List3>;
//   std::cout << "isEC = " << ext3::isList<List8> << '\n';
//   // ext::Print<List8>;

//   std::cout << "size(List8) = " << ext3::Size<List8> << '\n';
//   std::cout << "isEmpty(List8) = " << ext3::isEmpty<List8> << '\n';

//   std::cout << "ElementAt = " << ext3::At<List8, 5> << '\n';
//   constexpr int value = ext3::At<List<1, 2>, 1>;
//   std::cout << "value = " << value << '\n';
//   using List9 = ext3::PopFront1<List8>;
//   std::cout << "isEC = " << ext3::isList<List9> << '\n';
//   std::cout << "front = " << ext3::Front<List9> << '\n';
//   std::cout << "back = " << ext3::Back<List9> << '\n';
//   std::cout << "At = " << ext3::At<List1, 1> << '\n';

//   using List10 = ext3::Reverse<List<1, 2, 3, 4, 5>>;
//   std::cout << "isEC = " << ext3::isList<List10> << '\n';
//   // ext::Print<List10>;
//   using List11 = ext3::PopBack1<List<1, 2, 3, 4, 5>>;
//   std::cout << "isEC = " << ext3::isList<List11> << '\n';
//   // // ext::Print<List11>;
//   using List12 = ext3::PopFront<List<1, 2, 3, 4, 5>, 3>;
//   std::cout << "isEC = " << ext3::isList<List12> << '\n';
//   // // ext::Print<List12>;
//   using List13 = ext3::PopBack<List<1, 2, 3, 4, 5>, 3>;
//   std::cout << "isEC = " << ext3::isList<List13> << '\n';
//   // // ext::Print<List13>;
//   // // ext::Print<List14>;
//   std::cout << "element = " << ext3::At<List<1, 2, 3, 4, 5>, 2> << '\n';

//   using List15 = ext3::PopFront1<List<1>>;
//   std::cout << "isEC = " << ext3::isList<List15> << '\n';

//   std::cout << "areSameType = " << ext0::areSameType<1, 2, 3, 4u, 5, 6> << '\n';

//   std::cout << "check = " << ext3::isNonEmptyList<List<1>> << '\n';
// }
// } // namespace AnyListTest2

// namespace AnyListTest3 {
// template<auto...>
// struct List {};

// template<auto...>
// struct Seq {};

// struct A {
//   double x{};
// };

// struct Quad {
//   constexpr auto operator()(auto x) const {
//     return x * x;
//   }
// };

// constexpr int add(int x, int y) {
//   return x + y;
// }

// void test() {
//   std::cout << "AnyListTest3\n";
//   // struct Void {
//   //   using type = void*;
//   // };
//   // using TT = int; // List<1, 2>;
//   // using RR = ext3::IfElseExt<ext3::isList<TT>, ext3::TypeAt_t<TT, 0>, Void>;
//   // std::cout << "sizeof(RR) = " << sizeof(RR) << '\n';
//   // // ext::Print<RR>;

//   using List1 = List<1, 2, 3, 4, 5>;
//   using List2 = ext3::MapC<Quad, List1>;
//   std::cout << "List2.size = " << ext3::Size<List2> << '\n';
//   // ext::Print<List2>;
//   // using List3 = ext3::MapF<Function, List1>;
//   // std::cout << "List3.size = " << ext3::Size<List3> << '\n';
//   // // ext::Print<List3>;
//   // using List4 = ext3::MapT<F1, List1>;
//   // std::cout << "List4.size = " << ext3::Size<List4> << '\n';
//   // // ext::Print<List4>;
//   std::cout << "FoldL = " << ext3::FoldLF<add, 0, List<>> << '\n';
//   std::cout << "FoldL0 = " << ext3::FoldL0F<add, List<1, 2, 3>> << '\n';
//   std::cout << "FoldL0 = "
//             << ext3::FoldL0F<[](int x, int y) { return x * y; },
//                              List<1, 2, 3>> << '\n';
//   // std::cout << "FoldL = " << ext3::FoldLT<Op1, 0, List< 1, 2, 3>> <<
//   // '\n'; std::cout << "FoldL0 = " << ext3::FoldL0T<Op1, List< 1, 2, 3>> <<
//   // '\n'; std::cout << "FoldL = " << ext3::FoldLC<B, 0, List< 1, 2, 3>> <<
//   // '\n'; std::cout << "FoldL0 = " << ext3::FoldL0C<B, List< 1, 2, 3>> <<
//   // '\n'; using List5 = ext3::MapC<A, List< 1, 2, 3>>; std::cout <<
//   // "List5.size = " << ext3::Size<List5> << '\n';

//   using List6 = List<1, 2, 3, 1, 2, 1, 1, 4, 6>;
//   using Inds = ext3::IndicesOf<List6, 1>;
//   std::cout << "Inds.size = " << ext3::Size<Inds> << '\n';
//   std::cout << "IndexOfFirst = " << ext3::IndexOfFirst<List6, 2> << '\n';
//   std::cout << "IndexOfLast = " << ext3::IndexOfLast<List6, 2> << '\n';

//   using List7 = ext3::EraseAll<List6, 2>;
//   std::cout << "List7.size = " << ext3::Size<List7> << '\n';
//   // ext::Print<List7>;
//   using List8 = List<0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10>;
//   using List9 = List<2, 3, 6, 9>;
//   using List10 = ext3::Diff<List8, List9>;
//   std::cout << "List10.size = " << ext3::Size<List10> << '\n';
//   using List11 = ext3::NoDuplicates<List6>;
//   std::cout << "List11.size = " << ext3::Size<List11> << '\n';
//   using List12 = ext3::ReplaceAll<List6, 2, 99>;
//   std::cout << "List12.size = " << ext3::Size<List12> << '\n';
//   // ext::Print<List12>;
//   using List13 = ext3::PowerSet<List<1, 2>>;
//   std::cout << "List13.size = " << ext1::Size<List13> << '\n';
//   // ext::Print<List13>;
//   using List14 = ext3::PairSet<List<1, 2>>;
//   std::cout << "List14.size = " << ext1::Size<List14> << '\n';
//   // ext::Print<List14>;
//   using List15 = ext3::SymPairSet<List<1, 2, 3>>;
//   std::cout << "List15.size = " << ext1::Size<List15> << '\n';
//   // ext::Print<List15>;
//   // using List16 = List<1, 2, 3, 4>;
//   // std::cout << "max = " << ext3::Max<List16> << '\n';
//   // std::cout << "min = " << ext3::Min<List16> << '\n';
//   // std::cout << "sum = " << ext3::Sum<List16> << '\n';
//   // std::cout << "prod = " << ext3::Prod<List16> << '\n';

//   // using List17 = ext3::SortF<less, List6>;
//   // std::cout << "List17.size = " << ext3::Size<List17> << '\n';
//   // // ext::Print<List17>;
//   // using List18 = ext3::SortT<LessT, List6>;
//   // std::cout << "List18.size = " << ext3::Size<List18> << '\n';
//   // // ext::Print<List18>;
//   // using List19 = ext3::SortC<Less, List6>;
//   // std::cout << "List19.size = " << ext3::Size<List19> << '\n';
//   // // ext::Print<List19>;

//   using List20 = ext3::Zip<List<1, 2, 3>, List<1.f, 2.f>>;
//   std::cout << "List20.size = " << ext1::Size<List20> << '\n';
//   // ext::Print<List20>;
//   using List21 = ext3::Enum<List<'a', 'b', 'c'>>;
//   std::cout << "List21.size = " << ext1::Size<List21> << '\n';
//   // ext::Print<List21>;

//   // TO DO
//   // Does not work as intended with errors
//   // using List22 = ext3::PopBack<int>;
// }
// } // namespace AnyListTest3

// namespace Overload {

// template<class T>
// struct sig_t {};

// template<class R, class... Args>
// struct sig_t<R(Args...)> {
//   template<class T>
//   using member = R (T::*)(Args...);
//   template<class T>
//   using const_member = R (T::*)(Args...) const;
// };

// template<class T, class Sig>
// using sig_m = typename sig_t<Sig>::template member<T>;

// template<class T, class Sig>
// using sig_cm = typename sig_t<Sig>::template const_member<T>;

// template<int P>
// struct priority : priority<P + 1> {};

// template<>
// struct priority<10> {};

// // Priority 1: Const version
// template<typename Ret, typename... Args, typename Class>
// auto auto_resolve(Ret (Class::*mem)(Args...) const, priority<1>) {
//   return mem;
// }

// // Priority 2: Non-const version
// template<typename Ret, typename... Args, typename Class>
// auto auto_resolve(Ret (Class::*mem)(Args...), priority<0>) {
//   return mem;
// }

// // A const-qualified function type means the user is trying to disambiguate
// // a member function pointer.
// template<class Fun> // Fun = R(As...) const
// struct Sig {
//   template<class T>
//   constexpr Fun T::*operator()(Fun T::*t) const
//       /* nolint */ volatile noexcept {
//     return t;
//   }
//   // template<class F, class T>
//   // constexpr F T::*operator()(F T::*t) const /* nolint */ volatile noexcept {
//   //   return t;
//   // }
// };

// // // A function type with no arguments means the user is trying to disambiguate
// // // a member function pointer.
// // template <class R>
// // struct Sig<R()> : Sig<R() const> {
// //     using Fun = R();
// //     using Sig<R() const>::operator();

// //     template <class T>
// //     constexpr Fun T::* operator()(Fun T::* t) const noexcept {
// //         return t;
// //     }
// // };

// template<class R, class... As>
// struct SigImpl : Sig<R(As...) const> {
//   using Fun = R(As...);
//   using Sig<R(As...) const>::operator();

//   template<class T>
//   constexpr Fun T::*operator()(Fun T::*t) const noexcept {
//     return t;
//   }
//   // constexpr Fun* operator()(Fun* t) const noexcept {
//   //   return t;
//   // }
//   // template<class F>
//   // constexpr F* operator()(F* t) const noexcept {
//   //   return t;
//   // }
// };

// template<class R, class... As>
// struct Sig<R(As...)> : SigImpl<R, As...> {};

// template<class sign>
// inline constexpr Sig<sign> const sig = {};

// template<class signature, class T>
// struct Sig4 {

//   template<class U>
//   static constexpr auto Of(sig_cm<U, signature> f) {
//     return static_cast<sig_cm<U, signature>>(f);
//   }

//   static constexpr auto Of(sig_m<T, signature> f) {
//     return static_cast<sig_m<T, signature>>(f);
//   }
// };

// struct A {
//   void f(int) const {
//     std::cout << "A::f(int) const\n";
//   }
//   void f(int) {
//     std::cout << "A::f(int)\n";
//   }
//   void f(int, double) {
//     std::cout << "A::f(int, double)\n";
//   }
// };

// void test() {
//   // auto f1 = sig<void(int)>(&A::f);
//   // auto f2 = sig<void(int) const>(&A::f);
//   auto f3 = Sig4<void(int), A>::Of(&A::f);
//   auto f4 = Sig4<void(int), A>::Of(&A::f);

//   auto f = auto_resolve<void, int>(&A::f, priority<1>{});
//   A a;
//   (a.*f)(1);
// }
// } // namespace Overload

// namespace String {

// using namespace ext;

// template<std::pair p>
// struct A {};

// using Values::Str_t;
// using Values::str_v;
// using Values::StringLiteral;
// using Values::ToStringLiteral;
// using Values::toStringLiteral;
// using Values::detail::FixedString;
// using Values::detail::to_string;

// static_assert(to_string(0.123456789).view() == "0.123456789");
// static_assert(to_string(123.456).view() == "123.456");
// static_assert(to_string(0.1234567891).view() == "0.1234567891");
// static_assert(to_string(123.456).view() == "123.456");
// static_assert(to_string(0.0001).view() == "0.0001");
// static_assert(to_string(0.00000000000001).view() == "0.00000000000001");

// static_assert(to_string(123.456f).view() == "123.456");
// static_assert(to_string(0.00001f).view() == "0.00001");

// template<class T>
// struct Forget_t {
//   using type = void;
// };

// template<class T>
// using Forget = Forget_t<T>::type;

// template<template<auto> class T>
// struct ForgetT_t {
//   using type = void;
// };

// template<template<auto> class T>
// using ForgetT = ForgetT_t<T>::type;

// template<class T, class U>
// constexpr bool isOfType = Logic::areSame2<T, U>;

// template<auto V, class U>
// constexpr bool hasTypeOf = isOfType<Values::TypeOf<V>, U>;

// using Values::Bool_t;
// using Values::Int_t;
// using Values::detail::ClassType;
// using Values::detail::ClassValue;

// template<class T, class Flag = Bool_t<true>>
// struct hasValue_t : Bool_t<false> {};

// template<class T>
// struct hasValue_t<T, Bool_t<(T::value, true)>> : Bool_t<true> {};

// template<class T>
// constexpr bool hasValue = hasValue_t<T>::value;

// template<class T, class U, class Flag = Bool_t<true>>
// struct hasValueOfTypeT : Bool_t<false> {};

// template<class T, class U>
// struct hasValueOfTypeT<T, U, Bool_t<hasTypeOf<T::value, U>>> : Bool_t<true> {};

// template<class T, class U>
// constexpr bool hasValueOfType = hasValueOfTypeT<T, U>::value;

// template<class T, class Flag = void>
// struct hasType_t : Bool_t<false> {};

// template<class T>
// struct hasType_t<T, Forget<typename T::type>> : Bool_t<true> {};

// template<class T>
// constexpr bool hasType = hasType_t<T>::value;

// template<class T, class Flag = void>
// struct hasTType_t : Bool_t<false> {};

// template<class T>
// struct hasTType_t<T, ForgetT<T::template type>> : Bool_t<true> {};

// template<class T>
// constexpr bool hasTType = hasTType_t<T>::value;

// template<class T, class Flag = Bool_t<true>>
// struct hasOperator_t : Bool_t<false> {};

// template<class T>
// struct hasOperator_t<T, Bool_t<(&T::operator(), true)>> : Bool_t<true> {};

// template<class T>
// constexpr bool hasOperator = hasOperator_t<T>::value;

// template<class signature>
// struct RemoveConstThis_t {};

// template<class R, class... Args>
// struct RemoveConstThis_t<R(Args...) const> {
//   using type = R(Args...);
// };

// template<class R, class... Args>
// struct RemoveConstThis_t<R(Args...)> {
//   using type = R(Args...);
// };

// template<class signature>
// using RemoveConstThis = typename RemoveConstThis_t<signature>::type;

// template<class signature>
// struct AddConstThis_t {};

// template<class R, class... Args>
// struct AddConstThis_t<R(Args...) const> {
//   using type = R(Args...) const;
// };

// template<class R, class... Args>
// struct AddConstThis_t<R(Args...)> {
//   using type = R(Args...) const;
// };

// template<class signature>
// using AddConstThis = typename AddConstThis_t<signature>::type;

// template<class signature>
// struct Sig {
//   template<class T>
//   constexpr const AddConstThis<signature> T::*
//   operator()(AddConstThis<signature> T::*f) const volatile noexcept {
//     return static_cast<AddConstThis<signature> T::*>(f);
//   }
//   template<class T>
//   constexpr RemoveConstThis<signature> T::*
//   operator()(RemoveConstThis<signature> T::*f) const noexcept {
//     return static_cast<RemoveConstThis<signature> T::*>(f);
//   }
//   constexpr const RemoveConstThis<signature>*
//   operator()(RemoveConstThis<signature>* f) const noexcept {
//     return static_cast<RemoveConstThis<signature>*>(f);
//   }
// };

// template<class signature>
// constexpr Sig<signature> sig = {};

// template<class signature, class F, class = void>
// struct hasSigAs_t : Bool_t<false> {};

// template<class signature, class F>
// struct hasSigAs_t<
//     signature, F,
//     std::enable_if_t<(sig<signature>(&F::operator()), !Logic::False<F>)>>
//     : Bool_t<true> {};

// template<class signature, class F>
// constexpr bool hasSigAs = hasSigAs_t<signature, F>::value;

// template<class F, class T, class = void, class = void>
// struct Apply_t {
//   static_assert(Logic::False<F>, "UPS");
// };

// template<class F, class T>
// struct Apply_t<F, T, std::enable_if_t<hasOperator<F>>,
//                std::enable_if_t<hasValue<T>>> {
//   using type = Values::Value_t<Values::TypeOf<F()(T::value)>, F()(T::value)>;
// };

// template<class F, class T>
// struct Apply_t<F, T, std::enable_if_t<hasValue<F>>,
//                std::enable_if_t<hasValue<T>>> {
//   using type =
//       Values::Value_t<Values::TypeOf<F::value(T::value)>, F::value(T::value)>;
// };

// template<class F, class T>
// struct Apply_t<F, T, std::enable_if_t<hasTType<F>>,
//                std::enable_if_t<hasValue<T>>> {
//   using type =
//       Values::Value_t<Values::TypeOf<F::template type<T::value>::value>,
//                       F::template type<T::value>::value>;
// };

// template<class F, class T>
// struct Apply_t<F, T, std::enable_if_t<hasType<F>>,
//                std::enable_if_t<hasType<T>>> {
//   using type = typename F::template type<T::type>::type;
// };

// template<class F, class T>
// using Apply = typename Apply_t<F, T>::type;

// struct D {
//   static constexpr int value = 42;
// };

// struct FuncF {
//   static constexpr int value(int v) {
//     return 2 * v;
//   }
// };

// struct FuncO {
//   static constexpr int operator()(int v) noexcept {
//     return FuncF::value(v);
//   }
// };

// struct FuncT {
//   template<int v>
//   using type = Int_t<FuncF::value(v)>;
// };

// struct FuncOST {
//   template<class T>
//   static constexpr T operator()(T v) noexcept {
//     return 2 * v;
//   }
// };

// struct FuncOT {
//   template<class T>
//   constexpr T operator()(T v) noexcept {
//     return 2 * v;
//   }
//   template<class T>
//   constexpr T operator()(T v) const noexcept {
//     return 2 * v;
//   }
// };

// template<auto...>
// struct MList {};

// void test() {
//   using Str1 = Str_t<"abc">;
//   using Str2 = Str_t<"123">;
//   std::cout << Str1::value << '\n';
//   A<{1, 2.}> x;
//   std::cout << str_v<"123">() << '\n';
//   auto v = Str1::value + Str2::value;
//   std::cout << "v = " << v << '\n';
//   auto str = str_v<"abc"> + str_v<"123">;
//   std::cout << "str = " << str() << '\n';
//   using List = AL::List<1, 2, 3>;
//   using List1 = AL::MapT<Values::ToStringLiteral_t, List>;
//   StringLiteral txt = AL::FoldL0T<AL::detail::JoinWithComma, List1>;
//   std::cout << "[" << txt << "]\n";

//   std::cout << List{} << '\n';
//   std::cout << EL::List<int, 1, 2, 3>{} << '\n';

//   std::cout << "hasValue = " << hasValue<Str1> << '\n';
//   std::cout << "hasValueOfType = "
//             << hasValueOfType<Str1, Str1::value_type> << '\n';
//   std::cout << "hasType = " << hasType<Str1> << '\n';
//   std::cout << Str1::value << '\n';

//   using R1 = Apply<FuncF, D>;
//   using R2 = Apply<FuncO, D>;
//   using R3 = Apply<FuncT, D>;
//   std::cout << "R1 = " << R1::value << '\n';
//   std::cout << "R2 = " << R2::value << '\n';
//   std::cout << "R3 = " << R3::value << '\n';
//   std::cout << "hasSigAs = " << hasSigAs<int(int), FuncO> << '\n';
//   // Print<List1>;

//   std::cout << "sig = " << sig<int(int)>(&FuncOST::operator()) << '\n';
//   std::cout << "FuncOST(1) = " << FuncOST{}(1) << '\n';

//   std::cout << "toStrLit = " << toStringLiteral<1.23>() << '\n';
//   std::cout << "toStrLit = " << toStringLiteral<1.25>() << '\n';
//   std::cout << "toStrLit = " << toStringLiteral<123.456>() << '\n';
//   std::cout << "to_string = " << to_string(1.23).view() << '\n';
//   std::cout << "to_string = " << to_string(0. / 0.).view() << '\n';
//   std::cout << "to_string_constexpr = " << to_string(0.1f + 0.2f).view()
//             << '\n';
//   std::cout << "to_string_constexpr = " << to_string(123.456f).view() << '\n';
//   std::cout << "to_string_constexpr = " << to_string(1.23f).view() << '\n';
//   static_assert(to_string(123.456).view() == "123.456");
//   static_assert(to_string(123.456f).view() == "123.456");
//   std::cout << to_string(0.00).view() << '\n';
//   std::cout << "int = "
//             << toStringLiteral<std::numeric_limits<int64_t>::min()>() << '\n';
//   std::cout << "int = " << std::numeric_limits<int64_t>::min() << '\n';
//   static_assert(to_string(123.4567f).view() == "123.4567");
//   static_assert(to_string(123.45678f).view() == "123.45678");
//   std::cout << "sizeof() = " << 8 * sizeof(uint64_t) << '\n';

//   StringLiteral str1 = "123abc456";
//   std::cout << "str = " << str1.map([](char c) { return c + 1; }) << '\n';

//   using MList1 = MList<1, 2, 3>;
//   std::cout << MList1{} << '\n';
// }
// } // namespace String

// namespace Macro {
// using namespace ext;
// using namespace ext::Values;

// #define HAS_MEMBER_OF_TYPE_IMPL(member)                                        \
//   namespace detail {                                                           \
//   template<class T, class R, class Flag = void>                                \
//   struct has_##member##_OfTypeImpl : Bool_t<false> {};                         \
//   template<class T, class R>                                                   \
//   struct has_##member##_OfTypeImpl<T, R, ForgetV<T::member>>                   \
//       : isOfType_t<T::member, R> {};                                           \
//   }

// #define HAS_MEMBER_OF_TYPE(member)                                             \
//   HAS_MEMBER_OF_TYPE_IMPL(member)                                              \
//   template<class T, class R>                                                   \
//   struct has_##member##_OfType_t : detail::has_##member##_OfTypeImpl<T, R> {}; \
//   template<class T, class R>                                                   \
//   constexpr bool has_##member##_OfType = has_##member##_OfType_t<T, R>::value; \
//   template<class WT, class WR>                                                 \
//   struct has_##member##_OfType_w                                               \
//       : has_##member##_OfType_t<typename WT::type, typename WR::type> {};      \
//   template<class WT, class WR>                                                 \
//   constexpr bool has_##member##_OfType_u =                                     \
//       has_##member##_OfType_w<WT, WR>::value;

// // HAS_MEMBER_OF_TYPE_IMPL(value)
// HAS_MEMBER_OF_TYPE(value)

// struct A {
//   static constexpr int value = 1;
// };

// struct B {
//   static constexpr bool value = true;
// };
// void test() {
//   std::cout << "has_value_OfType = " << has_value_OfType<A, int> << '\n';
//   std::cout << "has_value_OfType = " << has_value_OfType<B, int> << '\n';
// }
// } // namespace Macro

// namespace ValuesChecks1 {
// using namespace ext;
// using Values::Bool_t;
// using Values::Type_t;

// struct A {
//   template<class... Ts>
//   using type = TL::List<Ts...>;
// };

// struct B {
//   template<auto... Es>
//   using type = AL::List<Es...>;
// };

// struct C {
//   template<class T, T... Es>
//   using type = EL::List<T, Es...>;
// };

// struct D {
//   using type = void;
// };

// using TList1 = TL::List<int, EL::List<int, 1, 2>, double, AL::List<1, 'c'>,
//                         List<char, int>, std::vector<int>,
//                         TL::List<int, EL::List<int, 1, 2>>>;

// template<class T = void>
// void f(int x) {
//   std::cout << "f(" << x << ")\n";
// }

// void test() {

//   // Print<TList1>;

//   std::cout << "hasTType = " << Values::hasListTemplateType<A> << '\n';
//   std::cout << "hasTType = " << Values::hasListTemplateType<B> << '\n';
//   std::cout << "hasTType = " << Values::hasListTemplateType<C> << '\n';
//   std::cout << "hasTType = " << Values::hasListTemplateType<D> << '\n';

//   f(1);
//   f<double>(1);
// }
// } // namespace ValuesChecks1

// namespace Signature {
// using namespace ext;

// using poly::AnyPtr;

// struct A {
//   void f(int*) const {
//     std::cout << "A::f() const\n";
//   }
// };
// struct B {
//   void f(int*) {
//     std::cout << "B::f()\n";
//   }
// };
// struct C {
//   void f(int*) const {
//     std::cout << "C::f() const\n";
//   }
//   void f(int*) {
//     std::cout << "C::f()\n";
//   }
// };
// struct D {
//   void f() const {
//     std::cout << "D::f() const\n";
//   }
//   int g() const {
//     std::cout << "D::g() const\n";
//     return 0;
//   }
//   int h() {
//     std::cout << "D::h()\n";
//     return 0;
//   }
// };

// void f(const A*, int*) {
//   std::cout << "f(const A*)\n";
// }
// void f(B*, int*) {
//   std::cout << "f(B*)\n";
// }
// void f(const C*, int*) {
//   std::cout << "f(const C*)\n";
// }
// void f(C*, int*) {
//   std::cout << "f(C*)\n";
// }

// using Fun::sig;

// using AList1 = AL::List<&A::f, &B::f, sig<void(int*)>(&C::f),
//                         sig<void(int*) const>(&C::f)>;
// using AList2 = AL::List<sig<void(int*)>(&A::f), sig<void(int*)>(&B::f),
//                         sig<void(int*)>(&C::f), sig<void(int*) const>(&C::f)>;
// using AList3 = AL::List<sig<void(A*, int*)>(&f), sig<void(B*, int*)>(&f),
//                         sig<void(C*, int*)>(&f), sig<void(const C*, int*)>(&f)>;

// struct FG {
//   template<class B>
//   struct Interface : B {
//     int g() const {
//       return poly::call<0>(this);
//     }
//     void f() const {
//       poly::call<1>(this);
//     }
//     int h() {
//       return poly::call<2>(this);
//     }
//   };

//   template<class T>
//   using Members = AL::List<sig<int() const>(&T::g), &T::f, sig<int()>(&T::h)>;
// };

// void test() {
//   int x = 1;
//   A a;
//   B b;
//   C c;
//   AL::At<AList3, 2>(&c, &x);

//   D d;
//   const AnyPtr<FG> w3 = &d;
//   std::cout << "w3->g()\n";
//   if (w3 != nullptr) {
//     w3->g();
//     w3->f();
//     w3->h();
//   }
//   std::cout << Logic::Equiv<true, true> << " "
//             << Logic::Equiv<true, false> << " "
//             << Logic::Equiv<false, true> << " "
//             << Logic::Equiv<false, false> << '\n';
// }
// } // namespace Signature

// namespace ALIfAllExistsNone {

// using namespace ext;

// constexpr bool is_even(int x) {
//   return x % 2 == 0;
// }

// template<int x>
// struct IsEven : Logic::Bool_t<(x % 2 == 0)> {};

// struct isEven {
//   constexpr bool operator()(int x) const noexcept {
//     return x % 2 == 0;
//   }
// };

// namespace lns = EL;

// using List1 = lns::List<int, 1, 2, 3>;
// using List2 = lns::List<int, 1, 3, 5>;
// using List3 = lns::List<int, 0, 2, 4>;

// using ListT1 = TL::List<int, double, const char*, short&>;
// using ListT2 = TL::List<int, double, const char>;
// using ListT3 = TL::List<int*, double*, const char*>;

// void test() {
//   std::cout << "ifAllF 1 = " << lns::ifAllF<is_even, List1> << '\n';
//   std::cout << "ifAllT 1 = " << lns::ifAllT<IsEven, List1> << '\n';
//   std::cout << "ifAllC 1 = " << lns::ifAllC<isEven, List1> << '\n';
//   std::cout << "ifAllF 2 = " << lns::ifAllF<is_even, List2> << '\n';
//   std::cout << "ifAllT 2 = " << lns::ifAllT<IsEven, List2> << '\n';
//   std::cout << "ifAllC 2 = " << lns::ifAllC<isEven, List2> << '\n';
//   std::cout << "ifAllF 3 = " << lns::ifAllF<is_even, List3> << '\n';
//   std::cout << "ifAllT 3 = " << lns::ifAllT<IsEven, List3> << '\n';
//   std::cout << "ifAllC 3 = " << lns::ifAllC<isEven, List3> << '\n';

//   std::cout << "ifExistsF 1 = " << lns::ifExistsF<is_even, List1> << '\n';
//   std::cout << "ifExistsT 1 = " << lns::ifExistsT<IsEven, List1> << '\n';
//   std::cout << "ifExistsC 1 = " << lns::ifExistsC<isEven, List1> << '\n';
//   std::cout << "ifExistsF 2 = " << lns::ifExistsF<is_even, List2> << '\n';
//   std::cout << "ifExistsT 2 = " << lns::ifExistsT<IsEven, List2> << '\n';
//   std::cout << "ifExistsC 2 = " << lns::ifExistsC<isEven, List2> << '\n';
//   std::cout << "ifExistsF 3 = " << lns::ifExistsF<is_even, List3> << '\n';
//   std::cout << "ifExistsT 3 = " << lns::ifExistsT<IsEven, List3> << '\n';
//   std::cout << "ifExistsC 3 = " << lns::ifExistsC<isEven, List3> << '\n';

//   std::cout << "ifNoneF 1 = " << lns::ifNoneF<is_even, List1> << '\n';
//   std::cout << "ifNoneT 1 = " << lns::ifNoneT<IsEven, List1> << '\n';
//   std::cout << "ifNoneC 1 = " << lns::ifNoneC<isEven, List1> << '\n';
//   std::cout << "ifNoneF 2 = " << lns::ifNoneF<is_even, List2> << '\n';
//   std::cout << "ifNoneT 2 = " << lns::ifNoneT<IsEven, List2> << '\n';
//   std::cout << "ifNoneC 2 = " << lns::ifNoneC<isEven, List2> << '\n';
//   std::cout << "ifNoneF 3 = " << lns::ifNoneF<is_even, List3> << '\n';
//   std::cout << "ifNoneT 3 = " << lns::ifNoneT<IsEven, List3> << '\n';
//   std::cout << "ifNoneC 3 = " << lns::ifNoneC<isEven, List3> << '\n';

//   std::cout << '\n';
//   std::cout << "ifAll 1 = " << TL::ifAll<std::is_pointer, ListT1> << '\n';
//   std::cout << "ifAll 2 = " << TL::ifAll<std::is_pointer, ListT2> << '\n';
//   std::cout << "ifAll 3 = " << TL::ifAll<std::is_pointer, ListT3> << '\n';
//   std::cout << "ifExists 1 = " << TL::ifExists<std::is_pointer, ListT1> << '\n';
//   std::cout << "ifExists 2 = " << TL::ifExists<std::is_pointer, ListT2> << '\n';
//   std::cout << "ifExists 3 = " << TL::ifExists<std::is_pointer, ListT3> << '\n';
//   std::cout << "ifNone 1 = " << TL::ifNone<std::is_pointer, ListT1> << '\n';
//   std::cout << "ifNone 2 = " << TL::ifNone<std::is_pointer, ListT2> << '\n';
//   std::cout << "ifNone 3 = " << TL::ifNone<std::is_pointer, ListT3> << '\n';
// }
// } // namespace ALIfAllExistsNone

// namespace ArgDispatch2 {

// using namespace ext;
// using namespace Logic;
// using Values::Bool_t;
// using Values::ForgetT;
// using Values::ForgetV;

// namespace detail {
// template<class T, class Flag = void>
// struct hasUniqueOperatorImpl : Bool_t<false> {};

// template<class T>
// struct hasUniqueOperatorImpl<T, ForgetV<&T::operator()>> : Bool_t<true> {};

// } // namespace detail

// template<class T>
// struct hasUniqueOperator_t : detail::hasUniqueOperatorImpl<T> {};

// template<class T>
// constexpr bool hasUniqueOperator = hasUniqueOperator_t<T>::value;

// template<class WT>
// struct hasUniqueOperator_w : hasUniqueOperator_t<typename WT::type> {};

// template<class WT>
// constexpr bool hasUniqueOperator_u = hasUniqueOperator_w<WT>::value;

// template<auto f>
// struct hasUniqueOperatorF_t : hasUniqueOperator_t<decltype(f)> {};

// template<auto f>
// constexpr bool hasUniqueOperatorF = hasUniqueOperatorF_t<f>::value;

// template<class WF>
// struct hasUniqueOperatorF_w : hasUniqueOperatorF_t<WF::value> {};

// template<class WF>
// constexpr bool hasUniqueOperatorF_u = hasUniqueOperatorF_w<WF>::value;

// namespace detail {
// template<class signature, class T, class Flag = void>
// struct hasOpSigImpl : Bool_t<false> {};

// template<class signature, class T>
// struct hasOpSigImpl<signature, T, ForgetV<sig<signature>(&T::operator())>>
//     : Bool_t<true> {};
// } // namespace detail

// template<class signature, class T>
// struct hasOpSig_t : detail::hasOpSigImpl<signature, T> {};

// template<class signature, class T>
// constexpr bool hasOpSig = hasOpSig_t<signature, T>::value;

// template<class Wsignature, class WT>
// struct hasOpSig_w : hasOpSig_t<typename Wsignature::type, typename WT::type> {};

// template<class Wsignature, class WT>
// constexpr bool hasOpSig_u = hasOpSig_w<Wsignature, WT>::value;

// template<class signature, auto f>
// struct hasOpSigF_t : hasOpSig_t<signature, decltype(f)> {};

// template<class signature, auto f>
// constexpr bool hasOpSigF = hasOpSigF_t<signature, f>::value;

// template<class Wsignature, class WF>
// struct hasOpSigF_w : hasOpSigF_t<typename Wsignature::type, WF::value> {};

// template<class Wsignature, class WF>
// constexpr bool hasOpSigF_u = hasOpSigF_w<Wsignature, WF>::value;

// using Fun::ArgsOf;
// using Fun::ArgsOfF;
// using Fun::ReturnOf;
// using Fun::ReturnOfF;
// using Fun::SigOf;
// using Fun::SigOfF;

// using Fun::auto_call;
// using Fun::Dispatcher;

// void f(const int& x, char y) {
//   std::cout << "f(" << x << ", " << y << ");\n";
// }
// void g(int& x, int y) {
//   std::cout << "g(" << x << ", " << y << ");\n";
// }
// void h(float x, double y) {
//   std::cout << "h(" << x << ", " << y << ");\n";
// }

// void func() {
// }
// void test() {
//   std::cout << "has operator() = " << hasUniqueOperatorF<[](int x) {}> << '\n';
//   std::cout << "has operator() = "
//             << hasOpSigF<void(int), [](int x) {}> << '\n';
//   static constexpr auto ptr = &f;
//   using T = SigOfF<[]() {}>;
//   // TD<T> z;
//   int x = 1;
//   auto_call(f, 1, 'c', 1.2);
//   Dispatcher d(std::move(x), 1.2, 'c');
//   d.call(f);
//   // TD<decltype(f)> z;
// }

// } // namespace ArgDispatch2

// namespace Cascade {
// using namespace ext;
// using namespace Logic;
// using Fun::auto_call;
// using Fun::Dispatcher;
// using Values::Bool_t;
// using Values::Int_t;
// using Values::Value_t;

// bool f(int x) {
//   std::cout << "f(" << x << ");\n";
//   return x % 2;
// }

// bool g(char x) {
//   std::cout << "g(" << x << ");\n";
//   return true;
// }
// bool h(int x, char y) {
//   std::cout << "h(" << x << ", " << y << ");\n";
//   return false;
// }

// using FList = AL::List<f, g, h>;
// using TList = TL::FromAList<FList>;

// using Fun::cascade_auto_call;
// using Fun::cascade_call;

// void test() {
//   f(1);
//   g('c');
//   h(2, 'd');
//   // TD<TList> z;
//   std::cout << "!\n";
//   int res = cascade_auto_call<AL::List<h, f>>(2, 'c');
//   std::cout << "res = " << res << '\n';
// }
// } // namespace Cascade

// namespace Edges {

// using namespace ext;
// using Values::Bool_t;
// using Values::Int_t;
// using Values::Value_t;
// using namespace Logic;

// using Fun::auto_call;
// using Fun::cascade_auto_call;
// using Fun::cascade_call;

// using TFun::Compose;

// using Values::Apply;
// using Values::Apply_t;
// using Values::ForgetT;
// using Values::ForgetV;
// using Values::Get;
// using Values::Tuple;

// namespace FunL {
// // Function List Helpers
// namespace detail {
// template<class T, class Flag = void>
// struct hasUniqueOperatorImpl : Bool_t<false> {};

// template<class T>
// struct hasUniqueOperatorImpl<T, ForgetV<&T::operator()>> : Bool_t<true> {};

// } // namespace detail

// template<class T>
// struct hasUniqueOperator_t : detail::hasUniqueOperatorImpl<T> {};

// template<class T>
// constexpr bool hasUniqueOperator = hasUniqueOperator_t<T>::value;

// template<class WT>
// struct hasUniqueOperator_w : hasUniqueOperator_t<typename WT::type> {};

// template<class WT>
// constexpr bool hasUniqueOperator_u = hasUniqueOperator_w<WT>::value;

// namespace detail {
// template<class T>
// struct isFunctionImpl : Bool_t<false> {};

// template<class R, class... Args>
// struct isFunctionImpl<R(Args...)> : Bool_t<true> {};

// template<class R, class... Args>
// struct isFunctionImpl<R(Args...) noexcept> : Bool_t<true> {};

// template<class R, class... Args>
// struct isFunctionImpl<R (*)(Args...)> : Bool_t<true> {};

// template<class R, class... Args>
// struct isFunctionImpl<R (*)(Args...) noexcept> : Bool_t<true> {};
// } // namespace detail

// template<class T>
// struct isFunction_t : detail::isFunctionImpl<T> {};

// template<class T>
// constexpr bool isFunction = isFunction_t<T>::value;

// template<class WT>
// struct isFunction_w : isFunction_t<typename WT::type> {};

// template<class WT>
// constexpr bool isFunction_u = isFunction_w<WT>::value;

// template<auto f>
// struct isUniqueFunctionF_t : detail::isFunctionImpl<Values::TypeOf<f>> {};

// template<auto f>
// constexpr bool isUniqueFunctionF = isUniqueFunctionF_t<f>::value;

// template<class WF>
// struct isUniqueFunctionF_w : isUniqueFunctionF_t<WF::value> {};

// template<class WF>
// constexpr bool isUniqueFunctionF_u = isUniqueFunctionF_w<WF>::value;

// template<class T>
// struct isUniquelyCallable_t : Or_w<isFunction_t<T>, hasUniqueOperator_t<T>> {};

// template<class T>
// constexpr bool isUniquelyCallable = isUniquelyCallable_t<T>::value;

// template<class WT>
// struct isUniquelyCallable_w : isUniquelyCallable_t<typename WT::type> {};

// template<class WT>
// constexpr bool isUniquelyCallable_u = isUniquelyCallable_w<WT>::value;

// template<class FList>
// struct ExtractArgs_t {
//   using type = TL::NoDuplicates<TL::Join<TL::Map<Fun::ArgsOf, FList>>>;
// };

// template<class FList>
// using ExtractArgs = typename ExtractArgs_t<FList>::type;
// } // namespace FunL

// template<class S>
// struct IntState {
//   using state_type = S;
//   S state;
// };

// using namespace ext::SM;

// using DSL::event;
// using DSL::state;

// // 0 -- Source, 1 -- Source Status, 2 -- Event, 3 -- Guard_t, 4 -- Action_t,
// // 5 -- Destination, 6 -- Destination Status
// // Edge<class F, class S, class E, class G, class A, class D, class S1>

// namespace EdgeOp {
// template<class List>
// using SourceOf_t = TL::At_t<List, 0>;

// template<class List>
// using SourceOf = typename SourceOf_t<List>::type;

// template<class List>
// using SourceStatusOf_t = TL::At_t<List, 1>;

// template<class List>
// using SourceStatusOf = typename SourceStatusOf_t<List>::type;

// template<class List>
// using EventOf_t = TL::At_t<List, 2>;

// template<class List>
// using EventOf = typename EventOf_t<List>::type;

// template<class List>
// using GuardNode_t = TL::At_t<List, 3>;

// template<class List>
// using GuardNode = typename GuardNode_t<List>::type;

// template<class List>
// using GuardTypeOf_t = Type_t<typename GuardNode<List>::value_type>;

// template<class List>
// using GuardTypeOf = typename GuardTypeOf_t<List>::type;

// template<class List>
// using guard_of_t = GuardNode<List>;

// template<class List>
// constexpr auto guard_of = guard_of_t<List>::value;

// template<class List>
// using ActionNode_t = TL::At_t<List, 4>;

// template<class List>
// using ActionNode = typename ActionNode_t<List>::type;

// template<class List>
// using ActionTypeOf_t = Type_t<typename ActionNode<List>::value_type>;

// template<class List>
// using ActionTypeOf = typename ActionTypeOf_t<List>::type;

// template<class List>
// using action_of_t = ActionNode<List>;

// template<class List>
// constexpr auto action_of = action_of_t<List>::value;

// template<class List>
// using TargetOf_t = TL::At_t<List, 5>;

// template<class List>
// using TargetOf = typename TargetOf_t<List>::type;

// template<class List>
// using TargetStatusOf_t = TL::At_t<List, 6>;

// template<class List>
// using TargetStatusOf = typename TargetStatusOf_t<List>::type;
// } // namespace EdgeOp

// template<class Edge>
// struct isAutoEdge_t : areSame2_t<EdgeOp::EventOf<Edge>, void> {};

// template<class Edge>
// constexpr bool isAutoEdge = isAutoEdge_t<Edge>::value;

// template<class T>
// struct isInitial_t : std::is_same<std::remove_cv_t<T>, Core::Initial> {};
// template<class T>
// struct isRegular_t : std::is_same<std::remove_cv_t<T>, Core::Regular> {};
// template<class T>
// struct isFinal_t : std::is_same<std::remove_cv_t<T>, Core::Final> {};

// template<class T>
// struct hasInitialSource : isInitial_t<EdgeOp::SourceStatusOf<T>> {};
// template<class T>
// struct hasInitialTarget : isInitial_t<EdgeOp::TargetStatusOf<T>> {};

// template<class T>
// struct hasFinalSource : isFinal_t<EdgeOp::SourceStatusOf<T>> {};
// template<class T>
// struct hasFinalTarget : isFinal_t<EdgeOp::TargetStatusOf<T>> {};

// template<class Table>
// struct ExtractInitV_t {
//   using ListInitS =
//       TL::Map<EdgeOp::SourceOf, TL::Filter<hasInitialSource, Table>>;
//   using ListInitT =
//       TL::Map<EdgeOp::TargetOf, TL::Filter<hasInitialTarget, Table>>;
//   using type = TL::NoDuplicates<TL::Merge2<ListInitS, ListInitT>>;
// };

// template<class Table>
// using ExtractInitV = typename ExtractInitV_t<Table>::type;

// template<class Table>
// struct ExtractFinalV_t {
//   using ListFinalS =
//       TL::Map<EdgeOp::SourceOf, TL::Filter<hasFinalSource, Table>>;
//   using ListFinalT =
//       TL::Map<EdgeOp::TargetOf, TL::Filter<hasFinalTarget, Table>>;
//   using type = TL::NoDuplicates<TL::Merge2<ListFinalS, ListFinalT>>;
// };

// template<class Table>
// using ExtractFinalV = typename ExtractFinalV_t<Table>::type;

// template<class Table>
// struct ExtractStates_t {
//   using ListSources = TL::NoDuplicates<TL::Map<EdgeOp::SourceOf, Table>>;
//   using ListTargets = TL::NoDuplicates<TL::Map<EdgeOp::TargetOf, Table>>;
//   using type = TL::NoDuplicates<TL::Merge2<ListSources, ListTargets>>;
// };

// template<class Table>
// using ExtractStates = typename ExtractStates_t<Table>::type;

// template<class Table>
// struct ExtractEvents_t {
//   using type = TL::NoDuplicates<TL::Map<EdgeOp::EventOf, Table>>;
// };

// template<class Table>
// using ExtractEvents = typename ExtractEvents_t<Table>::type;

// template<class Table>
// struct ExtractGuards_t {
//   using type =
//       AL::FromTList<TL::NoDuplicates<TL::Map<EdgeOp::guard_of_t, Table>>>;
// };

// template<class Table>
// using ExtractGuards = typename ExtractGuards_t<Table>::type;

// template<class Table>
// struct ExtractGuardTypes_t {
//   using type = TL::NoDuplicates<TL::Map<EdgeOp::GuardTypeOf, Table>>;
// };

// template<class Table>
// using ExtractGuardTypes = typename ExtractGuardTypes_t<Table>::type;

// template<class Table>
// struct ExtractGuardArgs_t {
//   using Guards = ExtractGuardTypes<Table>;
//   using type = FunL::ExtractArgs<Guards>;
// };

// template<class Table>
// using ExtractGuardArgs = typename ExtractGuardArgs_t<Table>::type;

// template<class Table>
// struct ExtractActions_t {
//   using type =
//       AL::FromTList<TL::NoDuplicates<TL::Map<EdgeOp::action_of_t, Table>>>;
// };

// template<class Table>
// using ExtractActions = typename ExtractActions_t<Table>::type;

// template<class Table>
// struct ExtractActionTypes_t {
//   using type = TL::NoDuplicates<TL::Map<EdgeOp::ActionTypeOf, Table>>;
// };

// template<class Table>
// using ExtractActionTypes = typename ExtractActionTypes_t<Table>::type;

// template<class Table>
// struct ExtractActionArgs_t {
//   using Actions = ExtractActionTypes<Table>;
//   using type = FunL::ExtractArgs<Actions>;
// };

// template<class Table>
// using ExtractActionArgs = typename ExtractActionArgs_t<Table>::type;

// template<class Table>
// struct ExtractArgs_t {
//   using GuardTypeList = ExtractGuardTypes<Table>;
//   using ActionTypeList = ExtractActionTypes<Table>;
//   using FList = TL::Merge2<GuardTypeList, ActionTypeList>;
//   using type = FunL::ExtractArgs<FList>;
// };

// template<class Table>
// using ExtractArgs = typename ExtractArgs_t<Table>::type;

// template<class TList>
// struct MakeNonConstLRef_t {
//   using NoCVRefList = TL::Map<std::remove_cvref_t, TList>;
//   using RefList = TL::Map<std::add_lvalue_reference_t, NoCVRefList>;
//   using type = TL::NoDuplicates<RefList>;
// };

// template<class TList>
// using MakeNonConstLRef = typename MakeNonConstLRef_t<TList>::type;

// template<class Table>
// using ExtractArgRefs = MakeNonConstLRef<ExtractArgs<Table>>;

// template<class Table>
// using ExtractGuardLRefArgs = MakeNonConstLRef<ExtractGuardArgs<Table>>;

// template<class Table>
// using ExtractActionLRefArgs = MakeNonConstLRef<ExtractActionArgs<Table>>;

// //////

// ////////
// ///
// ///
// ///

// namespace detail {
// template<class Edge>
// struct isEdgeImpl {
//   using IsList = TL::isList_t<Edge>;
//   using IsCorrectSize = isEqual_w<TL::Size_t<Edge>, Int_t<7>>;
//   using IsSourceStatusCorrect = TL::Contains_w<Type_t<Core::StateStatusList>,
//                                                EdgeOp::SourceStatusOf_t<Edge>>;
//   using IsTargetStatusCorrect = TL::Contains_w<Type_t<Core::StateStatusList>,
//                                                EdgeOp::TargetStatusOf_t<Edge>>;
//   using IsGuardCorrect =
//       And_w<Values::isValue_w<EdgeOp::GuardNode_t<Edge>>,
//             FunL::isUniquelyCallable_w<EdgeOp::GuardTypeOf_t<Edge>>>;
//   using IsActionCorrect =
//       And_w<Values::isValue_w<EdgeOp::ActionNode_t<Edge>>,
//             FunL::isUniquelyCallable_w<EdgeOp::ActionTypeOf_t<Edge>>>;
//   using IsCorrect =
//       And_w<IsList, IsCorrectSize, IsSourceStatusCorrect, IsTargetStatusCorrect,
//             IsGuardCorrect, IsActionCorrect>;
//   using value_type = bool;
//   static constexpr value_type value = IsCorrect::value;
// };
// } // namespace detail

// template<class Edge>
// struct isEdge_t : detail::isEdgeImpl<Edge> {};

// template<class Edge>
// constexpr bool isEdge = isEdge_t<Edge>::value;

// template<class WEdge>
// struct isEdge_w : isEdge_t<typename WEdge::type> {};

// template<class WEdge>
// constexpr bool isEdge_u = isEdge_w<WEdge>::value;

// template<class TList>
// struct isEdgeList_t : TL::ifAll_t<isEdge_t, TList> {};

// template<class TList>
// constexpr bool isEdgeList = isEdgeList_t<TList>::value;

// template<class WList>
// struct isEdgeList_w : isEdgeList_t<typename WList::type> {};

// template<class WList>
// constexpr bool isEdgeList_u = isEdgeList_w<WList>::value;

// template<class Table>
// struct hasUniqueInitial_t
//     : isEqual_w<TL::Size_w<ExtractInitV_t<Table>>, Int_t<1>> {};

// template<class Table>
// constexpr bool hasUniqueInitial = hasUniqueInitial_t<Table>::value;

// template<class WTable>
// struct hasUniqueInitial_w : hasUniqueInitial_t<typename WTable::type> {};

// template<class WTable>
// constexpr bool hasUniqueInitial_u = hasUniqueInitial_w<WTable>::value;

// template<class Table>
// struct hasFinal_t : TL::Not_w<TL::isEmpty_w<ExtractFinalV_t<Table>>> {};

// template<class Table>
// constexpr bool hasFinal = hasFinal_t<Table>::value;

// template<class WTable>
// struct hasFinal_w : hasFinal_t<typename WTable::type> {};

// template<class WTable>
// constexpr bool hasFinal_u = hasFinal_w<WTable>::value;

// namespace detail {

// template<class TList, class V>
// struct EdgesFromCheckImpl {
//   using IsCorrect = isEdgeList_t<TList>;
//   using value_type = bool;
//   static constexpr value_type value = IsCorrect::value;
// };

// template<class TList, class V>
// constexpr bool EdgesFromCheck = EdgesFromCheckImpl<TList, V>::value;

// template<class TList, class V, bool isCorrect = EdgesFromCheck<TList, V>>
// struct EdgesFromImpl {
//   static_assert(isEdgeList<TList>,
//                 "The first argument of EdgesFrom MUST be an edge list!");
// };

// template<class TList, class V>
// struct EdgesFromImpl<TList, V, true> {
//   template<class Edge>
//   using isSourceV_t =
//       areSame2_t<std::remove_cvref_t<EdgeOp::SourceOf<Edge>>, V>;
//   using type = TL::Filter<isSourceV_t, TList>;
// };
// } // namespace detail

// template<class TList, class V>
// struct EdgesFrom_t : detail::EdgesFromImpl<TList, V> {};

// template<class TList, class V>
// using EdgesFrom = typename EdgesFrom_t<TList, V>::type;

// template<class WList, class WV>
// struct EdgesFrom_w : EdgesFrom_t<typename WList::type, typename WV::type> {};

// template<class WList, class WV>
// using EdgesFrom_u = typename EdgesFrom_w<WList, WV>::type;

// namespace detail {
// template<class TList, class E, bool isCorrect = isEdgeList<TList>>
// struct EdgesByImpl {
//   static_assert(isEdgeList<TList>,
//                 "The first argument of EdgesBy MUST be an edge list!");
// };

// template<class TList, class E>
// struct EdgesByImpl<TList, E, true> {
//   template<class Edge>
//   using isEventE_t = areSame2_t<std::remove_cvref_t<EdgeOp::EventOf<Edge>>, E>;
//   using type = TL::Filter<isEventE_t, TList>;
// };
// } // namespace detail

// template<class TList, class E>
// struct EdgesBy_t : detail::EdgesByImpl<TList, E> {};

// template<class TList, class E>
// using EdgesBy = typename EdgesBy_t<TList, E>::type;

// template<class WList, class WE>
// struct EdgesBy_w : EdgesBy_t<typename WList::type, typename WE::type> {};

// template<class WList, class WE>
// using EdgesBy_u = typename EdgesBy_w<WList, WE>::type;

// template<class TList, class S, class E>
// struct EdgesFromBy_t : EdgesBy_t<EdgesFrom<TList, S>, E> {};

// template<class TList, class S, class E>
// using EdgesFromBy = typename EdgesFromBy_t<TList, S, E>::type;

// template<class WList, class WS, class WE>
// struct EdgesFromBy_w : EdgesFromBy_t<typename WList::type, typename WS::type,
//                                      typename WE::type> {};

// template<class WList, class WS, class WE>
// using EdgesFromBy_u = typename EdgesFromBy_w<WList, WS, WE>::type;

// template<class T, class U>
// struct areSimilar_t
//     : areSame2_t<std::remove_cvref_t<T>, std::remove_cvref_t<U>> {};

// template<class T, class U>
// constexpr bool areSimilar = areSimilar_t<T, U>::value;

// template<class WT, class WU>
// struct areSimilar_w : areSimilar_t<typename WT::type, typename WU::type> {};

// template<class WT, class WU>
// constexpr bool areSimilar_u = areSimilar_w<WT, WU>::value;

// namespace detail {
// template<class TList, class T, bool isCorrect = TL::isList<TList>>
// struct ContainsSimilarImpl {
//   static_assert(TL::isList<TList>,
//                 "The first argument of ConainsSimilar MUST be a type list!");
// };

// template<class TList, class T>
// struct ContainsSimilarImpl<TList, T, true> {
//   template<class V>
//   struct Bind {
//     template<class U>
//     struct isSimilarToV : areSimilar_t<V, U> {};
//   };
//   using value_type = bool;
//   static constexpr value_type value =
//       TL::ifExists<Bind<T>::template isSimilarToV, TList>;
// };
// } // namespace detail

// template<class TList, class T>
// struct ContainsSimilar_t : detail::ContainsSimilarImpl<TList, T> {};

// template<class TList, class T>
// constexpr bool ContainsSimilar = ContainsSimilar_t<TList, T>::value;

// template<class WList, class WT>
// struct ContainsSimilar_w
//     : ContainsSimilar_t<typename WList::type, typename WT::type> {};

// template<class WList, class WT>
// constexpr bool ContainsSimilar_u = ContainsSimilar_w<WList, WT>::value;

// template<class FTable, class S, class E>
// struct FromByAutoArgs_t {
//   using Vertices = ExtractStates<FTable>;
//   using AutoEdges = TL::Filter<isAutoEdge_t, FTable>;
//   using EdgesFromSByE = EdgesFromBy<FTable, S, E>;
//   using AllArgs = ExtractArgs<TL::Merge2<AutoEdges, EdgesFromSByE>>;
//   template<class V>
//   struct Bind {
//     template<class U>
//     struct isSimilarToV : areSimilar_t<V, U> {};
//   };
//   template<class V>
//   using hasNoSimilar_t = TL::ifNone_t<Bind<V>::template isSimilarToV, Vertices>;

//   using type = TL::Filter<hasNoSimilar_t, AllArgs>;
// };

// template<class FTable, class S, class E>
// using FromByAutoArgs = typename FromByAutoArgs_t<FTable, S, E>::type;

// template<class FTable, class S, class E>
// struct FromByAutoArgRefs_t {
//   using ArgList = FromByAutoArgs<FTable, S, E>;
//   using type = MakeNonConstLRef<ArgList>;
//   // using type = MakeRefs<ArgList>;
// };

// template<class FTable, class S, class E>
// using FromByAutoArgRefs = typename FromByAutoArgRefs_t<FTable, S, E>::type;

// template<class FTable>
// struct AllAutoArgs_t {
//   using Vertices = ExtractStates<FTable>;
//   using AutoEdges = TL::Filter<isAutoEdge_t, FTable>;
//   using AllArgs = ExtractArgs<AutoEdges>;
//   template<class V>
//   struct Bind {
//     template<class U>
//     struct isSimilarToV : areSimilar_t<V, U> {};
//   };
//   template<class V>
//   using hasNoSimilar_t = TL::ifNone_t<Bind<V>::template isSimilarToV, Vertices>;

//   using type = TL::Filter<hasNoSimilar_t, AllArgs>;
// };

// template<class FTable>
// using AllAutoArgs = typename AllAutoArgs_t<FTable>::type;

// template<class FTable>
// struct AllAutoArgRefs_t {
//   using ArgList = AllAutoArgs<FTable>;
//   using type = MakeNonConstLRef<ArgList>;
// };
// template<class FTable>
// using AllAutoArgRefs = typename AllAutoArgRefs_t<FTable>::type;

// // TO DO
// namespace detail {

// template<class Table, class S, class Visited = TL::List<>>
// struct hasNoCycleFrom_t {
//   static constexpr bool isSVisited = TL::Contains<Visited, S>;

//   template<class S1, class Visited1>
//   struct hasNoCycleFromNonVis_t {
//     using EdgesFromS = EdgesFrom<Table, S1>;
//     using Visited2 = TL::Append<Visited1, S1>;
//     template<class Edge>
//     using hasNoCycleAfter_t =
//         hasNoCycleFrom_t<Table, EdgeOp::TargetOf<Edge>, Visited2>;
//     using value_type = bool;
//     static constexpr value_type value =
//         TL::ifAll<hasNoCycleAfter_t, EdgesFromS>;
//   };
//   using value_type = bool;
//   static constexpr value_type value =
//       IfElse_v<isSVisited, Bool_t<false>, hasNoCycleFromNonVis_t<S, Visited>>;
// };

// template<class Table, class S>
// constexpr bool hasNoCycleFrom = hasNoCycleFrom_t<Table, S>::value;

// template<class Table, bool isCorrect = isEdgeList<Table>>
// struct isDAGImpl {
//   static_assert(isEdgeList<Table>,
//                 "The argument of isDAG MUST be a list of edges!");
// };

// template<class Table>
// struct isDAGImpl<Table, true> {
//   using Vertices = ExtractStates<Table>;
//   using value_type = bool;
//   template<class S>
//   using hasNoCycleFromT = hasNoCycleFrom_t<Table, S>;
//   static constexpr value_type value = TL::ifAll<hasNoCycleFromT, Vertices>;
// };
// } // namespace detail

// template<class Table>
// struct isDAG_t : detail::isDAGImpl<Table> {};

// template<class Table>
// constexpr bool isDAG = isDAG_t<Table>::value;

// template<class WTable>
// struct isDAG_w : isDAG_t<typename WTable::type> {};

// template<class WTable>
// constexpr bool isDAG_u = isDAG_w<WTable>::value;

// namespace detail {
// template<class Table, class F, bool isCorrect = isEdgeList<Table>>
// struct hasValidAutoEdgesAtImpl {
//   static_assert(
//       isEdgeList<Table>,
//       "The first argument of hasValidAutoEdgesAt MUST be a list of edges!");
// };

// template<class Table, class F>
// struct hasValidAutoEdgesAtImpl<Table, F, true> {
//   using AutoEdgesAtF = EdgesFromBy<Table, F, void>;
//   using value_type = bool;

//   template<class Edge>
//   struct hasNonTrivialGuard_t {
//     using Guard_t = EdgeOp::guard_of_t<Edge>;
//     using TrGuard_t = Values::MakeValue<Core::always_true>;
//     static constexpr value_type value = areSame2<Guard_t, TrGuard_t>;
//   };
//   static constexpr bool value =
//       Imply<(TL::Size<AutoEdgesAtF> > 1),
//             TL::ifAll<hasNonTrivialGuard_t, AutoEdgesAtF>>;
// };
// } // namespace detail

// template<class Table, class F>
// struct hasValidAutoEdgesAt_t : detail::hasValidAutoEdgesAtImpl<Table, F> {};

// template<class Table, class F>
// constexpr bool hasValidAutoEdgesAt = hasValidAutoEdgesAt_t<Table, F>::value;

// template<class WTable, class WF>
// struct hasValidAutoEdgesAt_w
//     : hasValidAutoEdgesAt_t<typename WTable::type, typename WF::type> {};

// template<class WTable, class WF>
// constexpr bool hasValidAutoEdgesAt_u = hasValidAutoEdgesAt_w<WTable, WF>::value;

// namespace detail {
// template<class Table, bool isCorrect = isEdgeList<Table>>
// struct hasValidAutoEdgesImpl {};

// template<class Table>
// struct hasValidAutoEdgesImpl<Table, true> {
//   using Vertices = ExtractStates<Table>;
//   template<class S>
//   using hasValidEdgesAt = hasValidAutoEdgesAt_t<Table, S>;
//   using value_type = bool;
//   static constexpr value_type value = TL::ifAll<hasValidEdgesAt, Vertices>;
// };
// } // namespace detail

// template<class Table>
// struct hasValidAutoEdges_t : detail::hasValidAutoEdgesImpl<Table> {};

// template<class Table>
// constexpr bool hasValidAutoEdges = hasValidAutoEdges_t<Table>::value;

// template<class WTable>
// struct hasValidAutoEdges_w : hasValidAutoEdges_t<typename WTable::type> {};

// template<class WTable>
// constexpr bool hasValidAutoEdges_u = hasValidAutoEdges_w<WTable>::value;

// //////

// // MUST be private in a state machine class
// struct IdleState {};

// template<class TList, bool isCorrect = TL::isList<TList>>
// struct AnyStateImpl {
//   static_assert(TL::isList<TList>,
//                 "The artument of AnyState MUST be a list of vertices!");
// };

// template<class TList>
// struct AnyStateImpl<TList, true> {
//   using ClearList = TL::Map<std::remove_cvref_t, TList>;
//   using ExtendList = TL::PushFront1<IdleState, ClearList>;
//   using WrapList = TL::Map<IntState, ExtendList>;
//   using type = TL::Convert<WrapList, std::variant>;
// };

// template<class TList>
// using AnyState = typename AnyStateImpl<TList>::type;
// ///////
// // Transition
// ///////
// namespace v2 {
// template<class Table>
// struct ExtractTransitionTable_t {
//   using type = TL::ConvertToList<
//       TL::RemoveCVRec<Apply_t<SM::Convert::PackEdgeInType_t, Table{}()>>>;
// };

// template<class Table>
// using ExtractTransitionTable = typename ExtractTransitionTable_t<Table>::type;

// template<class... Data>
// constexpr Tuple<Data...> transition(Data... data) noexcept {
//   using T = Tuple<Data...>;
//   return T(data...);
// }
// } // namespace v2

// using SM::transition;
// using SM::Convert::ExtractTransitionData;
// using SM::Convert::ExtractTransitionData_t;
// using v2::ExtractTransitionTable;
// using v2::ExtractTransitionTable_t;

// ///////
// // Auto Transition
// ///////

// template<class S, class Edge, class ArgList>
// struct AutoEdgeTransitionImpl;

// template<class S, class Edge, class ArgList, class AutoEdges, class Visited>
// struct AutoEdgeFullTransitionImpl;

// template<class S, class F, class AutoEdges, class Visited>
// struct AutoFullTransitionImpl;

// template<class S, class Edge, class ArgList>
// constexpr auto AutoEdgeTransition =
//     AutoEdgeTransitionImpl<S, Edge, ArgList>::value;

// template<class S, class Edge, class ArgList, class AutoEdges, class Visited>
// constexpr auto AutoEdgeFullTransition =
//     AutoEdgeFullTransitionImpl<S, Edge, ArgList, AutoEdges, Visited>::value;

// template<class S, class F, class AutoEdges, class Visited = TL::List<>>
// constexpr auto AutoFullTransition =
//     AutoFullTransitionImpl<S, F, AutoEdges, Visited>::value;

// template<class S, class Edge, class ArgList>
// struct AutoEdgeTransitionUnPack {
//   static_assert(False<S>, "Internall Error of AutoEdgeTransition!");
// };

// template<class S, class Edge, class... Args, template<class...> class List>
// struct AutoEdgeTransitionUnPack<S, Edge, List<Args...>> {

//   using F = EdgeOp::SourceOf<Edge>;
//   using D = EdgeOp::TargetOf<Edge>;

//   using GuardType = EdgeOp::GuardTypeOf<Edge>;
//   static constexpr auto guard = EdgeOp::guard_of<Edge>;
//   using ActionType = EdgeOp::ActionTypeOf<Edge>;
//   static constexpr auto action = EdgeOp::action_of<Edge>;

//   static void leave_state(S& current) {
//     current = IntState<IdleState>{};
//   }
//   template<class R>
//   static void enter_state(S& current) { // need ctor args here
//     current = IntState<R>{};
//   }

//   static bool exec(S& current, Args... args) {
//     assert(std::get_if<IntState<F>>(&current));
//     if (auto_call(guard, std::get_if<IntState<F>>(&current)->state,
//                   std::forward<Args>(args)...)) {
//       leave_state(current);
//       auto_call(action, std::forward<Args>(args)...);
//       // auto_call(enter_state<D>, current, std::forward<Args>(args)...);
//       // will need later when ctor args will be added
//       enter_state<D>(current);
//       return true;
//     }
//     return false;
//   }
// };

// template<class S, class Edge, class ArgList>
// struct AutoEdgeTransitionImpl {
//   static constexpr auto value =
//       AutoEdgeTransitionUnPack<S, Edge, ArgList>::exec;
//   using value_type = Values::TypeOf<value>;
// };

// template<class S, class Edge, class ArgList, class AutoEdges, class Visited>
// struct AutoEdgeFullTransitionUnpack {
//   static_assert(False<S>, "Internal error of AutoEdgeFullTransition!");
// };

// template<class S, class Edge, class... Args, template<class...> class TList,
//          class AutoEdges, class Visited>
// struct AutoEdgeFullTransitionUnpack<S, Edge, TList<Args...>, AutoEdges,
//                                     Visited> {
//   using ArgList = TList<Args...>;
//   using D = EdgeOp::TargetOf<Edge>;

//   static bool exec(S& current, Args... args) {
//     if (AutoEdgeTransition<S, Edge, ArgList>(current,
//                                              std::forward<Args>(args)...)) {
//       AutoFullTransition<S, D, AutoEdges>(current, std::forward<Args>(args)...);
//       return true;
//     }
//     return false;
//   }
// };
// template<class S, class Edge, class ArgList, class AutoEdges, class Visited>
// struct AutoEdgeFullTransitionImpl {
//   static constexpr auto value =
//       AutoEdgeFullTransitionUnpack<S, Edge, ArgList, AutoEdges, Visited>::exec;
//   using value_type = Values::TypeOf<value>;
// };

// template<class S, class ArgList, class FList>
// struct AutoFullTransitionUpack {
//   static_assert(False<S>, "Internal error of AutoFullTransition!");
// };

// template<class S, class... Args, template<class...> class ArgList, class FList>
// struct AutoFullTransitionUpack<S, ArgList<Args...>, FList> {
//   static int exec(S& current, Args... args) {
//     return cascade_call<FList>(current, std::forward<Args>(args)...);
//   }
// };

// template<class S, class F, class AutoEdges, class Visited>
// struct AutoFullTransitionImpl {
//   static_assert(!TL::Contains<Visited, F>,
//                 "There MUST be NO loops among auto edges!");
//   // TO DO
//   // Need an intelegent way of choosing const T& or T&
//   using ArgList = AllAutoArgRefs<AutoEdges>;
//   // ArgList does not contain the current state.
//   // It will be read from a separate argument.
//   using EdgesFromS = EdgesFromBy<AutoEdges, F, void>;
//   template<class Edge>
//   using MakeEdgeFullTransitFunction_t =
//       AutoEdgeFullTransitionImpl<S, Edge, ArgList, AutoEdges, Visited>;
//   using TransitionsFromS_T = TL::Map<MakeEdgeFullTransitFunction_t, EdgesFromS>;
//   using TransitionsFromS = AL::FromTList<TransitionsFromS_T>;

//   static constexpr auto value =
//       AutoFullTransitionUpack<S, ArgList, TransitionsFromS>::exec;
//   using value_type = Values::TypeOf<value>;
// };

// ///////
// // Event Transition
// ///////

// template<class S, class Edge, class ArgList>
// struct EdgeTransitionImpl;

// template<class S, class Edge, class ArgList, class AutoEdges>
// struct EdgeFullTransitionImpl;

// template<class S, class F, class E, class FTable>
// struct FullTransitionImpl;

// template<class S, class Edge, class ArgList>
// constexpr auto EdgeTransition = EdgeTransitionImpl<S, Edge, ArgList>::value;

// template<class S, class Edge, class ArgList, class AutoEdges>
// constexpr auto EdgeFullTransition =
//     EdgeFullTransitionImpl<S, Edge, ArgList, AutoEdges>::value;

// template<class S, class F, class E, class FTable>
// constexpr auto FullTransition = FullTransitionImpl<S, F, E, FTable>::value;

// template<class S, class Edge, class ArgList>
// struct EdgeTransitionUnpack {
//   static_assert(False<S>, "Internal error of EdgeTransition!");
// };

// template<class S, class Edge, template<class...> class List, class... Args>
// struct EdgeTransitionUnpack<S, Edge, List<Args...>> {

//   using F = EdgeOp::SourceOf<Edge>;
//   using D = EdgeOp::TargetOf<Edge>;

//   using GuardType = EdgeOp::GuardTypeOf<Edge>;
//   static constexpr auto guard = EdgeOp::guard_of<Edge>;
//   using ActionType = EdgeOp::ActionTypeOf<Edge>;
//   static constexpr auto action = EdgeOp::action_of<Edge>;

//   static void leave_state(S& current) {
//     current = IntState<IdleState>{};
//   }
//   template<class R>
//   static void enter_state(S& current) { // need ctor args here
//     current = IntState<R>{};
//   }

//   static bool exec(S& current, Args... args) {
//     assert(std::get_if<IntState<F>>(&current));
//     if (auto_call(guard, std::get_if<IntState<F>>(&current)->state,
//                   std::forward<Args>(args)...)) {
//       leave_state(current);
//       auto_call(action, std::forward<Args>(args)...);
//       // auto_call(enter_state<D>, current, std::forward<Args>(args)...);
//       // will need later when ctor args will be added
//       enter_state<D>(current);
//       return true;
//     }
//     return false;
//   }
// };

// template<class S, class Edge, class ArgList>
// struct EdgeTransitionImpl {
//   // ArgList не содержит state данных, их надо читать напрямую

//   static constexpr auto value = EdgeTransitionUnpack<S, Edge, ArgList>::exec;
//   using value_type = Values::TypeOf<value>;
// };

// template<class S, class Edge, class ArgList, class AutoEdges>
// struct EdgeFullTransitionUnpack {
//   static_assert(False<S>, "Internal error of EdgeFullTransition!");
// };

// template<class S, class Edge, template<class...> class List, class... Args,
//          class AutoEdges>
// struct EdgeFullTransitionUnpack<S, Edge, List<Args...>, AutoEdges> {
//   using ArgList = List<Args...>;
//   using D = EdgeOp::TargetOf<Edge>;

//   static bool exec(S& current, Args... args) {
//     if (EdgeTransition<S, Edge, ArgList>(current,
//                                          std::forward<Args>(args)...)) {
//       (void)auto_call(AutoFullTransition<S, D, AutoEdges>, current,
//                       std::forward<Args>(args)...);
//       return true;
//     }
//     return false;
//   }
// };

// template<class S, class Edge, class ArgList, class AutoEdges>
// struct EdgeFullTransitionImpl {
//   static constexpr auto value =
//       EdgeFullTransitionUnpack<S, Edge, ArgList, AutoEdges>::exec;
//   using value_type = Values::TypeOf<value>;
// };

// template<class S, class ArgList, class FList>
// struct FullTransitionUnPack {
//   static_assert(False<S>, "Internal error of FullTransition!");
// };

// template<class S, template<class...> class List, class... Args, class FList>
// struct FullTransitionUnPack<S, List<Args...>, FList> {
//   static int exec(S& current, Args... args) {
//     return cascade_call<FList>(current, std::forward<Args>(args)...);
//   }
// };

// template<class S, class F, class E, class FTable>
// struct FullTransitionImpl {
//   static_assert(!areSame2<E, void>,
//                 "Cannot call FullTransition with (void) Event!");
//   using EdgesFromSByE = EdgesFromBy<FTable, F, E>;
//   using EdgesFromSAuto = EdgesFromBy<FTable, F, void>;
//   using EdgesOut = TL::Merge<EdgesFromSAuto, EdgesFromSByE>;
//   // TO DO
//   // Need an intelegent way of choosing const T& or T&
//   using ArgList = FromByAutoArgRefs<FTable, F, E>;
//   using AutoTable = TL::Filter<isAutoEdge_t, FTable>;
//   template<class Edge>
//   using MakeTransitFunction_t =
//       EdgeFullTransitionImpl<S, Edge, ArgList, AutoTable>;
//   using TransitionsFromSByE_T = TL::Map<MakeTransitFunction_t, EdgesOut>;
//   using TransitionsFromSByE = AL::FromTList<TransitionsFromSByE_T>;

//   static constexpr auto value =
//       FullTransitionUnPack<S, ArgList, TransitionsFromSByE>::exec;
//   using value_type = Values::TypeOf<value>;
// };

// ///////

// namespace detail {
// template<class State>
// struct IsStateVisitor {
//   template<class S>
//   bool operator()(S&&) const {
//     using IPS = std::remove_cvref_t<S>;
//     using PS = typename IPS::state_type;
//     return areSimilar<State, PS>;
//   }
// };

// template<class Table, class AState, class E>
// struct ProcessVisitor {
//   ProcessVisitor(AState& astate, E& event) : astate(astate), event(event) {
//   }
//   template<class F>
//   int operator()(F&) const {
//     using IPF = std::remove_cvref_t<F>;
//     using PF = typename IPF::state_type;
//     return auto_call(FullTransition<AState, PF, E, Table>, astate, event);
//   }
//   int operator()(IntState<IdleState>&) const {
//     return -1;
//   }

//   AState& astate;
//   E& event;
// };

// template<class Finals>
// struct IsCompleteVisitor {
//   template<class S>
//   bool operator()(S&) const {
//     using IPS = std::remove_cvref_t<S>;
//     using PS = typename IPS::state_type;
//     if constexpr (ContainsSimilar<Finals, PS>) {
//       return true;
//     } else {
//       return false;
//     }
//   }
// };

// template<class Table, class AutoTable>
// struct CheckTableImpl {
//   using HasUniqueInitial = hasUniqueInitial_t<Table>;
//   using HasFinal = hasFinal_t<Table>;
//   using NoAutoLoops = isDAG_t<AutoTable>;
//   using HasValidAutoEdges = hasValidAutoEdges_t<AutoTable>;
//   using IsCorrect =
//       And_w<HasUniqueInitial, HasFinal, NoAutoLoops, HasValidAutoEdges>;
//   using value_type = bool;
//   static constexpr value_type value = IsCorrect::value;
// };

// template<class Table, class AutoTable>
// constexpr bool CheckTable = CheckTableImpl<Table, AutoTable>::value;

// template<class Table, class AutoTable = TL::Filter<isAutoEdge_t, Table>,
//          bool isCorrect = CheckTable<Table, AutoTable>>
// class SMImpl {
//   static_assert(hasUniqueInitial<Table>,
//                 "The transition table MUST contain exactly on initial state!");
//   static_assert(hasFinal<Table>,
//                 "The transition table MUST contain at least one final state!");
//   static_assert(
//       isDAG<AutoTable>,
//       "There MUST bo NO loops among edges with no events (automatic edges)!");
// };

// template<class Table, class AutoTable>
// class SMImpl<Table, AutoTable, true> {
//   using FullTable = Table;
//   using States = ExtractStates<FullTable>;
//   using Events = ExtractEvents<FullTable>;
//   using InnerState = AnyState<States>;
//   using Initial = TL::Front<ExtractInitV<FullTable>>;
//   using FinalList = ExtractFinalV<FullTable>;
//   using AState = AnyState<States>;

// public:
//   template<class Event>
//   int process(Event&& event) {
//     using PEvent = std::remove_cvref_t<Event>;
//     if (!isRunning())
//       return -1;
//     if constexpr (ContainsSimilar<Events, PEvent>) {
//       return std::visit(
//           ProcessVisitor<FullTable, AState, PEvent>(state_, event), state_);
//     } else {
//       return -1;
//     }
//   }

//   template<class State>
//   bool isState() const {
//     using PState = std::remove_cvref_t<State>;
//     return std::visit(IsStateVisitor<PState>{}, state_);
//   }

//   template<class State>
//   int start(State&& s) {
//     using PState = std::remove_cvref_t<State>;
//     if constexpr (ContainsSimilar<States, PState>) {
//       using IPState = IntState<PState>;
//       state_ = IPState{std::forward<PState>(s)};
//       return processAutoTransition<IPState>();
//     } else {
//       return -1;
//     }
//   }

//   template<class State>
//   int start() {
//     using PState = std::remove_cvref_t<State>;
//     return start<PState>(PState{});
//   }

//   int start() {
//     return start<Initial>();
//   }

//   bool isComplete() const {
//     return std::visit(IsCompleteVisitor<FinalList>{}, state_);
//   }

//   bool isStarted() const {
//     return !holds_alternative<IntState<IdleState>>(state_);
//   }

//   bool isRunning() const {
//     return isStarted() && !isComplete();
//   }

// private:
//   template<class State>
//   int processAutoTransition() {
//     using PState = std::remove_cvref_t<State>;
//     return auto_call(AutoFullTransition<AState, PState, AutoTable>, state_);
//   }

//   AState state_ = IntState<IdleState>{};
// };
// } // namespace detail

// template<class SmTable>
// using SM = detail::SMImpl<ExtractTransitionTable<SmTable>>;

// ///////
// template<size_t x>
// struct S {
//   S() {
//     std::cout << "S<" << x << ">\n";
//   }
// };

// template<size_t>
// struct E {};

// template<>
// struct E<2> {
//   int x;
// };

// bool is_odd(const E<2>& value, S<3>&) noexcept {
//   std::cout << "is_odd(" << value.x << ")\n";
//   return value.x % 2;
// }

// bool is_even(const S<3>&, E<2> value) noexcept {
//   std::cout << "is_even(" << value.x << ")\n";
//   return !(value.x % 2);
// }

// bool state_guard1(S<1>) {
//   std::cout << "state_guard1\n";
//   return true;
// }

// bool state_guard0(S<0>) {
//   std::cout << "state_guard0\n";
//   return true;
// }

// struct SmTable {
//   constexpr auto operator()() const noexcept {
//     return Edges::v2::transition(
//         (*state<S<0>>)[state_guard0] == state<S<1>>, /**/
//         state<S<1>>[state_guard1] == state<S<3>>,    /**/
//         state<S<1>> + event<E<1>> == state<S<2>>,    /**/
//         state<S<2>> + event<E<2>> == state<S<3>>,
//         state<S<3>> + event<E<2>>[is_odd] == state<S<1>>,
//         state<S<3>> + event<E<2>>[is_even] == state<S<2>>,
//         state<S<2>> + event<E<3>> == !state<S<4>>, /**/
//         state<S<3>> + event<E<3>> == state<S<4>>);
//   }
// };

// using SmTable = SmTable;

// using FullTable = ExtractTransitionTable<SmTable>;
// using AutoTable = TL::Filter<isAutoEdge_t, FullTable>;

// using ListInit = ExtractInitV<FullTable>;
// using ListFinal = ExtractFinalV<FullTable>;
// using Vertices = ExtractStates<FullTable>;

// using InternalState = AnyState<Vertices>;

// using CurrentState = S<3>;
// using TargetState = S<3>;
// using CurrentEvent = E<2>;
// static InternalState s; // = IntState<CurrentState>{};
// static CurrentEvent e{1};

// template<int ind>
// struct PrintValid {
//   void operator()() const noexcept {
//     std::cout << "hasValidEdgesAt = "
//               << hasValidAutoEdgesAt<FullTable, S<ind>> << '\n';
//   }
// };

// void test() {
//   int res = -1;
//   res = std::visit(
//       detail::ProcessVisitor<FullTable, InternalState, CurrentEvent>(s, e), s);
//   IntState<TargetState>* ptr = std::get_if<IntState<TargetState>>(&s);
//   std::cout << "\nTest\n";
//   std::cout << "res = " << res << '\n';
//   std::cout << "ptr = " << ptr << '\n';

//   SM<SmTable> sm;
//   std::cout << "isStarted = " << sm.isStarted() << '\n';
//   sm.start();
//   std::cout << "isStarted = " << sm.isStarted() << '\n';
//   sm.start();
//   sm.start<S<2>>(S<2>{});
//   std::cout << "isState = " << sm.isState<S<2>>() << '\n';
//   res = sm.process(E<2>{2});
//   std::cout << "is accepted = " << res << '\n';
//   std::cout << "isState = " << sm.isState<S<3>>() << '\n';
//   std::cout << "isComplete = " << sm.isComplete() << '\n';
//   res = sm.process(E<2>{2});
//   std::cout << "is accepted = " << res << '\n';
//   std::cout << "isState = " << sm.isState<S<2>>() << '\n';
//   std::cout << "isComplete = " << sm.isComplete() << '\n';
//   res = sm.process(E<3>{});
//   std::cout << "is accepted = " << res << '\n';
//   std::cout << "isState = " << sm.isState<S<4>>() << '\n';
//   std::cout << "isComplete = " << sm.isComplete() << '\n';
//   res = sm.process(E<3>{});
//   std::cout << "is accepted = " << res << '\n';
//   std::cout << "isState = " << sm.isState<S<4>>() << '\n';
//   std::cout << "isComplete = " << sm.isComplete() << '\n';
//   std::cout << "isStarted = " << sm.isStarted() << '\n';

//   using Loop::From;
//   using Loop::To;
//   Loop::For<From{0}, To{5}>::Do<PrintValid>();
//   std::cout << "hasValidAutoEdges = " << hasValidAutoEdges<FullTable> << '\n';
// }

// } // namespace Edges

// namespace TupleTest {
// using namespace ext;
// using Values::Forward;
// using Values::ForwardAsTuple;
// using Values::Get;
// using Values::Tuple;
// using Values::TypeAt;

// template<class T>
// void print_one(T&& x) {
//   std::cout << "x = " << Get<0>(x) << '\n';
// }
// template<class... Ts>
// void print(Ts&&... args) {
//   using T = Tuple<Ts&&...>;
//   print_one(T(Forward<Ts>(args)...));
// }

// void test() {
//   int w = 1;
//   double u = 2.2;
//   print(2, u);

//   Tuple<> x;
//   Tuple<int&> yy{w};
//   Tuple<int> y(2);
//   Tuple<int, double> z(1, 2.1);
//   std::cout << "z(0) = " << Get<0>(z) << '\n';
//   std::cout << "z(1) = " << Get<1>(z) << '\n';
//   std::cout << "y(0) = " << Get<0>(y) << '\n';
//   using T1 = Tuple<int, double, char>;
//   // std::cout << "y(1) = " << Get<1>(y) << '\n';
//   // Print<TypeAt<T1, 0>>;
// }
// } // namespace TupleTest

// namespace TypeName {
// using namespace ext;
// using Values::StringLiteral;

// namespace detail {
// template<class T, int... inds>
// constexpr auto get_type_name(const char* ptr, EL::List<int, inds...>) {
//   static const char str[sizeof...(inds) + 1] = {ptr[inds]..., '\0'};
//   return str;
// }
// } // namespace detail

// template<class T>
// constexpr const char* get_type_name() {
// #if defined(__GNUC__)
//   static constexpr int cexpr_l = 9;
//   static constexpr int ret_l = 11;
//   static constexpr int namesp_l = 8;
//   static constexpr int fname_l = 15;
//   static constexpr int withT_l = 9;
//   static constexpr int indentation =
//       cexpr_l + 1 + ret_l + 1 + namesp_l + 2 + fname_l + 1 + withT_l + 1;
//   return detail::get_type_name<T>(
//       __PRETTY_FUNCTION__,
//       ext::EL::MakeList<int, indentation,
//                         (static_cast<int>(sizeof(__PRETTY_FUNCTION__)) - 2)>{});
// #else
//   return "";
// #endif
// }
// // #if defined(_MSC_VER) && !defined(__clang__)
// // return detail::get_type_name<T, 65>(
// //     __FUNCSIG__, make_index_sequence<sizeof(__FUNCSIG__) - 65 - 8>{});
// // #elif defined(__clang__) && (__clang_major__ >= 12)
// // return detail::get_type_name<T, 50>(
// //     __PRETTY_FUNCTION__,
// //     make_index_sequence<sizeof(__PRETTY_FUNCTION__) - 50 - 2>{});
// // #elif defined(__clang__)
// // return detail::get_type_name<T, 63>(
// //     __PRETTY_FUNCTION__,
// //     make_index_sequence<sizeof(__PRETTY_FUNCTION__) - 63 - 2>{});
// // #elif defined(__GNUC__)
// // return detail::get_type_name<T, 69>(
// //     __PRETTY_FUNCTION__,
// //     make_index_sequence<sizeof(__PRETTY_FUNCTION__) - 69 - 2>{});
// // #elif defined(__ICCARM__)
// // return detail::get_type_name<T, 72>(
// //     __PRETTY_FUNCTION__,
// //     make_index_sequence<sizeof(__PRETTY_FUNCTION__) - 72 - 2>{});
// // #endif

// class A {};

// template<StringLiteral str>
// struct B {};

// void test() {
//   static constexpr const char str[] = "Hello";
//   std::cout << "length = " << std::char_traits<char>::length(str) << '\n';
//   // using Z = B<get_type_name<A>()>;
//   // Z b;
//   const char* p = get_type_name<A>();
//   std::cout << "Type Name = \"" << p << "\"";
// }
// } // namespace TypeName

namespace StateMachine {
using namespace ext;
using namespace ext::SM;

using SM::event;
using SM::state;

void action0() {
}

bool always_true() noexcept {
  return true;
}

template<size_t x>
struct S {
  S() {
    std::cout << "S<" << x << ">\n";
  }
};

template<size_t>
struct E {};

template<>
struct E<2> {
  int x;
};

bool is_odd(const E<2>& value, S<3>&) noexcept {
  std::cout << "is_odd(" << value.x << ")\n";
  return value.x % 2;
}

bool is_even(const S<3>&, E<2> value) noexcept {
  std::cout << "is_even(" << value.x << ")\n";
  return !(value.x % 2);
}

bool state_guard1(S<1>) {
  std::cout << "state_guard1\n";
  return true;
}

bool state_guard0(S<0>) {
  std::cout << "state_guard0\n";
  return true;
}

bool state_guard2(S<2>) {
  std::cout << "state_guard2\n";
  return true;
}
namespace v3 {
struct SmTable {
  constexpr auto operator()() const noexcept {
    return SM::transition(action0 >>= state<S<0>> >>= action0,      /**/
                          action0 >>= state<S<0>>,                  /**/
                          state<S<0>> >>= action0,                  /**/
                          action0 <<= state<S<0>> <<= action0,      /**/
                          action0 <<= state<S<0>>,                  /**/
                          state<S<0>> <<= action0,                  /**/
                          state<S<0>>,                              /**/
                          state<S<1>>[state_guard1] == state<S<3>>, /**/
                          state<S<1>> + event<E<1>> == state<S<2>>, /**/
                          state<S<2>> + event<E<2>> == state<S<3>>, /**/
                          // event<E<1>>,                              /**/
                          state<S<2>> + event<E<1>>[state_guard2] / action0,
                          state<S<3>> + event<E<2>>[is_odd] == state<S<1>>,
                          state<S<3>> + event<E<2>>[is_even] == state<S<2>>,
                          state<S<2>> + event<E<3>> == !state<S<4>>, /**/
                          state<S<3>> + event<E<3>> == state<S<4>>,
                          (*state<S<0>>)[state_guard0] == state<S<1>> /**/
    );
  }
};
} // namespace v3

} // namespace StateMachine

struct Reg;
struct Init;
struct Fin;

namespace StateMachine {

template<class TList1, class TList2>
struct ProdImpl {
  template<class T>
  struct Pairs_t {
    template<class U>
    using PairWithU = TL::List<T, U>;
    using type = TL::Map<PairWithU, TList2>;
  };
  template<class T>
  using Pairs = typename Pairs_t<T>::type;
  using type = TL::Join<TL::Map<Pairs, TList1>>;
};
template<class TList1, class TList2>
using Prod = typename ProdImpl<TList1, TList2>::type;

using Loop::From;
using Loop::Step;
using Loop::To;

template<class Pair>
struct IsConvertible : std::is_convertible<TL::First<Pair>, TL::Second<Pair>> {
};

void test() {
  constexpr auto a00 = state<S<0>> + event<E<0>>[state_guard0] / action0;
  constexpr auto a01 = state<S<0>> + event<E<0>>[state_guard0];
  constexpr auto a02 = state<S<0>> + event<E<0>> / action0;
  constexpr auto a03 = state<S<0>> + event<E<0>>;
  constexpr auto a04 = state<S<0>>[state_guard0] / action0;
  constexpr auto a05 = state<S<0>>[state_guard0];
  constexpr auto a06 = state<S<0>> / action0;
  constexpr auto a07 = state<S<0>>;
  constexpr auto a10 = *state<S<0>> + event<E<0>>[state_guard0] / action0;
  constexpr auto a11 = *state<S<0>> + event<E<0>>[state_guard0];
  constexpr auto a12 = *state<S<0>> + event<E<0>> / action0;
  constexpr auto a13 = *state<S<0>> + event<E<0>>;
  constexpr auto a14 = (*state<S<0>>)[state_guard0] / action0;
  constexpr auto a15 = (*state<S<0>>)[state_guard0];
  constexpr auto a16 = *state<S<0>> / action0;
  constexpr auto a17 = *state<S<0>>;
  constexpr auto ev0 = event<E<0>>[state_guard0] / action0;
  constexpr auto ev1 = event<E<0>>[state_guard0];
  constexpr auto ev2 = event<E<0>> / action0;
  constexpr auto ev3 = event<E<0>>;
  using ListS =
      TL::List<Values::TypeOf<a00>, Values::TypeOf<a01>, Values::TypeOf<a02>,
               Values::TypeOf<a03>, Values::TypeOf<a04>, Values::TypeOf<a05>,
               Values::TypeOf<a06>, Values::TypeOf<a07>>;
  using ListE = TL::List<Values::TypeOf<ev0>, Values::TypeOf<ev1>,
                         Values::TypeOf<ev2>, Values::TypeOf<ev3>>;
  using ProdList = Prod<ListE, ListE>;
  // print<ProdList, TL::List<>>();
  using ResList = AL::FromTList<TL::Map<IsConvertible, ProdList>>;
  std::cout << "ResList = \n" << ResList{} << '\n';
  // using pr = TL::Front<ProdSE>;
  // print<pr, TL::List<>>();

  // print<ProdSE, TL::List<>>();
  using SM = SM::StateMachine<v3::SmTable>;
  SM sm0;
  // sm0.start();
  // std::cout << "isStarted sm0 = " << sm0.isStarted() << '\n';
  // SM sm = std::move(sm0);
  // std::cout << "isStarted sm0 = " << sm0.isStarted() << '\n';
  // bool res;
  // std::cout << "isStarted = " << sm.isStarted() << '\n';
  // sm.start();
  // std::cout << "isStarted = " << sm.isStarted() << '\n';
  // sm.start();
  // sm.start<S<2>>(S<2>{});
  // std::cout << "isState = " << sm.isAt<S<2>>() << '\n';
  // res = sm.process(E<2>{2});
  // std::cout << "is accepted = " << res << '\n';
  // std::cout << "isState = " << sm.isAt<S<3>>() << '\n';
  // std::cout << "isComplete = " << sm.isComplete() << '\n';
  // res = sm.process(E<2>{2});
  // std::cout << "is accepted = " << res << '\n';
  // std::cout << "isState = " << sm.isAt<S<2>>() << '\n';
  // std::cout << "isComplete = " << sm.isComplete() << '\n';
  // res = sm.process(E<1>{});
  // std::cout << "is accepted = " << res << '\n';
  // std::cout << "isState = " << sm.isAt<S<2>>() << '\n';
  // std::cout << "isComplete = " << sm.isComplete() << '\n';
  // res = sm.process(E<3>{});
  // std::cout << "is accepted = " << res << '\n';
  // std::cout << "isState = " << sm.isAt<S<4>>() << '\n';
  // std::cout << "isComplete = " << sm.isComplete() << '\n';
  // res = sm.process(E<3>{});
  // std::cout << "is accepted = " << res << '\n';
  // std::cout << "isState = " << sm.isAt<S<4>>() << '\n';
  // std::cout << "isComplete = " << sm.isComplete() << '\n';
  // std::cout << "isStarted = " << sm.isStarted() << '\n';
}
} // namespace StateMachine

// namespace SM2 {
// using namespace ext;
// using namespace ext::SM;

// template<int x>
// struct S {
//   S() {
//     std::cout << "S<" << x << ">()\n";
//   }
//   S(const S&) {
//     std::cout << "S<" << x << ">(const S&)\n";
//   }
//   S(S&&) noexcept {
//     std::cout << "S<" << x << ">(S&&) noexcept\n";
//   }
//   S& operator=(const S&) {
//     std::cout << "operator=(const S<" << x << ">&)\n";
//     return *this;
//   }
//   S& operator=(S&&) noexcept {
//     std::cout << "operator=(S<" << x << ">&&) noexcept\n";
//     return *this;
//   }
//   ~S() {
//     std::cout << "~S<" << x << ">()\n";
//   }
// };

// template<int x>
// struct E {
//   E() {
//     std::cout << "E<" << x << ">()\n";
//   }
//   E(const E&) {
//     std::cout << "E<" << x << ">(const E&)\n";
//   }
//   E(E&&) noexcept {
//     std::cout << "E<" << x << ">(E&&) noexcept\n";
//   }
//   E& operator=(const E&) {
//     std::cout << "operator=(const E<" << x << ">&)\n";
//     return *this;
//   }
//   E& operator=(E&&) noexcept {
//     std::cout << "operator=(E<" << x << ">&&) noexcept\n";
//     return *this;
//   }
//   ~E() {
//     std::cout << "~E<" << x << ">()\n";
//   }
// };

// static int entry_cnt = 0;
// static int exit_cnt = 0;

// template<int x>
// void on_exit() {
//   ++exit_cnt;
//   std::cout << "on_exit S<" << x << ">()\n";
// }
// template<int x>
// void on_entry() {
//   ++entry_cnt;
//   std::cout << "on_entry S<" << x << ">()\n";
// }
// template<int from, int to, int event>
// bool pass() {
//   std::cout << "Guard: S<" << from << "> -> S<" << to << "> by E<" << event
//             << ">: true\n";
//   return true;
// }
// template<int from, int to, int event>
// bool abort() {
//   std::cout << "Guard: S<" << from << "> -> S<" << to << "> by E<" << event
//             << ">: false\n";
//   return false;
// }
// template<int from, int to, int event>
// void action() {
//   std::cout << "Action: S<" << from << "> -> S<" << to << "> by E<" << event
//             << ">\n";
// }
// // need to prohibit the following anonymous self transition
// // state<S<2>> / action<2, 0, 2>
// struct SmTable {
//   constexpr auto operator()() const noexcept {
//     return SM::transition(
//         state<S<0>> <<= on_entry<0>, state<S<0>> >>= on_exit<0>,
//         state<S<1>> <<= on_entry<1>, state<S<1>> >>= on_exit<1>, *state<S<0>>,
//         state<S<0>> + event<E<0>>[abort<0, 1, 0>] / action<0, 1, 0> ==
//             state<S<1>>,
//         state<S<0>> + event<E<1>>[pass<0, 1, 1>] / action<0, 1, 1> ==
//             state<S<1>>);
//   }
// };

// void test() {
//   {
//     using SM = SM::StateMachine<SmTable>;
//     SM sm;
//     std::cout << "start() ->\n";
//     sm.start();
//     std::cout << "start() <-\n";
//     // std::cout << "start() ->\n";
//     // sm.start();
//     // std::cout << "start() <-\n";
//     std::cout << "process() ->\n";
//     sm.process(E<0>{});
//     std::cout << "process() <-\n";
//     std::cout << "process() ->\n";
//     sm.process(E<1>{});
//     std::cout << "process() <-\n";
//     std::cout << "operations ->\n";
//     SM sm1;
//     std::cout << "start() <-\n";
//     sm1.start();
//     std::cout << "start() ->\n";
//     sm1 = std::move(sm);
//     std::cout << "operations <-\n";
//   }
//   std::cout << "entry_cnt = " << entry_cnt << '\n';
//   std::cout << "exit_cnt = " << exit_cnt << '\n';
// }
// } // namespace SM2

// namespace SM3 {
// using namespace ext;
// using namespace ext::SM;

// using RenameList =
//     TL::List<TL::List<Core::Regular, ::Reg>, TL::List<Core::Initial, ::Init>,
//              TL::List<Core::Final, ::Fin>>;

// template<int x>
// struct S {
//   S() {
//     std::cout << "S<" << x << ">()\n";
//   }
//   S(const S&) {
//     std::cout << "S<" << x << ">(const S&)\n";
//   }
//   S(S&&) noexcept {
//     std::cout << "S<" << x << ">(S&&) noexcept\n";
//   }
//   S& operator=(const S&) {
//     std::cout << "operator=(const S<" << x << ">&)\n";
//     return *this;
//   }
//   S& operator=(S&&) noexcept {
//     std::cout << "operator=(S<" << x << ">&&) noexcept\n";
//     return *this;
//   }
//   ~S() {
//     std::cout << "~S<" << x << ">()\n";
//   }
// };

// template<int x>
// struct E {
//   E() {
//     std::cout << "E<" << x << ">()\n";
//   }
//   E(const E&) {
//     std::cout << "E<" << x << ">(const E&)\n";
//   }
//   E(E&&) noexcept {
//     std::cout << "E<" << x << ">(E&&) noexcept\n";
//   }
//   E& operator=(const E&) {
//     std::cout << "operator=(const E<" << x << ">&)\n";
//     return *this;
//   }
//   E& operator=(E&&) noexcept {
//     std::cout << "operator=(E<" << x << ">&&) noexcept\n";
//     return *this;
//   }
//   ~E() {
//     std::cout << "~E<" << x << ">()\n";
//   }
// };

// template<int x, class = std::enable_if_t<(x != 2)>>
// bool Guard(S<x>& source, const E<x>& event, S<x + 1>& target) {
//   /*do something*/
//   return true;
// }

// template<int x, class = std::enable_if_t<(x == 2)>>
// bool Guard(S<x>& source, const E<x>& event, S<x - 1>& target) {
//   return true;
// }

// static int entry_cnt = 0;
// static int exit_cnt = 0;

// template<int x>
// void on_exit() {
//   ++exit_cnt;
//   std::cout << "on_exit S<" << x << ">()\n";
// }
// template<int x>
// void on_entry() {
//   ++entry_cnt;
//   std::cout << "on_entry S<" << x << ">()\n";
// }
// template<int from, int to, int event>
// bool pass() {
//   std::cout << "Guard: S<" << from << "> -> S<" << to << "> by E<" << event
//             << ">: true\n";
//   return true;
// }
// template<int from, int to, int event>
// bool abort() {
//   std::cout << "Guard: S<" << from << "> -> S<" << to << "> by E<" << event
//             << ">: false\n";
//   return false;
// }
// template<int from, int to, int event>
// void action() {
//   std::cout << "Action: S<" << from << "> -> S<" << to << "> by E<" << event
//             << ">\n";
// }

// struct SmTable {
//   constexpr auto operator()() const noexcept {
//     return SM::transition(*state<S<0>>);
//   }
// };

// using ListV = AL::List<state<S<0>>, event<E<0>>, pass<0, 1, 0>, action<0, 1, 0>,
//                        state<S<1>>>;
// using ListT = TL::Map<TL::List, TL::FromAList<ListV>>;
// using PListT = TL::Map<TL::PowerSet, ListT>;

// using List1 =
//     TL::Map<TL::PowerSet,
//             TL::Map<TL::List, TL::List<int, float, char, double, bool>>>;

// template<class TList1, class TList2>
// struct ProdImpl {
//   template<class T>
//   struct Pairs_t {
//     template<class U>
//     using PairWithU = TL::List<T, U>;
//     using type = TL::Map<PairWithU, TList2>;
//   };
//   template<class T>
//   using Pairs = typename Pairs_t<T>::type;
//   using type = TL::Join<TL::Map<Pairs, TList1>>;
// };
// template<class TList1, class TList2>
// using Prod = typename ProdImpl<TList1, TList2>::type;

// template<class A, class B>
// struct BinProd_t {
//   using type = TL::Map<TL::Join, Prod<A, TL::Map<TL::List, B>>>;
// };
// template<class A, class B>
// using BinProd = typename BinProd_t<A, B>::type;
// using UList = TL::PowerSet<TL::List<>>;

// // using Res = TL::FoldL<BinProd, UList, List1>;

// using ArgList = TL::FoldL<BinProd, UList, PListT>;
// using Node = TL::Front<ArgList>;

// using EPart = TL::Slice<Node, EL::List<int, 1, 2, 3>>;

// template<class E, class G>
// struct AttachG {
//   static_assert(TL::isNonEmptyList<E>, "UPS!");

//   template<class E1, class G1>
//   struct AttachG_T {
//     static constexpr auto event = TL::Front<E1>::value;
//     static constexpr auto guard = TL::Front<G1>::value;
//     using type = TL::List<Values::MakeValue<event[guard]>>;
//   };
//   using type = Logic::IfElse_u<TL::isEmpty<G>, Type_t<E>, AttachG_T<E, G>>;
// };

// template<class EG, class A>
// struct AttachA {
//   static_assert(TL::isNonEmptyList<EG>, "UPS!");

//   template<class EG1, class A1>
//   struct AttachA_T {
//     static constexpr auto eg = TL::Front<EG1>::value;
//     static constexpr auto action = TL::Front<A1>::value;
//     using type = TL::List<Values::MakeValue<eg / action>>;
//   };
//   using type = Logic::IfElse_u<TL::isEmpty<A>, Type_t<EG>, AttachA_T<EG, A>>;
// };

// template<class Triple>
// struct AttachToLeft {
//   using SE = TL::At<Triple, 0>;
//   static_assert(!TL::isEmpty<SE>, "UPS!");
//   using G = TL::At<Triple, 1>;
//   using A = TL::At<Triple, 2>;
//   using SEG = typename AttachG<SE, G>::type;
//   using SEGA = typename AttachA<SEG, A>::type;
//   using type = SEGA;
// };

// template<class S, class EGA>
// struct AttachS {
//   static_assert(TL::isNonEmptyList<EGA>, "UPS!");
//   template<class S1, class EGA1>
//   struct AttachS_T {
//     static constexpr auto s = TL::Front<S1>::value;
//     static constexpr auto ega = TL::Front<EGA1>::value;
//     using type = TL::List<Values::MakeValue<s + ega>>;
//   };

//   using type = Logic::IfElse_u<TL::isEmpty<S>, Type_t<EGA>, AttachS_T<S, EGA>>;
// };

// template<class SEGA, class T>
// struct AttachT {
//   static_assert(TL::isNonEmptyList<SEGA>, "UPS!");
//   template<class SEGA1, class T1>
//   struct AttachT_T {
//     static constexpr auto sega = TL::Front<SEGA1>::value;
//     static constexpr auto t = TL::Front<T1>::value;
//     using type = TL::List<Values::MakeValue<sega == t>>;
//   };
//   using type =
//       Logic::IfElse_u<TL::isEmpty<T>, Type_t<SEGA>, AttachT_T<SEGA, T>>;
// };

// template<class Node, bool isEventEmpty = TL::isEmpty<TL::At<Node, 1>>>
// struct Compose_t {
//   static_assert(!TL::isEmpty<TL::At<Node, 1>>, "UPS!");
//   using ENode = TL::Slice<Node, EL::List<int, 1, 2, 3>>;
//   using EGA = typename AttachToLeft<ENode>::type;
//   using S = TL::At<Node, 0>;
//   using SEGA = typename AttachS<S, EGA>::type;
//   using T = TL::At<Node, 4>;
//   using type = typename AttachT<SEGA, T>::type;
// };

// template<class Node>
// struct Compose_t<Node, true> {
//   static_assert(TL::isEmpty<TL::At<Node, 1>>, "UPS!");
//   using SNode = TL::Slice<Node, EL::List<int, 0, 2, 3>>;
//   using SGA = typename AttachToLeft<SNode>::type;
//   using T = TL::At<Node, 4>;
//   using type = typename AttachT<SGA, T>::type;
// };

// template<class Node>
// using Compose = typename Compose_t<Node>::type;

// template<class Node, bool isEventEmpty = TL::isEmpty<TL::At<Node, 1>>>
// struct SemiCompose_t {
//   static_assert(!TL::isEmpty<TL::At<Node, 1>>, "UPS!");
//   using ENode = TL::Slice<Node, EL::List<int, 1, 2, 3>>;
//   using EGA = typename AttachToLeft<ENode>::type;
//   using S = TL::At<Node, 0>;
//   using SEGA = typename AttachS<S, EGA>::type;
//   using type = SEGA;
// };

// template<class Node>
// struct SemiCompose_t<Node, true> {
//   static_assert(TL::isEmpty<TL::At<Node, 1>>, "UPS!");
//   using SNode = TL::Slice<Node, EL::List<int, 0, 2, 3>>;
//   using SGA = typename AttachToLeft<SNode>::type;
//   using type = SGA;
// };

// // template<class Node>
// // using SemiCompose = typename SemiCompose_t<Node>::type;

// // template<class Node>
// // struct IsCorrect
// //     : Logic::And_w<TL::isList_t<Node>,
// //                    Logic::Or_w<TL::isNonEmptyList_w<TL::At_t<Node, 0>>,
// //                                TL::isNonEmptyList_w<TL::At_t<Node, 1>>>> {};

// // template<class Node>
// // struct IsCorrect1 : Logic::And_w<TL::isList_t<Node>,
// //                                  TL::isNonEmptyList_w<TL::At_t<Node, 0>>> {};

// // using ArgList1G = TL::Filter<IsCorrect1, ArgList>;
// // using ExprList1 = TL::NoDuplicates<TL::Join<TL::Map<Compose, ArgList1G>>>;
// // using AExprList1 = AL::FromTList<ExprList1>;

// // using ArgListG = TL::Filter<IsCorrect, ArgList>;
// // using ExprList = TL::NoDuplicates<TL::Join<TL::Map<SemiCompose, ArgListG>>>;
// // using AExprList = AL::FromTList<ExprList>;

// void test() {
//   // std::cout << "AExprList1.size = " << AL::Size<AExprList1> << '\n';
//   // std::cout << "AExprList.size = " << AL::Size<AExprList> << '\n';
//   // PrintI<Values::MakeValue<state<S<0>>>>;
//   // print<AExprList1, RenameList>();
//   {
//     using SM = SM::StateMachine<SmTable>;
//     SM sm;
//     std::cout << "start() ->\n";
//     sm.start();
//     std::cout << "start() <-\n";
//   }
//   std::cout << "entry_cnt = " << entry_cnt << '\n';
//   std::cout << "exit_cnt = " << exit_cnt << '\n';
// }
// } // namespace SM3

// namespace SM4 {
// using namespace ext;
// using namespace ext::SM;

// using RenameList =
//     TL::List<TL::List<Core::Regular, ::Reg>, TL::List<Core::Initial, ::Init>,
//              TL::List<Core::Final, ::Fin>>;

// template<int x>
// struct S {
//   S() {
//     std::cout << "S<" << x << ">()\n";
//   }
//   S(const S&) {
//     std::cout << "S<" << x << ">(const S&)\n";
//   }
//   S(S&&) noexcept {
//     std::cout << "S<" << x << ">(S&&) noexcept\n";
//   }
//   S& operator=(const S&) {
//     std::cout << "operator=(const S<" << x << ">&)\n";
//     return *this;
//   }
//   S& operator=(S&&) noexcept {
//     std::cout << "operator=(S<" << x << ">&&) noexcept\n";
//     return *this;
//   }
//   ~S() {
//     std::cout << "~S<" << x << ">()\n";
//   }
// };

// template<int x>
// struct E {
//   E() {
//     std::cout << "E<" << x << ">()\n";
//   }
//   E(const E&) {
//     std::cout << "E<" << x << ">(const E&)\n";
//   }
//   E(E&&) noexcept {
//     std::cout << "E<" << x << ">(E&&) noexcept\n";
//   }
//   E& operator=(const E&) {
//     std::cout << "operator=(const E<" << x << ">&)\n";
//     return *this;
//   }
//   E& operator=(E&&) noexcept {
//     std::cout << "operator=(E<" << x << ">&&) noexcept\n";
//     return *this;
//   }
//   ~E() {
//     std::cout << "~E<" << x << ">()\n";
//   }
// };

// static int entry_cnt = 0;
// static int exit_cnt = 0;

// template<int x>
// void on_exit() {
//   ++exit_cnt;
//   std::cout << "on_exit S<" << x << ">()\n";
// }
// template<int x>
// void on_entry() {
//   ++entry_cnt;
//   std::cout << "on_entry S<" << x << ">()\n";
// }
// template<int from, int to, int event>
// bool pass() {
//   std::cout << "Guard: S<" << from << "> -> S<" << to << "> by E<" << event
//             << ">: true\n";
//   return true;
// }
// template<int from, int to, int event>
// bool abort() {
//   std::cout << "Guard: S<" << from << "> -> S<" << to << "> by E<" << event
//             << ">: false\n";
//   return false;
// }
// template<int from, int to, int event>
// void action() {
//   std::cout << "Action: S<" << from << "> -> S<" << to << "> by E<" << event
//             << ">\n";
// }

// struct SmTable {
//   constexpr auto operator()() const noexcept {
//     return transition(*state<S<0>>, on_entry<0> >>= state<S<0>>,
//                       state<S<0>> >>= on_exit<0>,
//                       on_entry<0> >>= state<S<0>> >>= on_exit<0>, state<S<1>>);
//   }
// };

// using Data = Convert::ExtractTransitionData<SmTable>;
// using EnExList = Convert::EnExList<Data>;
// using Edges = Convert::EdgeList<Data>;
// using States = Convert::ExtractStates<Data>;
// using St = TL::Front<States>;

// template<class Node>
// using IsOnEntryNonTrivial =
//     Logic::Not_w<DSL::StateOp::isOnEntryTrivial_t<Node>>;

// using SNodes = TL::Filter<DSL::StateOp::Bind<St>::template isSame_t, EnExList>;
// using SEntryNonT = TL::Filter<IsOnEntryNonTrivial, SNodes>;
// using SJustEntryNonT = TL::Map<DSL::StateOp::OnEntryW, SEntryNonT>;
// using USJustEntryNonT = TL::NoDuplicates<SJustEntryNonT>;

// template<class R>
// using OnEntryList = TL::NoDuplicates<
//     TL::Map<DSL::StateOp::OnEntryW,
//             TL::Filter<IsOnEntryNonTrivial,
//                        TL::Filter<DSL::StateOp::Bind<R>::template isSame_t,
//                                   EnExList>>>>;

// using Empty = TL::EmptyLike<EnExList>;
// using LNoAction = TL::MakeLike<Core::NoAction, Empty>;

// using OnEntryActions = TL::Map<OnEntryList, States>;
// template<class List>
// using AddTrivialAction =
//     Logic::IfElse_u<TL::isEmpty<List>, Values::Type_t<Core::NoAction>,
//                     TL::Front_t<List>>;
// using OnEntryActionList1 = TL::Map<AddTrivialAction, OnEntryActions>;
// // using OnEntryActionList = TL::Join<OnEntryActionList1>;

// using List1 = TL::List<>;
// using Pairs1 = TL::PairSet<List1>;

// template<template<class...> class F, class... Ts>
// struct TBind {
//   template<class... Args>
//   using type = F<Ts..., Args...>;
// };

// template<class T>
// struct IsInt_t : TBind<areSame2_t, int>::template type<T> {};

// template<class T>
// constexpr bool IsInt = IsInt_t<T>::value;

// // a -> Wa
// template<class T>
// struct Pure0 {
//   using Extract = T;
// };

// // a -> Wa
// template<class T>
// using Pure = Pure0<T>;

// // (a->b) -> W(a->b)
// template<template<class> class F>
// struct Pure1 {
//   template<class T>
//   using Extract = F<T>;
// };

// // (a->b->c) -> W(a->b->c)
// template<template<class, class> class F>
// struct Pure2 {
//   template<class T, class U>
//   using Extract = F<T, U>;
// };

// // a -> Wa
// template<class T>
// using Return0 = Pure0<T>;

// // a -> Wa
// template<class T>
// using Return = Pure<T>;

// // (a->b) -> W(a->b)
// template<template<class> class F>
// using Return1 = Pure1<F>;

// // (a->b->c) -> W(a->b->c)
// template<template<class, class> class F>
// using Return2 = Pure2<F>;

// // Wa -> a
// template<class WT>
// using Join = typename WT::Extract;

// // ((b->c)->(a->b)->W(a->c)) -> W(b->c) -> W(a->b) -> W(a->c)

// // Compose does not exist
// // pure(f.g)
// // (b->c) -> (a->b) -> W(a->c)
// template<template<class> class F, template<class> class G>
// struct PureCompose2 {
//   template<class T>
//   using Extract = F<G<T>>;
// };

// // W(a->b) -> Wa -> Wb
// template<class WF, class WT>
// struct Ap {
//   using Extract = WF::template Extract<typename WT::Extract>;
// };

// // W(a->b) -> Wa -> b
// // W(a->Wb) -> Wa -> Wb
// template<class WF, class WT>
// using EAp = typename Ap<WF, WT>::Extract;

// // W((b->c)->(a->b)->(a->c)) -> W(b->c) -> W(a->b) ->W(a->c)
// template<class WF, class WT, class WU>
// struct Ap2 {
//   using Extract =
//       WF::template Extract<WT::template Extract, WU::template Extract>;
// };

// // template<class WF, class WU>
// // struct ApCompose : Ap2<PureCompose2, WF, WU> {};

// // (a->b) -> Wa -> Wb
// template<template<class> class F, class WT>
// struct FMap {
//   using Extract = F<typename WT::Extract>;
// };

// // (a->Wb) -> Wa -> Wb
// template<template<class> class F, class WT>
// struct Bind : F<typename WT::Extract> {};

// // (a->Wb) -> Wa -> Wb
// template<template<class> class F, class WT>
// using Bind10 = Bind<F, WT>;

// // (a->b->Wc) -> Wa -> Wb -> Wc
// template<template<class, class> class F, class WT, class WU>
// struct Bind200 : F<typename WT::Extract, typename WU::Extract> {};

// // ((b->c)->(a->b)->W(a->c)) -> W(b->c) -> W(a->b) -> W(a->c)
// template<template<template<class> class, template<class> class> class F,
//          class WT, class WU>
// struct Bind211 : F<WT::template Extract, WU::template Extract> {};

// // W(b->c) -> W(a->b) -> W(a->c)
// template<class WT, class WU>
// struct DotCompose : Bind211<PureCompose2, WT, WU> {};

// template<template<class> class... Fs>
// struct PureKleisli {};

// // (b->Wc) -> (a->Wb) -> W(a->Wc)
// template<template<class> class F1, template<class> class... Fs>
// struct PureKleisli<F1, Fs...> {
//   template<class T>
//   using Extract = Bind<F1, typename PureKleisli<Fs...>::template Extract<T>>;
// };

// // a -> WWa
// template<>
// struct PureKleisli<> {
//   template<class T>
//   using Extract = Pure<T>;
// };

// struct Type1 {
//   using Extract = int;
// };

// // a -> Wa
// template<class T>
// struct AddConst {
//   using Extract = const T;
// };

// // a -> Wa
// template<class T>
// struct AddVolatile {
//   using Extract = volatile T;
// };

// // a -> Wa
// template<class T>
// struct AddLRef {
//   using Extract = T&;
// };

// // a -> Wa
// template<class T>
// struct AddRRef {
//   using Extract = T&&;
// };

// void test() {
//   std::cout << "IsInt = " << IsInt<int> << '\n';
//   std::cout << "IsInt = " << IsInt<char> << '\n';
// }
// } // namespace SM4
