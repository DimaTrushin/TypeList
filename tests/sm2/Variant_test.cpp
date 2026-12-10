#include "Lists/SM2/Variant.h"

#include "Lists/LContainers.h"

#include <gtest/gtest.h>

#include <cstdint>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using ext::SM2::MadeBy;

namespace TL = ext::TL;

namespace {

template<class... Ts>
using Variant = ext::SM2::Variant<ext::Values::Type_t<TL::List<Ts...>>>;

template<int n>
struct Empty {};

struct Plain {
  int count = 3;
  double ratio = 0.5;
};

struct Text {
  std::string text = std::string(40, 't');
};

struct Numbers {
  std::vector<int> numbers = std::vector<int>(16, 7);
};

// Counts the constructions, copies, moves and destructions of Tracked.
struct Counts {
  int built = 0;
  int copied = 0;
  int moved = 0;
  int destroyed = 0;
};

Counts counts;

template<int n>
struct Tracked {
  int value = n;

  Tracked() noexcept {
    ++counts.built;
  }
  explicit Tracked(int v) noexcept : value(v) {
    ++counts.built;
  }
  Tracked(const Tracked& other) noexcept : value(other.value) {
    ++counts.copied;
  }
  Tracked(Tracked&& other) noexcept : value(other.value) {
    ++counts.moved;
  }
  Tracked& operator=(const Tracked&) = delete;
  ~Tracked() {
    ++counts.destroyed;
  }
};

struct Failure : std::runtime_error {
  Failure() : std::runtime_error("failure") {
  }
};

// Its construction and its copy throw on a negative value; no move.
struct Throwing {
  int value = 0;

  explicit Throwing(int v) : value(v) {
    if (v < 0) {
      throw Failure{};
    }
  }
  Throwing(const Throwing& other) : value(other.value) {
    if (value < 0) {
      throw Failure{};
    }
  }
  Throwing& operator=(const Throwing&) = delete;
};

// Neither copyable nor movable, as a state with a RAII resource.
struct Pinned {
  int value = 0;

  explicit Pinned(int v) noexcept : value(v) {
  }
  Pinned(const Pinned&) = delete;
  Pinned& operator=(const Pinned&) = delete;
};

enum class IsNothrow { No, Yes };

struct WitnessList;
using WitnessVariant = ext::SM2::Variant<WitnessList>;

// Records the index of the variant it is built in during its construction.
template<IsNothrow isNothrow>
struct Witness {
  int seen;

  explicit Witness(const WitnessVariant& variant) noexcept(isNothrow ==
                                                           IsNothrow::Yes);
};

struct WitnessList {
  using type = TL::List<Plain, Witness<IsNothrow::Yes>, Witness<IsNothrow::No>>;
};

template<IsNothrow isNothrow>
Witness<isNothrow>::Witness(const WitnessVariant& variant) noexcept(
    isNothrow == IsNothrow::Yes)
    : seen(variant.index()) {
}

class SM2VariantCounts : public ::testing::Test {
protected:
  void SetUp() override {
    counts = {};
  }
};

using TrackedVariant = Variant<Tracked<1>, Tracked<2>, Empty<0>>;
} // namespace

TEST(SM2Variant, IndexWidthAndSize) {
  static_assert(std::is_same_v<Variant<Empty<0>>::Index, std::uint8_t>);
  static_assert(sizeof(Variant<Empty<0>, Empty<1>>) == 2);
  static_assert(sizeof(Variant<char, int>) == 8);
  static_assert(alignof(Variant<char, double>) == alignof(double));
  // The index is in the bytes after the largest alternative.
  static_assert(sizeof(Variant<double, char[9]>) == 16);
  static_assert(sizeof(Variant<char[3], std::int16_t>) == 4);
}

