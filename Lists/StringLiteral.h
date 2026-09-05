#pragma once

#include "ValuesBasic.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <ostream>
#include <string_view>
#include <type_traits>

namespace ext {
namespace Values {
//--------------------------------------------------------------------------------
// StringLiteral
//--------------------------------------------------------------------------------

namespace detail {
[[noreturn]] inline void stringLiteralIndexError() noexcept {
  std::abort();
}

constexpr int checkStringIndex(int ind, int n) noexcept {
  if (ind < 0 || ind >= n)
    stringLiteralIndexError();
  return ind;
}
} // namespace detail

template<std::size_t N>
struct StringLiteral {
  static_assert(N > 0, "StringLiteral capacity MUST be at least 1!");

  constexpr StringLiteral(const char (&str)[N]) {
    std::copy_n(str, N, data);
  }

  static constexpr std::size_t capacity() noexcept {
    return N;
  }

  static constexpr std::size_t size() noexcept {
    return N - 1;
  }

  constexpr bool isCorrect() const {
    for (std::size_t i = 0; i < size(); ++i) {
      if (data[i] == '\0')
        return false;
    }
    return data[N - 1] == '\0';
  }

  constexpr std::string_view view() const {
    return {data, N - 1};
  }

  constexpr StringLiteral map(auto f) const noexcept {
    char tmp[N];
    if constexpr (N > 1)
      std::transform(data, data + N - 1, tmp, f);
    tmp[N - 1] = '\0';
    return tmp;
  }

  constexpr char operator[](int ind) const noexcept {
    return data[detail::checkStringIndex(ind, static_cast<int>(size()))];
  }

  constexpr char front() const noexcept {
    static_assert(N > 1, "front() of an empty StringLiteral is invalid!");
    return data[0];
  }
  constexpr char back() const noexcept {
    static_assert(N > 1, "back() of an empty StringLiteral is invalid!");
    return data[N - 2];
  }

  template<std::size_t K>
  constexpr StringLiteral<(K < N ? K : N - 1) + 1> front() const noexcept {
    static constexpr std::size_t K0 = (K < N ? K : N - 1);
    char tmp[K0 + 1];
    std::copy_n(data, K0, tmp);
    tmp[K0] = '\0';
    return tmp;
  }

  template<std::size_t K>
  constexpr StringLiteral<(K < N ? K : N - 1) + 1> back() const noexcept {
    static constexpr std::size_t K0 = (K < N ? K : N - 1);
    char tmp[K0 + 1];
    std::copy_n(data + (N - K0 - 1), K0, tmp);
    tmp[K0] = '\0';
    return tmp;
  }

  template<std::size_t K>
  constexpr StringLiteral<(K < N ? N - K : 1)> pop_front() const noexcept {
    static constexpr std::size_t K0 = (K < N ? K : N - 1);
    char tmp[N - K0];
    std::copy_n(data + K0, N - K0, tmp);
    return tmp;
  }

  template<std::size_t K>
  constexpr StringLiteral<(K < N ? N - K : 1)> pop_back() const noexcept {
    static constexpr std::size_t K0 = (K < N ? K : N - 1);
    char tmp[N - K0];
    if constexpr (N - K0 > 1)
      std::copy_n(data, N - K0 - 1, tmp);
    tmp[N - K0 - 1] = '\0';
    return tmp;
  }

  constexpr StringLiteral<N - 1> pop_front() const noexcept {
    static_assert(N > 1, "pop_front() of an empty StringLiteral is invalid!");
    return pop_front<1>();
  }

  constexpr StringLiteral<N - 1> pop_back() const noexcept {
    static_assert(N > 1, "pop_back() of an empty StringLiteral is invalid!");
    return pop_back<1>();
  }

