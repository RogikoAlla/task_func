#include "func/factory.hpp"

#include <gtest/gtest.h>

#include <cmath>

TEST(Power, ValueDerivativeAndString) {
  const func::TFunctionFactory factory;
  const func::TFunctionPtr square = factory.Create("power", 2.0);
  EXPECT_DOUBLE_EQ((*square)(4.0), 16.0);
  EXPECT_DOUBLE_EQ((*square)(-3.0), 9.0);
  EXPECT_DOUBLE_EQ((*square)(0.0), 0.0);
  EXPECT_DOUBLE_EQ(square->GetDeriv(3.0), 6.0);
  EXPECT_DOUBLE_EQ(square->GetDeriv(0.0), 0.0);
  EXPECT_EQ(square->ToString(), "x^2");
  EXPECT_EQ(square->Type(), "power");
}

TEST(Power, NegativeBaseWithFractionalExponentIsNan) {
  const func::TFunctionFactory factory;
  const func::TFunctionPtr root = factory.Create("power", 0.5);
  EXPECT_NO_THROW((*root)(-1.0));
  EXPECT_TRUE(std::isnan((*root)(-1.0)));
}

TEST(Power, RejectsMissingExponent) {
  const func::TFunctionFactory factory;
  EXPECT_THROW(factory.Create("power"), std::logic_error);
}
