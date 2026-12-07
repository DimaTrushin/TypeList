#pragma once

#include "Lists.h"
#include "TypeName.h"

#include <iostream>
#include <string>

namespace ext {
namespace SM {
namespace Logger {
//--------------------------------------------------------------------------------
// Silent
//--------------------------------------------------------------------------------

struct Silent {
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
struct Cout {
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
