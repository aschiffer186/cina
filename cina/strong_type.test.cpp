#include <cina/strong_type.hpp>

#include <gtest/gtest.h>

#include <concepts>

TEST(strong_type, constructor) {
  // Only test non-trivial constructor properties

  // Test incompatible strong-types are not constructible from each other
  EXPECT_FALSE((std::constructible_from<cina::strong_type<int, "Tag">,
                                        cina::strong_type<int, "Tag2">>));

  // Check we don't violate reference rules and that we don't allow construcing
  // references from temporaries.
  EXPECT_FALSE(
      (std::constructible_from<cina::strong_type<int&, "Tag">, int&&>));
  EXPECT_FALSE(
      (std::constructible_from<cina::strong_type<int&, "Tag">, const int&&>));
  EXPECT_FALSE(
      (std::constructible_from<cina::strong_type<int&, "Tag">, const int&>));
  EXPECT_FALSE(
      (std::constructible_from<cina::strong_type<const int&, "Tag">, int&&>));
  EXPECT_FALSE((std::constructible_from<cina::strong_type<const int&, "Tag">,
                                        const int&&>));
  EXPECT_TRUE(
      (std::constructible_from<cina::strong_type<const int&, "Tag">, int&>));
}