  char data[N]{};
};
//--------------------------------------------------------------------------------
// operator+
//--------------------------------------------------------------------------------

template<std::size_t N, std::size_t M>
constexpr StringLiteral<N + M - 1> operator+(const StringLiteral<N>& left,
                                             const StringLiteral<M>& right) {
  char buffer[N + M - 1]{};
  std::copy_n(left.data, N - 1, buffer);
  std::copy_n(right.data, M, buffer + (N - 1));
  return buffer;
}

template<std::size_t N, std::size_t M>
constexpr StringLiteral<N + M - 1> operator+(const StringLiteral<N>& left,
                                             const char (&right)[M]) {
  return left + StringLiteral(right);
}

template<std::size_t N, std::size_t M>
constexpr StringLiteral<N + M - 1> operator+(const char (&left)[N],
                                             const StringLiteral<M>& right) {
  return StringLiteral(left) + right;
}
//--------------------------------------------------------------------------------
// operator==, operator!=
//--------------------------------------------------------------------------------

template<std::size_t N, std::size_t M>
constexpr bool operator==(const StringLiteral<N>&,
                          const StringLiteral<M>&) noexcept {
  return false;
}

template<std::size_t N>
constexpr bool operator==(const StringLiteral<N>& left,
                          const StringLiteral<N>& right) noexcept {
  for (std::size_t i = 0; i < N; ++i) {
    if (left.data[i] != right.data[i])
      return false;
  }
  return true;
}

template<std::size_t N, std::size_t M>
constexpr bool operator==(const StringLiteral<N>& left,
                          const char (&right)[M]) noexcept {
  return left == StringLiteral(right);
}

template<std::size_t N, std::size_t M>
constexpr bool operator==(const char (&left)[N],
                          const StringLiteral<M>& right) noexcept {
  return right == left;
}

template<std::size_t N, std::size_t M>
constexpr bool operator!=(const StringLiteral<N>& left,
                          const StringLiteral<M>& right) noexcept {
  return !(left == right);
}

template<std::size_t N, std::size_t M>
constexpr bool operator!=(const StringLiteral<N>& left,
                          const char (&right)[M]) noexcept {
  return left != StringLiteral(right);
}

template<std::size_t N, std::size_t M>
constexpr bool operator!=(const char (&left)[N],
                          const StringLiteral<M>& right) noexcept {
  return right != left;
}
//--------------------------------------------------------------------------------
// isStringLiteral
//--------------------------------------------------------------------------------

namespace detail {
template<auto v>
struct isStringLiteralImpl : Bool_t<false> {};

template<std::size_t N, StringLiteral<N> v>
struct isStringLiteralImpl<v> : Bool_t<true> {};
} // namespace detail

template<auto v>
struct isStringLiteral_t : detail::isStringLiteralImpl<v> {};

template<auto v>
constexpr bool isStringLiteral = isStringLiteral_t<v>::value;

template<class WV>
struct isStringLiteral_w : isStringLiteral_t<WV::value> {};

template<class WV>
constexpr bool isStringLiteral_u = isStringLiteral_w<WV>::value;
//--------------------------------------------------------------------------------
// Str_t
//--------------------------------------------------------------------------------

template<StringLiteral str>
using Str_t = Value_t<StringLiteral<str.capacity()>, str>;

template<StringLiteral str>
constexpr Str_t<str> str_v = {};
//--------------------------------------------------------------------------------
// FixedString
//--------------------------------------------------------------------------------

namespace detail {

template<std::size_t N>
struct FixedString {

  std::array<char, N> data{};
  std::size_t size = 0;

  constexpr FixedString() = default;

  template<std::size_t M>
    requires(M <= N + 1)
  constexpr FixedString(const char (&buffer)[M]) {
    if (M == 0)
      return;
    // Not null terminated
    std::copy_n(buffer, M - 1, data.data());
    size = M - 1;
  }

  template<std::size_t M>
    requires(M <= N)
  constexpr FixedString(char (&buffer)[M]) {
    std::copy_n(buffer, M, data.data());
    size = M;
  }

  template<std::size_t M>
    requires(M <= N + 1)
  constexpr operator StringLiteral<M>() const noexcept {
    char tmp[M]{};
    std::copy_n(data.data(), M - 1, tmp);
    tmp[M - 1] = '\0';
    return tmp;
  }

  constexpr bool isCorrect() const {
    for (std::size_t i = 0; i < size; ++i) {
      if (data[i] == '\0')
        return false;
    }
    return true;
  }

  constexpr std::string_view view() const {
    return {data.data(), size};
  }

  constexpr char back() const {
    return data[size - 1];
  }

  constexpr bool pop_back() {
    if (size == 0)
      return false;
    --size;
    return true;
  }

  constexpr bool append(char c) {
    if (size < N) {
      data[size++] = c;
      return true;
    }
    return false;
  }

  template<std::size_t M>
  constexpr bool append(const char (&buffer)[M]) {
    if (M == 0)
      return true;
    for (std::size_t i = 0; i < M - 1; ++i) {
      bool result = append(buffer[i]);
      if (!result)
        return false;
    }
    return true;
  }

