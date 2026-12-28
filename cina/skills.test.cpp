#include <cina/skills.hpp>
#include <cina/type_factory.hpp>

#include <gtest/gtest.h>

#include <concepts>
#include <optional>
#include <string>

TEST(skills, dereference) {
  using test_type = cina::new_type<int, "Tag">;
  using const_test_type = cina::new_type<const int, "Tag2">;

  // No non-const access to non-reference types
  test_type t1{5};
  EXPECT_TRUE((std::same_as<decltype(*t1), const int&>));
  EXPECT_EQ(*t1, 5);

  const test_type t2{5};
  EXPECT_TRUE((std::same_as<decltype(*t2), const int&>));
  EXPECT_EQ(*t2, 5);

  const_test_type ct1{};
  EXPECT_TRUE((std::same_as<decltype(*ct1), const int&>));
  EXPECT_EQ(*ct1, 0);

  const const_test_type ct2{};
  EXPECT_TRUE((std::same_as<decltype(*ct2), const int&>));
  EXPECT_EQ(*ct2, 0);

  // Test we get rvalue-references when moving non-reference types
  EXPECT_TRUE((std::same_as<decltype(*std::move(t1)), int&&>));
  EXPECT_TRUE((std::same_as<decltype(*std::move(t2)), const int&&>));
  EXPECT_TRUE((std::same_as<decltype(*std::move(ct1)), const int&&>));
  EXPECT_TRUE((std::same_as<decltype(*std::move(ct2)), const int&&>));

  // Test that references have shallow const
  using test_view = cina::new_type<int&, "View">;
  int i{};
  test_view tv{i};
  EXPECT_TRUE((std::same_as<decltype(*tv), int&>));
  *tv = 5;
  EXPECT_EQ(i, 5);

  const test_view tv2{i};
  EXPECT_TRUE((std::same_as<decltype(*tv2), int&>));
  *tv2 = 10;
  EXPECT_EQ(i, 10);

  using const_test_view = cina::new_type<const int&, "View">;
  const_test_view ctv{i};
  EXPECT_TRUE((std::same_as<decltype(*ctv), const int&>));

  const const_test_view ctv2{i};
  EXPECT_TRUE((std::same_as<decltype(*ctv2), const int&>));

  // Test that pointers dereference to references and have shallow const
  using test_pointer = cina::new_type<int*, "Pointer">;
  test_pointer tp{&i};
  EXPECT_TRUE((std::same_as<decltype(*tp), int&>));
  EXPECT_EQ(&*tp, &i);
  *tp = 20;
  EXPECT_EQ(i, 20);

  const test_pointer tp2{&i};
  EXPECT_TRUE((std::same_as<decltype(*tp2), int&>));
  EXPECT_EQ(&*tp2, &i);
  *tp2 = 25;
  EXPECT_EQ(i, 25);

  using const_test_pointer = cina::new_type<const int*, "Pointer">;
  const_test_pointer ctp1{&i};
  EXPECT_TRUE((std::same_as<decltype(*ctp1), const int&>));

  const const_test_pointer ctp2{&i};
  EXPECT_TRUE((std::same_as<decltype(*ctp2), const int&>));
}

TEST(skills, indirection) {
  struct test {
    int foo() { return 10; }

    int foo() const { return 20; }
  };

  using test_type = cina::new_type<test, "Tag">;
  test_type t1{};
  EXPECT_TRUE((std::same_as<decltype(t1.operator->()), test*>));
  EXPECT_EQ(t1->foo(), 10);

  const test_type t2{};
  EXPECT_TRUE((std::same_as<decltype(t2.operator->()), const test*>));
  EXPECT_EQ(t2->foo(), 20);

  using const_test_type = cina::new_type<const test, "Tag">;
  const_test_type ct1{};
  EXPECT_TRUE((std::same_as<decltype(ct1.operator->()), const test*>));
  EXPECT_EQ(ct1->foo(), 20);

  const const_test_type ct2{};
  EXPECT_TRUE((std::same_as<decltype(ct2.operator->()), const test*>));
  EXPECT_EQ(ct2->foo(), 20);
}