#pragma once

#include "Alias.h"
#include "ValuesBasic.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <string_view>

namespace ext {
namespace Values {
//--------------------------------------------------------------------------------
// StringLiteral
//--------------------------------------------------------------------------------

template<std::size_t N>
struct StringLiteral {

  constexpr StringLiteral(const char (&str)[N]) {
    std::copy_n(str, N, data);
  }

  static constexpr std::size_t capacity() noexcept {
    return N;
  }

  static constexpr std::size_t size() noexcept {
    return N - 1;
  }

  constexpr std::string_view view() const {
    return {data, N};
  }

  constexpr StringLiteral map(auto f) const noexcept {
    char tmp[N];
    if constexpr (N > 1)
      std::transform(data, data + N - 1, tmp, f);
    tmp[N - 1] = '\0';
    return tmp;
  }

  constexpr char front() const noexcept {
    return data[0];
  }
  constexpr char back() const noexcept {
    return data[N - 2];
  }

  template<size_t K>
  constexpr StringLiteral<(K < N ? K : N - 1) + 1> front() const noexcept {
    static constexpr size_t K0 = (K < N ? K : N - 1);
    char tmp[K0 + 1];
    std::copy_n(data, K0, tmp);
    tmp[K0] = '\0';
    return tmp;
  }

  template<size_t K>
  constexpr StringLiteral<(K < N ? K : N - 1) + 1> back() const noexcept {
    static constexpr size_t K0 = (K < N ? K : N - 1);
    char tmp[K0 + 1];
    std::copy_n(data + (N - K0 - 1), K0, tmp);
    tmp[K0] = '\0';
    return tmp;
  }

  template<size_t K>
  constexpr StringLiteral<(K < N ? N - K : 1)> pop_front() const noexcept {
    static constexpr size_t K0 = (K < N ? K : N - 1);
    char tmp[N - K0];
    std::copy_n(data + K0, N - K0, tmp);
    return tmp;
  }

  template<size_t K>
  constexpr StringLiteral<(K < N ? N - K : 1)> pop_back() const noexcept {
    static constexpr size_t K0 = (K < N ? K : N - 1);
    char tmp[N - K0];
    if constexpr (N - K0 > 1)
      std::copy_n(data, N - K0 - 1, tmp);
    tmp[N - K0 - 1] = '\0';
    return tmp;
  }

  constexpr StringLiteral<N - 1> pop_front() const noexcept {
    return pop_front<1>();
  }

  constexpr StringLiteral<N - 1> pop_back() const noexcept {
    return pop_back<1>();
  }

  char data[N]{};
};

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

template<size_t N>
struct FixedString {

  std::array<char, N> data{};
  size_t size = 0;

  constexpr FixedString() = default;

