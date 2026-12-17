#pragma once

#include "StringLiteral.h"

#include <cstddef>
#include <string_view>

namespace ext {
namespace TypeName {
using Values::StringLiteral;

namespace detail {
constexpr std::string_view
extract_pretty_type(std::string_view pretty) noexcept {
#if defined(_MSC_VER) && !defined(__clang__)
  constexpr std::string_view noexcept_sfx = " noexcept";
  constexpr std::string_view void_sfx = "(void)";
  if (pretty.ends_with(noexcept_sfx))
    pretty.remove_suffix(noexcept_sfx.size());
  if (pretty.ends_with(void_sfx))
    pretty.remove_suffix(void_sfx.size());
  if (pretty.empty() || pretty.back() != '>')
    return pretty;

  const std::size_t end = pretty.size() - 1;
  int depth = 0;
  for (std::size_t i = pretty.size(); i-- > 0;) {
    if (pretty[i] == '>')
      ++depth;
    else if (pretty[i] == '<') {
      --depth;
      if (depth == 0)
        return pretty.substr(i + 1, end - (i + 1));
    }
  }
  return pretty;
#else
  constexpr std::string_view marker = "T = ";
  const auto start = pretty.find(marker);
  if (start == std::string_view::npos)
    return pretty;
  const auto from = start + marker.size();
  const auto end = pretty.rfind(']');
  if (end == std::string_view::npos || end < from)
    return pretty.substr(from);
  return pretty.substr(from, end - from);
#endif
}

struct NameSpan {
  std::size_t from;
  std::size_t size;
};

template<std::size_t M>
constexpr NameSpan typeSpanOf(const char (&pretty)[M]) noexcept {
  const std::string_view all(pretty, M - 1);
  const auto name = extract_pretty_type(all);
  return {static_cast<std::size_t>(name.data() - all.data()), name.size()};
}
} // namespace detail

//--------------------------------------------------------------------------------
// full
//--------------------------------------------------------------------------------

// The name is a static copy of a slice: run-time code that refers to the
// pretty function string, or to a view of it, keeps the whole string in the
// binary (also at -O0, where constexpr locals are materialized).
template<class T>
constexpr auto full() noexcept {
#if defined(_MSC_VER) && !defined(__clang__)
  constexpr auto span = detail::typeSpanOf(__FUNCSIG__);
  static constexpr StringLiteral<span.size + 1> name{
      Values::detail::FromSlice{}, __FUNCSIG__, span.from};
#elif defined(__clang__) || defined(__GNUC__) || defined(__ICCARM__)
  constexpr auto span = detail::typeSpanOf(__PRETTY_FUNCTION__);
  static constexpr StringLiteral<span.size + 1> name{
      Values::detail::FromSlice{}, __PRETTY_FUNCTION__, span.from};
#else
  static constexpr StringLiteral<1> name{""};
#endif
  return name;
}
//--------------------------------------------------------------------------------
// brief
//--------------------------------------------------------------------------------

namespace detail {
using Values::detail::FixedString;

constexpr bool isIdentChar(char c) noexcept {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
         (c >= '0' && c <= '9') || c == '_';
}

constexpr bool isSpace(char c) noexcept {
  return c == ' ' || c == '\t';
}

// Length of a "...", including both quotes. Honors \".
// 0 if unterminated.
constexpr std::size_t quotedLength(std::string_view s) noexcept {
  if (s.empty() || s.front() != '"')
    return 0;
  bool escaped = false;
  for (std::size_t i = 1; i < s.size(); ++i) {
    if (escaped) {
      escaped = false;
      continue;
    }
    if (s[i] == '\\') {
      escaped = true;
      continue;
    }
    if (s[i] == '"')
      return i + 1;
  }
  return 0;
}

// Length of <...>, including both brackets. No strings expected in
// StringLiteral's template args (just N).
constexpr std::size_t angleLength(std::string_view s) noexcept {
  if (s.empty() || s.front() != '<')
    return 0;
  int depth = 0;
  for (std::size_t i = 0; i < s.size(); ++i) {
    if (s[i] == '<')
      ++depth;
    else if (s[i] == '>') {
      --depth;
      if (depth == 0)
        return i + 1;
    }
  }
  return 0;
}

constexpr void skipSpaces(std::string_view& s) noexcept {
  while (!s.empty() && isSpace(s.front()))
    s.remove_prefix(1);
}

#if defined(_MSC_VER) && !defined(__clang__)
constexpr bool skipMsvcKeyword(std::string_view s, std::size_t i,
                               std::size_t& skip) noexcept {
  constexpr std::string_view keys[] = {"enum class ", "enum struct ", "class ",
                                       "struct ",     "enum ",        "union "};
  const auto tail = s.substr(i);
  for (auto key : keys) {
    if (tail.starts_with(key)) {
      skip = key.size();
      return true;
    }
  }
  return false;
}

template<std::size_t N>
constexpr void appendEscaped(FixedString<N>& out, char c) noexcept {
  if (c == '"' || c == '\\') {
    out.append('\\');
    out.append(c);
    return;
  }
  out.append(c);
}

constexpr int parseNextNumber(std::string_view& sv) noexcept {
  while (!sv.empty() && (sv.front() < '0' || sv.front() > '9'))
    sv.remove_prefix(1);
  if (sv.empty())
    return -1;
  int val = 0;
  while (!sv.empty() && sv.front() >= '0' && sv.front() <= '9') {
    val = val * 10 + (sv.front() - '0');
    sv.remove_prefix(1);
  }
  return val;
}
#endif

// Depth never exceeds the length, so token_start_at_depth needs no bound
// checks.
template<std::size_t M>
constexpr auto stripNS(StringLiteral<M> str) noexcept {
  FixedString<M> result{};
  std::size_t token_start_at_depth[M] = {};

  std::size_t bracket_depth = 0;
  std::size_t paren_depth = 0;
  std::size_t size = 0;
  char* const out = result.data.data();
  const char* const text = str.data;
  constexpr std::size_t n = M - 1;
#if defined(_MSC_VER) && !defined(__clang__)
  const auto view = str.view();
#endif

  for (std::size_t i = 0; i < n; ++i) {
    const char c = text[i];
#if defined(_MSC_VER) && !defined(__clang__)
    std::size_t skip = 0;
    if (skipMsvcKeyword(view, i, skip)) {
      i += skip - 1;
      continue;
    }
#endif
    // Letters, '_', '[', '{', ... : none of the characters handled below.
    if (c > '>') {
      out[size++] = c;
      continue;
    }

    if (c == '"') {
      out[size++] = c;
      for (++i; i < n; ++i) {
        out[size++] = text[i];
        if (text[i] == '\\' && i + 1 < n)
          out[size++] = text[++i];
        else if (text[i] == '"')
          break;
      }
      continue;
    }

    if (c == ':' && i + 1 < n && text[i + 1] == ':') {
      const bool isMemberPointer = i + 2 < n && text[i + 2] == '*';
      if (isMemberPointer) {
        out[size++] = ':';
        out[size++] = ':';
      } else {
        size = token_start_at_depth[bracket_depth + paren_depth];
      }
      ++i;
      continue;
    }

    out[size++] = c;

    if (c == '<') {
      ++bracket_depth;
      token_start_at_depth[bracket_depth + paren_depth] = size;
    } else if (c == '>') {
      if (bracket_depth > 0)
        --bracket_depth;
    } else if (c == '(') {
      ++paren_depth;
      token_start_at_depth[bracket_depth + paren_depth] = size;
    } else if (c == ')') {
      if (paren_depth > 0)
        --paren_depth;
    } else if (c == ',' || c == ' ') {
      token_start_at_depth[bracket_depth + paren_depth] = size;
    }
  }

  result.size = size;
  return result;
}

// If in starts with StringLiteral<N>{"text"} (or MSVC char{…}), append
// "text" and consume the dump. Type-only StringLiteral<N> is left alone.
template<std::size_t N>
constexpr bool consumeStringLiteralDump(std::string_view& in,
                                        FixedString<N>& out) noexcept {
  constexpr std::string_view kHead = "StringLiteral<";
  if (!in.starts_with(kHead))
    return false;
  if (out.size > 0 && isIdentChar(out.back()))
    return false;

  std::string_view rest = in.substr(kHead.size() - 1); // starts at '<'
  const std::size_t args = angleLength(rest);
  if (args == 0)
    return false;
  rest.remove_prefix(args);
  skipSpaces(rest);
  if (rest.empty() || rest.front() != '{')
    return false;
  rest.remove_prefix(1);
  skipSpaces(rest);

  if (!rest.empty() && rest.front() == '"') {
    const std::size_t q = quotedLength(rest);
    if (q == 0)
      return false;
    out.append(rest.substr(0, q));
    rest.remove_prefix(q);
    skipSpaces(rest);
    if (rest.empty() || rest.front() != '}')
      return false;
    rest.remove_prefix(1);
    in = rest;
    return true;
  }

#if defined(_MSC_VER) && !defined(__clang__)
  if (rest.starts_with("char")) {
    rest.remove_prefix(4);
    skipSpaces(rest);
    if (rest.empty() || rest.front() != '{')
      return false;
    rest.remove_prefix(1);
    const auto close = rest.find('}');
    if (close == std::string_view::npos)
      return false;
    std::string_view numbers = rest.substr(0, close);
    out.append('"');
    for (;;) {
      const int val = parseNextNumber(numbers);
      if (val < 0)
        break;
      if (val != 0)
        appendEscaped(out, static_cast<char>(val));
    }
    out.append('"');
    rest.remove_prefix(close + 1);
    skipSpaces(rest);
    if (!rest.empty() && rest.front() == '}')
      rest.remove_prefix(1);
    in = rest;
    return true;
  }
#endif
  return false;
}

template<std::size_t M>
constexpr auto replace_string_literals(StringLiteral<M> input) noexcept {
  FixedString<M> result{};
  const char* const text = input.data;
  constexpr std::size_t n = M - 1;
  std::size_t i = 0;
  while (i < n) {
    std::size_t dump = i;
    while (dump < n && text[dump] != 'S')
      ++dump;
    result.append(std::string_view(text + i, dump - i));
    if (dump == n)
      break;
    std::string_view current(text + dump, n - dump);
    if (consumeStringLiteralDump(current, result)) {
      i = n - current.size();
    } else {
      result.append('S');
      i = dump + 1;
    }
  }
  return result;
}
} // namespace detail

template<class T>
constexpr auto brief() noexcept {
  static constexpr auto stripped = detail::stripNS(full<T>());
  static constexpr StringLiteral<stripped.size + 1> as_type = stripped;
  static constexpr auto pretty = detail::replace_string_literals(as_type);
  static constexpr StringLiteral<pretty.size + 1> name = pretty;
  return name;
}
} // namespace TypeName
} // namespace ext
