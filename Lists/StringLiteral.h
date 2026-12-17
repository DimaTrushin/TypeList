#pragma once

#include "Builtins.h"
#include "ValuesBasic.h"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iosfwd>
#include <limits>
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

// gcc evaluates indexing of an array cheaper than indexing through a
// pointer: the fallbacks take arrays where they can.
// Char loops only in constant evaluation: at run time without builtins, and
// at -O0, a loop costs several instructions per char.
using CharTraits = std::string_view::traits_type;

template<std::size_t N, std::size_t M>
constexpr void copyChars(char (&to)[N], std::size_t to_at,
                         const char (&from)[M], std::size_t from_at,
                         std::size_t count) noexcept {
#ifdef EXT_CONSTEXPR_MEMCPY
  if (count != 0)
    EXT_CONSTEXPR_MEMCPY(to + to_at, from + from_at, count);
#else
  if !consteval {
    CharTraits::copy(to + to_at, from + from_at, count);
    return;
  }
  for (std::size_t i = 0; i < count; ++i)
    to[to_at + i] = from[from_at + i];
#endif
}

constexpr void copyChars(char* to, const char* from,
                         std::size_t count) noexcept {
#ifdef EXT_CONSTEXPR_MEMCPY
  if (count != 0)
    EXT_CONSTEXPR_MEMCPY(to, from, count);
#else
  if !consteval {
    CharTraits::copy(to, from, count);
    return;
  }
  for (std::size_t i = 0; i < count; ++i)
    to[i] = from[i];
#endif
}

template<std::size_t N>
constexpr bool equalChars(const char (&left)[N],
                          const char (&right)[N]) noexcept {
#ifdef EXT_CONSTEXPR_MEMCMP
  if (EXT_CONSTEXPR_FOLDS(EXT_CONSTEXPR_MEMCMP(left, right, N)))
    return EXT_CONSTEXPR_MEMCMP(left, right, N) == 0;
#endif
  if !consteval {
    return CharTraits::compare(left, right, N) == 0;
  }
  for (std::size_t i = 0; i < N; ++i) {
    if (left[i] != right[i])
      return false;
  }
  return true;
}

template<std::size_t N>
constexpr bool hasNullChar(const char (&str)[N],
                           std::size_t count) noexcept {
#ifdef EXT_CONSTEXPR_MEMCHR
  if (count == 0)
    return false;
  if (EXT_CONSTEXPR_FOLDS(EXT_CONSTEXPR_MEMCHR(str, '\0', count) !=
                          nullptr))
    return EXT_CONSTEXPR_MEMCHR(str, '\0', count) != nullptr;
#endif
  if !consteval {
    return CharTraits::find(str, count, '\0') != nullptr;
  }
  for (std::size_t i = 0; i < count; ++i) {
    if (str[i] == '\0')
      return true;
  }
  return false;
}

// Tags of the constructors that build a result in place: a returned prvalue
// is not copied, a returned local is copied char by char.
struct FromSlice {};
struct FromBuffer {};
struct FromConcat {};
struct FromMap {};
} // namespace detail

template<std::size_t N>
struct StringLiteral {
  static_assert(N > 0, "StringLiteral capacity MUST be at least 1!");

  constexpr StringLiteral(const char (&str)[N]) {
    detail::copyChars(data, 0, str, 0, N);
  }

  template<std::size_t M>
  constexpr StringLiteral(detail::FromSlice, const char (&str)[M],
                          std::size_t from) noexcept {
    detail::copyChars(data, 0, str, from, N - 1);
  }

  constexpr StringLiteral(detail::FromBuffer, const char* str,
                          std::size_t count) noexcept {
    detail::copyChars(data, str, count);
  }

  template<std::size_t M>
  constexpr StringLiteral(detail::FromConcat, const char (&left)[M],
                          const char (&right)[N - M + 1]) noexcept {
    detail::copyChars(data, 0, left, 0, M - 1);
    detail::copyChars(data, M - 1, right, 0, N - M + 1);
  }

  template<class F>
  constexpr StringLiteral(detail::FromMap, const char (&str)[N],
                          F f) noexcept {
    for (std::size_t i = 0; i + 1 < N; ++i)
      data[i] = static_cast<char>(f(str[i]));
  }

  static constexpr std::size_t capacity() noexcept {
    return N;
  }

  static constexpr std::size_t size() noexcept {
    return N - 1;
  }

  constexpr bool isCorrect() const {
    return !detail::hasNullChar(data, N - 1) && data[N - 1] == '\0';
  }

  constexpr std::string_view view() const {
    return {data, N - 1};
  }

  constexpr StringLiteral map(auto f) const noexcept {
    return StringLiteral(detail::FromMap{}, data, f);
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
    return {detail::FromSlice{}, data, 0};
  }

  template<std::size_t K>
  constexpr StringLiteral<(K < N ? K : N - 1) + 1> back() const noexcept {
    return {detail::FromSlice{}, data, N - (K < N ? K : N - 1) - 1};
  }

  template<std::size_t K>
  constexpr StringLiteral<(K < N ? N - K : 1)> pop_front() const noexcept {
    return {detail::FromSlice{}, data, K < N ? K : N - 1};
  }