namespace {
template<int n>
struct Many {};

template<class Ints>
struct ManyOf;

template<int... is>
struct ManyOf<std::integer_sequence<int, is...>> {
  using type = Variant<Many<is>...>;
};

template<int count>
using ManyVariant =
    typename ManyOf<std::make_integer_sequence<int, count>>::type;
} // namespace

TEST(SM2Variant, IndexWidthForManyAlternatives) {
  static_assert(std::is_same_v<ManyVariant<255>::Index, std::uint8_t>);
  static_assert(std::is_same_v<ManyVariant<256>::Index, std::uint16_t>);
  static_assert(sizeof(ManyVariant<256>) == 4);
  ManyVariant<300> many;
  many.emplace<Many<299>>();
  EXPECT_EQ(many.index(), 299);
  EXPECT_EQ(many.idle, 300);
  EXPECT_TRUE(many.holds<Many<299>>());
  int visited = 0;
  EXPECT_TRUE((many.visit<TL::List<Many<0>, Many<299>>>(
      [&visited](auto&) { ++visited; })));
  EXPECT_EQ(visited, 1);
}

TEST(SM2Variant, StartsIdle) {
  Variant<Plain, Text> variant;
  EXPECT_TRUE(variant.isIdle());
  EXPECT_EQ(variant.index(), variant.idle);
  EXPECT_FALSE(variant.holds<Plain>());
  EXPECT_FALSE((variant.holdsAnyOf<TL::List<Plain, Text>>()));
  using PlainOrText = Variant<Plain, Text>;
  static_assert(PlainOrText::indexOf<Plain> == 0);
  static_assert(PlainOrText::indexOf<Text> == 1);
  static_assert(PlainOrText::idle == 2);
}

TEST(SM2Variant, EmplaceBuildsByBraces) {
  Variant<Plain, Text, Numbers> variant;
  Plain& plain = variant.emplace<Plain>();
  EXPECT_TRUE(variant.holds<Plain>());
  EXPECT_EQ(&plain, &variant.get<Plain>());
  EXPECT_EQ(plain.count, 3);
  EXPECT_EQ(plain.ratio, 0.5);
  static_assert(noexcept(variant.emplace<Plain>()));
  static_assert(!noexcept(variant.emplace<Text>()));
}

TEST(SM2Variant, EmplaceFromArguments) {
  Variant<Plain, Text> variant;
  variant.emplace<Text>(std::string(50, 'a'));
  EXPECT_EQ(variant.get<Text>().text, std::string(50, 'a'));
  const auto& constant = variant;
  EXPECT_EQ(constant.get<Text>().text.size(), 50u);
}

TEST(SM2Variant, EmplaceFromFactoryWithoutMove) {
  Variant<Pinned, Plain> variant;
  const auto make = []() noexcept { return Pinned{7}; };
  using Made = MadeBy<Pinned, decltype(make)>;
  static_assert(std::is_nothrow_constructible_v<Pinned, Made>);
  static_assert(noexcept(variant.emplace<Pinned>(Made{make})));
  variant.emplace<Pinned>(Made{make});
  EXPECT_EQ(variant.get<Pinned>().value, 7);
}

TEST_F(SM2VariantCounts, FactoryResultIsNotMoved) {
  TrackedVariant variant;
  const auto make = [] { return Tracked<1>{5}; };
  using Made = MadeBy<Tracked<1>, decltype(make)>;
  static_assert(!std::is_nothrow_constructible_v<Tracked<1>, Made>);
  variant.emplace<Tracked<1>>(Made{make});
  EXPECT_EQ(variant.get<Tracked<1>>().value, 5);
  EXPECT_EQ(counts.built, 1);
  EXPECT_EQ(counts.moved, 0);
  EXPECT_EQ(counts.copied, 0);
}

TEST(SM2Variant, ThrowingEmplaceStaysIdle) {
  Variant<Throwing, Plain> variant;
  EXPECT_THROW(variant.emplace<Throwing>(-1), Failure);
  EXPECT_TRUE(variant.isIdle());
  variant.emplace<Throwing>(2);
  EXPECT_EQ(variant.get<Throwing>().value, 2);
}

