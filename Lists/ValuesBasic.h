#pragma once

#include <utility>

namespace ext {
namespace Values {
//--------------------------------------------------------------------------------
// Value_t<T, x> val_v
//--------------------------------------------------------------------------------

template<class T, T x>
struct Value_t {
  using value_type = T;
  static constexpr value_type value = x;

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
struct Bool_t : Value_t<bool, v> {};

template<bool v>
constexpr Bool_t<v> bool_v = {};

template<char v>
struct Char_t : Value_t<char, v> {};

template<char v>
constexpr Char_t<v> char_v = {};

template<unsigned char v>
struct UChar_t : Value_t<unsigned char, v> {};

template<unsigned char v>
constexpr UChar_t<v> uchar_v = {};

template<short v>
struct Short_t : Value_t<short, v> {};

template<short v>
constexpr Short_t<v> short_v = {};

template<unsigned short v>
struct UShort_t : Value_t<unsigned short, v> {};

template<unsigned short v>
constexpr UShort_t<v> ushort_v = {};

template<int v>
struct Int_t : Value_t<int, v> {};

template<int v>
constexpr Int_t<v> int_v = {};

template<unsigned int v>
struct UInt_t : Value_t<unsigned int, v> {};

template<unsigned int v>
constexpr UInt_t<v> uint_v = {};

template<long long v>
struct LongLong_t : Value_t<long long, v> {};

template<long long v>
constexpr LongLong_t<v> longlong_v = {};

template<unsigned long long v>
struct ULongLong_t : Value_t<unsigned long long, v> {};

template<unsigned long long v>
constexpr ULongLong_t<v> ulonglong_v = {};

template<float v>
struct Float_t : Value_t<float, v> {};

template<float v>
constexpr Float_t<v> float_v = {};

template<double v>
struct Double_t : Value_t<double, v> {};

template<double v>
constexpr Double_t<v> double_v = {};
//--------------------------------------------------------------------------------
// Type_t
//--------------------------------------------------------------------------------

template<class T>
struct Type_t {
  using type = T;
};
//--------------------------------------------------------------------------------
// Tuple
//--------------------------------------------------------------------------------
// STL version of tuple does not allow using tuple elements as template
// arguments, because of the private data. Therefore I need my own version of
// tuple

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
  constexpr Tuple(T value, Ts... values) : Base(values...), data(value) {
  }
  T data;
};
//--------------------------------------------------------------------------------
// Get
//--------------------------------------------------------------------------------

namespace detail {
template<class T, class... Ts>
constexpr Tuple<Ts...> DropFirst(const Tuple<T, Ts...>& t) {
  return t;
}
template<class T, class... Ts>
constexpr Tuple<Ts...> DropFirst(Tuple<T, Ts...>&& t) {
  return std::move(t);
}

template<int ind>
struct GetImpl {
  template<class T>
  constexpr auto operator()(T&& t) const noexcept {
    return GetImpl<ind - 1>()(DropFirst(std::forward<T>(t)));
  }
};

template<>
struct GetImpl<0> {
  template<class T>
  constexpr auto operator()(T&& t) const noexcept {
    return std::forward<T>(t).data;
  }
};
} // namespace detail

template<int ind, class T>
constexpr auto Get(T&& t) noexcept {
  return detail::GetImpl<ind>()(std::forward<T>(t));
}
//--------------------------------------------------------------------------------
// TypeOf
//--------------------------------------------------------------------------------

namespace detail {

template<auto E>
struct TypeOfImpl : Type_t<decltype(E)> {};
} // namespace detail

template<auto E>
struct TypeOf_t : detail::TypeOfImpl<E> {};

template<auto E>
using TypeOf = typename TypeOf_t<E>::type;

template<class WE>
struct TypeOf_w : TypeOf_t<WE::value> {};

template<class WE>
using TypeOf_u = typename TypeOf_w<WE>::type;
} // namespace Values
} // namespace ext