#include "func/factory.hpp"
#include "func/operators.hpp"

#include <gtest/gtest.h>

TEST(Multiplication, MultipliesPointwise) {
  const func::TFunctionFactory factory;
  const auto square = factory.Create("power", 2);
  const auto three = factory.Create("const", 3.0);
  const func::TFunction product = *square * *three;
  EXPECT_DOUBLE_EQ(product(2.0), 12.0);
  EXPECT_DOUBLE_EQ(product(0.0), 0.0);
  EXPECT_DOUBLE_EQ(product(-2.0), 12.0);
  EXPECT_DOUBLE_EQ(product.GetDeriv(2.0), 12.0);
  EXPECT_DOUBLE_EQ(product.GetDeriv(0.0), 0.0);
  EXPECT_DOUBLE_EQ(product.GetDeriv(-2.0), -12.0);
}

TEST(Multiplication, UsesProductRuleForTwoVariables) {
  const func::TFunctionFactory factory;
  const auto x = factory.Create("ident");
  const func::TFunction square = *x * *x;
  EXPECT_DOUBLE_EQ(square(4.0), 16.0);
  EXPECT_DOUBLE_EQ(square.GetDeriv(4.0), 8.0);
}