TEST_F(SM2VariantCounts, ReplaceDestroysTheSourceFirst) {
  TrackedVariant variant;
  variant.emplace<Tracked<1>>();
  variant.replace<Tracked<1>, Tracked<2>>(9);
  EXPECT_TRUE(variant.holds<Tracked<2>>());
  EXPECT_EQ(variant.get<Tracked<2>>().value, 9);
  EXPECT_EQ(counts.built, 2);
  EXPECT_EQ(counts.destroyed, 1);
}

TEST(SM2Variant, ThrowingReplaceLeavesIdle) {
  Variant<Throwing, Plain> variant;
  variant.emplace<Plain>();
  EXPECT_THROW((variant.replace<Plain, Throwing>(-1)), Failure);
  EXPECT_TRUE(variant.isIdle());
}

TEST(SM2Variant, IdleIsWrittenOnlyBeforeAThrowingBuild) {
  WitnessVariant variant;
  variant.emplace<Plain>();
  variant.replace<Plain, Witness<IsNothrow::Yes>>(variant);
  EXPECT_EQ(variant.get<Witness<IsNothrow::Yes>>().seen,
            WitnessVariant::indexOf<Plain>);
  variant.replace<Witness<IsNothrow::Yes>, Witness<IsNothrow::No>>(variant);
  EXPECT_EQ(variant.get<Witness<IsNothrow::No>>().seen, WitnessVariant::idle);
  EXPECT_TRUE(variant.holds<Witness<IsNothrow::No>>());
}

TEST_F(SM2VariantCounts, ReplaceBySourceMovesTheTargetOnce) {
  TrackedVariant variant;
  variant.emplace<Tracked<1>>(4);
  int sourceAtMake = 0;
  variant.replaceBy<Tracked<1>, Tracked<2>>(
      [&sourceAtMake](Tracked<1>& source) noexcept {
        sourceAtMake = source.value;
        return Tracked<2>{source.value * 10};
      });
  EXPECT_EQ(sourceAtMake, 4);
  EXPECT_TRUE(variant.holds<Tracked<2>>());
  EXPECT_EQ(variant.get<Tracked<2>>().value, 40);
  EXPECT_EQ(counts.moved, 1);
  EXPECT_EQ(counts.copied, 0);
  // The source and the temporary.
  EXPECT_EQ(counts.destroyed, 2);
}

TEST_F(SM2VariantCounts, ThrowingReplaceByDestroysTheSource) {
  TrackedVariant variant;
  variant.emplace<Tracked<1>>();
  const auto make = [](Tracked<1>&) -> Tracked<2> { throw Failure{}; };
  static_assert(!noexcept(variant.replaceBy<Tracked<1>, Tracked<2>>(make)));
  EXPECT_THROW((variant.replaceBy<Tracked<1>, Tracked<2>>(make)), Failure);
  EXPECT_TRUE(variant.isIdle());
  EXPECT_EQ(counts.destroyed, 1);
}

TEST(SM2Variant, VisitCallsOnlyTheSubset) {
  Variant<Empty<0>, Empty<1>, Plain> variant;
  int calls = 0;
  const auto count = [&calls](const auto&) { ++calls; };
  EXPECT_FALSE((variant.visit<TL::List<Empty<0>, Plain>>(count)));
  variant.emplace<Empty<1>>();
  EXPECT_FALSE((variant.visit<TL::List<Empty<0>, Plain>>(count)));
  EXPECT_EQ(calls, 0);
  variant.reset();
  variant.emplace<Plain>();
  EXPECT_TRUE(
      (variant.visit<TL::List<Empty<0>, Plain>>([&calls](auto& alternative) {
        using T = std::remove_reference_t<decltype(alternative)>;
        static_assert(!std::is_const_v<T>);
        if constexpr (std::is_same_v<T, Plain>) {
          calls += alternative.count;
        }
      })));
  EXPECT_EQ(calls, 3);
  const auto& constant = variant;
  EXPECT_TRUE((constant.visit<TL::List<Plain>>([&calls](auto& alternative) {
    static_assert(
        std::is_const_v<std::remove_reference_t<decltype(alternative)>>);
    calls += alternative.count;
  })));
  EXPECT_EQ(calls, 6);
  EXPECT_TRUE((variant.holdsAnyOf<TL::List<Empty<1>, Plain>>()));
  EXPECT_FALSE((variant.holdsAnyOf<TL::List<Empty<0>, Empty<1>>>()));
}

