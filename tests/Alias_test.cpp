#include "Lists/Alias.h"

#include <gtest/gtest.h>
#include <memory>
#include <string>
#include <type_traits>

using ext::Alias;

namespace {
struct NameTag;
using Name = Alias<std::string, NameTag>;
using Owner = Alias<std::unique_ptr<int>, struct OwnerTag>;
} // namespace

TEST(Alias, LvalueConvertsToItsMember) {
  const Name name{std::string{"x"}};
  const std::string& view = name;
  EXPECT_EQ(&view, &name.value);
}

TEST(Alias, TemporaryMovesItsValueOut) {
  const std::string& text = Name{std::string{"temporary"}};
  EXPECT_EQ(text, "temporary");

  std::unique_ptr<int> moved = Owner{std::make_unique<int>(7)};
  ASSERT_NE(moved, nullptr);
  EXPECT_EQ(*moved, 7);

  static_assert(!std::is_convertible_v<Owner&, std::unique_ptr<int>>);
  static_assert(std::is_nothrow_convertible_v<Owner, std::unique_ptr<int>>);
  static_assert(std::is_nothrow_convertible_v<const Name&, const std::string&>);
}
