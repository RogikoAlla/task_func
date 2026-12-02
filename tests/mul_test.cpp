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
  EXPECT_THROW(product.GetDeriv(1.0), std::logic_error);
}