TEST_F(SM2VariantCounts, ResetDestroysTheAlternative) {
  TrackedVariant variant;
  variant.reset();
  variant.emplace<Tracked<2>>();
  variant.reset();
  EXPECT_TRUE(variant.isIdle());
  EXPECT_EQ(counts.destroyed, 1);
  variant.emplace<Tracked<1>>();
  variant.reset<Tracked<1>>();
  EXPECT_TRUE(variant.isIdle());
  EXPECT_EQ(counts.destroyed, 2);
  variant.emplace<Empty<0>>();
  variant.reset();
  EXPECT_EQ(counts.destroyed, 2);
}

TEST_F(SM2VariantCounts, DestructorDestroysTheAlternative) {
  {
    TrackedVariant variant;
    variant.emplace<Tracked<2>>();
  }
  EXPECT_EQ(counts.destroyed, 1);
  {
    TrackedVariant variant;
  }
  EXPECT_EQ(counts.destroyed, 1);
}

TEST(SM2Variant, CopyIsExact) {
  Variant<Plain, Text, Numbers> variant;
  variant.emplace<Text>();
  auto text = variant;
  EXPECT_TRUE(text.holds<Text>());
  EXPECT_EQ(text.get<Text>().text, std::string(40, 't'));
  EXPECT_NE(text.get<Text>().text.data(), variant.get<Text>().text.data());
  variant.reset();
  variant.emplace<Plain>();
  variant.get<Plain>().count = 11;
  auto plain = variant;
  EXPECT_EQ(plain.get<Plain>().count, 11);
  text = plain;
  EXPECT_EQ(text.get<Plain>().count, 11);
  plain.reset();
  plain.emplace<Numbers>();
  text = plain;
  EXPECT_EQ(text.get<Numbers>().numbers, std::vector<int>(16, 7));
  const auto& same = text;
  text = same;
  EXPECT_EQ(text.get<Numbers>().numbers.size(), 16u);
  Variant<Plain, Text, Numbers> idle;
  text = idle;
  EXPECT_TRUE(text.isIdle());
}

TEST(SM2Variant, ThrowingCopyAssignmentLeavesIdle) {
  Variant<Throwing, Plain> source;
  source.emplace<Throwing>(1);
  source.get<Throwing>().value = -1;
  Variant<Throwing, Plain> target;
  target.emplace<Plain>();
  EXPECT_THROW(target = source, Failure);
  EXPECT_TRUE(target.isIdle());
  EXPECT_TRUE(source.holds<Throwing>());
  using Throws = Variant<Throwing, Plain>;
  EXPECT_THROW(Throws{source}, Failure);
}

TEST(SM2Variant, MoveTakesWithoutAllocatingAndLeavesIdle) {
  Variant<Plain, Text, Numbers> variant;
  variant.emplace<Text>();
  const char* const text = variant.get<Text>().text.data();
  auto moved = std::move(variant);
  EXPECT_TRUE(variant.isIdle());
  EXPECT_EQ(moved.get<Text>().text.data(), text);
  Variant<Plain, Text, Numbers> numbers;
  numbers.emplace<Numbers>();
  const int* const ints = numbers.get<Numbers>().numbers.data();
  moved = std::move(numbers);
  EXPECT_TRUE(numbers.isIdle());
  EXPECT_EQ(moved.get<Numbers>().numbers.data(), ints);
  auto& same = moved;
  moved = std::move(same);
  EXPECT_TRUE(moved.holds<Numbers>());
}