  template<std::size_t K>
  constexpr StringLiteral<(K < N ? N - K : 1)> pop_back() const noexcept {
    return {detail::FromSlice{}, data, 0};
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
  return {detail::FromConcat{}, left.data, right.data};
}

template<std::size_t N, std::size_t M>
constexpr StringLiteral<N + M - 1> operator+(const StringLiteral<N>& left,
                                             const char (&right)[M]) {
  return {detail::FromConcat{}, left.data, right};
}

template<std::size_t N, std::size_t M>
constexpr StringLiteral<N + M - 1> operator+(const char (&left)[N],
                                             const StringLiteral<M>& right) {
  return {detail::FromConcat{}, left, right.data};
}
//--------------------------------------------------------------------------------
// operator==, operator!=
//--------------------------------------------------------------------------------

template<std::size_t N, std::size_t M>
constexpr bool operator==(const StringLiteral<N>& left,
                          const StringLiteral<M>& right) noexcept {
  if constexpr (N == M)
    return detail::equalChars(left.data, right.data);
  else
    return false;
}

template<std::size_t N, std::size_t M>
constexpr bool operator==(const StringLiteral<N>& left,
                          const char (&right)[M]) noexcept {
  if constexpr (N == M)
    return detail::equalChars(left.data, right);
  else
    return false;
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
  return !(left == right);
}

template<std::size_t N, std::size_t M>
constexpr bool operator!=(const char (&left)[N],
                          const StringLiteral<M>& right) noexcept {
  return !(right == left);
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
    copyChars(data.data(), buffer, M - 1);
    size = M - 1;
  }

  template<std::size_t M>
    requires(M <= N)
  constexpr FixedString(char (&buffer)[M]) {
    copyChars(data.data(), buffer, M);
    size = M;
  }

  template<std::size_t M>
    requires(M <= N + 1)
  constexpr operator StringLiteral<M>() const noexcept {
    return {FromBuffer{}, data.data(), M - 1};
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
    return append(std::string_view(buffer, M - 1));
  }

  template<std::size_t M>
  constexpr bool append(const FixedString<M>& str) {
    return append(str.view());
  }

  constexpr bool append(std::string_view str) {
    const std::size_t room = N - size;
    const std::size_t count = str.size() < room ? str.size() : room;
    copyChars(data.data() + size, str.data(), count);
    size += count;
    return count == str.size();
  }
};
} // namespace detail
//--------------------------------------------------------------------------------
// to_string, toStringLiteral, ToStringLiteral
//--------------------------------------------------------------------------------

namespace detail {

template<class T>
concept isWideChar = std::is_same_v<std::remove_cv_t<T>, wchar_t> ||
                     std::is_same_v<std::remove_cv_t<T>, char8_t> ||
                     std::is_same_v<std::remove_cv_t<T>, char16_t> ||
                     std::is_same_v<std::remove_cv_t<T>, char32_t>;

template<class T>
  requires(std::is_integral_v<T> &&
           !std::is_same_v<std::remove_cv_t<T>, bool> &&
           !std::is_same_v<std::remove_cv_t<T>, char> && !isWideChar<T>)
constexpr FixedString<sizeof(T) * 8> to_string(T val) {
  using U = std::make_unsigned_t<std::remove_cv_t<T>>;
  FixedString<sizeof(T) * 8> str{};
  U magnitude = static_cast<U>(val);
  if constexpr (std::is_signed_v<T>) {
    if (val < 0) {
      str.append('-');
      magnitude = static_cast<U>(U(0) - magnitude);
    }
  }
  char digits[std::numeric_limits<U>::digits10 + 1]{};
  std::size_t count = 0;
  do {
    digits[count++] = static_cast<char>('0' + magnitude % 10);
    magnitude = static_cast<U>(magnitude / 10);
  } while (magnitude != 0);
  while (count > 0)
    str.append(digits[--count]);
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

template<isWideChar T>
constexpr FixedString<2> to_string(T val) {
  return to_string(static_cast<char>(val));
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
  static constexpr std::size_t value3 =
      value2 > value1 - 3 ? value2 : value1 - 3;
};

template<>
struct UIntOfImpl<8> {
  using type = uint64_t;
  static constexpr std::size_t value = 64;
  static constexpr std::size_t value1 = value / 4;
  static constexpr std::size_t value2 = value1 / 2;
  static constexpr std::size_t value3 =
      value2 > value1 - 2 ? value2 : value1 - 2;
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
constexpr bool sign_bit(T value) noexcept {
  return (std::bit_cast<UIntOf<T>>(value) >> (UIntOfSize<T> - 1)) != 0;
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
  res.append(std::string_view(digits, static_cast<std::size_t>(precision)));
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

  if (precision > static_cast<int>(PrecisionLimit<T>))
    precision = static_cast<int>(PrecisionLimit<T>);
  if (precision < 0)
    precision = 0;

  FixedString<str_size> res;
  const bool neg = sign_bit(Value);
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
    return {FromBuffer{}, str.data.data(), str.size};
  }
};

// A wide character is printed only when it is the same char in ASCII.
template<auto val>
consteval bool isPrintable() {
  using T = decltype(val);
  if constexpr (isWideChar<T>)
    return static_cast<char32_t>(val) < 0x80;
  else if constexpr (std::is_floating_point_v<T>)
    return sizeof(T) == 4 || sizeof(T) == 8;
  else
    return std::is_integral_v<T>;
}
} // namespace detail

template<auto val>
  requires(detail::isPrintable<val>())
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

// A template on the stream, so that only the callers need <ostream>.
template<class Traits, std::size_t N>
std::basic_ostream<char, Traits>& operator<<(
    std::basic_ostream<char, Traits>& out, const StringLiteral<N>& str) {
  out << str.data;
  return out;
}
} // namespace Values
} // namespace ext
