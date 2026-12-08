#pragma once

#include "Builtins.h"
#include "Lists.h"
#include "TypeName.h"

#include <iostream>
#include <string>

namespace ext {
namespace SM {
namespace Logger {
//--------------------------------------------------------------------------------
// Tag, isLogger
//--------------------------------------------------------------------------------

// A logger is a State Machine template argument derived from Tag. Like
// Silent, it has the member types Base (the logger that operator<< returns)
// and Next (the logger of the nested calls), operator<< and
// printCommaSplit<Args...>().
struct Tag {};

template<class T>
constexpr bool isLogger = EXT_IS_BASE_OF(Tag, T);
//--------------------------------------------------------------------------------
// None, isOn
//--------------------------------------------------------------------------------

// The default logger: the logging calls are compiled out, nothing of a logger
// is instantiated for it.
struct None : Tag {
  using Base = None;
  using Next = None;
};

template<class Log>
constexpr bool isOn = !EXT_IS_SAME(Log, None);
//--------------------------------------------------------------------------------
// Silent
//--------------------------------------------------------------------------------

struct Silent : Tag {
  using Base = Silent;
  using Next = Silent;
  template<class T>
  Base operator<<(const T&) const noexcept {
    return Base{};
  }
  template<class... Args>
  Base printCommaSplit() const noexcept {
    return Base{};
  }
};
//--------------------------------------------------------------------------------
// Cout
//--------------------------------------------------------------------------------

namespace detail {
using Values::StringLiteral;
using Values::Type_t;
using Values::type_t;

template<class T>
using Name = Values::MakeValue<TypeName::brief<T>()>;

template<auto x, auto y>
struct JoinWithComma {
  static constexpr auto value = x + ", " + y;
  using value_type = std::remove_cv_t<decltype(value)>;
};

template<int tab>
struct Cout : Tag {
  using Base = Cout<0>;
  using Next = Cout<tab + 2>;
  template<class T>
  Base operator<<(const T& t) const noexcept {
    std::cout << std::string(tab, ' ') << t;
    return Base{};
  }

  template<class T>
  Base operator<<(const Type_t<T>&) const noexcept {
    std::cout << std::string(tab, ' ') << TypeName::brief<T>();
    return Base{};
  }

  template<class... Args>
  Base printCommaSplit() const noexcept {
    using List = TL::List<Args...>;
    using NList = TL::fast::Map<detail::Name, List>;
    using ANList = AL::fast::FromTList<NList>;
    if constexpr (!AL::fast::isEmpty<ANList>) {
      static constexpr auto str = AL::fast::FoldL0T<JoinWithComma, ANList>;
      std::cout << std::string(tab, ' ') << str;
    }
    return Base{};
  }
};
} // namespace detail

using Cout = detail::Cout<0>;
} // namespace Logger
} // namespace SM
} // namespace ext