TEST(SM2Variant, MoveOfBytesLeavesIdle) {
  Variant<Plain, int> variant;
  variant.emplace<Plain>().count = 8;
  Variant<Plain, int> moved = std::move(variant);
  EXPECT_TRUE(variant.isIdle());
  EXPECT_EQ(moved.get<Plain>().count, 8);
  variant = std::move(moved);
  EXPECT_TRUE(moved.isIdle());
  EXPECT_EQ(variant.get<Plain>().count, 8);
}

// A member in the tail padding of the variant, as the flag of an object.
struct WithTail {
  [[no_unique_address]] Variant<Plain, Text> variant;
  char tail = 0;
};

static_assert(sizeof(WithTail) == sizeof(Variant<Plain, Text>));

TEST(SM2Variant, CopyOfBytesKeepsTheTailOfTheTarget) {
  WithTail source;
  source.variant.emplace<Plain>().count = 5;
  source.tail = 's';
  WithTail target;
  target.tail = 't';
  target.variant = source.variant;
  EXPECT_EQ(target.variant.get<Plain>().count, 5);
  EXPECT_EQ(target.tail, 't');
  target.variant.reset();
  target.variant = std::move(source.variant);
  EXPECT_EQ(target.variant.get<Plain>().count, 5);
  EXPECT_EQ(target.tail, 't');
  EXPECT_EQ(source.tail, 's');
}

TEST_F(SM2VariantCounts, MoveDestroysTheMovedAlternative) {
  TrackedVariant variant;
  variant.emplace<Tracked<1>>(3);
  TrackedVariant moved = std::move(variant);
  EXPECT_EQ(moved.get<Tracked<1>>().value, 3);
  EXPECT_EQ(counts.moved, 1);
  EXPECT_EQ(counts.destroyed, 1);
}

TEST(SM2Variant, SpecialMembersFollowTheAlternatives) {
  using Bytes = Variant<Plain, int, Empty<0>>;
  static_assert(std::is_trivially_copy_constructible_v<Bytes>);
  static_assert(std::is_trivially_copy_assignable_v<Bytes>);
  static_assert(std::is_trivially_destructible_v<Bytes>);
  static_assert(std::is_nothrow_move_constructible_v<Bytes>);
  static_assert(!std::is_trivially_move_constructible_v<Bytes>);

  using Strings = Variant<Plain, Text, Numbers>;
  static_assert(!std::is_trivially_destructible_v<Strings>);
  static_assert(std::is_copy_constructible_v<Strings>);
  static_assert(!std::is_nothrow_copy_constructible_v<Strings>);
  static_assert(std::is_nothrow_move_constructible_v<Strings>);
  static_assert(std::is_nothrow_move_assignable_v<Strings>);

  using Pinning = Variant<Plain, Pinned>;
  static_assert(!std::is_copy_constructible_v<Pinning>);
  static_assert(!std::is_move_constructible_v<Pinning>);
  static_assert(!std::is_copy_assignable_v<Pinning>);
  static_assert(!std::is_move_assignable_v<Pinning>);
  static_assert(std::is_trivially_destructible_v<Pinning>);

  using Throws = Variant<Plain, Throwing>;
  static_assert(std::is_copy_constructible_v<Throws>);
  static_assert(!std::is_nothrow_move_constructible_v<Throws>);
}

TEST(SM2Variant, NonMovableStateLivesInPlace) {
  Variant<Pinned, Plain> variant;
  variant.emplace<Pinned>(3);
  EXPECT_EQ(variant.get<Pinned>().value, 3);
  variant.replace<Pinned, Plain>();
  variant.replace<Plain, Pinned>(4);
  EXPECT_EQ(variant.get<Pinned>().value, 4);
}
