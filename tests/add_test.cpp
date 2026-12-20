#include "func/factory.hpp"
#include "func/operators.hpp"

#include <gtest/gtest.h>

#include <vector>

// Сумма считается в точке, производная — сумма производных.
TEST(Addition, AddsPointwise) {
  const func::TFunctionFactory factory;
  const auto x = factory.Create("ident");
  const auto three = factory.Create("const", 3.0);
  const func::TFunction sum = *x + *three;
  EXPECT_DOUBLE_EQ(sum(0.0), 3.0);
  EXPECT_DOUBLE_EQ(sum(2.0), 5.0);
  EXPECT_DOUBLE_EQ(sum(-4.0), -1.0);
  EXPECT_EQ(sum.Type(), "expression");
  EXPECT_EQ(sum.ToString(), "(expr)");
  EXPECT_DOUBLE_EQ(sum.GetDeriv(1.0), 1.0);
  EXPECT_DOUBLE_EQ(sum.GetDeriv(-4.0), 1.0);

  const func::TFunction nested = sum + *three;
  EXPECT_DOUBLE_EQ(nested(2.0), 8.0);
  EXPECT_DOUBLE_EQ(nested.GetDeriv(2.0), 1.0);
}

// Сумма x^2 и полинома из примера, производная в точках 1 и 2.
TEST(Addition, AddsPowerAndPolynomialFromExample) {
  const func::TFunctionFactory factory;
  const auto f = factory.Create("power", 2);
  const auto g = factory.Create("polynomial", std::vector<double>{7, 0, 3, 15});
  const func::TFunction sum = *f + *g;
  EXPECT_DOUBLE_EQ(sum(1.0), 26.0);
  EXPECT_DOUBLE_EQ(sum(10.0), 15407.0);
  EXPECT_DOUBLE_EQ(sum.GetDeriv(1.0), 53.0);
  EXPECT_DOUBLE_EQ(sum.GetDeriv(2.0), 196.0);
}
