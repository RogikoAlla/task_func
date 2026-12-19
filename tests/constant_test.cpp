#include "func/factory.hpp"

#include <gtest/gtest.h>

// Константа не зависит от x, производная 0, целое печатается без дроби.
TEST(Constant, ValueDerivativeAndString) {
  const func::TFunctionFactory factory;
  const func::TFunctionPtr whole = factory.Create("const", 5.0);
  EXPECT_DOUBLE_EQ((*whole)(0.0), 5.0);
  EXPECT_DOUBLE_EQ((*whole)(12.0), 5.0);
  EXPECT_DOUBLE_EQ(whole->GetDeriv(-3.0), 0.0);
  EXPECT_EQ(whole->ToString(), "5");
  EXPECT_EQ(whole->Type(), "const");

  const func::TFunctionPtr fractional = factory.Create("const", -2.5);
  EXPECT_DOUBLE_EQ((*fractional)(1.0), -2.5);
  EXPECT_EQ(fractional->ToString(), "-2.500000");
}

// const без числа или со списком даёт исключение.
TEST(Constant, RejectsMissingParameter) {
  const func::TFunctionFactory factory;
  EXPECT_THROW(factory.Create("const"), std::logic_error);
  EXPECT_THROW(factory.Create("const", std::vector<double>{1.0}),
               std::logic_error);
}
