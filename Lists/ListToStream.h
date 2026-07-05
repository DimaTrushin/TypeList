#pragma once

#include "Lists.h"
#include "StringLiteral.h"

#include <ostream>

namespace ext {
namespace AL {
//--------------------------------------------------------------------------------
// operator<<
//--------------------------------------------------------------------------------

namespace detail {
using Values::StringLiteral;

template<StringLiteral left, StringLiteral right, StringLiteral delimiter>
struct Join {
  static constexpr auto value = left + delimiter + right;
  using value_type = Values::TypeOf<value>;
};

template<StringLiteral left, StringLiteral right>
struct JoinWithComma : Join<left, right, ", "> {};
} // namespace detail

template<class TList, class = std::enable_if_t<isList<TList>>>
std::ostream& operator<<(std::ostream& out, TList) {
  if constexpr (isEmpty<TList>) {
    out << "[ ]";
  } else {
    using SList = fast::MapT<Values::ToStringLiteral_t, TList>;
    static constexpr detail::StringLiteral content =
        FoldL0T<detail::JoinWithComma, SList>;
    static constexpr detail::StringLiteral txt = "[" + content + "]";
    out << txt;
  }
  return out;
}
} // namespace AL

using AL::operator<<;

namespace EL {
//--------------------------------------------------------------------------------
// operator<<
//--------------------------------------------------------------------------------

template<class TList, class = std::enable_if_t<isList<TList>>>
std::ostream& operator<<(std::ostream& out, TList) {
  using AList = AL::fast::FromEList<TList, AL::List>;
  out << AList{};
  return out;
}
} // namespace EL

using EL::operator<<;
} // namespace ext
