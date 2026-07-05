#pragma once

#include "StringLiteral.h"

#include <string>
#include <string_view>

namespace ext {
namespace TypeName {
using Values::StringLiteral;
//--------------------------------------------------------------------------------
// full
//--------------------------------------------------------------------------------

template<class T>
constexpr auto full() noexcept {
  static constexpr int type = 4;
  static constexpr int nspace = 13;
#if defined(_MSC_VER) && !defined(__clang__)
  static constexpr Values::StringLiteral str = __FUNCSIG__;
  static constexpr int spec = 7;
  static constexpr int fname1 = 5;
  static constexpr int fname2 = 16;
  static constexpr int front = type + 1 + spec + 1 + nspace + 2 + fname1;
  static constexpr int back = fname2;
  return str.template pop_front<front>().template pop_back<back>();
#elif defined(__clang__)
  Values::StringLiteral str = __PRETTY_FUNCTION__;
  static constexpr int fname = 6;
  static constexpr int withgap = 4;
  static constexpr int front = type + 1 + nspace + 2 + fname + 1 + withgap + 1;
  static constexpr int back = 1;
  return str.template pop_front<front>().template pop_back<back>();
#elif defined(__GNUC__)
  Values::StringLiteral str = __PRETTY_FUNCTION__;
  static constexpr int cexpr = 9;
  static constexpr int fname = 6;
  static constexpr int withgap = 9;
  static constexpr int front =
      cexpr + 1 + type + 1 + nspace + 2 + fname + 1 + withgap + 1;
  static constexpr int back = 1;
  return str.template pop_front<front>().template pop_back<back>();
#elif defined(__ICCARM__)
  Values::StringLiteral str = __PRETTY_FUNCTION__;
  return str;
#endif
}
//--------------------------------------------------------------------------------
// breaf
//--------------------------------------------------------------------------------

namespace detail {
using Values::detail::FixedString;

// neural network
// did not even try to read this
constexpr bool startsWithAt(std::string_view str, size_t index,
                            std::string_view prefix) {
  if (index + prefix.length() > str.length())
    return false;
  for (size_t i = 0; i < prefix.length(); ++i) {
    if (str[index + i] != prefix[i])
      return false;
  }
  return true;
}

// neural network
// did not even try to read this
template<size_t M>
constexpr auto stripNS(StringLiteral<M> str) noexcept {
  FixedString<M> result{};

  // Tracks the start index of the current active token (after the last seen
  // '::') for each template/parenthesis nesting layer. Max depth limit set
  // to 32.
  size_t token_start_at_depth[32] = {0};

  int bracket_depth = 0;
  int paren_depth = 0;

  for (size_t i = 0; i < str.size(); ++i) {
    char c = str[i];

#if defined(_MSC_VER) && !defined(__clang__)
    if (startsWithAt(str.view(), i, "class ")) {
      i += 5;
      continue;
    }

    if (startsWithAt(str.view(), i, "struct ")) {
      i += 6;
      continue;
    }
#endif
    // If we hit a scope separator '::'
    if (c == ':' && (i + 1 < str.size()) && str[i + 1] == ':') {
      int current_depth = bracket_depth + paren_depth;

      // Rewind our output buffer index back to the start of this specific token
      // layer, effectively wiping out everything to its left within this scope
      // level.
      if (current_depth < 32) {
        result.size = token_start_at_depth[current_depth];
      }

      ++i; // Skip the second colon
      continue;
    }

    // Write the current character into our fixed string buffer
    result.data[result.size] = c;
    result.size++;

    // Track changes to nesting depth *after* writing the symbol or processing
    // scope bounds
    if (c == '<') {
      ++bracket_depth;
      if ((bracket_depth + paren_depth) < 32) {
        token_start_at_depth[bracket_depth + paren_depth] = result.size;
      }
    } else if (c == '>') {
      if (bracket_depth > 0)
        --bracket_depth;
    } else if (c == '(') {
      ++paren_depth;
      if ((bracket_depth + paren_depth) < 32) {
        token_start_at_depth[bracket_depth + paren_depth] = result.size;
      }
    } else if (c == ')') {
      if (paren_depth > 0)
        --paren_depth;
    }
    // Commas and spaces separate template arguments, restarting the token
    // baseline tracker
    else if (c == ',' || c == ' ') {
      int current_depth = bracket_depth + paren_depth;
      if (current_depth < 32) {
        token_start_at_depth[current_depth] = result.size;
      }
    }
  }

  result.data[result.size] = '\0'; // Null-terminate safely
  return result;
}

// neural network
// Helper to check if a string_view starts with a prefix
constexpr bool starts_with(std::string_view sv, std::string_view prefix) {
  if (sv.size() < prefix.size())
    return false;
  for (size_t i = 0; i < prefix.size(); ++i) {
    if (sv[i] != prefix[i])
      return false;
  }
  return true;
}

#if defined(_MSC_VER) && !defined(__clang__)
// neural network
// Helper to parse a single number and advance the view
constexpr int parse_next_number(std::string_view& sv) {
  // Skip non-digit characters
  while (!sv.empty() && (sv.front() < '0' || sv.front() > '9')) {
    sv.remove_prefix(1);
  }
  if (sv.empty())
    return -1;

  int val = 0;
  while (!sv.empty() && sv.front() >= '0' && sv.front() <= '9') {
    val = val * 10 + (sv.front() - '0');
    sv.remove_prefix(1);
  }
  return val;
}

// neural network
// The main processing function
template<size_t M>
constexpr auto replace_string_literals(StringLiteral<M> input) {
  detail::FixedString<M - 1> result;

  std::string_view current = input.view();
  current.remove_suffix(1);
  std::string_view pattern_start = "StringLiteral<";

  while (!current.empty()) {
    if (starts_with(current, pattern_start)) {
      // Find where the whole expression ends by looking for the matching outer
      // '}' Format: StringLiteral<n>{char{a1,a2,...,0}}
      size_t outer_brace_open = current.find('{');
      size_t inner_char_start = current.find("char{");

      if (outer_brace_open != std::string_view::npos &&
          inner_char_start != std::string_view::npos) {
        // Advance past "StringLiteral<n>{char{"
        current.remove_prefix(inner_char_start + 5);

        // Isolate the inner block containing numbers until the first closing
        // '}'
        size_t inner_brace_close = current.find('}');
        if (inner_brace_close != std::string_view::npos) {
          std::string_view numbers_block = current.substr(0, inner_brace_close);

          result.append('"');

          // Parse each number inside this block
          while (!numbers_block.empty()) {
            int val = parse_next_number(numbers_block);
            if (val == -1)
              break;        // No more digits
            if (val != 0) { // Skip trailing null-terminator
              result.append(static_cast<char>(val));
            }
          }

          result.append('"');

          // Advance current past the closing tokens "}}"
          current.remove_prefix(inner_brace_close);
          if (starts_with(current, "}}")) {
            current.remove_prefix(2);
          } else if (starts_with(current, "} }")) {
            current.remove_prefix(3);
          } else {
            // Safe fallback match to clear out the outer closing bracket
            size_t next_close = current.find('}');
            if (next_close != std::string_view::npos)
              current.remove_prefix(next_close + 1);
          }
          continue;
        }
      }
    }

    // If no token sequence matched, push the current character and move forward
    result.append(current.front());
    current.remove_prefix(1);
  }

  return result;
}
#elif defined(__GNUC__) || defined(__clang__)
template<size_t M>
constexpr auto replace_string_literals(StringLiteral<M> input) {
  detail::FixedString<M - 1> result;

  std::string_view current = input.view();
  current.remove_suffix(1);
  std::string_view pattern_start = "StringLiteral<";

  while (!current.empty()) {
    if (starts_with(current, pattern_start)) {
      // Find where the whole expression ends by looking for the matching outer
      // '}' Format: StringLiteral<n>{"a1a2...0"}
      size_t brace_open = current.find('{');

      if (brace_open != std::string_view::npos) {
        // Advance past "StringLiteral<n>{"
        current.remove_prefix(brace_open + 1);

        size_t brace_close = current.find('}');
        if (brace_close != std::string_view::npos) {
          std::string_view str_block = current.substr(0, brace_close);
          result.append(str_block);

          current.remove_prefix(brace_close + 1);
          continue;
        }
      }
    }
    // If no token sequence matched, push the current character and move forward
    result.append(current.front());
    current.remove_prefix(1);
  }

  return result;
}
#else
template<size_t M>
constexpr auto replace_string_literals(StringLiteral<M> input) {
  detail::FixedString<M - 1> str = input.data;
  return str;
}
#endif

template<size_t M, StringLiteral<M> str>
constexpr auto correctStrLits() {
  static constexpr auto fstr = replace_string_literals(str);
  static constexpr StringLiteral<fstr.size + 1> str1 = fstr;
  return str1;
}
} // namespace detail

template<class T>
constexpr auto breaf() noexcept {
  static constexpr auto fstr = detail::stripNS(full<T>());
  static constexpr StringLiteral<fstr.size + 1> str = fstr;
  return detail::correctStrLits<str.capacity(), str>();
}
} // namespace TypeName
} // namespace ext
