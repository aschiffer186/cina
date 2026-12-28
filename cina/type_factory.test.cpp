#include <cina/type_factory.hpp>

#include <cina/skills.hpp>

#include <gtest/gtest.h>

TEST(type_factory, strong_type_base) {
  struct test {};

  using type = cina::new_type<test, "Tag">;

  // Test basic type
  EXPECT_TRUE((std::derived_from<type, cina::strong_type<test, "Tag">>));
  EXPECT_TRUE(
      (std::derived_from<type,
                         cina::skills::dereference::skill<
                             cina::_detail::_strong_type_impl<test, "Tag">>>));
  EXPECT_TRUE(
      (std::derived_from<type,
                         cina::skills::indirection::skill<
                             cina::_detail::_strong_type_impl<test, "Tag">>>));

  // Test references
  using view = cina::new_type<test&, "View">;
  EXPECT_TRUE((std::derived_from<view, cina::strong_type<test&, "View">>));
  EXPECT_TRUE((
      std::derived_from<view,
                        cina::skills::dereference::skill<
                            cina::_detail::_strong_type_impl<test&, "View">>>));
  EXPECT_TRUE((
      std::derived_from<view,
                        cina::skills::indirection::skill<
                            cina::_detail::_strong_type_impl<test&, "View">>>));

  using const_view = cina::new_type<const test&, "View">;
  EXPECT_TRUE(
      (std::derived_from<const_view, cina::strong_type<const test&, "View">>));
  EXPECT_TRUE((std::derived_from<
               const_view,
               cina::skills::dereference::skill<
                   cina::_detail::_strong_type_impl<const test&, "View">>>));
  EXPECT_TRUE((std::derived_from<
               const_view,
               cina::skills::indirection::skill<
                   cina::_detail::_strong_type_impl<const test&, "View">>>));

  // Test pointers
  using pointer = cina::new_type<test*, "Pointer">;
  EXPECT_TRUE(
      (std::derived_from<pointer, cina::strong_type<test*, "Pointer">>));
  EXPECT_TRUE(
      (std::derived_from<
          pointer, cina::skills::dereference::skill<
                       cina::_detail::_strong_type_impl<test*, "Pointer">>>));
  EXPECT_TRUE(
      (std::derived_from<
          pointer, cina::skills::indirection::skill<
                       cina::_detail::_strong_type_impl<test*, "Pointer">>>));

  using const_pointer = cina::new_type<const test*, "Pointer">;
  EXPECT_TRUE((std::derived_from<const_pointer,
                                 cina::strong_type<const test*, "Pointer">>));
  EXPECT_TRUE((std::derived_from<
               const_pointer,
               cina::skills::dereference::skill<
                   cina::_detail::_strong_type_impl<const test*, "Pointer">>>));
  EXPECT_TRUE((std::derived_from<
               const_pointer,
               cina::skills::indirection::skill<
                   cina::_detail::_strong_type_impl<const test*, "Pointer">>>));

  // Make sure we aren't adding fluff
  EXPECT_EQ(sizeof(type), sizeof(test));
  EXPECT_EQ(alignof(type), alignof(test));
  EXPECT_TRUE(std::is_standard_layout_v<type>);
  EXPECT_TRUE(std::is_structural_v<type>);
  EXPECT_TRUE(std::is_implicit_lifetime_v<type>);
}