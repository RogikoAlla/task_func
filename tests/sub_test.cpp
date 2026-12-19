#include "func/factory.hpp"
#include "func/operators.hpp"

#include <gtest/gtest.h>

// Разность x^2 - 1 и её производная 2x.
TEST(Subtraction, SubtractsPointwise) {
  const func::TFunctionFactory factory;
  const auto square = factory.Create("power", 2);
  const auto one = factory.Create("const", 1.0);
  const func::TFunction diff = *square - *one;
  EXPECT_DOUBLE_EQ(diff(3.0), 8.0);
  EXPECT_DOUBLE_EQ(diff(0.0), -1.0);
  EXPECT_DOUBLE_EQ(diff(-2.0), 3.0);
  EXPECT_DOUBLE_EQ(diff.GetDeriv(3.0), 6.0);
  EXPECT_DOUBLE_EQ(diff.GetDeriv(0.0), 0.0);
  EXPECT_DOUBLE_EQ(diff.GetDeriv(-2.0), -4.0);
}
