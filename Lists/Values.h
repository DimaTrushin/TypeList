#pragma once
#include "Logic.h"

#include <concepts>

namespace ext {
namespace Values {
//--------------------------------------------------------------------------------
// isOfType
//--------------------------------------------------------------------------------

namespace detail {
template<auto v, class T>
struct isOfTypeImpl
    : Logic::areSame2_t<std::remove_cv_t<decltype(v)>, std::remove_cv_t<T>> {};
} // namespace detail

template<auto v, class T>
struct isOfType_t : detail::isOfTypeImpl<v, T> {};

template<auto v, class T>
constexpr bool isOfType = isOfType_t<v, T>::value;

template<class Wv, class WT>
struct isOfType_w : isOfType_t<Wv::value, typename WT::type> {};

template<class Wv, class WT>
constexpr bool isOfType_u = isOfType_w<Wv, WT>::value;
//--------------------------------------------------------------------------------
// ClassValue ClassType
//--------------------------------------------------------------------------------

namespace detail {
template<class T>
concept ClassValue = requires(T t) {
  { T::value } -> std::convertible_to<typename T::value_type>;
};

template<class T>
concept ClassType = requires(T t) {
  typename T::type;
};
} // namespace detail
//--------------------------------------------------------------------------------
// Forget
//--------------------------------------------------------------------------------

namespace detail {

template<class... T>
struct ForgetTImpl : Type_t<void>, Int_t<0> {};

template<auto... v>
struct ForgetVImpl : Type_t<void>, Int_t<0> {};
} // namespace detail

template<class... T>
struct ForgetT_t : detail::ForgetTImpl<T...> {};

template<class... T>
using ForgetT = typename ForgetT_t<T...>::type;

template<class... W>
struct ForgetT_w : ForgetT_t<typename W::type...> {};

template<class... W>
using ForgetT_u = typename ForgetT_w<W...>::type;

template<class... T>
constexpr auto ForgetT_v = ForgetT_t<T...>::value;

template<auto... v>
struct ForgetV_t : detail::ForgetVImpl<v...> {};

template<auto... v>
using ForgetV = typename ForgetV_t<v...>::type;

template<class... W>
struct ForgetV_w : ForgetV_t<W::value...> {};

template<class... W>
using ForgetV_u = typename ForgetV_w<W...>::type;

template<auto... v>
constexpr auto ForgetV_v = ForgetV_t<v...>::value;
//--------------------------------------------------------------------------------
// hasType
//--------------------------------------------------------------------------------

namespace detail {

template<class T, class Flag = void>
struct hasTypeImpl : Bool_t<false> {};

template<class T>
struct hasTypeImpl<T, ForgetT<typename T::type>> : Bool_t<true> {};
} // namespace detail

template<class T>
struct hasType_t : detail::hasTypeImpl<T> {};

template<class T>
constexpr bool hasType = hasType_t<T>::value;

template<class W>
struct hasType_w : hasType_t<typename W::type> {};

template<class W>
constexpr bool hasType_u = hasType_w<W>::value;
//--------------------------------------------------------------------------------
// hasValue
//--------------------------------------------------------------------------------

namespace detail {

template<class T, class Flag = void>
struct hasValueImpl : Bool_t<false> {};

template<class T>
struct hasValueImpl<T, ForgetV<T::value>> : Bool_t<true> {};
} // namespace detail

template<class T>
struct hasValue_t : detail::hasValueImpl<T> {};

template<class T>
constexpr bool hasValue = hasValue_t<T>::value;

template<class W>
struct hasValue_w : hasValue_t<typename W::type> {};

template<class W>
constexpr bool hasValue_u = hasValue_w<W>::value;
//--------------------------------------------------------------------------------
// hasValueOfType
//--------------------------------------------------------------------------------

namespace detail {
template<class T, class R, class Flag = void>
struct hasValueOfTypeImpl : Bool_t<false> {};

template<class T, class R>
struct hasValueOfTypeImpl<T, R, ForgetV<T::value>> : isOfType_t<T::value, R> {};
} // namespace detail

template<class T, class R>
struct hasValueOfType_t : detail::hasValueOfTypeImpl<T, R> {};

template<class T, class R>
constexpr bool hasValueOfType = hasValueOfType_t<T, R>::value;

template<class WT, class WR>
struct hasValueOfType_w
    : hasValueOfType_t<typename WT::type, typename WR::type> {};

template<class WT, class WR>
constexpr bool hasValueOfType_u = hasValueOfType_w<WT, WR>::value;
//--------------------------------------------------------------------------------
// isValue, isBool, isChar, isUChar, isShort, isUShort, isInt, isUInt,
// isLongLong, isULongLong, isFloat, isDouble
//--------------------------------------------------------------------------------

namespace detail {
template<class T, class Flag = void>
struct isValueImpl : Bool_t<false> {};

template<class T>
struct isValueImpl<T, ForgetT<decltype(T::value), typename T::value_type>>
    : isOfType_t<T::value, typename T::value_type> {};

template<class T, class R, class Flag = void>
struct isValueOfTypeImpl : Bool_t<false> {};

template<class T, class R>
struct isValueOfTypeImpl<T, R,
                         ForgetT<decltype(T::value), typename T::value_type>>
    : Logic::And_t<isOfType<T::value, typename T::value_type>,
                   Logic::areSame2<std::remove_cv_t<typename T::value_type>,
                                   std::remove_cv_t<R>>> {};
} // namespace detail

template<class T>
struct isValue_t : detail::isValueImpl<T> {};

template<class T>
constexpr bool isValue = isValue_t<T>::value;

template<class W>
struct isValue_w : isValue_t<typename W::type> {};

template<class W>
constexpr bool isValue_u = isValue_w<W>::value;

template<class T>
struct isBool_t : detail::isValueOfTypeImpl<T, bool> {};

template<class T>
constexpr bool isBool = isBool_t<T>::value;

template<class W>
struct isBool_w : isBool_t<typename W::type> {};

template<class W>
constexpr bool isBool_u = isBool_w<W>::value;

template<class T>
struct isChar_t : detail::isValueOfTypeImpl<T, char> {};

template<class T>
constexpr bool isChar = isChar_t<T>::value;

template<class W>
struct isChar_w : isChar_t<typename W::type> {};

template<class W>
constexpr bool isChar_u = isChar_w<W>::value;

template<class T>
struct isUChar_t : detail::isValueOfTypeImpl<T, unsigned char> {};

template<class T>
constexpr bool isUChar = isUChar_t<T>::value;

template<class W>
struct isUChar_w : isUChar_t<typename W::type> {};

template<class W>
constexpr bool isUChar_u = isUChar_w<W>::value;

template<class T>
struct isShort_t : detail::isValueOfTypeImpl<T, short> {};

template<class T>
constexpr bool isShort = isShort_t<T>::value;

template<class W>
struct isShort_w : isShort_t<typename W::type> {};

template<class W>
constexpr bool isShort_u = isShort_w<W>::value;

template<class T>
struct isUShort_t : detail::isValueOfTypeImpl<T, unsigned short> {};

template<class T>
constexpr bool isUShort = isUShort_t<T>::value;

template<class W>
struct isUShort_w : isUShort_t<typename W::type> {};

template<class W>
constexpr bool isUShort_u = isUShort_w<W>::value;

template<class T>
struct isInt_t : detail::isValueOfTypeImpl<T, int> {};

template<class T>
constexpr bool isInt = isInt_t<T>::value;

template<class W>
struct isInt_w : isInt_t<typename W::type> {};

template<class W>
constexpr bool isInt_u = isInt_w<W>::value;

template<class T>
struct isUInt_t : detail::isValueOfTypeImpl<T, unsigned int> {};

template<class T>
constexpr bool isUInt = isUInt_t<T>::value;

template<class W>
struct isUInt_w : isUInt_t<typename W::type> {};

template<class W>
constexpr bool isUInt_u = isUInt_w<W>::value;

template<class T>
struct isLongLong_t : detail::isValueOfTypeImpl<T, long long> {};

template<class T>
constexpr bool isLongLong = isLongLong_t<T>::value;

template<class W>
struct isLongLong_w : isLongLong_t<typename W::type> {};

template<class W>
constexpr bool isLongLong_u = isLongLong_w<W>::value;

template<class T>
struct isULongLong_t : detail::isValueOfTypeImpl<T, unsigned long long> {};

template<class T>
constexpr bool isULongLong = isULongLong_t<T>::value;

template<class W>
struct isULongLong_w : isULongLong_t<typename W::type> {};

template<class W>
constexpr bool isULongLong_u = isULongLong_w<W>::value;

template<class T>
struct isFloat_t : detail::isValueOfTypeImpl<T, float> {};

template<class T>
constexpr bool isFloat = isFloat_t<T>::value;

template<class W>
struct isFloat_w : isFloat_t<typename W::type> {};

template<class W>
constexpr bool isFloat_u = isFloat_w<W>::value;

template<class T>
struct isDouble_t : detail::isValueOfTypeImpl<T, double> {};

template<class T>
constexpr bool isDouble = isDouble_t<T>::value;

template<class W>
struct isDouble_w : isDouble_t<typename W::type> {};

template<class W>
constexpr bool isDouble_u = isDouble_w<W>::value;
//--------------------------------------------------------------------------------
// Operators +a, -a, a+b, a-b, a*b, a/b, a%b, ~a, a&b, a|b, a^b, a<<b, a>>b
//--------------------------------------------------------------------------------

template<detail::ClassValue A>
constexpr auto operator+(A) {
  using T = typename A::value_type;
  return val_v<T, A::value>;
}

template<detail::ClassValue A>
constexpr auto operator-(A) {
  using T = decltype(-A::value);
  return val_v<T, -A::value>;
}

template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator+(A, B) {
  using T = decltype(A::value + B::value);
  return val_v<T, A::value + B::value>;
}

template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator-(A, B) {
  using T = decltype(A::value - B::value);
  return val_v<T, A::value - B::value>;
}

template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator*(A, B) {
  using T = decltype(A::value * B::value);
  return val_v<T, A::value * B::value>;
}

template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator/(A, B) {
  using T = decltype(A::value / B::value);
  return val_v<T, A::value / B::value>;
}

template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator%(A, B) {
  using T = decltype(A::value % B::value);
  return val_v<T, A::value % B::value>;
}
template<detail::ClassValue A>
constexpr auto operator~(A) {
  using T = decltype(~A::value);
  return val_v<T, ~A::value>;
}

template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator&(A, B) {
  using T = decltype(A::value & B::value);
  return val_v<T, A::value & B::value>;
}
template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator|(A, B) {
  using T = decltype(A::value | B::value);
  return val_v<T, A::value | B::value>;
}
template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator^(A, B) {
  using T = decltype(A::value ^ B::value);
  return val_v<T, A::value ^ B::value>;
}

template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator<<(A, B) {
  using T = decltype(A::value << B::value);
  return val_v<T, (A::value << B::value)>;
}

template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator>>(A, B) {
  using T = decltype(A::value >> B::value);
  return val_v<T, (A::value >> B::value)>;
}
//--------------------------------------------------------------------------------
// Operators !a, a&&b, a||b
//--------------------------------------------------------------------------------

template<detail::ClassValue A>
constexpr auto operator!(A) {
  return val_v<bool, (!A::value)>;
}

template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator&&(A, B) {
  return val_v<bool, (A::value && B::value)>;
}

template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator||(A, B) {
  return val_v<bool, (A::value || B::value)>;
}
//--------------------------------------------------------------------------------
// Operators a==b, a!=b, a<b, a>b, a<=b, a>=b
//--------------------------------------------------------------------------------

template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator==(A, B) {
  return val_v<bool, (A::value == B::value)>;
}
template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator!=(A, B) {
  return val_v<bool, (A::value != B::value)>;
}
template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator<(A, B) {
  return val_v<bool, (A::value < B::value)>;
}
template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator>(A, B) {
  return val_v<bool, (A::value > B::value)>;
}
template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator<=(A, B) {
  return val_v<bool, (A::value <= B::value)>;
}
template<detail::ClassValue A, detail::ClassValue B>
constexpr auto operator>=(A, B) {
  return val_v<bool, (A::value >= B::value)>;
}
} // namespace Values
} // namespace ext