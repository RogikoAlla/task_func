#include "func/factory.hpp"
#include "func/operators.hpp"

#include <gtest/gtest.h>

#include <cmath>

TEST(Division, DividesPointwise) {
  const func::TFunctionFactory factory;
  const auto eight = factory.Create("const", 8.0);
  const auto two = factory.Create("const", 2.0);
  const func::TFunction quotient = *eight / *two;
  EXPECT_DOUBLE_EQ(quotient(0.0), 4.0);
  EXPECT_DOUBLE_EQ(quotient(5.0), 4.0);
  EXPECT_DOUBLE_EQ(quotient.GetDeriv(1.0), 0.0);
}

TEST(Division, ZeroDenominatorIsNotAnException) {
  const func::TFunctionFactory factory;
  const auto one = factory.Create("const", 1.0);
  const auto x = factory.Create("ident");
  const func::TFunction quotient = *one / *x;
  EXPECT_NO_THROW(quotient(0.0));
  EXPECT_TRUE(std::isinf(quotient(0.0)));
  EXPECT_DOUBLE_EQ(quotient(2.0), 0.5);
  EXPECT_NO_THROW(quotient.GetDeriv(0.0));
  EXPECT_TRUE(std::isinf(quotient.GetDeriv(0.0)));
  EXPECT_DOUBLE_EQ(quotient.GetDeriv(2.0), -0.25);
}
