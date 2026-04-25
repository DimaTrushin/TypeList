#pragma once
#include <algorithm>
#include <concepts>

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
// Bool, Char, Short, UShort, Int, UInt, LongLong, ULongLong, Float, Double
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
// Str_t
//--------------------------------------------------------------------------------

namespace detail {

template<std::size_t N>
struct StringLiteral {
  constexpr StringLiteral(const char (&str)[N]) {
    std::copy_n(str, N, data);
  }
  static constexpr std::size_t size() noexcept {
    return N;
  }

  char data[N]{};
};

template<std::size_t N, std::size_t M>
constexpr StringLiteral<N + M - 1> operator+(StringLiteral<N> left,
                                             StringLiteral<M> right) {
  char buffer[N + M - 1]{};
  std::copy_n(left.data, N - 1, buffer);
  std::copy_n(right.data, M, buffer + (N - 1));
  return buffer;
}

template<std::size_t N, std::size_t M>
constexpr StringLiteral<N + M - 1> operator+(StringLiteral<N> left,
                                             const char (&right)[M]) {
  return left + StringLiteral(right);
}
template<std::size_t N, std::size_t M>
constexpr StringLiteral<N + M - 1> operator+(const char (&left)[N],
                                             StringLiteral<M> right) {
  return StringLiteral(left) + right;
}
} // namespace detail

template<detail::StringLiteral str>
using Str_t = Value_t<detail::StringLiteral<str.size()>, str>;

template<detail::StringLiteral str>
constexpr Str_t<str> str_v = {};
//--------------------------------------------------------------------------------
// Type_t
//--------------------------------------------------------------------------------

template<class T>
struct Type_t {
  using type = T;
};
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