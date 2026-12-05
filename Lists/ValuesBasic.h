#pragma once

namespace ext {
namespace Values {
//--------------------------------------------------------------------------------
// Value_t<T, x> val_v
//--------------------------------------------------------------------------------

template<class T, T x>
struct Value_t {
  using value_type = T;
  // Not of type value_type: gcc instantiates a static data member of a member
  // typedef type in time linear in the number of the specializations.
  static constexpr T value = x;

  constexpr value_type operator()() const noexcept {
    return value;
  }
};
//--------------------------------------------------------------------------------
// Bool, Char, UChar, Short, UShort, Int, UInt, LongLong, ULongLong, Float,
// Double
//--------------------------------------------------------------------------------

template<class T, T x>
constexpr Value_t<T, x> val_v = {};

template<bool v>
using Bool_t = Value_t<bool, v>;

template<bool v>
constexpr Bool_t<v> bool_v = {};

template<char v>
using Char_t = Value_t<char, v>;

template<char v>
constexpr Char_t<v> char_v = {};

template<unsigned char v>
using UChar_t = Value_t<unsigned char, v>;

template<unsigned char v>
constexpr UChar_t<v> uchar_v = {};

template<short v>
using Short_t = Value_t<short, v>;

template<short v>
constexpr Short_t<v> short_v = {};

template<unsigned short v>
using UShort_t = Value_t<unsigned short, v>;

template<unsigned short v>
constexpr UShort_t<v> ushort_v = {};

template<int v>
using Int_t = Value_t<int, v>;

template<int v>
constexpr Int_t<v> int_v = {};

template<unsigned int v>
using UInt_t = Value_t<unsigned int, v>;

template<unsigned int v>
constexpr UInt_t<v> uint_v = {};

template<long v>
using Long_t = Value_t<long, v>;

template<long v>
constexpr Long_t<v> long_v = {};

template<unsigned long v>
using ULong_t = Value_t<unsigned long, v>;

template<unsigned long v>
constexpr ULong_t<v> ulong_v = {};

template<long long v>
using LongLong_t = Value_t<long long, v>;

template<long long v>
constexpr LongLong_t<v> longlong_v = {};

template<unsigned long long v>
using ULongLong_t = Value_t<unsigned long long, v>;

template<unsigned long long v>
constexpr ULongLong_t<v> ulonglong_v = {};

template<float v>
using Float_t = Value_t<float, v>;

template<float v>
constexpr Float_t<v> float_v = {};

template<double v>
using Double_t = Value_t<double, v>;

template<double v>
constexpr Double_t<v> double_v = {};
//--------------------------------------------------------------------------------
// Type_t
//--------------------------------------------------------------------------------

template<class T>
struct Type_t {
  using type = T;
};

template<class T>
constexpr Type_t<T> type_t = {};
//--------------------------------------------------------------------------------
// TypeOf
//--------------------------------------------------------------------------------

template<auto E>
struct TypeOf_t : Type_t<decltype(E)> {};

template<auto E>
using TypeOf = typename TypeOf_t<E>::type;

template<class WV>
struct TypeOf_w : TypeOf_t<WV::value> {};

template<class WV>
using TypeOf_u = typename TypeOf_w<WV>::type;
//--------------------------------------------------------------------------------
// MakeValue
//--------------------------------------------------------------------------------

template<auto v>
using MakeValue = Value_t<decltype(v), v>;

template<auto v>
struct MakeValue_t : Type_t<MakeValue<v>> {};

template<class WV>
struct MakeValue_w : MakeValue_t<WV::value> {};

template<class WV>
using MakeValue_u = typename MakeValue_w<WV>::type;
} // namespace Values
} // namespace ext