  template<size_t M, class = std::enable_if_t<(M <= N + 1)>>
  constexpr FixedString(const char (&buffer)[M]) {
    if (M == 0)
      return;
    // Not null terminated
    std::copy_n(buffer, M - 1, data.data());
    size = M - 1;
  }
  template<size_t M, class = std::enable_if_t<(M <= N)>>
  constexpr FixedString(char (&buffer)[M]) {
    std::copy_n(buffer, M, data.data());
    size = M;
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
  };
  template<size_t M>
  constexpr bool append(const char (&buffer)[M]) {
    if (M == 0)
      return true;
    for (size_t i = 0; i < M - 1; ++i) {
      bool result = append(buffer[i]);
      if (!result)
        return false;
    }
    return true;
  }
  template<size_t M>
  constexpr bool append(const FixedString<M>& str) {
    for (size_t i = 0; i < str.size; ++i) {
      bool result = append(str.data[i]);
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
struct isBool_t : std::is_same<std::remove_cv_t<T>, bool> {};

template<class T>
constexpr bool isBool = isBool_t<T>::value;

template<class T>
struct isChar_t : std::is_same<std::remove_cv_t<T>, char> {};

template<class T>
constexpr bool isChar = isChar_t<T>::value;

template<class T, class = std::enable_if_t<(std::is_integral_v<T> &&
                                            !isBool<T> && !isChar<T>)>>
constexpr FixedString<sizeof(T) * 8> to_string(T val) {
  FixedString<sizeof(T) * 8> str{};
  auto result = std::to_chars(&*str.data.begin(), &*str.data.end(), val);
  str.size = result.ptr - &*str.data.begin();
  return str;
}

constexpr FixedString<sizeof(bool) * 8> to_string(bool val) {
  if (val)
    return "true";
  return "false";
}

constexpr FixedString<sizeof(char) * 8> to_string(char val) {
  FixedString<sizeof(char) * 8> str;
  str.append(val);
  return str;
}

inline constexpr std::array<double, 17> pow10_table = {
    1e0, 1e1,  1e2,  1e3,  1e4,  1e5,  1e6,  1e7, 1e8,
    1e9, 1e10, 1e11, 1e12, 1e13, 1e14, 1e15, 1e16};

template<size_t size>
struct UIntOfImpl {};

template<>
struct UIntOfImpl<4> {
  using type = uint32_t;
  static constexpr size_t value = 32;
  static constexpr size_t value1 = value / 4;
  static constexpr size_t value2 = value1 / 2;
  static constexpr size_t value3 = std::max(value2, value1 - 3);
};
template<>
struct UIntOfImpl<8> {
  using type = uint64_t;
  static constexpr size_t value = 64;
  static constexpr size_t value1 = value / 4;
  static constexpr size_t value2 = value1 / 2;
  static constexpr size_t value3 = std::max(value2, value1 - 2);
};

template<class T, class = std::enable_if_t<std::is_floating_point_v<T>>>
struct UIntOf_t {
private:
public:
  using type = typename UIntOfImpl<sizeof(T)>::type;
  static constexpr size_t value = UIntOfImpl<sizeof(T)>::value;
  static constexpr size_t value1 = UIntOfImpl<sizeof(T)>::value1;
  static constexpr size_t value2 = UIntOfImpl<sizeof(T)>::value2;
  static constexpr size_t value3 = UIntOfImpl<sizeof(T)>::value3;
};

template<class T>
using UIntOf = typename UIntOf_t<T>::type;

template<class T>
constexpr size_t UIntOfSize = UIntOf_t<T>::value;

template<class T>
constexpr size_t FractionSize = UIntOf_t<T>::value1;

template<class T>
constexpr size_t PrecisionDef = UIntOf_t<T>::value2;

template<class T>
constexpr size_t PrecisionLimit = UIntOf_t<T>::value3;

template<class T, class = std::enable_if_t<std::is_floating_point_v<T>>>
constexpr FixedString<UIntOfSize<T>> i_part(T value) {
  FixedString<UIntOfSize<T>> res{};
  float val = (value < 0) ? (res.append('-'), -value) : value;
  UIntOf<T> ipart = static_cast<UIntOf<T>>(val);
  res.append(to_string(ipart));
  return res;
}

template<class T, class = std::enable_if_t<std::is_floating_point_v<T>>>
constexpr FixedString<FractionSize<T>> f_part(T value, int precision) {
  T fpart = value - static_cast<UIntOf<T>>(value);
  UIntOf<T> scaled =
      static_cast<UIntOf<T>>(fpart * detail::pow10_table[precision] + 0.5);
  precision = std::min<int>(precision, PrecisionLimit<T>);
  FixedString<FractionSize<T>> tmp{};
  tmp.size = precision;
  for (int i = precision - 1; i >= 0; --i) {
    tmp.data[i] = (scaled % 10) + '0';
    scaled /= 10;
  }
  return tmp;
}

template<size_t M>
constexpr auto trim(const FixedString<M>& str) {
  while (str.size > 0 && str.back() == '0')
    str.pop_back();
  if (str.size > 0 && str.back() == '.')
    str.pop_back();
  return str;
}

template<class T, class = std::enable_if_t<std::is_floating_point_v<T>>>
constexpr auto to_string(T Value, int precision = detail::PrecisionLimit<T>) {
  constexpr size_t str_size = detail::UIntOfSize<T> * 2;

  // not constexpr for MSVC
  if (std::isnan(Value)) {
    return FixedString<str_size>("nan");
  }
  // not constexpr for MSVC
  if (std::isinf(Value)) {
    if (Value < 0)
      return FixedString<str_size>("-inf");
    return FixedString<str_size>("inf");
  }

  precision = std::min<int>(precision, detail::PrecisionLimit<T>);
  FixedString<str_size> res;
  T val = (Value < 0) ? (res.append('-'), -Value) : Value;
  res.append(detail::i_part(val));
  res.append('.');
  res.append(detail::f_part(val, precision));
  return detail::trim(res);
}

template<FixedString str>
struct Context {
  static constexpr StringLiteral<str.size + 1> make() {
    char tmp[str.size + 1]{};
    std::copy_n(str.data.data(), str.size, tmp);
    tmp[str.size] = '\0';
    return tmp;
  }
};

template<auto val>
constexpr bool isIntegralOrFloat = std::is_integral_v<decltype(val)> ||
                                   std::is_floating_point_v<decltype(val)>;
template<auto val>
using enableIfIntegralOrFloat = std::enable_if_t<isIntegralOrFloat<val>>;
} // namespace detail

template<auto val, class = detail::enableIfIntegralOrFloat<val>>
constexpr auto toStringLiteral() {
  return detail::Context<detail::to_string(val)>::make();
}

template<auto val>
struct ToStringLiteral_t
    : Value_t<decltype(toStringLiteral<val>()), toStringLiteral<val>()> {};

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
//--------------------------------------------------------------------------------
// Alias<StringLiteral, Tag>
//--------------------------------------------------------------------------------

template<class Tag, size_t N>
struct Alias<Values::StringLiteral<N>, Tag> {
  using T = Values::StringLiteral<N>;

  constexpr explicit Alias(const T& value) noexcept : value_(value) {
  }

  constexpr operator const T&() const noexcept {
    return value_;
  }

private:
  T value_;
};
} // namespace ext