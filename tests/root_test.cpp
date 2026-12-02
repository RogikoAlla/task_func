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
