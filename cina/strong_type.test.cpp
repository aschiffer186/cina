#include <cina/strong_type.hpp>

#include <gtest/gtest.h>

#include <concepts>
#include <vector>

TEST(strong_type, cxx_properties) {
  // Strong type wrappers should be laid out exactly like the underlying type
  // with no fluff.
  using test_type = cina::strong_type<int, "Tag">;
  EXPECT_EQ(sizeof(test_type), sizeof(int));
  EXPECT_EQ(alignof(test_type), alignof(int));
  EXPECT_TRUE(std::is_standard_layout_v<test_type>);
  EXPECT_TRUE(std::is_structural_v<test_type>);
  EXPECT_TRUE(std::is_implicit_lifetime_v<test_type>);

  struct complicated_type {
    virtual ~complicated_type() {}

    virtual void func() {}
  };

  using test_type2 = cina::strong_type<complicated_type, "Tag">;
  EXPECT_EQ(sizeof(test_type2), sizeof(complicated_type));
  EXPECT_EQ(alignof(test_type2), alignof(complicated_type));
  EXPECT_FALSE(std::is_standard_layout_v<test_type2>);
  EXPECT_FALSE(std::is_structural_v<test_type2>);
  EXPECT_FALSE(std::is_implicit_lifetime_v<test_type2>);
}

TEST(strong_type, constructor) {
  // Only test non-trivial constructor properties

  // Test incompatible strong-types are not constructible from each other
  EXPECT_FALSE((std::constructible_from<cina::strong_type<int, "Tag">,
                                        cina::strong_type<int, "Tag2">>));

  // Ensure constructors are explicit
  EXPECT_TRUE((std::constructible_from<cina::strong_type<int, "Tag">, int>));
  EXPECT_FALSE((std::convertible_to<int, cina::strong_type<int, "Tag">>));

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

  // Ensure constructors are explicit
  EXPECT_TRUE((std::constructible_from<cina::strong_type<int&, "Tag">, int&>));
  EXPECT_FALSE((std::convertible_to<int&, cina::strong_type<int&, "Tag">>));

  // Check pointer rules are followed
  EXPECT_FALSE(
      (std::constructible_from<cina::strong_type<int*, "Tag">, const int*>));
  EXPECT_TRUE(
      (std::constructible_from<cina::strong_type<const int*, "Tag">, int*>));

  // Check that we allow derived -> base conversions
  class base {};

  class derived : public base {};

  EXPECT_TRUE(
      (std::constructible_from<cina::strong_type<base&, "Tag">, derived&>));
  EXPECT_FALSE(
      (std::constructible_from<cina::strong_type<derived&, "Tag">, base&>));
  EXPECT_TRUE(
      (std::constructible_from<cina::strong_type<base*, "Tag">, derived*>));
  EXPECT_FALSE(
      (std::constructible_from<cina::strong_type<derived*, "Tag">, base*>));

  // Check properties of constructing with references
  int i{};
  cina::strong_type<int&, "Tag"> rt{i};
  EXPECT_EQ(&rt.unwrap(), &i);

  cina::strong_type<const int&, "Tag"> rt2{i};
  EXPECT_EQ(&rt2.unwrap(), &i);

  // Check properties of constructing with pointers
  cina::strong_type<int*, "Tag"> pt{&i};
  EXPECT_EQ(pt.unwrap(), &i);

  cina::strong_type<const int*, "Tag"> pt2{&i};
  EXPECT_EQ(pt2.unwrap(), &i);
}

TEST(strong_type, unwrap) {
  // No non-const lvalue reference for normal types
  cina::strong_type<int, "Tag"> st;
  EXPECT_TRUE((std::same_as<decltype(st.unwrap()), const int&>));

  const cina::strong_type<int, "Tag"> st2;
  EXPECT_TRUE((std::same_as<decltype(st2.unwrap()), const int&>));

  cina::strong_type<const int, "Tag"> st3{1};
  EXPECT_TRUE((std::same_as<decltype(st3.unwrap()), const int&>));

  const cina::strong_type<const int, "Tag"> st4{2};
  EXPECT_TRUE((std::same_as<decltype(st4.unwrap()), const int&>));

  // Allow non-const rvalue reference
  EXPECT_TRUE((std::same_as<decltype(std::move(st).unwrap()), int&&>));
  EXPECT_TRUE((std::same_as<decltype(std::move(st2).unwrap()), const int&&>));
  EXPECT_TRUE((std::same_as<decltype(std::move(st3).unwrap()), const int&&>));
  EXPECT_TRUE((std::same_as<decltype(std::move(st4).unwrap()), const int&&>));

  // Allow non-const lvalue reference for reference types
  // Ensure shallow const
  int i{};
  cina::strong_type<int&, "Tag"> rt{i};
  EXPECT_TRUE((std::same_as<decltype(rt.unwrap()), int&>));

  const cina::strong_type<int&, "Tag"> rt2{i};
  EXPECT_TRUE((std::same_as<decltype(rt2.unwrap()), int&>));

  cina::strong_type<const int&, "Tag"> rt3{i};
  EXPECT_TRUE((std::same_as<decltype(rt3.unwrap()), const int&>));

  cina::strong_type<const int&, "Tag"> rt4{i};
  EXPECT_TRUE((std::same_as<decltype(rt4.unwrap()), const int&>));

  // Allow non-const lvalue reference for pointer types
  // Ensure shallow const
  cina::strong_type<int*, "Tag"> pt{&i};
  EXPECT_TRUE((std::same_as<decltype(pt.unwrap()), int*>));

  const cina::strong_type<int*, "Tag"> pt2{&i};
  EXPECT_TRUE((std::same_as<decltype(pt2.unwrap()), int*>));

  cina::strong_type<const int*, "Tag"> pt3{&i};
  EXPECT_TRUE((std::same_as<decltype(pt3.unwrap()), const int*>));

  const cina::strong_type<const int*, "Tag"> pt4{&i};
  EXPECT_TRUE((std::same_as<decltype(pt4.unwrap()), const int*>));

  // Check some properties of unwrap() for references
  EXPECT_EQ(i, 0);
  rt.unwrap() = 5;
  EXPECT_EQ(i, 5);

  // Check some properties of unwrap() for pointers
  *pt.unwrap() = 6;
  EXPECT_EQ(i, 6);
}