#pragma once
#include "Logic.h"

#include <limits>
#include <type_traits>

namespace ext {
namespace Values {
//--------------------------------------------------------------------------------
// isOfType
//--------------------------------------------------------------------------------

template<auto v, class T>
struct isOfType_t : Logic::areSame2_t<TypeOf<v>, std::remove_cv_t<T>> {};

template<auto v, class T>
constexpr bool isOfType = isOfType_t<v, T>::value;

template<class Wv, class WT>
struct isOfType_w : isOfType_t<Wv::value, typename WT::type> {};

template<class Wv, class WT>
constexpr bool isOfType_u = isOfType_w<Wv, WT>::value;
//--------------------------------------------------------------------------------
// Forget
//--------------------------------------------------------------------------------

template<class... T>
struct ForgetT_t : Type_t<void>, Int_t<0> {};

template<class... T>
using ForgetT = typename ForgetT_t<T...>::type;

template<class... W>
struct ForgetT_w : ForgetT_t<typename W::type...> {};

template<class... W>
using ForgetT_u = typename ForgetT_w<W...>::type;

template<class... T>
constexpr auto ForgetT_v = ForgetT_t<T...>::value;
//--------------------------------------------------------------------------------
// hasType
//--------------------------------------------------------------------------------

template<class T, class Flag = void>
struct hasType_t : Bool_t<false> {};

template<class T>
struct hasType_t<T, ForgetT<typename T::type>> : Bool_t<true> {};

template<class T>
constexpr bool hasType = hasType_t<T>::value;

template<class W>
struct hasType_w : hasType_t<typename W::type> {};

template<class W>
constexpr bool hasType_u = hasType_w<W>::value;
//--------------------------------------------------------------------------------
// hasListTemplateType
//--------------------------------------------------------------------------------

namespace detail {

template<template<class U, U...> class T>
struct ForgetELImpl : Type_t<void> {};

template<template<class U, U...> class T>
using ForgetEL = typename ForgetELImpl<T>::type;

template<template<auto...> class T>
struct ForgetALImpl : Type_t<void> {};

template<template<auto...> class T>
using ForgetAL = typename ForgetALImpl<T>::type;

template<template<class...> class T>
struct ForgetTLImpl : Type_t<void> {};

template<template<class...> class T>
using ForgetTL = typename ForgetTLImpl<T>::type;
} // namespace detail

template<class T, class Flag = void>
struct hasListTemplateType_t : Bool_t<false> {};

template<class T>
struct hasListTemplateType_t<T, detail::ForgetAL<T::template type>>
    : Bool_t<true> {};

template<class T>
struct hasListTemplateType_t<T, detail::ForgetEL<T::template type>>
    : Bool_t<true> {};

template<class T>
struct hasListTemplateType_t<T, detail::ForgetTL<T::template type>>
    : Bool_t<true> {};

template<class T>
constexpr bool hasListTemplateType = hasListTemplateType_t<T>::value;

template<class W>
struct hasListTemplateType_w : hasListTemplateType_t<typename W::type> {};

template<class W>
constexpr bool hasListTemplateType_u = hasListTemplateType_w<W>::value;
//--------------------------------------------------------------------------------
// hasValue
//--------------------------------------------------------------------------------

template<class T, class Flag = void>
struct hasValue_t : Bool_t<false> {};

template<class T>
struct hasValue_t<T, ForgetT<decltype(T::value)>> : Bool_t<true> {};

template<class T>
constexpr bool hasValue = hasValue_t<T>::value;

template<class W>
struct hasValue_w : hasValue_t<typename W::type> {};

template<class W>
constexpr bool hasValue_u = hasValue_w<W>::value;
//--------------------------------------------------------------------------------
// hasValueOfType
//--------------------------------------------------------------------------------

template<class T, class R, class Flag = void>
struct hasValueOfType_t : Bool_t<false> {};

template<class T, class R>
struct hasValueOfType_t<T, R, ForgetT<decltype(T::value)>>
    : isOfType_t<T::value, R> {};

template<class T, class R>
constexpr bool hasValueOfType = hasValueOfType_t<T, R>::value;

template<class WT, class WR>
struct hasValueOfType_w
    : hasValueOfType_t<typename WT::type, typename WR::type> {};

template<class WT, class WR>
constexpr bool hasValueOfType_u = hasValueOfType_w<WT, WR>::value;
//--------------------------------------------------------------------------------
// isValue, isBool, isChar, isUChar, isShort, isUShort, isInt, isUInt,
// isLong, isULong, isLongLong, isULongLong, isFloat, isDouble
//--------------------------------------------------------------------------------

template<class T, class Flag = void>
struct isValue_t : Bool_t<false> {};

template<class T>
struct isValue_t<T, ForgetT<decltype(T::value), typename T::value_type>>
    : isOfType_t<T::value, typename T::value_type> {};

template<class T>
constexpr bool isValue = isValue_t<T>::value;

template<class W>
struct isValue_w : isValue_t<typename W::type> {};

template<class W>
constexpr bool isValue_u = isValue_w<W>::value;

namespace detail {
template<class T, class R>
struct isValueOfTypeImpl : Bool_t<false> {};

template<class T, class R>
  requires isValue<T>
struct isValueOfTypeImpl<T, R>
    : Logic::areSame2_t<std::remove_cv_t<typename T::value_type>,
                        std::remove_cv_t<R>> {};
} // namespace detail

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
struct isLong_t : detail::isValueOfTypeImpl<T, long> {};

template<class T>
constexpr bool isLong = isLong_t<T>::value;

template<class W>
struct isLong_w : isLong_t<typename W::type> {};

template<class W>
constexpr bool isLong_u = isLong_w<W>::value;

template<class T>
struct isULong_t : detail::isValueOfTypeImpl<T, unsigned long> {};

template<class T>
constexpr bool isULong = isULong_t<T>::value;

template<class W>
struct isULong_w : isULong_t<typename W::type> {};

template<class W>
constexpr bool isULong_u = isULong_w<W>::value;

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

namespace detail {
template<class T>
concept ClassValue = isValue<T>;

template<class T>
concept ClassType = hasType<T>;
} // namespace detail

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
//--------------------------------------------------------------------------------
// MakeSeq count (shared by EL / AL / TL)
//--------------------------------------------------------------------------------

namespace detail {

template<class T, T begin, T end, T step, bool = std::is_signed_v<T>>
struct MakeSeqDirectionOkImpl : Bool_t<(begin == end) || (end > begin)> {};

template<class T, T begin, T end, T step>
struct MakeSeqDirectionOkImpl<T, begin, end, step, true>
    : Bool_t<(begin == end) || ((end > begin) == (step > T{0}))> {};

template<class T, T step, bool = std::is_signed_v<T>>
struct MakeSeqStepOkImpl : Bool_t<true> {};

template<class T, T step>
struct MakeSeqStepOkImpl<T, step, true>
    : Bool_t<step != T(~(std::make_unsigned_t<T>(-1) >> 1))> {};

template<class T, T begin, T end, T step>
constexpr bool CheckMakeSeq =
    (step != T{0}) && MakeSeqStepOkImpl<T, step>::value &&
    MakeSeqDirectionOkImpl<T, begin, end, step>::value;

template<class T, T begin, T end, T step>
constexpr auto makeSeqCount() {
  using U = std::make_unsigned_t<T>;
  using W = std::common_type_t<U, unsigned int>;
  if (begin == end)
    return W{0};

  W dist;
  W mag;
  if constexpr (std::is_signed_v<T>) {
    if (step > T{0}) {
      dist =
          static_cast<W>(static_cast<U>(static_cast<W>(static_cast<U>(end)) -
                                        static_cast<W>(static_cast<U>(begin))));
      mag = static_cast<W>(static_cast<U>(step));
    } else {
      dist =
          static_cast<W>(static_cast<U>(static_cast<W>(static_cast<U>(begin)) -
                                        static_cast<W>(static_cast<U>(end))));
      mag = static_cast<W>(static_cast<U>(
          static_cast<W>(U{0}) - static_cast<W>(static_cast<U>(step))));
    }
  } else {
    dist = static_cast<W>(end) - static_cast<W>(begin);
    mag = static_cast<W>(step);
  }
  return dist / mag + W(dist % mag != 0);
}

} // namespace detail
} // namespace Values
} // namespace ext
