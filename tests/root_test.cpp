#include "func/factory.hpp"
#include "func/operators.hpp"
#include "func/root.hpp"

#include <gtest/gtest.h>

TEST(Root, ZeroIterationsReturnsStart) {
  const func::TFunctionFactory factory;
  const func::TFunction shifted = *factory.Create("ident") - *factory.Create("const", 2.0);
  EXPECT_DOUBLE_EQ(func::FindRoot(shifted, 0.0, 0, 1.0), 0.0);
}

TEST(Root, OneStepReachesLinearRoot) {
  const func::TFunctionFactory factory;
  const func::TFunction shifted = *factory.Create("ident") - *factory.Create("const", 2.0);
  EXPECT_DOUBLE_EQ(func::FindRoot(shifted, 0.0, 1, 1.0), 2.0);
  EXPECT_DOUBLE_EQ(func::FindRoot(shifted, 5.0, 1, 1.0), 2.0);
}

TEST(Root, DescendsToSquareRoot) {
  const func::TFunctionFactory factory;
  const func::TFunction equation =
      *factory.Create("power", 2) - *factory.Create("const", 4.0);
  EXPECT_NEAR(func::FindRoot(equation, 3.0, 80, 0.05), 2.0, 1e-6);
  EXPECT_NEAR(func::FindRoot(equation, -3.0, 80, 0.05), -2.0, 1e-6);
}