  template<std::size_t M>
  constexpr bool append(const FixedString<M>& str) {
    for (std::size_t i = 0; i < str.size; ++i) {
      bool result = append(str.data[i]);
      if (!result)
        return false;
    }
    return true;
  }

  constexpr bool append(std::string_view str) {
    for (std::size_t i = 0; i < str.size(); ++i) {
      bool result = append(str[i]);
      if (!result)
        return false;
    }
    return true;
  }
};
} // namespace detail
//--------------------------------------------------------------------------------
// to_string, toStringLiteral, ToStringLiteral
//--------------------------------------------------------------------------------

namespace detail {

template<class T>
  requires(std::is_integral_v<T> &&
           !std::is_same_v<std::remove_cv_t<T>, bool> &&
           !std::is_same_v<std::remove_cv_t<T>, char>)
constexpr FixedString<sizeof(T) * 8> to_string(T val) {
  FixedString<sizeof(T) * 8> str{};
  auto result =
      std::to_chars(str.data.data(), str.data.data() + str.data.size(), val);
  if (result.ec == std::errc{})
    str.size = static_cast<std::size_t>(result.ptr - str.data.data());
  return str;
}

constexpr FixedString<8> to_string(bool val) {
  if (val)
    return "true";
  return "false";
}

constexpr FixedString<2> to_string(char val) {
  FixedString<2> str;
  str.append(val);
  return str;
}

inline constexpr std::array<double, 17> pow10_table = {
    1e0, 1e1,  1e2,  1e3,  1e4,  1e5,  1e6,  1e7, 1e8,
    1e9, 1e10, 1e11, 1e12, 1e13, 1e14, 1e15, 1e16};

template<std::size_t size>
struct UIntOfImpl {};

template<>
struct UIntOfImpl<4> {
  using type = uint32_t;
  static constexpr std::size_t value = 32;
  static constexpr std::size_t value1 = value / 4;
  static constexpr std::size_t value2 = value1 / 2;
  static constexpr std::size_t value3 = std::max(value2, value1 - 3);
};

template<>
struct UIntOfImpl<8> {
  using type = uint64_t;
  static constexpr std::size_t value = 64;
  static constexpr std::size_t value1 = value / 4;
  static constexpr std::size_t value2 = value1 / 2;
  static constexpr std::size_t value3 = std::max(value2, value1 - 2);
};

template<class T>
  requires std::is_floating_point_v<T> && (sizeof(T) == 4 || sizeof(T) == 8)
struct UIntOf_t {
  using type = typename UIntOfImpl<sizeof(T)>::type;
  static constexpr std::size_t value = UIntOfImpl<sizeof(T)>::value;
  static constexpr std::size_t value1 = UIntOfImpl<sizeof(T)>::value1;
  static constexpr std::size_t value2 = UIntOfImpl<sizeof(T)>::value2;
  static constexpr std::size_t value3 = UIntOfImpl<sizeof(T)>::value3;
};

template<class T>
using UIntOf = typename UIntOf_t<T>::type;

template<class T>
constexpr std::size_t UIntOfSize = UIntOf_t<T>::value;

template<class T>
constexpr std::size_t FractionSize = UIntOf_t<T>::value1;

template<class T>
constexpr std::size_t PrecisionLimit = UIntOf_t<T>::value3;

template<class T>
constexpr bool is_nan(T value) noexcept {
  return value != value;
}

template<class T>
constexpr bool is_infinity(T value) noexcept {
  return value == std::numeric_limits<T>::infinity() ||
         value == -std::numeric_limits<T>::infinity();
}

template<class T>
  requires std::is_floating_point_v<T>
constexpr bool uint_fits(T val) noexcept {
  using U = UIntOf<T>;
  constexpr int half_bits = std::numeric_limits<U>::digits / 2;
  constexpr T bound = T(U(1) << half_bits) * T(U(1) << half_bits);
  return val < bound;
}

template<std::size_t N, class U>
constexpr void append_decimal(FixedString<N>& res, U ipart, U frac,
                              int precision) {
  res.append(to_string(ipart));
  if (precision <= 0)
    return;
  res.append('.');
  char digits[17]{};
  for (int i = precision - 1; i >= 0; --i) {
    digits[i] = static_cast<char>('0' + (frac % 10));
    frac /= 10;
  }
  for (int i = 0; i < precision; ++i)
    res.append(digits[i]);
}

template<class T>
  requires std::is_floating_point_v<T>
constexpr void split_round(T val, int precision, UIntOf<T>& ipart,
                           UIntOf<T>& frac) {
  using U = UIntOf<T>;
  ipart = static_cast<U>(val);
  T fpart = val - static_cast<T>(ipart);
  T scale = static_cast<T>(pow10_table[precision]);
  T rounded = fpart * scale + T(0.5);
  if (rounded >= scale) {
    if (ipart != std::numeric_limits<U>::max())
      ++ipart;
    rounded = T(0);
  }
  frac = static_cast<U>(rounded);
}

template<std::size_t M>
constexpr auto trim(FixedString<M> str) {
  while (str.size > 0 && str.back() == '0')
    str.pop_back();
  if (str.size > 0 && str.back() == '.')
    str.pop_back();
  return str;
}

template<class T>
  requires std::is_floating_point_v<T>
constexpr bool use_scientific(T val, int precision) noexcept {
  if (!uint_fits(val))
    return true;
  if (val >= T(1))
    return false;
  T scale = static_cast<T>(pow10_table[precision]);
  return val * scale + T(0.5) < T(1);
}

template<class T>
  requires std::is_floating_point_v<T> && (sizeof(T) == 4 || sizeof(T) == 8)
constexpr auto to_string(T Value, int precision = PrecisionLimit<T>) {
  constexpr std::size_t str_size = UIntOfSize<T> * 2;
  using U = UIntOf<T>;

  if (is_nan(Value))
    return FixedString<str_size>("nan");
  if (is_infinity(Value)) {
    if (Value < 0)
      return FixedString<str_size>("-inf");
    return FixedString<str_size>("inf");
  }

  precision = std::min<int>(precision, PrecisionLimit<T>);
  if (precision < 0)
    precision = 0;

  FixedString<str_size> res;
  const bool neg = std::signbit(Value);
  T val = neg ? -Value : Value;
  if (neg)
    res.append('-');

  if (val == T(0)) {
    res.append('0');
    return res;
  }

  U ipart{};
  U frac{};
  int exp = 0;
  if (use_scientific(val, precision)) {
    T m = val;
    while (m >= T(10) && exp < 400) {
      m /= T(10);
      ++exp;
    }
    while (m > T(0) && m < T(1) && exp > -400) {
      m *= T(10);
      --exp;
    }
    if (m >= T(10)) {
      m /= T(10);
      ++exp;
    }
    split_round(m, precision, ipart, frac);
    while (ipart >= 10) {
      ipart /= 10;
      ++exp;
      frac = 0;
    }
    append_decimal(res, ipart, frac, precision);
    res = trim(res);
    res.append('e');
    if (exp >= 0)
      res.append('+');
    res.append(to_string(exp));
    return res;
  }

  split_round(val, precision, ipart, frac);
  append_decimal(res, ipart, frac, precision);
  return trim(res);
}

template<FixedString str>
struct Context {
  static constexpr StringLiteral<str.size + 1> make() {
    char tmp[str.size + 1]{};
    std::copy_n(&*str.data.begin(), str.size, tmp);
    tmp[str.size] = '\0';
    return tmp;
  }
};

template<auto val>
constexpr bool isIntegralOrFloat = std::is_integral_v<decltype(val)> ||
                                   std::is_floating_point_v<decltype(val)>;
} // namespace detail

template<auto val>
  requires detail::isIntegralOrFloat<val>
constexpr auto toStringLiteral() {
  return detail::Context<detail::to_string(val)>::make();
}

template<auto val>
  requires isStringLiteral<val>
constexpr auto toStringLiteral() {
  return val;
}

template<auto val>
struct ToStringLiteral_t : Values::MakeValue<toStringLiteral<val>()> {};

template<auto val>
constexpr auto ToStringLiteral = ToStringLiteral_t<val>::value;

template<class W>
struct ToStringLiteral_w : ToStringLiteral_t<W::value> {};

template<class W>
constexpr auto ToStringLiteral_u = ToStringLiteral_w<W>::value;
//--------------------------------------------------------------------------------
// operator<<
//--------------------------------------------------------------------------------

template<std::size_t N>
std::ostream& operator<<(std::ostream& out, StringLiteral<N> str) {
  out << str.data;
  return out;
}
} // namespace Values
} // namespace ext
